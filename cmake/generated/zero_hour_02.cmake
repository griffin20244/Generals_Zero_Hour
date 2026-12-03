# Auto-generated native CMake targets for Zero Hour projects 15-28.

# Generated from GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/wwshade.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade
  PREFIX zh
  ORIGINAL_NAME "wwshade"
  KIND STATIC
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpdiff.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpspec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpdiff.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpspec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpdiff.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpspec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdbumpdiff.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdbumpspec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdcubemap.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddef.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddeffactory.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddefmanager.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdforcelinks.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdglossmask.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdhwshader.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdinterface.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdlegacyw3d.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdlib.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdloader.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdmesh.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdrenderer.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdsimple.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdsubmesh.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpdiff.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpdiff.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpdiff_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpspec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpspec.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd6bumpspec_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpdiff.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpdiff_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpdiffpass0.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpdiffpass1.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpspec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpspec_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpspecpass0.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd7bumpspecpass1.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpdiff.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpdiff.psh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpdiff.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpdiff_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpspec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpspec.psh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpspec.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8bumpspec_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8ssbumpdiff.psh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8ssbumpdiff.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8ssbumpspec.psh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shd8ssbumpspec.vsh"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdbumpdiff.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdbumpspec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdclassids.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdcubemap.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddef.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddeffactory.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shddefmanager.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdforcelinks.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdglossmask.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdhw_constants.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdhwshader.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdinterface.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdlegacyw3d.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdloader.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdmesh.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdrenderer.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdsimple.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade/shdsubmesh.h"
  INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/DXSDK/INCLUDE"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/DirectX/include"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/STLPORT"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/ww3d2"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwdebug"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwlib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwmath"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwsaveload"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "WWShade.lib"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade CONFIG "Debug"
  DEFINITIONS
    "_MBCS"
    "_LIB"
    "WWDEBUG"
    "WIN32"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "WWShadeDebug.lib"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade CONFIG "Profile"
  DEFINITIONS
    "XSDK/INCLUDE\""
    "XSDK/INCLUDE\""
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "WWShadeProfile.lib"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade CONFIG "Internal"
  DEFINITIONS
    "WINVER=0x400"
    "WWDEBUG"
    "WIN32"
    "_WINDOWS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "WWShadeInternal.lib"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_wwvegas_wwshade_wwshade CONFIG "DebugW3D"
  DEFINITIONS
    "_MBCS"
    "_LIB"
    "WWDEBUG"
    "WIN32"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "WWShadeDebugW3D.lib"
  RUNTIME "/MTD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/debug.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_debug
  PREFIX zh
  ORIGINAL_NAME "debug"
  KIND STATIC
  TOOL
  PCH_HEADER "_pch.h"
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/_pch.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_cmd.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_debug.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_except.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_getdefaultcommands.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_internal.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_io_con.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_io_flat.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_io_net.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_io_ods.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_purecall.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_stack.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Include/rts/debug.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/_pch.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/compile_doxygen.bat"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug.dox"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_cmd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_debug.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_doc.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_io.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_macro.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_stack.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_stack.inl"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/internal.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/internal_except.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/internal_io.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/rc_exception.inl"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "debugdebug.lib"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug CONFIG "Internal"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  LINKS
    "debuginternal.lib"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug CONFIG "Profile"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  LINKS
    "debugprofile.lib"
  RUNTIME "/MD"
)
# Missing DSP references not present in fork: 1

# Generated from GeneralsMD/Code/Libraries/Source/debug/debug_dlg/debug_dlg.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_debug_dlg_debug_dlg
  PREFIX zh
  ORIGINAL_NAME "debug_dlg"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_dlg/debug_dlg.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/debug_dlg/debug_dlg.rc"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug_dlg_debug_dlg CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_debug_dlg_debug_dlg CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/netserv/netserv.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_netserv_netserv
  PREFIX zh
  ORIGINAL_NAME "netserv"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/netserv/netserv.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_netserv_netserv CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_netserv_netserv CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test1/test1.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test1_test1
  PREFIX zh
  ORIGINAL_NAME "test1"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test1/test1.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test1_test1 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test1_test1 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test2/test2.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test2_test2
  PREFIX zh
  ORIGINAL_NAME "test2"
  KIND EXECUTABLE
  TOOL
  GUI
  PCH_HEADER "stdafx.h"
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/StdAfx.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/test2.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/test2.rc"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/StdAfx.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/default.dbgcmd"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test2/resource.h"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test2_test2 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test2_test2 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test3/test3.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test3_test3
  PREFIX zh
  ORIGINAL_NAME "test3"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test3/test3.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test3_test3 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test3_test3 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test4/test4.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test4_test4
  PREFIX zh
  ORIGINAL_NAME "test4"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test4/test4.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test4_test4 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test4_test4 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test5/test5.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test5_test5
  PREFIX zh
  ORIGINAL_NAME "test5"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test5/test5.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test5_test5 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test5_test5 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/debug/test6/test6.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_debug_test6_test6
  PREFIX zh
  ORIGINAL_NAME "test6"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/debug/test6/test6.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test6_test6 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_debug_test6_test6 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Libraries/Source/profile/profile.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_profile_profile
  PREFIX zh
  ORIGINAL_NAME "profile"
  KIND STATIC
  TOOL
  PCH_HEADER "_pch.h"
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/_pch.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_cmd.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_funclevel.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_highlevel.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_result.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/_pch.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/compile_doxygen.bat"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/internal.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/internal_cmd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/internal_funclevel.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/internal_highlevel.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/internal_result.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile.dox"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_doc.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_funclevel.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_highlevel.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_priv.dox"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/profile_result.h"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_profile CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_profile CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "profiledebug.lib"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_profile CONFIG "Internal"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  LINKS
    "profileinternal.lib"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_profile CONFIG "Profile"
  DEFINITIONS
    "WIN32"
    "_MBCS"
    "_LIB"
  OPTIONS
    "/W3"
    "/WX"
    "/Zi"
    "/Ot"
    "/Oi"
    "/Oy"
    "/Ob2"
    "/Gy"
    "/GF"
    "/Gs"
  LINKS
    "profileprofile.lib"
  RUNTIME "/MD"
)

# Generated from GeneralsMD/Code/Libraries/Source/profile/test1/test1.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_libraries_source_profile_test1_test1
  PREFIX zh
  ORIGINAL_NAME "test1"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/profile/test1/test1.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_test1_test1 CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_test1_test1 CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_libraries_source_profile_test1_test1 CONFIG "Profile"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
  RUNTIME "/MD"
)

# Generated from GeneralsMD/Code/RTS.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_rts
  PREFIX zh
  ORIGINAL_NAME "RTS"
  KIND EXECUTABLE
  PRIMARY
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Main/RTS.RC"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Main/WinMain.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Main/Generals.ico"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Main/WinMain.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Main/resource.h"
  INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Include"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Include"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Include/Granny"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/gameenginedevice/Include"
)
gzh_apply_legacy_config(TARGET gzh_zh_rts CONFIG "Release"
  DEFINITIONS
    "IG_DEBUG_STACKTRACE"
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
    "/Ob2"
  LINKS
    "Benchmark.lib"
    "WW3D2.lib"
    "WWDebug.lib"
    "WWLib.lib"
    "WWUtil.lib"
    "WWMath.lib"
    "GameEngine.lib"
    "GameEngineDevice.lib"
    "binkw32.lib"
    "dxguid.lib"
    "dinput8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "d3dx8.lib"
    "mss32.lib"
    "d3d8.lib"
    "winmm.lib"
    "vfw32.lib"
    "dsound.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "libc.lib"
    "debug.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GameEngine"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
    "/nodefaultlib:\"libc.lib"
    "/nodefaultlib:\"debug.lib"
    "/OPT:REF"
    "/OPT:ICF"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_rts CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "BenchmarkD.lib"
    "WW3D2Debug.lib"
    "WWDebugDebug.lib"
    "WWUtilDebug.lib"
    "WWLibDebug.lib"
    "WWMathDebug.lib"
    "GameEngineDebug.lib"
    "GameEngineDeviceDebug.lib"
    "binkw32.lib"
    "dxguid.lib"
    "dinput8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "d3dx8.lib"
    "mss32.lib"
    "d3d8.lib"
    "winmm.lib"
    "vfw32.lib"
    "dsound.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "libcd.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
    "/nodefaultlib:\"libcd.lib"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_rts CONFIG "Internal"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
  LINKS
    "Benchmark.lib"
    "WW3D2Internal.lib"
    "WWDebugInternal.lib"
    "WWLibInternal.lib"
    "WWUtilInternal.lib"
    "WWMathInternal.lib"
    "GameEngineInternal.lib"
    "GameEngineDeviceInternal.lib"
    "binkw32.lib"
    "dxguid.lib"
    "dinput8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "d3dx8.lib"
    "mss32.lib"
    "d3d8.lib"
    "winmm.lib"
    "vfw32.lib"
    "dsound.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "libc.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
    "/nodefaultlib:\"libc.lib"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_rts CONFIG "DebugW3D"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "BenchmarkD.lib"
    "WWDownloadDebug.lib"
    "GameSpyHTTPDebug.lib"
    "GameSpyPresenceDebug.lib"
    "GameSpyStatsDebug.lib"
    "GameSpyPeerDebug.lib"
    "GameSpyPatchingDebug.lib"
    "WW3D2DebugW3D.lib"
    "WWDebugDebugW3D.lib"
    "WWUtilDebugW3D.lib"
    "WWLibDebugW3D.lib"
    "WWMathDebugW3D.lib"
    "GameEngineDebug.lib"
    "GameEngineDeviceDebug.lib"
    "binkw32.lib"
    "dxguid.lib"
    "dinput8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "d3dx8.lib"
    "mss32.lib"
    "d3d8.lib"
    "winmm.lib"
    "vfw32.lib"
    "dsound.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "libcd.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
    "/nodefaultlib:\"libcd.lib"
  RUNTIME "/MDD"
)
gzh_apply_legacy_config(TARGET gzh_zh_rts CONFIG "Profile"
  DEFINITIONS
    "IG_DEBUG_STACKTRACE"
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/WX"
    "/EHsc"
    "/Zi"
    "/O2"
    "/Ob2"
  LINKS
    "Benchmark.lib"
    "WW3D2Profile.lib"
    "WWDebugProfile.lib"
    "WWLibProfile.lib"
    "WWUtilProfile.lib"
    "WWMathProfile.lib"
    "GameEngineProfile.lib"
    "GameEngineDeviceProfile.lib"
    "binkw32.lib"
    "dxguid.lib"
    "dinput8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "d3dx8.lib"
    "mss32.lib"
    "d3d8.lib"
    "winmm.lib"
    "vfw32.lib"
    "dsound.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "gamespyhttp.lib"
    "libc.lib"
    "gameengine.lib"
  LINK_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Lib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
    "/nodefaultlib:\"libc.lib"
    "/nodefaultlib:\"gameengine.lib"
  RUNTIME "/MD"
)
# Missing DSP references not present in fork: 213

# Generated from GeneralsMD/Code/Tools/Autorun/Autorun.dsp; Visual Studio project metadata converted to native CMake.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_autorun_autorun
  PREFIX zh
  ORIGINAL_NAME "Autorun"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/ARGS.CPP"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/AUTORUN.RC"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/CDCNTRL.CPP"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/DrawButton.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/EZGIMEX.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/GETCD.CPP"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/GameText.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/IGR.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Jsupport.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Locale_API.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/TTFont.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Utils.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/ViewHTML.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_File.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_FileSystem.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_RAMFile.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_StdFile.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_StdFileSystem.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WinFix.CPP"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Wnd_file.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/autorun.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/locale.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/ARGS.H"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Autorun.ICO"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/CDCNTRL.H"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/CallbackHook.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/DrawButton.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/GameText.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/GetCD.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/IGR.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/JSUPPORT.H"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Locale_API.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/POINT.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/RECT.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/TTFont.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Utils.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/ViewHTML.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_FileSystem.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_RAMFile.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_StdFile.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_StdFileSystem.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WSYS_file.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/WinFix.H"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/Wnd_File.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/arrow.cur"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/autorun.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/gimex.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/leanAndMeanAutorun.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/locale.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/Autorun/resource.h"
  INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Include"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_autorun_autorun CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/Zi"
    "/Od"
    "/RTC1"
  LINKS
    "dxguid.lib"
    "dinput8.lib"
    "d3dx8.lib"
    "d3d8.lib"
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "winmm.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "vfw32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_autorun_autorun CONFIG "German"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_ENGLISH"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "winmm.lib"
    "dxguid.lib"
    "dinput8.lib"
    "d3dx8.lib"
    "d3d8.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "vfw32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_autorun_autorun CONFIG "French"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_ENGLISH"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "winmm.lib"
    "dxguid.lib"
    "dinput8.lib"
    "d3dx8.lib"
    "d3d8.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "vfw32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_autorun_autorun CONFIG "English"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "kernel32.lib"
    "user32.lib"
    "gdi32.lib"
    "winspool.lib"
    "comdlg32.lib"
    "advapi32.lib"
    "shell32.lib"
    "ole32.lib"
    "oleaut32.lib"
    "uuid.lib"
    "odbc32.lib"
    "odbccp32.lib"
    "winmm.lib"
    "dxguid.lib"
    "dinput8.lib"
    "d3dx8.lib"
    "d3d8.lib"
    "wsock32.lib"
    "imm32.lib"
    "wininet.lib"
    "vfw32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
)
# Missing DSP references not present in fork: 17
