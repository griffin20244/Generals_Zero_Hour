#pragma once

#include <memory>

class VideoBuffer;

namespace ModernMedia
{
    class VideoDecoder
    {
    public:
        explicit VideoDecoder(const char* filePath);
        ~VideoDecoder();

        VideoDecoder(const VideoDecoder&) = delete;
        VideoDecoder& operator=(const VideoDecoder&) = delete;

        bool IsValid() const;
        void Update();
        bool IsFrameReady() const;
        void Render(VideoBuffer* buffer);
        bool NextFrame();
        bool SeekToFrame(int frameIndex);

        int Width() const;
        int Height() const;
        int FrameIndex() const;
        int FrameCount() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };

    VideoDecoder* OpenVideo(const char* filePath);
}
