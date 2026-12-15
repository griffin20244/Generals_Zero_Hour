# Command & Conquer Generals (including Zero Hour) Source Code

This repository includes source code for Command & Conquer Generals and its expansion pack Zero Hour. The upstream source release supports the Steam Workshop for both games ([Generals](https://steamcommunity.com/workshop/browse/?appid=2229870) and [Zero Hour](https://steamcommunity.com/workshop/browse/?appid=2732960)).

## Native CMake build

The supporter branch contains a native CMake build graph for the original Generals and Zero Hour source trees. All 86 Visual Studio 6 project definitions have been translated into CMake-owned target manifests. CMake configuration no longer reads the legacy .dsp/.dsw files.

The active build target on `supporter` is **Windows x64**, using **Visual Studio 2022 + CMake + MSVC v143**. The CMake migration and source-level x64 compatibility work are in progress; the full game has not yet been proven to compile, link, or launch. Several original SDKs and generated source files are not included in this repository. See [BUILD_MIGRATION.md](BUILD_MIGRATION.md) for prerequisites and validation status. The checked-in PE binary audit is documented in [docs/X64_MIGRATION_AUDIT.md](docs/X64_MIGRATION_AUDIT.md).

Requirements:
- CMake 3.25 or newer
- vcpkg (use the pinned baseline and x64-windows triplet from the presets)
- Visual Studio 2022 with the Desktop development with C++ workload
- MSVC v143 x64 toolchain and a Windows SDK

Open the repository root in Visual Studio 2022 with **File → Open → Folder**, then select the vs2022-x64 CMake configure preset.

Configure Zero Hour:

    cmake --preset vs2022-x64

Build the main Zero Hour target:

    cmake --build --preset vs2022-win32-debug --target gzh_zh_rts

Configure the original Generals source tree:

    cmake --preset vs2022-win32-generals

Configure both games:

    cmake --preset vs2022-win32-both-games

Optional editors, asset tools, converters, and debug utilities are excluded from the default build. Set GZH_BUILD_TOOLS=ON to include them.

## Legacy Visual Studio 6 files

The original .dsp and .dsw files remain in the repository as archival/reference material. They are no longer used by the CMake configure step. The migrated project graph is maintained under cmake/generated/, with the target helper functions in cmake/LegacyProject.cmake.

## Dependencies and limitations

The original source release references third-party components that are not supplied as ready-to-use modern packages in this repository, including DirectX 8/D3DX8, STLport 4.5.3, the 3DS Max 4 SDK/NVASM, RAD Miles, Bink, SafeDisk, GameSpy, ZLib 1.1.4, and LZH-Light. Some generated inputs, such as the BrowserDispatch_i.c source used by EABrowserDispatch, are also absent.

External .lib dependencies are preserved by default. They must be supplied through the original or replacement SDKs and the configured library search paths. No dummy implementations are used to hide missing dependencies.

The current migration keeps the original renderer and gameplay design while converting the active Windows target to x64. Vulkan renderer work and Linux support remain separate future milestones. The legacy Visual Studio 6 project files are archival references; they still describe their original Win32 configurations.

## Compiling with the original toolchain

The upstream Visual Studio 6 workspace is preserved for historical reference only. New work on this branch should use the CMake presets above. Legacy source compatibility with MSVC v143 and dependency-complete linking still require validation; see the Visual Studio 2022 GitHub Actions workflow and BUILD_MIGRATION.md.

## License

This repository and its contents are licensed under GPL v3 with additional terms. See [LICENSE.md](LICENSE.md) for details.
