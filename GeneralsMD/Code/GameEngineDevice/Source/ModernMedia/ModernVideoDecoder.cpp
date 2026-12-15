#include "ModernMedia/ModernVideoDecoder.h"

#include "Common/AudioAffect.h"
#include "GameClient/VideoPlayer.h"
#include "ModernMedia/ModernAudioCompat.h"

// The legacy BaseType.h defines function-like min/max macros. They break
// std::min/std::max in this translation unit, so remove them before STL use.
#ifdef min
# undef min
#endif
#ifdef max
# undef max
#endif

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdio>
#include <cstring>
#include <new>
#include <new>
#include <string>

namespace ModernMedia
{
    namespace
    {
        using Clock = std::chrono::steady_clock;

        AVPixelFormat GetDestinationFormat(int format, int& bytesPerPixel)
        {
            switch (format) {
                case VideoBuffer::TYPE_X8R8G8B8:
                    bytesPerPixel = 4;
                    return AV_PIX_FMT_BGRA;
                case VideoBuffer::TYPE_R8G8B8:
                    bytesPerPixel = 3;
                    return AV_PIX_FMT_BGR24;
                case VideoBuffer::TYPE_R5G6B5:
                    bytesPerPixel = 2;
                    return AV_PIX_FMT_RGB565LE;
                case VideoBuffer::TYPE_X1R5G5B5:
                    bytesPerPixel = 2;
                    return AV_PIX_FMT_RGB555LE;
                default:
                    bytesPerPixel = 0;
                    return AV_PIX_FMT_NONE;
            }
        }
    }

    struct VideoDecoder::Impl
    {
        std::string path;
        AVFormatContext* format = nullptr;
        AVCodecContext* codec = nullptr;
        AVPacket* packet = nullptr;
        AVFrame* frame = nullptr;
        SwsContext* scaler = nullptr;
        int streamIndex = -1;
        int frameIndex = -1;
        int frameCount = 0;
        int width = 0;
        int height = 0;
        double frameDurationSeconds = 1.0 / 30.0;
        Clock::time_point nextPresentationTime = Clock::now();
        bool frameValid = false;
        bool flushSent = false;
        void* audioVoice = nullptr;

        explicit Impl(const char* filePath)
            : path(filePath ? filePath : "")
        {
        }

        ~Impl()
        {
            CloseVideo();
            if (audioVoice) {
                ModernAudio_StopVoice(audioVoice);
                audioVoice = nullptr;
            }
        }

        void CloseVideo()
        {
            if (scaler) {
                sws_freeContext(scaler);
                scaler = nullptr;
            }
            av_frame_free(&frame);
            av_packet_free(&packet);
            avcodec_free_context(&codec);
            if (format) {
                avformat_close_input(&format);
            }
            streamIndex = -1;
            frameValid = false;
            flushSent = false;
        }

        bool OpenVideo(bool startAudio)
        {
            CloseVideo();
            if (path.empty() || avformat_open_input(&format, path.c_str(), nullptr, nullptr) < 0) {
                return false;
            }
            if (avformat_find_stream_info(format, nullptr) < 0) {
                CloseVideo();
                return false;
            }

            const AVCodec* decoder = nullptr;
            streamIndex = av_find_best_stream(
                format, AVMEDIA_TYPE_VIDEO, -1, -1, &decoder, 0);
            if (streamIndex < 0 || !decoder) {
                CloseVideo();
                return false;
            }

            AVStream* stream = format->streams[streamIndex];
            codec = avcodec_alloc_context3(decoder);
            packet = av_packet_alloc();
            frame = av_frame_alloc();
            if (!codec || !packet || !frame ||
                avcodec_parameters_to_context(codec, stream->codecpar) < 0 ||
                avcodec_open2(codec, decoder, nullptr) < 0) {
                CloseVideo();
                return false;
            }

            width = codec->width;
            height = codec->height;
            frameCount = stream->nb_frames > 0
                ? static_cast<int>(std::min<std::int64_t>(stream->nb_frames, INT_MAX))
                : 0;

            AVRational rate = av_guess_frame_rate(format, stream, nullptr);
            if (rate.num > 0 && rate.den > 0) {
                frameDurationSeconds = static_cast<double>(rate.den) / rate.num;
            } else {
                frameDurationSeconds = 1.0 / 30.0;
            }

            if (frameCount <= 0 && stream->duration > 0 &&
                stream->time_base.num > 0 && stream->time_base.den > 0) {
                const double duration =
                    static_cast<double>(stream->duration) * stream->time_base.num /
                    stream->time_base.den;
                frameCount = static_cast<int>(std::min<double>(
                    duration / frameDurationSeconds, static_cast<double>(INT_MAX)));
            }

            frameIndex = -1;
            if (!DecodeNextFrame()) {
                CloseVideo();
                return false;
            }
            nextPresentationTime = Clock::now();

            if (startAudio && !audioVoice) {
                // Bink's embedded soundtrack is decoded independently from the
                // same original .bik asset; it is not extracted or rewritten.
                audioVoice = ModernAudio_PlayFilePath(path.c_str(), 0.8f);
            }
            return true;
        }

        bool DecodeNextFrame()
        {
            if (!format || !codec || !frame || !packet) {
                return false;
            }

            for (;;) {
                const int readResult = av_read_frame(format, packet);
                if (readResult >= 0) {
                    if (packet->stream_index == streamIndex) {
                        int sendResult = avcodec_send_packet(codec, packet);
                        if (sendResult == AVERROR(EAGAIN)) {
                            av_packet_unref(packet);
                            continue;
                        }
                        av_packet_unref(packet);
                        if (sendResult < 0) {
                            continue;
                        }

                        for (;;) {
                            const int receiveResult = avcodec_receive_frame(codec, frame);
                            if (receiveResult == AVERROR(EAGAIN) ||
                                receiveResult == AVERROR_EOF) {
                                break;
                            }
                            if (receiveResult < 0) {
                                return false;
                            }

                            ++frameIndex;
                            width = frame->width;
                            height = frame->height;
                            frameValid = true;
                            return true;
                        }
                    } else {
                        av_packet_unref(packet);
                    }
                    continue;
                }

                if (!flushSent) {
                    flushSent = true;
                    if (avcodec_send_packet(codec, nullptr) >= 0) {
                        for (;;) {
                            const int receiveResult = avcodec_receive_frame(codec, frame);
                            if (receiveResult == AVERROR(EAGAIN) ||
                                receiveResult == AVERROR_EOF) {
                                break;
                            }
                            if (receiveResult < 0) {
                                return false;
                            }

                            ++frameIndex;
                            width = frame->width;
                            height = frame->height;
                            frameValid = true;
                            return true;
                        }
                    }
                }
                frameValid = false;
                return false;
            }
        }

        bool Ready() const
        {
            return frameValid && Clock::now() >= nextPresentationTime;
        }

        void Advance()
        {
            if (!DecodeNextFrame()) {
                return;
            }
            nextPresentationTime = Clock::now() +
                std::chrono::duration_cast<Clock::duration>(
                    std::chrono::duration<double>(frameDurationSeconds));
        }

        bool Seek(int targetFrame)
        {
            if (targetFrame < 0 || (frameCount > 0 && targetFrame >= frameCount)) {
                return false;
            }

            // The Bink demuxer's portable seek support can be limited to the
            // stream start. Reopen and decode forward to guarantee frame-index
            // semantics instead of trusting a partially supported random seek.
            if (!OpenVideo(false)) {
                return false;
            }
            while (frameIndex < targetFrame) {
                if (!DecodeNextFrame()) {
                    return false;
                }
            }
            nextPresentationTime = Clock::now();
            return frameValid && frameIndex == targetFrame;
        }

        void Render(VideoBuffer* buffer)
        {
            if (!buffer || !frameValid || !frame) {
                return;
            }

            int bytesPerPixel = 0;
            const AVPixelFormat destinationFormat =
                GetDestinationFormat(static_cast<int>(buffer->format()), bytesPerPixel);
            if (destinationFormat == AV_PIX_FMT_NONE || bytesPerPixel == 0) {
                return;
            }

            const int outputWidth = static_cast<int>(buffer->width());
            const int outputHeight = static_cast<int>(buffer->height());
            if (outputWidth <= 0 || outputHeight <= 0 ||
                buffer->pitch() < static_cast<UnsignedInt>(outputWidth * bytesPerPixel)) {
                return;
            }

            scaler = sws_getCachedContext(
                scaler,
                frame->width,
                frame->height,
                static_cast<AVPixelFormat>(frame->format),
                outputWidth,
                outputHeight,
                destinationFormat,
                SWS_BILINEAR,
                nullptr,
                nullptr,
                nullptr);
            if (!scaler) {
                return;
            }

            void* lockedMemory = buffer->lock();
            if (!lockedMemory) {
                return;
            }

            auto* destination = static_cast<std::uint8_t*>(lockedMemory) +
                static_cast<std::size_t>(buffer->yPos()) * buffer->pitch() +
                static_cast<std::size_t>(buffer->xPos()) * bytesPerPixel;
            std::uint8_t* destinationPlanes[4] = { destination, nullptr, nullptr, nullptr };
            int destinationLines[4] = {
                static_cast<int>(buffer->pitch()), 0, 0, 0
            };

            sws_scale(
                scaler,
                frame->data,
                frame->linesize,
                0,
                frame->height,
                destinationPlanes,
                destinationLines);
            buffer->unlock();
        }
    };

    VideoDecoder::VideoDecoder(const char* filePath)
        : m_impl(new Impl(filePath))
    {
        if (!m_impl->OpenVideo(true)) {
            m_impl.reset();
        }
    }

    VideoDecoder::~VideoDecoder() = default;

    bool VideoDecoder::IsValid() const
    {
        return m_impl && m_impl->frameValid;
    }

    void VideoDecoder::Update()
    {
        // FFmpeg decoding is performed synchronously when advancing. This
        // method intentionally remains lightweight for the legacy player API.
    }

    bool VideoDecoder::IsFrameReady() const
    {
        return m_impl && m_impl->Ready();
    }

    void VideoDecoder::Render(VideoBuffer* buffer)
    {
        if (m_impl) m_impl->Render(buffer);
    }

    bool VideoDecoder::NextFrame()
    {
        if (!m_impl || !m_impl->frameValid) {
            return false;
        }
        m_impl->Advance();
        return m_impl->frameValid;
    }

    bool VideoDecoder::SeekToFrame(int frameIndex)
    {
        return m_impl && m_impl->Seek(frameIndex);
    }

    int VideoDecoder::Width() const { return m_impl ? m_impl->width : 0; }
    int VideoDecoder::Height() const { return m_impl ? m_impl->height : 0; }
    int VideoDecoder::FrameIndex() const { return m_impl ? m_impl->frameIndex : -1; }
    int VideoDecoder::FrameCount() const { return m_impl ? m_impl->frameCount : 0; }

    VideoDecoder* OpenVideo(const char* filePath)
    {
        VideoDecoder* decoder = new (std::nothrow) VideoDecoder(filePath);
        if (!decoder || !decoder->IsValid()) {
            delete decoder;
            return nullptr;
        }
        return decoder;
    }
}
