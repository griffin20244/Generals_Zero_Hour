# x64 external dependency integration

## Direct3D 8 compatibility

The x64 build uses the pinned BSD-licensed d3d8to9 compatibility layer to
provide a 64-bit `d3d8.dll` shim. The legacy D3DX8 helpers and imports are
removed from the build. This keeps the legacy D3D8 renderer API behind an x64
compatibility adapter; it is not a Vulkan renderer port.

## GameSpy SDK

The x64 build fetches the BSD-3-Clause GameSpy SDK at immutable revision
`07e3d15c500415abc281efb74322ab6d9c857eb8`. The legacy Peer, GP, HTTP,
Persist, and related import-library names are resolved to its aggregate
`gamespy::gamespy` CMake target. CI builds a separate SDK probe and then
compiles GameEngine against that SDK.

This restores the source/build dependency only. It does not reactivate retired
GameSpy service endpoints; online login, matchmaking, patching, and stats
still require compatible server infrastructure and protocol validation.
