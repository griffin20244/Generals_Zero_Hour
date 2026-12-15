# Windows x64 Migration Audit

This branch's active build system is Windows x64 (Visual Studio 2022 / MSVC v143) for **Zero Hour only**, using the `GeneralsMD/` source tree. The legacy Visual Studio 6 project files are retained as historical references and still describe Win32/x86; they are not consumed by the CMake configure step.

## Checked-in PE binaries

A PE header inspection of the checked-in executable and DLL files found these files are x86 (IMAGE_FILE_MACHINE_I386), not x64:

- `GeneralsMD/Run/BrowserEngine.dll`
- `GeneralsMD/Code/Tools/wolSetup/WOLAPI/wolapi.dll`
- `GeneralsMD/Code/Tools/wolSetup/WOLAPI/woldbg.dll`
- `GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdpp.exe`

These files have not been converted. The WOLAPI files are under the optional legacy setup-tool tree, and shdpp.exe is a legacy tooling binary. The BrowserEngine DLL in the Zero Hour Run directory is retained as a legacy asset but is no longer imported or loaded by the x64 build. The x64 DX8WebBrowser compatibility API hosts Microsoft WebView2 through its native x64 COM interfaces and a statically linked x64 WebView2Loader library. The target PC must have the Microsoft Edge WebView2 Evergreen Runtime installed. The new host renders each browser as a child HWND over the game window; fullscreen, focus, and input behavior still require runtime regression testing.

No prebuilt `.lib` files are tracked in this repository. Any separately supplied static/import libraries used by the CMake graph must be x64-compatible. Out-of-process legacy tools may remain x86 only when they are not loaded into the game process and their inter-process interface remains compatible.

## Build and source status

- CMake presets, MSVC toolchain setup, and vcpkg triplet target x64.
- The top-level CMake configuration rejects a 32-bit process target.
- Legacy x86 inline assembly found by MSVC x64 compilation is being replaced with portable implementations.
- The legacy Visual Studio 6 Zero Hour `.dsp`/`.dsw` files remain archival and are intentionally not rewritten; the active Visual Studio 2022 project graph is generated from the Zero Hour CMake x64 preset.
- A successful configure or a successful isolated translation-unit build is not proof that the full RTS executable links or runs.
- The WebView2 wrapper compiles as part of the WW3D2 target; actual browser launch requires the Evergreen Runtime on the target PC.
- The full migration gate remains: compile and link Zero Hour, launch it, load maps/assets, and test save/load, audio/video, browser UI, fullscreen/focus, and multiplayer behavior.
