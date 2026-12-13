# Modern audio/video backend migration

## Compatibility requirements

The migration must not rename, re-encode, delete, or otherwise rewrite shipped game
assets. Runtime decoders read the original bytes and produce PCM/video frames only
in memory.

The currently visible source contract includes:

- Movie lookup continues to use the original `.bik` files and the existing
  `Data/<language>/Movies` / `Data/Movies` search order.
- Sound effects currently accept WAV PCM and WAV IMA-ADPCM. Both are retained as
  supported source formats; IMA-ADPCM must be decoded at runtime rather than
  converted on disk.
- Music and speech streams continue to be opened through the game's
  `TheFileSystem` callbacks so files in BIG archives remain usable.
- Game-facing `AudioManager`, `VideoPlayerInterface`, and
  `VideoStreamInterface` contracts should remain stable during the migration.

## New backend components

- FFmpeg performs container and codec decoding. The initial required decoder
  capability probe checks Bink 1 video (`.bik`) and WAV IMA-ADPCM.
- miniaudio owns the output device and sample playback.
- FFmpeg-decoded PCM is passed to miniaudio in memory. Original assets are not
  transcoded or replaced.

## Migration guardrails

1. Do not remove the Bink/Miles code paths until the replacement compiles and
   the source asset compatibility tests pass.
2. Keep the legacy asset path and extension rules during the backend swap.
3. Do not silently fall back to a different file extension or assume that a
   Bink 2 file is equivalent to Bink 1.
4. Test representative assets extracted from the actual game data archives
   before declaring runtime compatibility complete.
5. Keep all work on the `supporter` branch.
