extern "C" {
#include <libavcodec/avcodec.h>
}

#include <miniaudio.h>

#include <cstdio>

int main()
{
    const AVCodec *binkVideo = avcodec_find_decoder(AV_CODEC_ID_BINKVIDEO);
    const AVCodec *imaAdpcm = avcodec_find_decoder(AV_CODEC_ID_ADPCM_IMA_WAV);

    if (binkVideo == nullptr) {
        std::fprintf(stderr, "FFmpeg Bink 1 decoder is unavailable.\n");
        return 1;
    }

    if (imaAdpcm == nullptr) {
        std::fprintf(stderr, "FFmpeg IMA ADPCM WAV decoder is unavailable.\n");
        return 2;
    }

    // This translation unit also verifies that the pinned miniaudio headers
    // are available to the modern media targets.
    static_assert(MA_VERSION_MAJOR >= 0, "Unexpected miniaudio version macro");

    std::printf("Bink decoder: %s\n", binkVideo->name);
    std::printf("IMA ADPCM decoder: %s\n", imaAdpcm->name);
    return 0;
}
