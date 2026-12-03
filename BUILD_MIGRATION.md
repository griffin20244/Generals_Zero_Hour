# CMake Migration: Baseline and Status

## Goal

Replace the Visual Studio 6 workspace/project build description with a generator-independent CMake build while preserving the original game source and project boundaries.

The first pass focuses on **Zero Hour**. The base Generals source tree is available as an optional second import. No gameplay, renderer, networking, AI, INI, or asset code is intentionally modified by this migration.

## Repository inventory

The fork was inspected on 2026-12-03.

- Repository: griffin20244/Generals_Zero_Hour
- Default branch baseline: main
- Source trees: Generals and GeneralsMD (Zero Hour)
- Tracked tree entries at inspection: 6,461
- Visual Studio project files across the two source trees: 86 .dsp
- Visual Studio workspace files: 20 .dsw
- Zero Hour project files: 50 .dsp
- Existing CMakeLists.txt before migration: none

The main executable projects are Code/RTS.dsp and Code/RTS.dsw in their respective game folders. The engine is split across GameEngine, GameEngineDevice, and the WWVegas / supporting library projects.

## What this first CMake pass does

- Adds a root CMake project and Visual Studio 2026 Win32 preset.
- Imports legacy .dsp projects as native CMake targets.
- Reads the source-file and include-directory entries from each .dsp file.
- Keeps non-code assets and headers visible in the IDE without compiling them as translation units.
- Resolves references to internal .lib projects where the project name is unambiguous.
- Keeps optional tools and debug/profile utilities out of the default import.
- Preserves the old source folders and .dsp/.dsw files for comparison during the transition.
- Provides separate options for Generals and Zero Hour.

## Important limits of this first pass

This is a **build-system migration foundation**, not yet a claim that the full game builds or runs with a modern compiler.

The old .dsp files contain configuration-dependent flags, precompiled-header settings, resource rules, old compiler switches, and configuration-specific library variants. This first importer extracts source files, include paths, common definitions, and the project/link relationships, but it does not yet reproduce every legacy compiler option or precompiled-header rule.

The upstream README identifies dependencies that are not supplied as ready-to-use modern packages in the source tree, including:

- STLport 4.5.3
- DirectX SDK components (the old projects reference D3D8/D3DX8)
- 3DS Max 4 SDK and NVASM
- RAD Miles Sound System and Bink SDKs
- SafeDisk API
- GameSpy SDK
- ZLib 1.1.4 and LZH-Light

Those dependencies must be audited individually. Do not replace unavailable libraries with empty stubs or silently omit functionality.

The original projects target Win32/x86. This first pass does not port the code to x64 or Linux. The initial preset uses the Win32 platform. Linux and x64 should be separate later milestones after the Windows build graph and compatibility baseline are verified.

## Configure and build

Requirements for the supplied preset:

- CMake 4.2 or newer (the Visual Studio 18 2026 generator was added in CMake 4.2)
- Visual Studio 2026 with the Desktop development with C++ workload and Win32 toolchain installed

Configure Zero Hour:

    cmake --preset vs2026-win32

Build the main target:

    cmake --build --preset vs2026-win32-debug --target zh_rts

Configure both games:

    cmake --preset vs2026-win32-both-games

The configure step creates the CMake build graph. A complete compile/link still depends on the legacy SDKs and on the subsequent compiler-compatibility work.

## Planned next stages

1. Validate the imported source lists against the .dsp project definitions and identify missing source entries.
2. Freeze the validated project graph into explicit native CMake target definitions, eliminating configure-time parsing of .dsp files.
3. Port per-configuration compiler definitions/options, resource rules, and precompiled-header behavior.
4. Build the internal libraries in dependency order.
5. Resolve or replace each unavailable third-party SDK with a documented, behavior-preserving implementation.
6. Produce a repeatable Windows x86 build and compare it with the original game behavior.
7. Only after that baseline, plan x64/Linux and the separate Vulkan renderer modernization.
