cmake_minimum_required(VERSION 3.25)

cmake_policy(SET CMP0091 NEW)

project(GeneralsZeroHourModernization
    VERSION 0.2.0
    DESCRIPTION "Native CMake build graph for Command & Conquer Generals and Zero Hour"
    LANGUAGES C CXX
)

option(GZH_BUILD_ZERO_HOUR "Define the Zero Hour game and its libraries" ON)
option(GZH_BUILD_GENERALS "Define the original Generals game and its libraries" OFF)
option(GZH_BUILD_TOOLS "Include optional editors, converters, and debug utilities in the default build" OFF)
option(GZH_LINK_EXTERNAL_LIBRARIES "Preserve external and system .lib dependencies from the original projects" ON)
option(GZH_ENABLE_LEGACY_PCH "Use precompiled headers where the old projects specified them" ON)
option(GZH_WARNINGS_AS_ERRORS "Treat warnings from imported legacy project settings as errors" OFF)

if(NOT GZH_BUILD_ZERO_HOUR AND NOT GZH_BUILD_GENERALS)
    message(FATAL_ERROR "Enable at least one of GZH_BUILD_ZERO_HOUR or GZH_BUILD_GENERALS.")
endif()

if(NOT WIN32)
    message(FATAL_ERROR
        "The current source baseline still depends on Win32 and legacy DirectX 8 APIs. "
        "CMake metadata is portable, but Linux support is a later engine-port milestone."
    )
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR
        "The original projects target Win32/x86. Configure with the Win32 platform "
        "(for example: cmake --preset vs2026-win32). x64 has not been ported."
    )
endif()

if(WIN32)
    enable_language(RC)
endif()

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

set(GZH_LEGACY_CONFIGURATION_TYPES
    Debug Release Internal Profile DebugW3D ProfileE DebugE
    Hybrid Max4Hybrid Max4Release German French Spanish English
)
if(CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES "${GZH_LEGACY_CONFIGURATION_TYPES}"
        CACHE STRING "Legacy game configurations represented by CMake" FORCE)
endif()

include(cmake/LegacyProject.cmake)

if(GZH_BUILD_ZERO_HOUR)
    include(cmake/generated/zero_hour_01.cmake)
    include(cmake/generated/zero_hour_02.cmake)
    include(cmake/generated/zero_hour_03.cmake)
    include(cmake/generated/zero_hour_04.cmake)
    gzh_resolve_legacy_dependencies(zh)
endif()

if(GZH_BUILD_GENERALS)
    include(cmake/generated/generals_01.cmake)
    include(cmake/generated/generals_02.cmake)
    include(cmake/generated/generals_03.cmake)
    gzh_resolve_legacy_dependencies(gen)
endif()

gzh_finalize_legacy_targets()

if(GZH_BUILD_ZERO_HOUR)
    message(STATUS "Zero Hour target: gzh_zh_rts")
endif()
if(GZH_BUILD_GENERALS)
    message(STATUS "Generals target: gzh_gen_rts")
endif()

get_property(_gzh_targets GLOBAL PROPERTY GZH_ALL_LEGACY_TARGETS)
list(LENGTH _gzh_targets _gzh_target_count)
message(STATUS "Loaded ${_gzh_target_count} native CMake targets from the legacy project inventory.")
message(STATUS "Optional tools in default build: ${GZH_BUILD_TOOLS}")
message(STATUS "External legacy libraries preserved: ${GZH_LINK_EXTERNAL_LIBRARIES}")
