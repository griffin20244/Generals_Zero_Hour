# External dependencies for the x64 build

## Direct3D 8

The old DirectX 8 SDK is no longer required as a compile-time SDK dependency.

- The project uses the BSD-licensed [d3d8to9](https://github.com/crosire/d3d8to9) compatibility layer, pinned in the root CMake file.
- The compatibility header at `cmake/compat/directx8/d3d8.h` exposes the D3D8 interfaces expected by the legacy renderer.
- The build produces a 64-bit `d3d8.dll` adapter and copies it beside the Zero Hour executable. The adapter translates D3D8 calls to the Windows D3D9 runtime.
- The remaining D3DX8 helpers were removed from the renderer. Texture loading uses the engine's existing `TextureLoader`; surface conversion and mip generation use `BitmapHandlerClass`; error text uses the Win32 `FormatMessageA` API.
- No D3DX8 import library or redistributable DLL is bundled or required.

The adapter does not port the renderer to Vulkan or replace the game's D3D8 rendering API. It is an x64 compatibility bridge.

## GameSpy

The original GameSpy SDK is not included in this repository. Its API and binary libraries are a separate, historically licensed dependency and cannot safely be replaced by empty headers or placeholder libraries.

To build the original online services, obtain an authorized **x64** GameSpy SDK for this game and configure:

```powershell
cmake --preset vs2022-x64 -DGZH_GAMESPY_SDK_ROOT="C:/SDKs/GeneralsGameSpy"
```

The root must contain the original include layout, including:

- `GameSpy/Peer/Peer.h`
- `GameSpy/GP/GP.h`
- `GameSpy/ghttp/ghttp.h`
- `GameSpy/gstats/gpersist.h`

Place the matching x64 import/static libraries in `lib/x64`, `Lib/x64`, `lib`, or `Lib` below that root. The legacy build graph references the GameSpy Peer, Presence, HTTP, Stats, and Patching libraries; these must all come from the same authorized SDK build and must match the selected MSVC runtime/configuration.

The community UniSpySDK source is not enabled as an automatic fallback: its upstream license identifies portions of the SDK as EA proprietary code with non-commercial-only permission unless separately licensed, and it does not establish a drop-in replacement for every Generals GameSpy extension (notably the patching layer). Do not combine arbitrary SDK versions or x86 libraries with this x64 build.

Without a licensed GameSpy SDK, the DirectX migration can be built and tested independently, but the full legacy GameEngine/RTS targets and their online services remain unavailable.
