# Legacy DirectX and GameSpy dependencies

## GameSpy SDK: restored as a build dependency

The original source tree referenced GameSpy headers and several separate
prebuilt import libraries, but did not contain the corresponding SDK files.
The x64 CMake build now fetches
[TheSuperHackers/GamespySDK](https://github.com/TheSuperHackers/GamespySDK)
at the immutable revision
`07e3d15c500415abc281efb74322ab6d9c857eb8`.

That SDK is published under the BSD 3-Clause license. Its CMake target
`gamespy::gamespy` supplies the Peer, GP, HTTP, Stats/Persist and supporting
modules. The legacy names (`GameSpyHTTP`, `GameSpyPresence`,
`GameSpyStats`, `GameSpyPeer`, and `GameSpyPatching`, including their
configuration suffixes) are resolved to that aggregate target. The
`gzh_gamespy_sdk_probe` target checks the headers and SDK build separately,
and the GameEngine target links the SDK directly.

This restores the missing compile/link dependency; it does **not** make the
retired original GameSpy service endpoints available. Actual online play still
requires a compatible service endpoint and client protocol configuration.

## Direct3D 8: not an x64 SDK-installation problem

The remaining renderer errors are not fixed by adding an old SDK include path.
Microsoft documents that Direct3D 8 and earlier APIs are unavailable to native
64-bit applications:
[64-bit programming for Game Developers](https://learn.microsoft.com/en-us/windows/desktop/DxTechArts/sixty-four-bit-programming-for-game-developers).

The current source still directly depends on D3D8/D3DX8 in:

- `WWVegas/WW3D2`: `d3d8.h`, `d3dx8.h`, and the DX8 wrapper/device APIs.
- `GameEngineDevice/W3DDevice`: D3DX8 utility headers such as
  `d3dx8core.h`.
- `WWVegas/WWMath`: `D3dx8math.h`.
- Legacy link settings: `d3d8.lib` and `d3dx8.lib`.

A downloaded or vendored DX8 header set would only hide the first compiler
error; the x64 program still cannot use the D3D8 runtime/import library. The
correct fix is to port the WW3D2 renderer and its device-facing call sites to
the selected native x64 backend, replace the remaining D3DX8 math helpers,
and remove the old link libraries. This branch is x64-only, so the old DX8
SDK must not be added as a supposed x64 dependency.

Until that renderer port is completed, the full game executable is not
expected to build. CI treats the D3D8-only target failures as a documented
renderer migration blocker, while failing on unrelated compiler/linker errors.
