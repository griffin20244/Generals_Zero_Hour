# Visual Studio 2022 / CMake migration

## Goal and scope

The legacy Visual Studio 6 workspace/project format has been replaced as the active build description by a native CMake target graph. Visual Studio 2022 opens the repository as a CMake project and generates its own solution and project files in the build directory.

The original .dsp and .dsw files remain in the repository as historical references. Normal CMake configuration does not parse them.

The migration inventory represents:
- 50 Zero Hour .dsp projects.
- 36 original Generals .dsp projects.
- Source files, headers, include directories, configuration-specific definitions/options, library references, and a supported subset of linker settings.

Generated target data is under cmake/generated/. cmake/LegacyProject.cmake declares native targets and resolves internal project-library references.

This converts the build metadata. It does not by itself modernize every legacy C++ source file or prove that either game has compiled, linked, or launched successfully.

## Requirements

- Windows 10 or Windows 11.
- Visual Studio 2022 with the **Desktop development with C++** workload.
- MSVC v143 (x64 target) and a Windows SDK.
- CMake 3.25 or newer.
- vcpkg with the repository's pinned baseline; set `VCPKG_ROOT`. The x64-windows triplet, WebView2 overlay port, and toolchain are selected by the configure presets.
- Microsoft Edge WebView2 Evergreen Runtime on each target PC.

The active CMake target has been switched to **Windows x64**. This is an architecture migration of the build configuration, not proof that every legacy source file or external dependency is already 64-bit compatible. The top-level CMake configuration now rejects 32-bit builds. Source-level x64 issues must be found and fixed by the x64 CI compile.

## Open in Visual Studio

1. Install the requirements above.
2. In Visual Studio 2022, choose **File → Open → Folder**.
3. Select the repository root containing CMakeLists.txt and CMakePresets.json.
4. Select the vs2022-x64 configure preset.
5. Choose the desired configuration, such as Debug or Release, and build the gzh_zh_rts target.

Visual Studio generates its solution and project files under out/build/; generated IDE files are not checked into source control.

## Configure and build from a terminal

Configure Zero Hour (set VCPKG_ROOT to your local vcpkg installation first):

~~~powershell
$env:VCPKG_ROOT = "C:\path\to\vcpkg"
cmake --preset vs2022-x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
~~~

Build Zero Hour:

~~~powershell
cmake --build --preset vs2022-x64-debug --target gzh_zh_rts --parallel 2
~~~

Configure original Generals:

~~~powershell
cmake --preset vs2022-x64-generals -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
~~~

Configure both game target graphs together:

~~~powershell
cmake --preset vs2022-x64-both-games -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
~~~

Build configurations currently represented by presets include Debug, Release, Internal, Profile, and DebugW3D. The CMake configuration list also retains the additional legacy configurations defined by the old projects.

Optional editors, asset tools, converters, and debug utilities are excluded from the default build. Set GZH_BUILD_TOOLS=ON to include them in the default build, or build a named tool target explicitly.

## External and missing dependencies

Several original project dependencies are not included in this repository or require separately supplied SDKs/libraries. Examples include:

- STLport 4.5.3.
- DirectX 8 / D3DX8 and related legacy SDK components.
- 3DS Max 4 SDK and NVASM for the old model-export tools.
- RAD Miles Sound System and Bink SDKs.
- Microsoft Edge WebView2 Evergreen Runtime on each target PC (the native x64 SDK/loader is installed by the checked-in vcpkg overlay).
- SafeDisk API and GameSpy SDK.
- Older ZLib and LZH-Light components.

The CMake conversion preserves external .lib references when GZH_LINK_EXTERNAL_LIBRARIES=ON. Those dependencies must exist in the expected include/library locations before a dependency-complete link can succeed. Do not replace missing licensed SDKs with unverified binaries.

For this x64 target, every linked static or import library must be built for x64. Any DLL loaded in-process by the game must also be x64; an x64 executable cannot load an x86 DLL. Legacy tools may remain x86 only when launched out-of-process and kept out of the game's module-loading path. See [docs/X64_MIGRATION_AUDIT.md](docs/X64_MIGRATION_AUDIT.md) for the checked-in PE files that still need runtime-use review.

Some legacy project entries reference files not tracked in this fork. A static-library project with no tracked C/C++ implementation is represented as an interface placeholder so that the graph records the missing component instead of fabricating a library. The placeholder is not a built implementation.

## Compatibility decisions

- Windows x64 is now the active build target; Win32 is no longer the configured target.
- C and C++ language levels are C99 and C++14 to avoid prematurely imposing newer language requirements on the legacy source.
- Common MSVC warning, optimization, exception, RTTI, and debug-information switches are translated where there is a direct modern equivalent.
- Obsolete Visual Studio 6 compiler switches and IDE-only settings are not blindly passed to MSVC v143.
- Legacy precompiled-header declarations are represented by CMake PCH settings where the referenced header can be found.
- Per-project legacy configurations are mapped into CMake configuration-specific settings.
- Rendering/gameplay behavior is not intentionally redesigned by this build-system migration. Source-level compatibility edits already present on this branch still require compiler validation and regression testing.

## Validation status and merge gate

The earlier Ninja-based CI run validated generation of the Zero Hour graph (50 projects), Generals graph (36 projects), and combined graph (86 projects). That run did not establish a complete game build.

The .github/workflows/cmake-configure.yml workflow is the authoritative Visual Studio 2022 / MSVC x64 validation path for the supporter branch. Its results must be checked before declaring the migration buildable.

The migration should not be considered fully build-verified until:
1. Visual Studio 2022 configures all intended target graphs.
2. The actual Zero Hour executable target compiles and links with the required dependencies.
3. The resulting executable launches and passes gameplay, asset-loading, audio, and multiplayer regression tests.

The x64 switch is a separate engineering stage from C++ standard upgrades, Linux support, and the Vulkan renderer. A successful CMake configure only proves that the x64 project graph can be generated; a successful compile and runtime regression pass are still required before calling the game fully ported.
