#include "ModernMedia/ModernAudioCompat.h"

extern "C" {
#include <libavcodec/avcodec.h>
}

#include <miniaudio.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace
{
    void Write16(std::vector<std::uint8_t>& bytes, std::size_t offset,
                 std::uint16_t value)
    {
        bytes[offset] = static_cast<std::uint8_t>(value & 0xff);
        bytes[offset + 1] = static_cast<std::uint8_t>(value >> 8);
    }

    void Write32(std::vector<std::uint8_t>& bytes, std::size_t offset,
                 std::uint32_t value)
    {
        bytes[offset] = static_cast<std::uint8_t>(value & 0xff);
        bytes[offset + 1] = static_cast<std::uint8_t>((value >> 8) & 0xff);
        bytes[offset + 2] = static_cast<std::uint8_t>((value >> 16) & 0xff);
        bytes[offset + 3] = static_cast<std::uint8_t>((value >> 24) & 0xff);
    }

    std::vector<std::uint8_t> MakeImaAdpcmWave()
    {
        // One valid mono IMA-ADPCM block: 8-byte block alignment yields
        // nine decoded samples (one predictor plus eight 4-bit nibbles).
        std::vector<std::uint8_t> wav(56, 0);
        std::memcpy(wav.data(), "RIFF", 4);
        Write32(wav, 4, 48);
        std::memcpy(wav.data() + 8, "WAVEfmt ", 8);
        Write32(wav, 16, 20);
        Write16(wav, 20, WAVE_FORMAT_IMA_ADPCM);
        Write16(wav, 22, 1);       // mono
        Write32(wav, 24, 8000);    // sample rate
        Write32(wav, 28, 7111);    // average bytes per second
        Write16(wav, 32, 8);       // block alignment
        Write16(wav, 34, 4);       // ADPCM bits per sample
        Write16(wav, 36, 2);       // extension size
        Write16(wav, 38, 9);       // samples per block
        std::memcpy(wav.data() + 40, "data", 4);
        Write32(wav, 44, 8);
        // The zeroed block header is predictor=0, step index=0, reserved=0.
        // Four zero bytes provide eight valid ADPCM nibbles.
        return wav;
    }

    bool TestMilesImaAdpcmDecode()
    {
        std::vector<std::uint8_t> source = MakeImaAdpcmWave();
        ModernAudio_RegisterMemoryFile(source.data(), source.size());

        AILSOUNDINFO info{};
        if (!AIL_WAV_info(source.data(), &info) ||
            info.format != WAVE_FORMAT_IMA_ADPCM ||
            info.channels != 1 || info.rate != 8000) {
            std::fprintf(stderr, "Miles-compatible WAV inspection failed.\n");
            ModernAudio_UnregisterMemoryFile(source.data());
            return false;
        }

        void* decoded = nullptr;
        U32 decodedSize = 0;
        const S32 result = AIL_decompress_ADPCM(&info, &decoded, &decodedSize);
        const bool valid = result != 0 && decoded != nullptr &&
            decodedSize >= 44 && info.format == WAVE_FORMAT_PCM &&
            info.channels == 1 && info.rate == 8000 && info.bits == 16 &&
            info.data_size > 0 &&
            std::memcmp(decoded, "RIFF", 4) == 0 &&
            std::memcmp(static_cast<const std::uint8_t*>(decoded) + 8, "WAVE", 4) == 0;

        if (!valid) {
            std::fprintf(stderr, "Miles-compatible IMA-ADPCM to PCM conversion failed.\n");
        }

        if (decoded) {
            AIL_mem_free_lock(decoded);
        }
        ModernAudio_UnregisterMemoryFile(source.data());
        return valid;
    }
}

int main()
{
    const AVCodec* binkVideo = avcodec_find_decoder(AV_CODEC_ID_BINKVIDEO);
    const AVCodec* imaAdpcm = avcodec_find_decoder(AV_CODEC_ID_ADPCM_IMA_WAV);

    if (binkVideo == nullptr) {
        std::fprintf(stderr, "FFmpeg Bink 1 decoder is unavailable.\n");
        return 1;
    }

    if (imaAdpcm == nullptr) {
        std::fprintf(stderr, "FFmpeg IMA ADPCM WAV decoder is unavailable.\n");
        return 2;
    }

    static_assert(MA_VERSION_MAJOR >= 0, "Unexpected miniaudio version macro");

    if (!TestMilesImaAdpcmDecode()) {
        return 3;
    }

    std::printf("Bink decoder: %s\n", binkVideo->name);
    std::printf("IMA ADPCM decoder: %s\n", imaAdpcm->name);
    std::printf("Miles IMA-ADPCM conversion: PASS (16-bit PCM WAV)\n");
    return 0;
}
