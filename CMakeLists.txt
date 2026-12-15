cmake_minimum_required(VERSION 3.25)

cmake_policy(SET CMP0091 NEW)

project(GeneralsZeroHourModernization
    VERSION 0.2.0
    DESCRIPTION "Native CMake build graph for Command & Conquer: Zero Hour"
    LANGUAGES C CXX
)

option(GZH_BUILD_ZERO_HOUR "Define the Zero Hour game and its libraries" ON)
option(GZH_BUILD_TOOLS "Include optional editors, converters, and debug utilities in the default build" OFF)
option(GZH_LINK_EXTERNAL_LIBRARIES "Preserve external and system .lib dependencies from the original projects" ON)
option(GZH_ENABLE_LEGACY_PCH "Use precompiled headers where the old projects specified them" ON)
option(GZH_WARNINGS_AS_ERRORS "Treat warnings from imported legacy project settings as errors" OFF)
set(GZH_GAMESPY_SDK_ROOT "" CACHE PATH
    "Root of an authorized x64 GameSpy SDK containing GameSpy headers and matching .lib files")

if(NOT GZH_BUILD_ZERO_HOUR)
    message(FATAL_ERROR "This branch builds Zero Hour only. Enable GZH_BUILD_ZERO_HOUR.")
endif()

if(NOT WIN32)
    message(FATAL_ERROR
        "The current source baseline still depends on Win32 and legacy DirectX 8 APIs. "
        "CMake metadata is portable, but Linux support is a later engine-port milestone."
    )
 
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "The supporter branch now targets Windows x64. Configure with the x64 platform "
        "(for example: cmake --preset vs2022-x64). Win32 builds are no longer the active target."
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

# Direct3D 8 SDK headers and import libraries are no longer shipped by the
# Windows SDK. Use the BSD-licensed d3d8to9 compatibility layer for the
# interface declarations and build a native x64 d3d8.dll translation shim.
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND GZH_BUILD_ZERO_HOUR)
    include(FetchContent)
    FetchContent_Declare(gzh_d3d8to9
        GIT_REPOSITORY https://github.com/crosire/d3d8to9.git
        GIT_TAG b5169b47438b56e9fe1c8d361ec77937b9d7ec6e
        GIT_SHALLOW FALSE
    )
    FetchContent_MakeAvailable(gzh_d3d8to9)

    if(NOT TARGET d3d8to9)
        message(FATAL_ERROR "The pinned d3d8to9 dependency did not define its expected target.")
    endif()

    set_target_properties(d3d8to9 PROPERTIES FOLDER "Dependencies/DirectX8")
    add_library(gzh_directx8 INTERFACE)
    target_include_directories(gzh_directx8 SYSTEM INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/compat/directx8"
        "${gzh_d3d8to9_SOURCE_DIR}/source"
    )

    foreach(_dx8_target IN ITEMS
        gzh_zh_gameengine_gameengine
        gzh_zh_gameenginedevice_gameenginedevice
        gzh_zh_libraries_source_wwvegas_ww3d2_ww3d2
        gzh_zh_libraries_source_wwvegas_wwmath_wwmath
        gzh_zh_rts
    )
        if(TARGET ${_dx8_target})
            target_link_libraries(${_dx8_target} PUBLIC gzh_directx8)
        endif()
    endforeach()

    # dx8wrapper dynamically loads D3D8.DLL. Deploy our x64 translation DLL
    # beside the executable so the normal Windows DLL search order finds it.
    if(TARGET gzh_zh_rts)
        add_dependencies(gzh_zh_rts d3d8to9)
        add_custom_command(TARGET gzh_zh_rts POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:d3d8to9>"
                "$<TARGET_FILE_DIR:gzh_zh_rts>/d3d8.dll"
            COMMENT "Deploying the x64 Direct3D 8 to 9 compatibility DLL"
            VERBATIM
        )
    endif()
endif()

# The original GameSpy SDK is a separate licensed dependency and is not
# redistributed with this repository. Do not silently substitute x86
# binaries or incomplete API stubs into an x64 build.
if(GZH_GAMESPY_SDK_ROOT)
    find_path(GZH_GAMESPY_INCLUDE_DIR
        NAMES GameSpy/Peer/Peer.h
        HINTS "${GZH_GAMESPY_SDK_ROOT}" "${GZH_GAMESPY_SDK_ROOT}/include"
        NO_DEFAULT_PATH
    )
    if(NOT GZH_GAMESPY_INCLUDE_DIR)
        message(FATAL_ERROR
            "GZH_GAMESPY_SDK_ROOT does not contain GameSpy/Peer/Peer.h. "
            "Point it at the include root of an authorized x64 Generals GameSpy SDK."
        )
    endif()

    foreach(_required_gamespy_header IN ITEMS
        GameSpy/GP/GP.h
        GameSpy/ghttp/ghttp.h
        GameSpy/gstats/gpersist.h
    )
        if(NOT EXISTS "${GZH_GAMESPY_INCLUDE_DIR}/${_required_gamespy_header}")
            message(FATAL_ERROR
                "The configured GameSpy SDK is incomplete: missing "
                "${GZH_GAMESPY_INCLUDE_DIR}/${_required_gamespy_header}"
            )
        endif()
    endforeach()

    set(_gamespy_library_dirs
        "${GZH_GAMESPY_SDK_ROOT}/lib/x64"
        "${GZH_GAMESPY_SDK_ROOT}/Lib/x64"
        "${GZH_GAMESPY_SDK_ROOT}/lib"
        "${GZH_GAMESPY_SDK_ROOT}/Lib"
        "${GZH_GAMESPY_SDK_ROOT}/lib/x64/Debug"
        "${GZH_GAMESPY_SDK_ROOT}/lib/x64/Release"
        "${GZH_GAMESPY_SDK_ROOT}/Lib/x64/Debug"
        "${GZH_GAMESPY_SDK_ROOT}/Lib/x64/Release"
    )
    foreach(_gamespy_target IN ITEMS
        gzh_zh_gameengine_gameengine
        gzh_zh_rts
    )
        if(TARGET ${_gamespy_target})
            target_include_directories(${_gamespy_target} PUBLIC "${GZH_GAMESPY_INCLUDE_DIR}")
            target_link_directories(${_gamespy_target} PRIVATE ${_gamespy_library_dirs})
        endif()
    endforeach()
else()
    message(WARNING
        "The original GameSpy SDK is not bundled. Set GZH_GAMESPY_SDK_ROOT to an authorized "
        "x64 SDK to build the legacy online-service code and link the GameEngine/RTS targets."
    )
endif()


# The old .dsp projects ran MIDL as a custom build step. CMake's generated
# static-library targets need that step recreated explicitly so the game
# headers and IID implementation are available to MSVC builds.
function(gzh_add_browser_dispatch_midl prefix code_root)
    set(_target "gzh_${prefix}_libraries_source_eabrowserdispatch_eabrowserdispatch")
    if(NOT TARGET ${_target})
        return()
    endif()

    find_program(GZH_MIDL_EXECUTABLE NAMES midl.exe midl)
    if(NOT GZH_MIDL_EXECUTABLE)
        message(FATAL_ERROR "MIDL was not found. Install the Windows SDK MIDL tools to build EABrowserDispatch.")
    endif()

    set(_idl "${CMAKE_SOURCE_DIR}/${code_root}/Code/Libraries/Source/EABrowserDispatch/BrowserDispatch.idl")
    set(_generated_root "${CMAKE_BINARY_DIR}/generated/${prefix}")
    set(_output_dir "${_generated_root}/EABrowserDispatch")
    set(_header "${_output_dir}/BrowserDispatch.h")
    set(_iid_source "${_output_dir}/BrowserDispatch_i.c")
    set(_type_library "${_output_dir}/BrowserDispatch.tlb")

    if(NOT EXISTS "${_idl}")
        message(FATAL_ERROR "Required browser-dispatch IDL source is missing: ${_idl}")
    endif()

    set_source_files_properties("${_idl}" PROPERTIES HEADER_FILE_ONLY TRUE)
    add_custom_command(
        OUTPUT "${_header}" "${_iid_source}" "${_type_library}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${_output_dir}"
        COMMAND "${GZH_MIDL_EXECUTABLE}"
            /nologo
            /out "${_output_dir}"
            /tlb "BrowserDispatch.tlb"
            /h "BrowserDispatch.h"
            /iid "BrowserDispatch_i.c"
            /mktyplib203
            /env x64
            "${_idl}"
        DEPENDS "${_idl}"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/${code_root}/Code/Libraries/Source/EABrowserDispatch"
        COMMENT "Generating EABrowserDispatch COM declarations with MIDL"
        VERBATIM
    )

    # The legacy IDL-only project is represented as an INTERFACE target.
    # Compile the generated IID implementation once in a concrete static
    # library, then propagate its include path and link dependency.
    set(_implementation_target "${_target}_generated")
    set(_midl_target "${_target}_midl")
    add_custom_target(${_midl_target}
        DEPENDS "${_header}" "${_iid_source}" "${_type_library}"
    )
    add_library(${_implementation_target} STATIC "${_iid_source}")
    add_dependencies(${_implementation_target} ${_midl_target})
    target_include_directories(${_implementation_target} PUBLIC "${_generated_root}")
    target_link_libraries(${_target} INTERFACE ${_implementation_target})
    add_dependencies(${_target} ${_midl_target})
    target_include_directories(${_target} INTERFACE "${_generated_root}")

    # Interface metadata targets do not force generated headers to exist before
    # consumers start compiling. Add the MIDL dependency directly to every
    # engine target that can include BrowserDispatch.h.
    foreach(_consumer IN ITEMS
        "gzh_${prefix}_gameengine_gameengine"
        "gzh_${prefix}_gameenginedevice_gameenginedevice"
    )
        if(TARGET ${_consumer})
            add_dependencies(${_consumer} ${_midl_target})
            target_include_directories(${_consumer} PRIVATE "${_generated_root}")
        endif()
    endforeach()
endfunction()

if(MSVC)
    if(GZH_BUILD_ZERO_HOUR)
        gzh_add_browser_dispatch_midl(zh GeneralsMD)
    endif()
endif()

# The x64 renderer hosts the embedded game browser with WebView2 instead
# of loading the legacy x86 BrowserEngine COM server.
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    find_package(unofficial-webview2 CONFIG REQUIRED)
    foreach(_browser_target IN ITEMS
        gzh_zh_libraries_source_wwvegas_ww3d2_ww3d2
    )
        if(TARGET ${_browser_target})
            target_compile_definitions(${_browser_target} PRIVATE GZH_USE_WEBVIEW2=1)
            target_link_libraries(${_browser_target} PUBLIC
                unofficial::webview2::webview2
                ole32
                user32
                shlwapi
                version
            )
        endif()
    endforeach()
endif()

# Ensure the selected WebView2 SDK and static loader are independently
# compile/link tested without requiring a browser runtime on the CI runner.
add_executable(gzh_webview2_x64_sdk_probe EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/tests/webview2/sdk_probe.cpp"
)
target_link_libraries(gzh_webview2_x64_sdk_probe PRIVATE
    unofficial::webview2::webview2
    ole32
    user32
    shlwapi
    version
)
set_target_properties(gzh_webview2_x64_sdk_probe PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON
)

# Modern media dependencies are kept behind one interface target. The game-facing
# audio/video interfaces remain unchanged while their implementation is migrated.
find_package(FFMPEG REQUIRED)
find_path(GZH_MINIAUDIO_INCLUDE_DIR NAMES miniaudio.h REQUIRED)

add_library(gzh_modern_media INTERFACE)
target_include_directories(gzh_modern_media SYSTEM INTERFACE
    ${FFMPEG_INCLUDE_DIRS}
    "${GZH_MINIAUDIO_INCLUDE_DIR}"
)
target_link_directories(gzh_modern_media INTERFACE ${FFMPEG_LIBRARY_DIRS})
target_link_libraries(gzh_modern_media INTERFACE ${FFMPEG_LIBRARIES})
if(WIN32)
    # miniaudio's WASAPI backend uses Windows multimedia/COM runtime APIs.
    target_link_libraries(gzh_modern_media INTERFACE ole32 winmm avrt uuid)
endif()

foreach(_media_target IN ITEMS
    gzh_zh_gameenginedevice_gameenginedevice
)
    if(TARGET ${_media_target})
        target_link_libraries(${_media_target} PUBLIC gzh_modern_media)
    endif()
endforeach()

# Compile the replacement backend into the Zero Hour device library.
if(TARGET gzh_zh_gameenginedevice_gameenginedevice)
    target_sources(gzh_zh_gameenginedevice_gameenginedevice PRIVATE
        "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Source/ModernMedia/ModernAudioCompat.cpp"
        "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Source/ModernMedia/ModernVideoDecoder.cpp"
    )
endif()


# Compile the replacement translation units independently of the legacy
# renderer/network SDKs. This catches regressions in the Miles/Bink adapters
# and FFmpeg/miniaudio backends even when the full legacy game graph cannot
# build on a runner without the old DirectX 8 and GameSpy SDKs.
function(gzh_add_modern_media_migration_check prefix code_root)
    set(_code "${CMAKE_SOURCE_DIR}/${code_root}/Code")
    add_library(gzh_${prefix}_modern_media_migration_check OBJECT
        "${_code}/GameEngineDevice/Source/ModernMedia/ModernAudioCompat.cpp"
        "${_code}/GameEngineDevice/Source/ModernMedia/ModernVideoDecoder.cpp"
        "${_code}/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManager.cpp"
        "${_code}/GameEngineDevice/Source/VideoDevice/Bink/BinkVideoPlayer.cpp"
    )
    target_include_directories(gzh_${prefix}_modern_media_migration_check PRIVATE
        "${_code}/GameEngine/Include"
        "${_code}/GameEngineDevice/Include"
        "${_code}/Libraries/Include"
        "${_code}/Libraries/Include/Granny"
        "${_code}/Libraries/Include/MSS"
        "${_code}/Libraries/Source/Benchmark"
        "${_code}/Libraries/Source/WWVegas"
        "${_code}/Libraries/Source/WWVegas/WW3D2"
        "${_code}/Libraries/Source/WWVegas/WWAudio"
        "${_code}/Libraries/Source/WWVegas/WWDebug"
        "${_code}/Libraries/Source/WWVegas/WWLib"
        "${_code}/Libraries/Source/WWVegas/WWMath"
        "${_code}/Libraries/Source/WWVegas/WWSaveLoad"
        "${_code}/Main"
    )
    target_link_libraries(gzh_${prefix}_modern_media_migration_check PRIVATE
        gzh_modern_media
    )
    target_compile_definitions(gzh_${prefix}_modern_media_migration_check PRIVATE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        _MBCS
        _LIB
        _WINDOWS
    )
    set_target_properties(gzh_${prefix}_modern_media_migration_check PROPERTIES
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS ON
    )
endfunction()

if(GZH_BUILD_ZERO_HOUR)
    gzh_add_modern_media_migration_check(zh GeneralsMD)
endif()

add_executable(gzh_modern_media_codec_probe
    tests/modern_media/codec_probe.cpp
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Source/ModernMedia/ModernAudioCompat.cpp"
)
target_include_directories(gzh_modern_media_codec_probe PRIVATE
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngine/Include"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/GameEngineDevice/Include"
    "${CMAKE_SOURCE_DIR}/GeneralsMD/Code/Libraries/Include"
)
target_link_libraries(gzh_modern_media_codec_probe PRIVATE gzh_modern_media)

gzh_finalize_legacy_targets()

if(GZH_BUILD_ZERO_HOUR)
    message(STATUS "Zero Hour target: gzh_zh_rts")
endif()

get_property(_gzh_targets GLOBAL PROPERTY GZH_ALL_LEGACY_TARGETS)
list(LENGTH _gzh_targets _gzh_target_count)
message(STATUS "Loaded ${_gzh_target_count} native CMake targets from the legacy project inventory.")
message(STATUS "Optional tools in default build: ${GZH_BUILD_TOOLS}")
message(STATUS "External legacy libraries preserved: ${GZH_LINK_EXTERNAL_LIBRARIES}")
