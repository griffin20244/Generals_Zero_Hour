cmake_minimum_required(VERSION 3.25)

project(GeneralsZeroHourModernization
    VERSION 0.1.0
    DESCRIPTION "CMake migration of the Command & Conquer Generals / Zero Hour source"
    LANGUAGES C CXX
)

option(GENERALS_BUILD_ZERO_HOUR "Import and build the Zero Hour game project" ON)
option(GENERALS_BUILD_GENERALS "Import and build the base Generals game project" OFF)
option(GENERALS_INCLUDE_LEGACY_TOOLS "Also import optional tools and debug/profile utilities" OFF)
option(GENERALS_LINK_EXTERNAL_LIBRARIES "Keep external .lib dependencies from the legacy project files" ON)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(WIN32)
    enable_language(RC)
endif()

include(cmake/LegacyDspImporter.cmake)

if(NOT GENERALS_BUILD_ZERO_HOUR AND NOT GENERALS_BUILD_GENERALS)
    message(FATAL_ERROR "Enable at least one of GENERALS_BUILD_ZERO_HOUR or GENERALS_BUILD_GENERALS.")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(WARNING
        "The original .dsp files describe Win32/x86 builds. This migration stage does not "
        "claim x64 compatibility. Use the vs2026-win32 CMake preset for the initial target."
    )
endif()

if(GENERALS_BUILD_ZERO_HOUR)
    gzh_import_game_tree("${CMAKE_CURRENT_SOURCE_DIR}/GeneralsMD" zh "Zero Hour" ${GENERALS_INCLUDE_LEGACY_TOOLS})
endif()

if(GENERALS_BUILD_GENERALS)
    gzh_import_game_tree("${CMAKE_CURRENT_SOURCE_DIR}/Generals" gen "Generals" ${GENERALS_INCLUDE_LEGACY_TOOLS})
endif()

message(STATUS "CMake source migration configured. See BUILD_MIGRATION.md for limitations and next steps.")
