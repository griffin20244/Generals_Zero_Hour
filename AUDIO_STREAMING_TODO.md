# TODO: Implement real incremental audio streaming

**Status:** Not implemented yet. This note records the work to resume later. No source-code changes are included.

## Current problem

The current `AIL_open_stream()` implementation is buffered playback, not true streaming:

1. It reads the entire source file into memory.
2. It decodes the complete audio file into PCM.
3. It stores/copies the PCM before playback through a `ma_audio_buffer`.

This makes startup latency and memory usage depend on the complete file duration.

## Required implementation

- [ ] Add an FFmpeg incremental decoder using custom AVIO callbacks backed by the game's existing file callbacks.
- [ ] Decode bounded chunks of audio instead of decoding the complete file.
- [ ] Feed decoded PCM into a bounded `ma_pcm_rb` ring buffer.
- [ ] Connect the ring buffer to miniaudio through a custom data source.
- [ ] Keep file I/O and FFmpeg decoding off the real-time audio callback.
- [ ] Rework loop ranges/counts, seeking, pause/resume, EOF handling and Miles completion callbacks.
- [ ] Ensure stream threads, decoder contexts, file handles and buffers are released safely.
- [ ] Avoid full-file PCM copies in the streaming path.

## Compatibility requirements

- Preserve the existing Miles-compatible `AIL_*` API.
- Keep the existing sample-playback path separate where full buffering is appropriate.
- Preserve WAV, IMA ADPCM and Bink support.
- Do not regress either Generals or Zero Hour.

## Validation checklist

- [ ] Build the Generals and Zero Hour migration targets.
- [ ] Verify memory use is bounded and does not scale with source-file duration.
- [ ] Verify streaming starts before the full file is decoded.
- [ ] Test long files, buffer underflow, loop boundaries, loop counts, seeking and pause/resume.
- [ ] Verify completion callbacks fire exactly once at actual end-of-stream.
- [ ] Test WAV, IMA ADPCM and Bink.

## Current build baseline

- **C++:** C++14
- **C standard:** C99
- **IDE/toolchain:** Visual Studio 2022 / MSVC
- **CMake generator:** `Visual Studio 17 2022`
- **Target architecture:** Win32 / x86

Keep this baseline unless a separate toolchain/standard migration is explicitly planned.
