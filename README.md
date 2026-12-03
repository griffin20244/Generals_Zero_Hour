
# Command & Conquer Generals (including Zero Hour) Source Code

This repository includes source code for Command & Conquer Generals and its expansion pack Zero Hour. The upstream source release supports the Steam Workshop for both games ([Generals](https://steamcommunity.com/workshop/browse/?appid=2229870) and [Zero Hour](https://steamcommunity.com/workshop/browse/?appid=2732960)).

## Native CMake build

The build/cmake-migration branch contains a native CMake build graph for the original Generals and Zero Hour source trees. All 86 Visual Studio 6 project definitions have been translated into CMake-owned target manifests. CMake configuration no longer reads the legacy .dsp/.dsw files.

The starting build target is Windows Win32/x86, matching the original source projects. The CMake migration does not yet mean the complete game compiles or links: a number of original SDKs and generated source files are not included in this repository. See [BUILD_MIGRATION.md](BUILD_MIGRATION.md) for the exact scope and known blockers.

Requirements:
- CMake 4.2 or newer for the Visual Studio 18 2026 generator
- Visual Studio 2026 with the Desktop development with C++ workload
- Win32/x86 C++ toolchain and Windows SDK

Configure Zero Hour:

    cmake --preset vs2026-win32

Build the main Zero Hour target:

    cmake --build --preset vs2026-win32-debug --target gzh_zh_rts

Configure the original Generals source tree:

    cmake --preset vs2026-win32-generals

Configure both games:

    cmake --preset vs2026-win32-both-games

Optional editors, asset tools, converters, and debug utilities are excluded from the default build. Set GZH_BUILD_TOOLS=ON to include them.

## Legacy Visual Studio 6 files

The original .dsp and .dsw files remain in the repository as archival/reference material. They are no longer used by the CMake configure step. The migrated project graph is maintained under cmake/generated/, with the target helper functions in cmake/LegacyProject.cmake.

## Dependencies and limitations

The original source release references third-party components that are not supplied as ready-to-use modern packages in this repository, including DirectX 8/D3DX8, STLport 4.5.3, the 3DS Max 4 SDK/NVASM, RAD Miles, Bink, SafeDisk, GameSpy, ZLib 1.1.4, and LZH-Light. Some generated inputs, such as the BrowserDispatch_i.c source used by EABrowserDispatch, are also absent.

External .lib dependencies are preserved by default. They must be supplied through the original or replacement SDKs and the configured library search paths. No dummy implementations are used to hide missing dependencies.

The current CMake stage preserves the original renderer and gameplay code. Vulkan renderer work, x64, and Linux support are separate future milestones after a repeatable Windows x86 build baseline is established.

## Compiling with the original toolchain

The upstream Visual Studio 6 workspace is preserved for historical reference, but new work on this branch should use the CMake presets above. The original source may require substantial source-compatibility changes before it can build with a modern compiler.

## License

This repository and its contents are licensed under GPL v3 with additional terms. See [LICENSE.md](LICENSE.md) for details.
