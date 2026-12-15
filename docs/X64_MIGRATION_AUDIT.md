# Windows x64 Migration Audit

This branch's active build system is Windows x64 (Visual Studio 2022 / MSVC v143). The legacy Visual Studio 6 project files are retained as historical references and still describe Win32/x86; they are not consumed by the CMake configure step.

## Checked-in PE binaries

A PE header inspection of the checked-in executable and DLL files found these files are x86 (IMAGE_FILE_MACHINE_I386), not x64:

- `Generals/Run/BrowserEngine.dll`
- `GeneralsMD/Run/BrowserEngine.dll`
- `Generals/Code/Tools/wolSetup/WOLAPI/wolapi.dll`
- `Generals/Code/Tools/wolSetup/WOLAPI/woldbg.dll`
- `GeneralsMD/Code/Tools/wolSetup/WOLAPI/wolapi.dll`
- `GeneralsMD/Code/Tools/wolSetup/WOLAPI/woldbg.dll`
- `GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdpp.exe`

These files have not been converted. The WOLAPI files are under the optional legacy setup-tool tree, and shdpp.exe is a legacy tooling binary. The BrowserEngine DLLs in both game Run directories are directly imported and loaded in-process by the legacy DX8WebBrowser wrapper. Since those DLLs are x86 and the old COM contract passes HWND through 32-bit LONG values, the x64 build now disables the embedded-browser implementation and retains safe no-op wrapper methods. Restoring embedded browser functionality requires a native x64 BrowserEngine replacement and a pointer-width-safe COM contract; simply changing the caller-side cast is not sufficient.

No prebuilt `.lib` files are tracked in this repository. Any separately supplied static/import libraries used by the CMake graph must be x64-compatible. Out-of-process legacy tools may remain x86 only when they are not loaded into the game process and their inter-process interface remains compatible.

## Build and source status

- CMake presets, MSVC toolchain setup, and vcpkg triplet target x64.
- The top-level CMake configuration rejects a 32-bit process target.
- Legacy x86 inline assembly found by MSVC x64 compilation is being replaced with portable implementations.
- A successful configure or a successful isolated translation-unit build is not proof that the full RTS executable links or runs.
- The full migration gate remains: compile and link both games, launch them, load maps/assets, and test save/load, audio/video, and multiplayer behavior.
