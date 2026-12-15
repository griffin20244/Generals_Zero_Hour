#include "ModernMedia/ModernAudioCompat.h"

#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

// Win32 headers may have been loaded by the legacy PCH before this file.
// Prevent their function-like min/max macros from corrupting std::min/max.
#ifdef min
# undef min
#endif
#ifdef max
# undef max
#endif

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/samplefmt.h>
#include <libswresample/swresample.h>
}

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <new>
#include <cerrno>
#include <string>
#include <unordered_map>
#include <vector>

struct ModernAudioDriver {};
struct ModernAudioProvider {};

struct ModernAudioVoice
{
    ma_audio_buffer buffer{};
    ma_sound sound{};
    std::vector<float> pcm;
    bool bufferInitialized = false;
    bool soundInitialized = false;
    bool is3D = false;
    bool isStream = false;
    bool started = false;
    bool completed = false;
    bool paused = false;
    float volume = 1.0f;
    float pan = 0.5f;
    float pitch = 1.0f;
    float minDistance = 1.0f;
    float maxDistance = 100.0f;
    float occlusion = 0.0f;
    S32 loopCount = 1;
    S32 loopsPlayed = 0;
    U32 userData[4] = {0, 0, 0, 0};
    AILSAMPLECB sampleCallback = nullptr;
    AIL3DSAMPLECB sample3DCallback = nullptr;
    AILSTREAMCB streamCallback = nullptr;
    U32 sampleRate = 0;
    U32 channels = 0;
};

namespace
{
    struct AudioPcm
    {
        std::vector<float> samples;
        int channels = 0;
        int sampleRate = 0;
    };

    struct MemoryInput
    {
        const std::uint8_t* data = nullptr;
        std::size_t size = 0;
        std::size_t position = 0;
    };

    struct ListenerState
    {
        float x = 0.0f, y = 0.0f, z = 0.0f;
        float fx = 0.0f, fy = 0.0f, fz = -1.0f;
        float ux = 0.0f, uy = 1.0f, uz = 0.0f;
    };

    ma_engine g_engine{};
    bool g_engineInitialized = false;
    ModernAudioDriver g_driver;
    ModernAudioProvider g_provider;
    ListenerState g_listener;
    std::vector<ModernAudioVoice*> g_voices;
    std::unordered_map<const void*, std::size_t> g_memoryFiles;

    AILFILEOPENCB g_fileOpen = nullptr;
    AILFILECLOSECB g_fileClose = nullptr;
    AILFILESEEKCB g_fileSeek = nullptr;
    AILFILEREADCB g_fileRead = nullptr;

    constexpr int kMemoryIoBufferSize = 32768;

    int ReadMemory(void* opaque, std::uint8_t* destination, int requested)
    {
        MemoryInput* input = static_cast<MemoryInput*>(opaque);
        if (!input || !destination || requested <= 0 || input->position >= input->size) {
            return AVERROR_EOF;
        }

        const std::size_t remaining = input->size - input->position;
        const std::size_t count = std::min<std::size_t>(remaining, static_cast<std::size_t>(requested));
        std::memcpy(destination, input->data + input->position, count);
        input->position += count;
        return static_cast<int>(count);
    }

    std::int64_t SeekMemory(void* opaque, std::int64_t offset, int whence)
    {
        MemoryInput* input = static_cast<MemoryInput*>(opaque);
        if (!input) {
            return AVERROR(EINVAL);
        }

        if (whence & AVSEEK_SIZE) {
            return static_cast<std::int64_t>(input->size);
        }

        whence &= ~AVSEEK_FORCE;
        std::int64_t base = 0;
        switch (whence) {
            case SEEK_SET: base = 0; break;
            case SEEK_CUR: base = static_cast<std::int64_t>(input->position); break;
            case SEEK_END: base = static_cast<std::int64_t>(input->size); break;
            default: return AVERROR(EINVAL);
        }

        const std::int64_t next = base + offset;
        if (next < 0 || static_cast<std::uint64_t>(next) > input->size) {
            return AVERROR(EINVAL);
        }

        input->position = static_cast<std::size_t>(next);
        return next;
    }

    bool EnsureEngine()
    {
        if (g_engineInitialized) {
            return true;
        }

        ma_engine_config config = ma_engine_config_init();
        const ma_result result = ma_engine_init(&config, &g_engine);
        if (result != MA_SUCCESS) {
            return false;
        }

        g_engineInitialized = true;
        return true;
    }

    void DestroyVoice(ModernAudioVoice* voice)
    {
        if (!voice) {
            return;
        }

        auto it = std::find(g_voices.begin(), g_voices.end(), voice);
        if (it == g_voices.end()) {
            // The audio engine may already have shut down and released this handle.
            return;
        }
        g_voices.erase(it);

        if (voice->soundInitialized) {
            ma_sound_stop(&voice->sound);
            ma_sound_uninit(&voice->sound);
            voice->soundInitialized = false;
        }
        if (voice->bufferInitialized) {
            ma_audio_buffer_uninit(&voice->buffer);
            voice->bufferInitialized = false;
        }

        delete voice;
    }

    void DestroyAllVoices()
    {
        while (!g_voices.empty()) {
            DestroyVoice(g_voices.back());
        }
    }

    bool AppendFrame(AVCodecContext* codec, SwrContext*& resampler,
                     AVFrame* frame, AudioPcm& output)
    {
        if (!codec || !frame) {
            return false;
        }

        int inputChannels = 0;
#if LIBAVUTIL_VERSION_MAJOR >= 57
        inputChannels = codec->ch_layout.nb_channels;
        if (inputChannels <= 0) {
            inputChannels = frame->ch_layout.nb_channels;
        }
#else
        inputChannels = codec->channels;
#endif
        inputChannels = std::max(1, std::min(inputChannels, static_cast<int>(MA_MAX_CHANNELS)));
        const int rate = codec->sample_rate > 0 ? codec->sample_rate : 48000;

        if (!resampler) {
#if LIBAVUTIL_VERSION_MAJOR >= 57
            AVChannelLayout inputLayout;
            if (frame->ch_layout.nb_channels > 0) {
                av_channel_layout_copy(&inputLayout, &frame->ch_layout);
            } else {
                av_channel_layout_default(&inputLayout, inputChannels);
            }

            AVChannelLayout outputLayout;
            av_channel_layout_default(&outputLayout, inputChannels);
            const int result = swr_alloc_set_opts2(
                &resampler,
                &outputLayout,
                AV_SAMPLE_FMT_FLT,
                rate,
                &inputLayout,
                static_cast<AVSampleFormat>(frame->format),
                codec->sample_rate > 0 ? codec->sample_rate : rate,
                0,
                nullptr);
            av_channel_layout_uninit(&inputLayout);
            av_channel_layout_uninit(&outputLayout);
            if (result < 0 || !resampler) {
                return false;
            }
#else
            const std::int64_t layout = av_get_default_channel_layout(inputChannels);
            resampler = swr_alloc_set_opts(
                nullptr, layout, AV_SAMPLE_FMT_FLT, rate,
                layout, static_cast<AVSampleFormat>(frame->format),
                codec->sample_rate > 0 ? codec->sample_rate : rate,
                0, nullptr);
            if (!resampler) {
                return false;
            }
#endif
            if (swr_init(resampler) < 0) {
                swr_free(&resampler);
                return false;
            }

            output.channels = inputChannels;
            output.sampleRate = rate;
        }

        const int outputCapacity = swr_get_out_samples(resampler, frame->nb_samples);
        if (outputCapacity <= 0) {
            return true;
        }

        const std::size_t oldSize = output.samples.size();
        output.samples.resize(oldSize + static_cast<std::size_t>(outputCapacity) * output.channels);
        std::uint8_t* destination[1] = {
            reinterpret_cast<std::uint8_t*>(output.samples.data() + oldSize)
        };

        const int converted = swr_convert(
            resampler,
            destination,
            outputCapacity,
            const_cast<const std::uint8_t**>(frame->extended_data),
            frame->nb_samples);
        if (converted < 0) {
            output.samples.resize(oldSize);
            return false;
        }

        output.samples.resize(oldSize + static_cast<std::size_t>(converted) * output.channels);
        return true;
    }

    bool DecodeAudioFormatContext(AVFormatContext* format, AudioPcm& output)
    {
        if (!format || avformat_find_stream_info(format, nullptr) < 0) {
            return false;
        }

        const AVCodec* decoder = nullptr;
        const int streamIndex = av_find_best_stream(
            format, AVMEDIA_TYPE_AUDIO, -1, -1, &decoder, 0);
        if (streamIndex < 0 || !decoder) {
            return false;
        }

        AVStream* stream = format->streams[streamIndex];
        AVCodecContext* codec = avcodec_alloc_context3(decoder);
        if (!codec) {
            return false;
        }

        bool success = false;
        SwrContext* resampler = nullptr;
        AVPacket* packet = av_packet_alloc();
        AVFrame* frame = av_frame_alloc();

        if (!packet || !frame ||
            avcodec_parameters_to_context(codec, stream->codecpar) < 0 ||
            avcodec_open2(codec, decoder, nullptr) < 0) {
            goto cleanup;
        }

#if LIBAVUTIL_VERSION_MAJOR >= 57
        if (codec->ch_layout.nb_channels <= 0) {
            av_channel_layout_default(&codec->ch_layout, 2);
        }
#endif

        while (av_read_frame(format, packet) >= 0) {
            if (packet->stream_index == streamIndex) {
                if (avcodec_send_packet(codec, packet) >= 0) {
                    for (;;) {
                        const int receiveResult = avcodec_receive_frame(codec, frame);
                        if (receiveResult == AVERROR(EAGAIN) || receiveResult == AVERROR_EOF) {
                            break;
                        }
                        if (receiveResult < 0 || !AppendFrame(codec, resampler, frame, output)) {
                            av_packet_unref(packet);
                            goto cleanup;
                        }
                        av_frame_unref(frame);
                    }
                }
            }
            av_packet_unref(packet);
        }

        if (avcodec_send_packet(codec, nullptr) >= 0) {
            for (;;) {
                const int receiveResult = avcodec_receive_frame(codec, frame);
                if (receiveResult == AVERROR(EAGAIN) || receiveResult == AVERROR_EOF) {
                    break;
                }
                if (receiveResult < 0 || !AppendFrame(codec, resampler, frame, output)) {
                    goto cleanup;
                }
                av_frame_unref(frame);
            }
        }

        if (resampler && !output.samples.empty()) {
            const int capacity = swr_get_out_samples(resampler, 0);
            if (capacity > 0) {
                const std::size_t oldSize = output.samples.size();
                output.samples.resize(oldSize + static_cast<std::size_t>(capacity) * output.channels);
                std::uint8_t* destination[1] = {
                    reinterpret_cast<std::uint8_t*>(output.samples.data() + oldSize)
                };
                const int flushed = swr_convert(resampler, destination, capacity, nullptr, 0);
                if (flushed >= 0) {
                    output.samples.resize(oldSize + static_cast<std::size_t>(flushed) * output.channels);
                } else {
                    output.samples.resize(oldSize);
                }
            }
        }

        success = output.channels > 0 && output.sampleRate > 0 && !output.samples.empty();

cleanup:
        swr_free(&resampler);
        av_frame_free(&frame);
        av_packet_free(&packet);
        avcodec_free_context(&codec);
        return success;
    }

    bool DecodeAudioMemory(const void* bytes, std::size_t size, AudioPcm& output)
    {
        if (!bytes || size == 0) {
            return false;
        }

        MemoryInput input;
        input.data = static_cast<const std::uint8_t*>(bytes);
        input.size = size;

        std::uint8_t* ioBuffer = static_cast<std::uint8_t*>(av_malloc(kMemoryIoBufferSize));
        if (!ioBuffer) {
            return false;
        }

        AVIOContext* io = avio_alloc_context(
            ioBuffer, kMemoryIoBufferSize, 0, &input,
            ReadMemory, nullptr, SeekMemory);
        if (!io) {
            av_free(ioBuffer);
            return false;
        }
        io->seekable = AVIO_SEEKABLE_NORMAL;

        AVFormatContext* format = avformat_alloc_context();
        if (!format) {
            avio_context_free(&io);
            return false;
        }
        format->pb = io;
        format->flags |= AVFMT_FLAG_CUSTOM_IO;

        bool success = avformat_open_input(&format, nullptr, nullptr, nullptr) >= 0;
        if (success) {
            success = DecodeAudioFormatContext(format, output);
        }

        if (format) {
            avformat_close_input(&format);
        }
        if (io) {
            av_freep(&io->buffer);
            avio_context_free(&io);
        }

        return success;
    }

    bool DecodeAudioPath(const char* path, AudioPcm& output)
    {
        if (!path || !*path) {
            return false;
        }

        AVFormatContext* format = nullptr;
        if (avformat_open_input(&format, path, nullptr, nullptr) < 0) {
            return false;
        }

        const bool success = DecodeAudioFormatContext(format, output);
        avformat_close_input(&format);
        return success;
    }

    ModernAudioVoice* CreateVoice(bool is3D, bool isStream)
    {
        if (!EnsureEngine()) {
            return nullptr;
        }

        ModernAudioVoice* voice = new (std::nothrow) ModernAudioVoice();
        if (!voice) {
            return nullptr;
        }

        voice->is3D = is3D;
        voice->isStream = isStream;
        g_voices.push_back(voice);
        return voice;
    }

    bool SetVoicePcm(ModernAudioVoice* voice, AudioPcm&& pcm)
    {
        if (!voice || pcm.channels <= 0 || pcm.sampleRate <= 0 ||
            pcm.samples.empty() || pcm.samples.size() % pcm.channels != 0) {
            return false;
        }

        if (voice->soundInitialized) {
            ma_sound_uninit(&voice->sound);
            voice->soundInitialized = false;
        }
        if (voice->bufferInitialized) {
            ma_audio_buffer_uninit(&voice->buffer);
            voice->bufferInitialized = false;
        }

        voice->pcm = std::move(pcm.samples);
        voice->channels = static_cast<U32>(pcm.channels);
        voice->sampleRate = static_cast<U32>(pcm.sampleRate);

        ma_audio_buffer_config bufferConfig = ma_audio_buffer_config_init(
            ma_format_f32,
            voice->channels,
            static_cast<ma_uint64>(voice->pcm.size() / voice->channels),
            voice->pcm.data(),
            nullptr);

        if (ma_audio_buffer_init(&bufferConfig, &voice->buffer) != MA_SUCCESS) {
            voice->pcm.clear();
            return false;
        }
        voice->bufferInitialized = true;

        const ma_uint32 soundFlags = voice->is3D ? 0 : MA_SOUND_FLAG_NO_SPATIALIZATION;
        if (ma_sound_init_from_data_source(
                &g_engine, &voice->buffer, soundFlags, nullptr, &voice->sound) != MA_SUCCESS) {
            ma_audio_buffer_uninit(&voice->buffer);
            voice->bufferInitialized = false;
            voice->pcm.clear();
            return false;
        }
        voice->soundInitialized = true;

        ma_sound_set_volume(&voice->sound, voice->volume);
        ma_sound_set_pan(&voice->sound, (voice->pan * 2.0f) - 1.0f);
        ma_sound_set_pitch(&voice->sound, voice->pitch);
        if (voice->is3D) {
            ma_sound_set_position(&voice->sound, 0.0f, 0.0f, 0.0f);
            ma_sound_set_min_distance(&voice->sound, voice->minDistance);
            ma_sound_set_max_distance(&voice->sound, voice->maxDistance);
            ma_sound_set_attenuation_model(&voice->sound, ma_attenuation_model_inverse);
        }
        return true;
    }

    bool ReadGameFile(const char* filename, std::vector<std::uint8_t>& bytes)
    {
        if (g_fileOpen && g_fileClose && g_fileSeek && g_fileRead) {
            U32 handle = 0;
            if (g_fileOpen(filename, &handle) && handle != 0) {
                const S32 fileSize = g_fileSeek(handle, 0, 2); // File::END
                if (fileSize <= 0 || g_fileSeek(handle, 0, 0) < 0) {
                    g_fileClose(handle);
                    return false;
                }

                bytes.resize(static_cast<std::size_t>(fileSize));
                std::size_t offset = 0;
                while (offset < bytes.size()) {
                    const U32 remaining = static_cast<U32>(
                        std::min<std::size_t>(bytes.size() - offset, 1024u * 1024u));
                    const U32 read = g_fileRead(handle, bytes.data() + offset, remaining);
                    if (read == 0) {
                        bytes.clear();
                        g_fileClose(handle);
                        return false;
                    }
                    offset += read;
                }

                g_fileClose(handle);
                return true;
            }
        }

        std::ifstream file(filename, std::ios::binary);
        if (!file) {
            return false;
        }
        file.seekg(0, std::ios::end);
        const std::streamoff size = file.tellg();
        if (size <= 0) {
            return false;
        }
        file.seekg(0, std::ios::beg);
        bytes.resize(static_cast<std::size_t>(size));
        file.read(reinterpret_cast<char*>(bytes.data()), size);
        return file.good() || file.gcount() == size;
    }

    bool ParseWavInfo(const void* fileBuffer, AILSOUNDINFO* info)
    {
        if (!fileBuffer || !info) {
            return false;
        }

        const auto found = g_memoryFiles.find(fileBuffer);
        if (found == g_memoryFiles.end() || found->second < 12) {
            return false;
        }

        const auto* bytes = static_cast<const std::uint8_t*>(fileBuffer);
        const std::size_t length = found->second;
        if (std::memcmp(bytes, "RIFF", 4) != 0 || std::memcmp(bytes + 8, "WAVE", 4) != 0) {
            return false;
        }

        std::uint16_t format = 0;
        std::uint16_t channels = 0;
        std::uint32_t sampleRate = 0;
        std::uint16_t bits = 0;
        std::uint16_t blockAlign = 0;
        const std::uint8_t* data = nullptr;
        std::uint32_t dataSize = 0;

        std::size_t offset = 12;
        while (offset + 8 <= length) {
            const std::uint8_t* chunk = bytes + offset;
            const std::uint32_t chunkSize =
                static_cast<std::uint32_t>(chunk[4]) |
                (static_cast<std::uint32_t>(chunk[5]) << 8) |
                (static_cast<std::uint32_t>(chunk[6]) << 16) |
                (static_cast<std::uint32_t>(chunk[7]) << 24);
            offset += 8;
            if (chunkSize > length - offset) {
                return false;
            }

            if (std::memcmp(chunk, "fmt ", 4) == 0 && chunkSize >= 16) {
                const std::uint8_t* fmt = bytes + offset;
                format = static_cast<std::uint16_t>(fmt[0] | (fmt[1] << 8));
                channels = static_cast<std::uint16_t>(fmt[2] | (fmt[3] << 8));
                sampleRate = static_cast<std::uint32_t>(fmt[4]) |
                             (static_cast<std::uint32_t>(fmt[5]) << 8) |
                             (static_cast<std::uint32_t>(fmt[6]) << 16) |
                             (static_cast<std::uint32_t>(fmt[7]) << 24);
                blockAlign = static_cast<std::uint16_t>(fmt[12] | (fmt[13] << 8));
                bits = static_cast<std::uint16_t>(fmt[14] | (fmt[15] << 8));
            } else if (std::memcmp(chunk, "data", 4) == 0) {
                data = bytes + offset;
                dataSize = chunkSize;
            }

            offset += chunkSize + (chunkSize & 1u);
        }

        if ((format != WAVE_FORMAT_PCM && format != WAVE_FORMAT_IMA_ADPCM) ||
            channels == 0 || sampleRate == 0 || !data || dataSize == 0) {
            return false;
        }

        info->format = format;
        info->channels = channels;
        info->rate = sampleRate;
        info->bits = bits;
        info->block_size = blockAlign;
        info->data = data;
        info->data_size = dataSize;
        info->file_data = fileBuffer;
        info->file_size = static_cast<U32>(length);
        return true;
    }

    bool DecodeAndSetVoice(ModernAudioVoice* voice, const void* bytes, std::size_t size)
    {
        AudioPcm pcm;
        return DecodeAudioMemory(bytes, size, pcm) && SetVoicePcm(voice, std::move(pcm));
    }

    void SetVoiceVolumePan(ModernAudioVoice* voice, float volume, float pan)
    {
        if (!voice) {
            return;
        }
        voice->volume = std::max(0.0f, volume);
        voice->pan = std::max(0.0f, std::min(1.0f, pan));
        if (voice->soundInitialized) {
            const float attenuation = voice->is3D ? (1.0f - 0.5f * voice->occlusion) : 1.0f;
            ma_sound_set_volume(&voice->sound, voice->volume * attenuation);
            ma_sound_set_pan(&voice->sound, (voice->pan * 2.0f) - 1.0f);
        }
    }

    void StartVoice(ModernAudioVoice* voice)
    {
        if (!voice || !voice->soundInitialized) {
            return;
        }
        voice->completed = false;
        voice->started = true;
        voice->paused = false;
        ma_sound_start(&voice->sound);
    }

    void StopVoice(ModernAudioVoice* voice)
    {
        if (!voice || !voice->soundInitialized) {
            return;
        }
        ma_sound_stop(&voice->sound);
        ma_sound_seek_to_pcm_frame(&voice->sound, 0);
        voice->started = false;
        voice->paused = false;
        voice->completed = false;
    }
}

void ModernAudio_RegisterMemoryFile(const void* data, std::size_t size)
{
    if (data && size > 0) {
        g_memoryFiles[data] = size;
    }
}

void ModernAudio_UnregisterMemoryFile(const void* data)
{
    if (data) {
        g_memoryFiles.erase(data);
    }
}

void ModernAudio_Update()
{
    AIL_update();
}

void* ModernAudio_PlayFilePath(const char* path, float volume)
{
    std::vector<std::uint8_t> bytes;
    if (!ReadGameFile(path, bytes)) {
        return nullptr;
    }

    AudioPcm pcm;
    if (!DecodeAudioMemory(bytes.data(), bytes.size(), pcm)) {
        // Video files are decoded from disk by FFmpeg; the game VFS path fallback
        // above is retained for streamed audio inside BIG archives.
        if (!DecodeAudioPath(path, pcm)) {
            return nullptr;
        }
    }

    ModernAudioVoice* voice = CreateVoice(false, true);
    if (!voice || !SetVoicePcm(voice, std::move(pcm))) {
        DestroyVoice(voice);
        return nullptr;
    }
    voice->loopCount = 1;
    SetVoiceVolumePan(voice, volume, 0.5f);
    StartVoice(voice);
    return voice;
}

void ModernAudio_StopVoice(void* voice)
{
    DestroyVoice(static_cast<ModernAudioVoice*>(voice));
}

void AIL_MSS_version(char* buffer, U32 bufferSize)
{
    if (buffer && bufferSize > 0) {
        std::snprintf(buffer, bufferSize, "ModernMedia / FFmpeg / miniaudio");
    }
}

S32 AIL_get_timer_highest_delay()
{
    return 0;
}

U32 AIL_sample_user_data(HSAMPLE sample, U32 index)
{
    return sample && index < 4 ? sample->userData[index] : 0;
}

U32 AIL_3D_user_data(H3DSAMPLE sample, U32 index)
{
    return sample && index < 4 ? sample->userData[index] : 0;
}

void AIL_set_file_callbacks(AILFILEOPENCB openProc, AILFILECLOSECB closeProc,
                            AILFILESEEKCB seekProc, AILFILEREADCB readProc)
{
    g_fileOpen = openProc;
    g_fileClose = closeProc;
    g_fileSeek = seekProc;
    g_fileRead = readProc;
}

void AIL_register_EOS_callback(HSAMPLE sample, AILSAMPLECB callback)
{
    if (sample) sample->sampleCallback = callback;
}
void AIL_register_3D_EOS_callback(H3DSAMPLE sample, AIL3DSAMPLECB callback)
{
    if (sample) sample->sample3DCallback = callback;
}
void AIL_register_stream_callback(HSTREAM stream, AILSTREAMCB callback)
{
    if (stream) stream->streamCallback = callback;
}
void AIL_stop_sample(HSAMPLE sample) { StopVoice(sample); }
void AIL_stop_3D_sample(H3DSAMPLE sample) { StopVoice(sample); }
void AIL_pause_stream(HSTREAM stream, S32 pause)
{
    if (!stream || !stream->soundInitialized) return;
    if (pause) {
        ma_sound_stop(&stream->sound);
        stream->paused = true;
        stream->started = false;
    } else {
        StartVoice(stream);
    }
}
void AIL_resume_sample(HSAMPLE sample) { StartVoice(sample); }
void AIL_resume_3D_sample(H3DSAMPLE sample) { StartVoice(sample); }

HSTREAM AIL_open_stream(HDIGDRIVER, const char* filename, S32)
{
    std::vector<std::uint8_t> bytes;
    if (!ReadGameFile(filename, bytes)) {
        return nullptr;
    }

    AudioPcm pcm;
    if (!DecodeAudioMemory(bytes.data(), bytes.size(), pcm)) {
        return nullptr;
    }

    ModernAudioVoice* voice = CreateVoice(false, true);
    if (!voice || !SetVoicePcm(voice, std::move(pcm))) {
        DestroyVoice(voice);
        return nullptr;
    }
    return voice;
}

void AIL_set_stream_volume_pan(HSTREAM stream, float volume, float pan)
{
    SetVoiceVolumePan(stream, volume, pan);
}
void AIL_stream_volume_pan(HSTREAM stream, float* volume, float* pan)
{
    if (!stream) return;
    if (volume) *volume = stream->volume;
    if (pan) *pan = stream->pan;
}
void AIL_close_stream(HSTREAM stream) { DestroyVoice(stream); }
void AIL_quick_unload(HAUDIO audio) { DestroyVoice(audio); }
void AIL_release_sample_handle(HSAMPLE sample) { DestroyVoice(sample); }
void AIL_release_3D_sample_handle(H3DSAMPLE sample) { DestroyVoice(sample); }
void AIL_sample_volume_pan(HSAMPLE sample, float* volume, float* pan)
{
    if (!sample) return;
    if (volume) *volume = sample->volume;
    if (pan) *pan = sample->pan;
}
void AIL_set_sample_volume_pan(HSAMPLE sample, float volume, float pan)
{
    SetVoiceVolumePan(sample, volume, pan);
}
void AIL_set_3D_sample_volume(H3DSAMPLE sample, float volume)
{
    if (!sample) return;
    sample->volume = std::max(0.0f, volume);
    if (sample->soundInitialized) {
        ma_sound_set_volume(&sample->sound, sample->volume * (1.0f - 0.5f * sample->occlusion));
    }
}
S32 AIL_sample_playback_rate(HSAMPLE sample)
{
    return sample ? static_cast<S32>(sample->sampleRate * sample->pitch) : 0;
}
void AIL_set_sample_playback_rate(HSAMPLE sample, S32 rate)
{
    if (!sample || sample->sampleRate == 0 || rate <= 0) return;
    sample->pitch = static_cast<float>(rate) / static_cast<float>(sample->sampleRate);
    if (sample->soundInitialized) ma_sound_set_pitch(&sample->sound, sample->pitch);
}
S32 AIL_3D_sample_playback_rate(H3DSAMPLE sample)
{
    return sample ? static_cast<S32>(sample->sampleRate * sample->pitch) : 0;
}
void AIL_set_3D_sample_playback_rate(H3DSAMPLE sample, S32 rate)
{
    AIL_set_sample_playback_rate(sample, rate);
}
void AIL_set_sample_processor(HSAMPLE, S32, HPROVIDER) {}
void AIL_set_filter_sample_preference(HSAMPLE, const char*, const void*) {}
void AIL_set_3D_sample_occlusion(H3DSAMPLE sample, float occlusion)
{
    if (!sample) return;
    sample->occlusion = std::max(0.0f, std::min(1.0f, occlusion));
    if (sample->soundInitialized) {
        ma_sound_set_volume(&sample->sound, sample->volume * (1.0f - 0.5f * sample->occlusion));
    }
}
S32 AIL_stream_loop_count(HSTREAM stream)
{
    return stream ? std::max(0, stream->loopCount - stream->loopsPlayed) : 0;
}
void AIL_set_stream_loop_count(HSTREAM stream, S32 count)
{
    if (stream) stream->loopCount = std::max(1, count);
}
void AIL_set_redist_directory(const char*) {}
void AIL_startup() { EnsureEngine(); }
S32 AIL_quick_startup(S32, S32, S32, S32, S32) { return EnsureEngine() ? 1 : 0; }
void AIL_quick_handles(HDIGDRIVER* digital, void*, void*)
{
    if (digital) *digital = &g_driver;
}
void AIL_shutdown()
{
    DestroyAllVoices();
    if (g_engineInitialized) {
        ma_engine_uninit(&g_engine);
        g_engineInitialized = false;
    }
}
S32 AIL_open_3D_provider(HPROVIDER provider) { return provider == &g_provider ? 0 : 1; }
void AIL_close_3D_listener(H3DPOBJECT) {}
void AIL_close_3D_provider(HPROVIDER) {}
void AIL_set_3D_speaker_type(HPROVIDER, U32) {}
void AIL_set_3D_position(void* object, float x, float y, float z)
{
    if (object == &g_listener) {
        g_listener.x = x; g_listener.y = y; g_listener.z = z;
        if (g_engineInitialized) {
            ma_engine_listener_set_position(&g_engine, 0, x, y, z);
        }
        return;
    }

    ModernAudioVoice* voice = static_cast<ModernAudioVoice*>(object);
    if (voice && voice->soundInitialized && voice->is3D) {
        ma_sound_set_position(&voice->sound, x, y, z);
    }
}
void AIL_set_3D_orientation(H3DPOBJECT listener, float fx, float fy, float fz,
                            float ux, float uy, float uz)
{
    if (listener != &g_listener) return;
    g_listener.fx = fx; g_listener.fy = fy; g_listener.fz = fz;
    g_listener.ux = ux; g_listener.uy = uy; g_listener.uz = uz;
    if (g_engineInitialized) {
        ma_engine_listener_set_direction(&g_engine, 0, fx, fy, fz);
        ma_engine_listener_set_world_up(&g_engine, 0, ux, uy, uz);
    }
}
S32 AIL_stream_ms_position(HSTREAM stream, long* milliseconds, long* totalMilliseconds)
{
    if (!stream || !stream->soundInitialized) return 0;
    ma_uint64 cursor = 0, length = 0;
    ma_sound_get_cursor_in_pcm_frames(&stream->sound, &cursor);
    ma_sound_get_length_in_pcm_frames(&stream->sound, &length);
    const long current = stream->sampleRate
        ? static_cast<long>((cursor * 1000ULL) / stream->sampleRate) : 0;
    const long total = stream->sampleRate
        ? static_cast<long>((length * 1000ULL) / stream->sampleRate) : 0;
    if (milliseconds) *milliseconds = current;
    if (totalMilliseconds) *totalMilliseconds = total;
    return 1;
}
void AIL_start_stream(HSTREAM stream) { StartVoice(stream); }
void AIL_init_sample(HSAMPLE sample)
{
    if (!sample) return;
    StopVoice(sample);
    sample->sampleCallback = nullptr;
    sample->sample3DCallback = nullptr;
}
void AIL_set_sample_file(HSAMPLE sample, void* fileBuffer, S32)
{
    if (!sample || !fileBuffer) return;
    const auto found = g_memoryFiles.find(fileBuffer);
    if (found == g_memoryFiles.end()) return;
    AudioPcm pcm;
    if (DecodeAudioMemory(fileBuffer, found->second, pcm)) {
        SetVoicePcm(sample, std::move(pcm));
    }
}
void AIL_start_sample(HSAMPLE sample) { StartVoice(sample); }
void AIL_set_3D_sample_file(H3DSAMPLE sample, void* fileBuffer)
{
    if (!sample || !fileBuffer) return;
    const auto found = g_memoryFiles.find(fileBuffer);
    if (found == g_memoryFiles.end()) return;
    AudioPcm pcm;
    if (DecodeAudioMemory(fileBuffer, found->second, pcm)) {
        SetVoicePcm(sample, std::move(pcm));
        if (sample->soundInitialized) {
            ma_sound_set_spatialization_enabled(&sample->sound, MA_TRUE);
        }
    }
}
void AIL_set_3D_sample_distances(H3DSAMPLE sample, float minDistance, float maxDistance)
{
    if (!sample) return;
    sample->minDistance = std::max(0.0f, minDistance);
    sample->maxDistance = std::max(sample->minDistance + 0.01f, maxDistance);
    if (sample->soundInitialized) {
        ma_sound_set_min_distance(&sample->sound, sample->minDistance);
        ma_sound_set_max_distance(&sample->sound, sample->maxDistance);
    }
}
void AIL_start_3D_sample(H3DSAMPLE sample) { StartVoice(sample); }
S32 AIL_enumerate_3D_providers(HPROENUM* next, HPROVIDER* provider, char** name)
{
    static char providerName[] = "Modern Spatial Audio";
    if (!next || *next != HPROENUM_FIRST) return 0;
    *next = 1;
    if (provider) *provider = &g_provider;
    if (name) *name = providerName;
    return 1;
}
H3DPOBJECT AIL_open_3D_listener(HPROVIDER provider)
{
    return provider == &g_provider ? static_cast<void*>(&g_listener) : nullptr;
}
S32 AIL_enumerate_filters(HPROENUM* next, HPROVIDER* provider, char** name)
{
    static char filterName[] = "ModernMedia Compatibility Filter";
    if (!next || *next != HPROENUM_FIRST) return 0;
    *next = 1;
    if (provider) *provider = &g_provider;
    if (name) *name = filterName;
    return 1;
}
HSAMPLE AIL_allocate_sample_handle(HDIGDRIVER)
{
    ModernAudioVoice* voice = CreateVoice(false, false);
    return voice;
}
H3DSAMPLE AIL_allocate_3D_sample_handle(HPROVIDER)
{
    ModernAudioVoice* voice = CreateVoice(true, false);
    return voice;
}
void AIL_set_sample_user_data(HSAMPLE sample, U32 index, U32 value)
{
    if (sample && index < 4) sample->userData[index] = value;
}
void AIL_set_3D_user_data(H3DSAMPLE sample, U32 index, U32 value)
{
    if (sample && index < 4) sample->userData[index] = value;
}
HAUDIO AIL_quick_load_and_play(const char* filename, S32, S32 loop)
{
    HSTREAM stream = AIL_open_stream(&g_driver, filename, 0);
    if (!stream) return nullptr;
    stream->loopCount = loop ? std::numeric_limits<S32>::max() : 1;
    AIL_start_stream(stream);
    return stream;
}
void AIL_quick_set_volume(HAUDIO audio, float volume, float pan)
{
    SetVoiceVolumePan(audio, volume, pan);
}
S32 AIL_WAV_info(const void* fileBuffer, AILSOUNDINFO* soundInfo)
{
    return ParseWavInfo(fileBuffer, soundInfo) ? 1 : 0;
}
S32 AIL_decompress_ADPCM(AILSOUNDINFO* soundInfo, void** output, U32* outputSize)
{
    if (!soundInfo || !output || !outputSize ||
        soundInfo->format != WAVE_FORMAT_IMA_ADPCM ||
        !soundInfo->file_data || soundInfo->file_size == 0) {
        return 0;
    }

    // Decode the original RIFF/WAVE container. The data chunk by itself is
    // compressed block data, not a standalone input file.
    AudioPcm pcm;
    if (!DecodeAudioMemory(soundInfo->file_data, soundInfo->file_size, pcm)) {
        return 0;
    }

    // Miles callers expect integer PCM after AIL_decompress_ADPCM. Returning
    // IEEE float with a PCM format tag produces invalid WAV metadata and can
    // be misinterpreted by legacy consumers, so emit conventional signed
    // 16-bit little-endian PCM instead.
    if (pcm.samples.size() >
        (static_cast<std::size_t>(std::numeric_limits<U32>::max()) - 44u) /
            sizeof(std::int16_t)) {
        return 0;
    }

    std::vector<std::int16_t> pcm16(pcm.samples.size());
    for (std::size_t i = 0; i < pcm.samples.size(); ++i) {
        const float value = std::max(-1.0f, std::min(1.0f, pcm.samples[i]));
        const float scaled = value < 0.0f ? value * 32768.0f : value * 32767.0f;
        pcm16[i] = static_cast<std::int16_t>(std::lrint(scaled));
    }

    const std::size_t dataBytes = pcm16.size() * sizeof(std::int16_t);
    const std::size_t totalBytes = 44u + dataBytes;
    auto* wav = new (std::nothrow) std::uint8_t[totalBytes];
    if (!wav) {
        return 0;
    }

    auto write16 = [wav](std::size_t at, std::uint16_t value) {
        wav[at] = static_cast<std::uint8_t>(value & 0xff);
        wav[at + 1] = static_cast<std::uint8_t>(value >> 8);
    };
    auto write32 = [wav](std::size_t at, std::uint32_t value) {
        wav[at] = static_cast<std::uint8_t>(value & 0xff);
        wav[at + 1] = static_cast<std::uint8_t>((value >> 8) & 0xff);
        wav[at + 2] = static_cast<std::uint8_t>((value >> 16) & 0xff);
        wav[at + 3] = static_cast<std::uint8_t>((value >> 24) & 0xff);
    };

    std::memcpy(wav, "RIFF", 4);
    write32(4, static_cast<std::uint32_t>(totalBytes - 8u));
    std::memcpy(wav + 8, "WAVEfmt ", 8);
    write32(16, 16);
    write16(20, WAVE_FORMAT_PCM);
    write16(22, static_cast<std::uint16_t>(pcm.channels));
    write32(24, static_cast<std::uint32_t>(pcm.sampleRate));
    write32(28, static_cast<std::uint32_t>(
        pcm.sampleRate * pcm.channels * sizeof(std::int16_t)));
    write16(32, static_cast<std::uint16_t>(
        pcm.channels * sizeof(std::int16_t)));
    write16(34, 16);
    std::memcpy(wav + 36, "data", 4);
    write32(40, static_cast<std::uint32_t>(dataBytes));
    std::memcpy(wav + 44, pcm16.data(), dataBytes);

    *output = wav;
    *outputSize = static_cast<U32>(totalBytes);
    soundInfo->format = WAVE_FORMAT_PCM;
    soundInfo->channels = static_cast<U32>(pcm.channels);
    soundInfo->rate = static_cast<U32>(pcm.sampleRate);
    soundInfo->bits = 16;
    soundInfo->block_size = static_cast<U32>(
        pcm.channels * sizeof(std::int16_t));
    soundInfo->data = wav + 44;
    soundInfo->data_size = static_cast<U32>(dataBytes);
    ModernAudio_RegisterMemoryFile(wav, totalBytes);
    return 1;
}
void AIL_mem_free_lock(void* memory)
{
    ModernAudio_UnregisterMemoryFile(memory);
    delete[] static_cast<std::uint8_t*>(memory);
}

void AIL_update()
{
    struct Completion {
        ModernAudioVoice* voice;
        AILSAMPLECB sample;
        AIL3DSAMPLECB sample3D;
        AILSTREAMCB stream;
    };
    std::vector<Completion> completions;
    const std::vector<ModernAudioVoice*> voices = g_voices;

    for (ModernAudioVoice* voice : voices) {
        if (!voice || !voice->soundInitialized || !voice->started ||
            voice->completed || voice->paused || !ma_sound_at_end(&voice->sound)) {
            continue;
        }

        if (voice->loopsPlayed + 1 < voice->loopCount) {
            ++voice->loopsPlayed;
            ma_sound_seek_to_pcm_frame(&voice->sound, 0);
            ma_sound_start(&voice->sound);
            continue;
        }

        voice->completed = true;
        voice->started = false;
        completions.push_back({voice, voice->sampleCallback, voice->sample3DCallback, voice->streamCallback});
    }

    // Completion handlers can release voices. Dispatch only after iteration.
    for (const Completion& completion : completions) {
        if (std::find(g_voices.begin(), g_voices.end(), completion.voice) == g_voices.end()) {
            continue;
        }
        if (completion.sample) completion.sample(completion.voice);
        if (completion.sample3D) completion.sample3D(completion.voice);
        if (completion.stream) completion.stream(completion.voice);
    }
}
