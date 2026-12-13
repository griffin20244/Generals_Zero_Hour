# CMake migration status

## Result of the migration pass

The build description has been converted from Visual Studio 6 project/workspace files to a native CMake target graph.

- 50 Zero Hour .dsp projects are represented by generated CMake target definitions.
- 36 original Generals .dsp projects are represented by generated CMake target definitions.
- Source files, headers, include directories, configuration-specific definitions/options, library references, and a supported subset of linker options are captured in the generated manifests.
- The root CMake project no longer reads .dsp or .dsw files during configure.
- The old .dsp and .dsw files remain in the repository as archival/reference material.
- Optional editors, asset tools, converters, and debug programs are excluded from the default build unless GZH_BUILD_TOOLS=ON.
- The source code itself has not been intentionally changed as part of this build-system conversion.

Generated target data lives under cmake/generated/. cmake/LegacyProject.cmake provides the small CMake layer that declares targets and resolves internal project-library references.

## Configure validation

The GitHub Actions configure check passed on the migration branch. It configured the Zero Hour graph (50 targets), the original Generals graph (36 targets), and both graphs together (86 targets), then verified that each primary RTS target was generated.

This validates CMake configuration and target-graph generation. It does not claim that the game has compiled, linked, or launched; the missing SDKs and generated source inputs listed below still block a dependency-complete build.

Validation run: https://github.com/griffin20244/Generals_Zero_Hour/actions/runs/47189791582

## Configure

Requirements for the Visual Studio 2026 preset:

- CMake 4.2 or newer (required for the Visual Studio 18 2026 generator)
- Visual Studio 2026 with the Desktop development with C++ workload
- The Win32/x86 C++ toolchain and Windows SDK
- A Windows environment

Configure Zero Hour:

    cmake --preset vs2026-win32

Build the main target:

    cmake --build --preset vs2026-win32-debug --target gzh_zh_rts

Configure the original Generals tree:

    cmake --preset vs2026-win32-generals

Configure both game trees:

    cmake --preset vs2026-win32-both-games

To include optional tools in the default build, set GZH_BUILD_TOOLS=ON.

The original source projects target Win32/x86. The CMake project deliberately rejects x64 configurations rather than pretending that the code has already been ported.

## What this migration does and does not guarantee

This is a full conversion of the project/workspace build metadata into CMake-owned target definitions. It is not yet proof that the complete game compiles, links, or runs with a modern toolchain. A build-system migration does not automatically modernize old C++ source code or recreate third-party SDKs that are absent from the repository.

Some .dsp entries refer to files that are not tracked in this fork. Many are non-code assets that were historically shown in the Visual Studio project tree; others are missing third-party or generated inputs. Missing entries are not replaced with dummy files. The Benchmark project, for example, has no tracked implementation sources in this fork and is retained as a placeholder rather than presented as a successfully built library.

The original build also references legacy or external components that need separate, behavior-preserving treatment:

- STLport 4.5.3
- DirectX 8 / D3DX8 and related legacy SDK components
- 3DS Max 4 SDK and NVASM (for the old model-export tools)
- RAD Miles Sound System and Bink SDKs
- SafeDisk API
- GameSpy SDK
- Older ZLib and LZH-Light source components

The converter preserves external .lib references when GZH_LINK_EXTERNAL_LIBRARIES=ON. Those libraries must be supplied through the original or replacement SDKs and the configured library search paths. Disabling that option is useful for configure-only checks, but it does not produce a fully linked game.

## Compatibility decisions

- The initial supported target is Windows Win32/x86, matching the original project metadata.
- C and C++ language levels are set to C99 and C++14 to avoid prematurely requiring newer language features from legacy source.
- Common MSVC warning, optimization, exception, RTTI, and debug-information switches are translated where there is a direct modern equivalent.
- Obsolete compiler switches and Visual Studio 6-specific IDE settings are not blindly passed to MSVC 2026.
- Existing precompiled-header declarations are represented by CMake precompiled-header settings where a header was identified.
- Per-project Debug, Release, Internal, Profile, and tool-specific configurations are represented in the CMake configuration list.
- The rendering backend is unchanged. The Vulkan renderer modernization is a separate stage after a repeatable legacy baseline exists.

## Next engineering gate

The next gate is a real Windows x86 configure and compile test on a machine with the required legacy SDKs. The first successful dependency-complete build should be followed by source-compatibility fixes and regression comparisons against the original executable. Only after that baseline should the project move to x64/Linux and the Vulkan renderer.
