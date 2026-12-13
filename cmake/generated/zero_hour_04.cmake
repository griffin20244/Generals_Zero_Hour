# Auto-generated native CMake targets for Zero Hour projects 43-50.

# Generated from GeneralsMD/Code/Tools/assetcull/assetcull.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_assetcull_assetcull
  PREFIX zh
  ORIGINAL_NAME "assetcull"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/assetcull/assetcull.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_assetcull_assetcull CONFIG "Release"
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
    "/debug"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_assetcull_assetcull CONFIG "Debug"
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
)

# Generated from GeneralsMD/Code/Tools/buildVersionUpdate/buildVersionUpdate.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_buildversionupdate_buildversionupdate
  PREFIX zh
  ORIGINAL_NAME "buildVersionUpdate"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/buildVersionUpdate/buildVersionUpdate.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_buildversionupdate_buildversionupdate CONFIG "Release"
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
    "/debug"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_buildversionupdate_buildversionupdate CONFIG "Debug"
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

# Generated from GeneralsMD/Code/Tools/mangler/mangler.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_mangler_mangler
  PREFIX zh
  ORIGINAL_NAME "mangler"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/crc.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/mangler.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/configfile.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/critsec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/monod.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/sem4.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/streamer.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/syslogd.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadfac.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/timezone.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wdebug.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstring.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wtime.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/xtime.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/field.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/packet.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/tcp.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/udp.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/Makefile"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/crc.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/endian.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/mangler.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/Makefile"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/arraylist.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/configfile.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/critsec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/dictionary.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/filed.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/linkedlist.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/mboxd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/monod.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/odevice.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/sem4.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/stderrd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/stdoutd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/streamer.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/syslogd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadfac.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadsafe.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/timezone.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/ustring.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wdebug.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstring.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstypes.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wtime.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/xtime.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/Makefile"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/field.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/packet.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/tcp.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/udp.h"
  INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_mangler_mangler CONFIG "Release"
  DEFINITIONS
    "_WINDOWS"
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
    "wsock32.lib"
  LINK_OPTIONS
    "/subsystem:console"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_mangler_mangler CONFIG "Debug"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
    "_WINDOWS"
    "DEBUG"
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
    "wsock32.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
)
# Missing DSP references not present in fork: 2

# Generated from GeneralsMD/Code/Tools/mangler/manglertest.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_mangler_manglertest
  PREFIX zh
  ORIGINAL_NAME "manglertest"
  KIND CONSOLE
  TOOL
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/crc.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/manglertest.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/configfile.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/critsec.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/monod.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/sem4.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/streamer.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/syslogd.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadfac.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/timezone.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wdebug.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstring.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wtime.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/xtime.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/field.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/packet.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/tcp.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/udp.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/crc.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/endian.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/Makefile"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/arraylist.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/configfile.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/critsec.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/dictionary.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/filed.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/linkedlist.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/mboxd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/monod.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/odevice.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/sem4.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/stderrd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/stdoutd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/streamer.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/syslogd.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadfac.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/threadsafe.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/timezone.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/ustring.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wdebug.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstring.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wstypes.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/wtime.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib/xtime.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/Makefile"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/field.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/packet.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/tcp.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet/udp.h"
  INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wlib"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/mangler/wnet"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_mangler_manglertest CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_CONSOLE"
    "_MBCS"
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
    "wsock32.lib"
  LINK_OPTIONS
    "/subsystem:console"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_mangler_manglertest CONFIG "Debug"
  DEFINITIONS
    "_WINDOWS"
    "DEBUG"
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
    "wsock32.lib"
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
)
# Missing DSP references not present in fork: 2

# Generated from GeneralsMD/Code/Tools/textureCompress/textureCompress.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_texturecompress_texturecompress
  PREFIX zh
  ORIGINAL_NAME "textureCompress"
  KIND EXECUTABLE
  MFC_FLAG "2"
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/textureCompress/textureCompress.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/textureCompress/textureCompress.rc"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_texturecompress_texturecompress CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
    "_AFXDLL"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "user32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
  RUNTIME "/MD"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_texturecompress_texturecompress CONFIG "Debug"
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
    "user32.lib"
  LINK_OPTIONS
    "/subsystem:windows"
    "/debug"
  RUNTIME "/MDD"
)

# Generated from GeneralsMD/Code/Tools/timingTest/timingTest.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_timingtest_timingtest
  PREFIX zh
  ORIGINAL_NAME "timingTest"
  KIND CONSOLE
  TOOL
  PCH_HEADER "stdafx.h"
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/timingTest/StdAfx.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/timingTest/timingTest.cpp"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/timingTest/StdAfx.h"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_timingtest_timingtest CONFIG "Release"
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
    "winmm.lib"
  LINK_OPTIONS
    "/subsystem:console"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_timingtest_timingtest CONFIG "Debug"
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
    "winmm.lib"
  LINK_OPTIONS
    "/subsystem:console"
    "/debug"
)
# Missing DSP references not present in fork: 1

# Generated from GeneralsMD/Code/Tools/versionUpdate/versionUpdate.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_versionupdate_versionupdate
  PREFIX zh
  ORIGINAL_NAME "versionUpdate"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/versionUpdate/versionUpdate.cpp"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_versionupdate_versionupdate CONFIG "Release"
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
    "/debug"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_versionupdate_versionupdate CONFIG "Debug"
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
# Missing DSP references not present in fork: 1

# Generated from GeneralsMD/Code/Tools/wolSetup/wolSetup.dsp; native CMake target metadata.
gzh_add_legacy_project(
  TARGET gzh_zh_tools_wolsetup_wolsetup
  PREFIX zh
  ORIGINAL_NAME "wolSetup"
  KIND EXECUTABLE
  TOOL
  GUI
  SOURCE_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/WOLAPI/wolapi_i.c"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/verchk.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/wolInit.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/wolSetup.cpp"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/wolSetup.rc"
  HEADER_FILES
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/resource.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/small.ico"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/verchk.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/wolSetup.h"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Tools/wolSetup/wolSetup.ico"
)
gzh_apply_legacy_config(TARGET gzh_zh_tools_wolsetup_wolsetup CONFIG "Release"
  DEFINITIONS
    "WIN32"
    "_WINDOWS"
    "_MBCS"
  OPTIONS
    "/W3"
    "/EHsc"
    "/O2"
  LINKS
    "version.lib"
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
gzh_apply_legacy_config(TARGET gzh_zh_tools_wolsetup_wolsetup CONFIG "Debug"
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
    "version.lib"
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
# Missing DSP references not present in fork: 1
