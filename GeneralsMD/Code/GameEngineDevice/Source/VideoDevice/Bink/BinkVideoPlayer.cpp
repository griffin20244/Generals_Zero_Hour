/*
**	Command & Conquer Generals(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "Lib/BaseType.h"
#include "VideoDevice/Bink/BinkVideoPlayer.h"

#include "Common/GlobalData.h"
#include "Common/Registry.h"
#include "Common/GameMemory.h"

#include <cstdio>

#define VIDEO_LANG_PATH_FORMAT "Data/%s/Movies/%s.%s"
#define VIDEO_PATH "Data\\\\Movies"
#define VIDEO_EXT "bik"

BinkVideoPlayer::BinkVideoPlayer()
{
}

BinkVideoPlayer::~BinkVideoPlayer()
{
    deinit();
}

void BinkVideoPlayer::init(void)
{
    // Video decoding and soundtrack playback are initialized by their
    // independent FFmpeg/miniaudio backends.
    VideoPlayer::init();
}

void BinkVideoPlayer::deinit(void)
{
    VideoPlayer::deinit();
}

void BinkVideoPlayer::reset(void)
{
    VideoPlayer::reset();
}

void BinkVideoPlayer::update(void)
{
    VideoPlayer::update();
}

void BinkVideoPlayer::loseFocus(void)
{
    VideoPlayer::loseFocus();
}

void BinkVideoPlayer::regainFocus(void)
{
    VideoPlayer::regainFocus();
}

VideoStreamInterface* BinkVideoPlayer::createStream(ModernMedia::VideoDecoder* decoder)
{
    if (!decoder || !decoder->IsValid()) {
        delete decoder;
        return NULL;
    }

    BinkVideoStream* stream = NEW BinkVideoStream;
    if (!stream) {
        delete decoder;
        return NULL;
    }

    stream->m_decoder = decoder;
    stream->m_next = m_firstStream;
    stream->m_player = this;
    m_firstStream = stream;
    return stream;
}

VideoStreamInterface* BinkVideoPlayer::open(AsciiString movieTitle)
{
    const Video* video = getVideo(movieTitle);
    if (!video) {
        return NULL;
    }

    char filePath[_MAX_PATH] = {0};

    // Keep the original mod override location and .bik extension intact.
    if (TheGlobalData->m_modDir.isNotEmpty()) {
        std::snprintf(
            filePath,
            sizeof(filePath),
            "%s%s\\\\%s.%s",
            TheGlobalData->m_modDir.str(),
            VIDEO_PATH,
            video->m_filename.str(),
            VIDEO_EXT);

        ModernMedia::VideoDecoder* decoder = ModernMedia::OpenVideo(filePath);
        if (decoder) {
            return createStream(decoder);
        }
    }

    // Keep the existing localized movie lookup order.
    std::snprintf(
        filePath,
        sizeof(filePath),
        VIDEO_LANG_PATH_FORMAT,
        GetRegistryLanguage().str(),
        video->m_filename.str(),
        VIDEO_EXT);

    ModernMedia::VideoDecoder* decoder = ModernMedia::OpenVideo(filePath);
    if (decoder) {
        return createStream(decoder);
    }

    // Final fallback remains Data\\Movies\\<name>.bik.
    std::snprintf(
        filePath,
        sizeof(filePath),
        "%s\\\\%s.%s",
        VIDEO_PATH,
        video->m_filename.str(),
        VIDEO_EXT);

    decoder = ModernMedia::OpenVideo(filePath);
    return createStream(decoder);
}

VideoStreamInterface* BinkVideoPlayer::load(AsciiString movieTitle)
{
    // FFmpeg performs buffered decoding while reading the original asset;
    // no converted movie file is generated.
    return open(movieTitle);
}

void BinkVideoPlayer::notifyVideoPlayerOfNewProvider(Bool)
{
    // Video soundtrack output is independent of the legacy 3D audio provider.
}

BinkVideoStream::BinkVideoStream()
    : m_decoder(NULL)
{
}

BinkVideoStream::~BinkVideoStream()
{
    delete m_decoder;
    m_decoder = NULL;
}

void BinkVideoStream::update(void)
{
    if (m_decoder) {
        m_decoder->Update();
    }
}

Bool BinkVideoStream::isFrameReady(void)
{
    return m_decoder && m_decoder->IsFrameReady();
}

void BinkVideoStream::frameDecompress(void)
{
    // FFmpeg has already decoded the current AVFrame during frame advance.
}

void BinkVideoStream::frameRender(VideoBuffer* buffer)
{
    if (m_decoder) {
        m_decoder->Render(buffer);
    }
}

void BinkVideoStream::frameNext(void)
{
    if (m_decoder) {
        m_decoder->NextFrame();
    }
}

Int BinkVideoStream::frameIndex(void)
{
    return m_decoder ? m_decoder->FrameIndex() : -1;
}

Int BinkVideoStream::frameCount(void)
{
    return m_decoder ? m_decoder->FrameCount() : 0;
}

void BinkVideoStream::frameGoto(Int index)
{
    if (m_decoder) {
        m_decoder->SeekToFrame(index);
    }
}

Int BinkVideoStream::height(void)
{
    return m_decoder ? m_decoder->Height() : 0;
}

Int BinkVideoStream::width(void)
{
    return m_decoder ? m_decoder->Width() : 0;
}
