# Command & Conquer: Generals – Zero Hour (Source)

This repository contains the **Zero Hour** source tree. The active game source is under `GeneralsMD/`; the separate original Generals source tree is not part of this branch.

## Native CMake build

The `supporter` branch uses a native CMake build graph for Zero Hour only. The 50 Zero Hour Visual Studio 6 project definitions represented by the checked-in source inventory have been translated into CMake-owned target manifests. CMake configuration does not parse the legacy `.dsp`/`.dsw` files.

The active build target is **Windows x64**, using **Visual Studio 2022 + CMake + MSVC v143**. The CMake migration and source-level x64 compatibility work are in progress; the full game has not yet been proven to compile, link, or launch. Several original SDKs and generated source files are not included in this repository. See [BUILD_MIGRATION.md](BUILD_MIGRATION.md) for prerequisites and validation status. The checked-in PE binary audit is documented in [docs/X64_MIGRATION_AUDIT.md](docs/X64_MIGRATION_AUDIT.md).

Requirements:
- CMake 3.25 or newer
- vcpkg (set `VCPKG_ROOT`; the pinned baseline, x64-windows triplet, WebView2 SDK overlay, and toolchain are selected by the preset)
- Microsoft Edge WebView2 Evergreen Runtime installed on the target PC
- Visual Studio 2022 with the Desktop development with C++ workload
- MSVC v143 x64 toolchain and a Windows SDK

Open the repository root in Visual Studio 2022 with **File → Open → Folder**, then select the `vs2022-x64` CMake configure preset.

In PowerShell, point `VCPKG_ROOT` at your local vcpkg checkout:

```powershell
$env:VCPKG_ROOT = "C:\path\to\vcpkg"
```

Configure Zero Hour:

```powershell
cmake --preset vs2022-x64
```

Build the main Zero Hour target:

```powershell
cmake --build --preset vs2022-x64-debug --target gzh_zh_rts
```

Optional editors, asset tools, converters, and debug utilities are excluded from the default build. Set `GZH_BUILD_TOOLS=ON` to include them.

## Legacy Visual Studio 6 files

The original Zero Hour `.dsp` and `.dsw` files remain as archival/reference material. They are no longer used by the CMake configure step. The migrated project graph is maintained under `cmake/generated/zero_hour_*.cmake`, with target helper functions in `cmake/LegacyProject.cmake`.

## Dependencies and limitations

The original source release references third-party components that are not supplied as ready-to-use modern packages in this repository, including DirectX 8/D3DX8, STLport 4.5.3, RAD Miles, Bink, SafeDisk, GameSpy, ZLib 1.1.4, and LZH-Light. The x64 embedded-browser host uses the native WebView2 SDK supplied by the checked-in vcpkg overlay and requires the Microsoft Edge WebView2 Evergreen Runtime on the target machine.

External `.lib` dependencies are preserved by default. They must be supplied through the original or replacement SDKs and the configured library search paths. No dummy implementations are used to hide missing dependencies.

The current migration keeps the Direct3D 8 renderer and Zero Hour gameplay design while converting the active Windows target to x64. The legacy Visual Studio 6 `.dsp`/`.dsw` files remain historical references only; Visual Studio 2022 generates x64 `.vcxproj` files from the CMake preset and does not load those Win32-era files. The x64 WebView2 host displays browser content in child HWND windows over the game window rather than copying the old BrowserEngine surface into Direct3D8; fullscreen and focus/input behavior still require runtime regression testing. Vulkan renderer work and Linux support remain separate future milestones.

## License

This repository and its contents are licensed under GPL v3 with additional terms. See [LICENSE.md](LICENSE.md) for details.
