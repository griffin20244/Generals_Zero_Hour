include_guard(GLOBAL)

include(CMakeParseArguments)

# Project definitions in cmake/generated are generated from the checked-in
# Visual Studio 6 project files once. Normal CMake configuration never parses
# .dsp or .dsw files.
function(gzh_add_legacy_project)
    cmake_parse_arguments(PARSE_ARGV 0 ARG
        "PRIMARY;TOOL;GUI"
        "TARGET;PREFIX;ORIGINAL_NAME;KIND;PCH_HEADER;MFC_FLAG"
        "SOURCE_FILES;HEADER_FILES;INCLUDE_DIRS"
    )

    foreach(_required TARGET PREFIX ORIGINAL_NAME KIND)
        if(NOT ARG_${_required})
            message(FATAL_ERROR "gzh_add_legacy_project: missing ${_required}")
        endif()
    endforeach()

    set(_has_compile_source FALSE)
    foreach(_source IN LISTS ARG_SOURCE_FILES)
        get_filename_component(_source_extension "${_source}" EXT)
        string(TOLOWER "${_source_extension}" _source_extension)
        if(_source_extension MATCHES "^\\.(c|cc|cpp|cxx|m|mm)$")
            set(_has_compile_source TRUE)
            break()
        endif()
    endforeach()

    set(_exclude TRUE)
    if(ARG_PRIMARY OR (ARG_TOOL AND GZH_BUILD_TOOLS))
        set(_exclude FALSE)
    endif()

    if(ARG_KIND STREQUAL "STATIC")
        if(_has_compile_source)
            add_library(${ARG_TARGET} STATIC EXCLUDE_FROM_ALL ${ARG_SOURCE_FILES})
        else()
            # Some legacy DSPs refer to vendor/source files that are not in
            # this fork. Keep an IDE-visible placeholder, but do not pretend
            # that it produces the missing .lib.
            add_library(${ARG_TARGET} INTERFACE)
            set_property(TARGET ${ARG_TARGET} PROPERTY GZH_NO_IMPLEMENTATION TRUE)
        endif()
    elseif(ARG_KIND STREQUAL "SHARED")
        if(NOT _has_compile_source)
            message(WARNING "[${ARG_TARGET}] DLL has no tracked C/C++ implementation; target omitted")
            return()
        endif()
        if(_exclude)
            add_library(${ARG_TARGET} SHARED EXCLUDE_FROM_ALL ${ARG_SOURCE_FILES})
        else()
            add_library(${ARG_TARGET} SHARED ${ARG_SOURCE_FILES})
        endif()
    elseif(ARG_KIND STREQUAL "EXECUTABLE" OR ARG_KIND STREQUAL "CONSOLE")
        if(NOT _has_compile_source)
            message(WARNING "[${ARG_TARGET}] executable has no tracked C/C++ implementation; target omitted")
            return()
        endif()
        if(ARG_GUI)
            if(_exclude)
                add_executable(${ARG_TARGET} WIN32 EXCLUDE_FROM_ALL ${ARG_SOURCE_FILES})
            else()
                add_executable(${ARG_TARGET} WIN32 ${ARG_SOURCE_FILES})
            endif()
        else()
            if(_exclude)
                add_executable(${ARG_TARGET} EXCLUDE_FROM_ALL ${ARG_SOURCE_FILES})
            else()
                add_executable(${ARG_TARGET} ${ARG_SOURCE_FILES})
            endif()
        endif()
    else()
        message(FATAL_ERROR "[${ARG_TARGET}] unsupported legacy project kind: ${ARG_KIND}")
    endif()

    get_target_property(_type ${ARG_TARGET} TYPE)
    if(_type STREQUAL "INTERFACE_LIBRARY")
        set(_scope INTERFACE)
    elseif(_type STREQUAL "STATIC_LIBRARY" OR _type STREQUAL "SHARED_LIBRARY")
        set(_scope PUBLIC)
    else()
        set(_scope PRIVATE)
    endif()

    if(ARG_HEADER_FILES)
        if(_type STREQUAL "INTERFACE_LIBRARY")
            target_sources(${ARG_TARGET} INTERFACE ${ARG_HEADER_FILES})
        else()
            set_source_files_properties(${ARG_HEADER_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)
            target_sources(${ARG_TARGET} PRIVATE ${ARG_HEADER_FILES})
        endif()
    endif()

    if(ARG_INCLUDE_DIRS)
        target_include_directories(${ARG_TARGET} ${_scope} ${ARG_INCLUDE_DIRS})
    endif()

    if(NOT _type STREQUAL "INTERFACE_LIBRARY")
        set_target_properties(${ARG_TARGET} PROPERTIES
            C_STANDARD 99
            C_STANDARD_REQUIRED ON
            CXX_STANDARD 14
            CXX_STANDARD_REQUIRED ON
            CXX_EXTENSIONS ON
            OUTPUT_NAME "${ARG_ORIGINAL_NAME}"
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${ARG_PREFIX}/${ARG_TARGET}"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/${ARG_PREFIX}/${ARG_TARGET}"
            ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib/${ARG_PREFIX}/${ARG_TARGET}"
            FOLDER "${ARG_PREFIX}/${ARG_ORIGINAL_NAME}"
        )
        if(MSVC)
            # Transitional compatibility for VC6-era for-loop scoping.
            # Remove after legacy loops have been rewritten with standard scope.
            target_compile_options(${ARG_TARGET} PRIVATE /Zc:forScope-)
            target_compile_definitions(${ARG_TARGET} PRIVATE
                _SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS)
        endif()
        if(ARG_PCH_HEADER AND GZH_ENABLE_LEGACY_PCH)
            # Legacy project files store PCH names relative to the project,
            # while CMake resolves target_precompile_headers relative to the
            # build directory. Resolve the real header through the project's
            # include directories first, then its source directories.
            set(_gzh_pch_path "")
            if(IS_ABSOLUTE "${ARG_PCH_HEADER}" AND EXISTS "${ARG_PCH_HEADER}")
                set(_gzh_pch_path "${ARG_PCH_HEADER}")
            else()
                foreach(_include_dir IN LISTS ARG_INCLUDE_DIRS)
                    if(EXISTS "${_include_dir}/${ARG_PCH_HEADER}")
                        set(_gzh_pch_path "${_include_dir}/${ARG_PCH_HEADER}")
                        break()
                    endif()
                endforeach()

                if(NOT _gzh_pch_path)
                    foreach(_source_file IN LISTS ARG_SOURCE_FILES)
                        get_filename_component(_source_dir "${_source_file}" DIRECTORY)
                        if(EXISTS "${_source_dir}/${ARG_PCH_HEADER}")
                            set(_gzh_pch_path "${_source_dir}/${ARG_PCH_HEADER}")
                            break()
                        endif()
                    endforeach()
                endif()
            endif()

            if(_gzh_pch_path)
                target_precompile_headers(${ARG_TARGET} PRIVATE "${_gzh_pch_path}")
            else()
                message(WARNING
                    "[${ARG_TARGET}] PCH header '${ARG_PCH_HEADER}' was not found "
                    "in project include/source directories; precompiled header disabled.")
            endif()
        endif()
        if(ARG_MFC_FLAG)
            set_property(TARGET ${ARG_TARGET} PROPERTY MFC_FLAG "${ARG_MFC_FLAG}")
        endif()
    endif()

    set_property(TARGET ${ARG_TARGET} PROPERTY GZH_ORIGINAL_NAME "${ARG_ORIGINAL_NAME}")
    set_property(TARGET ${ARG_TARGET} PROPERTY GZH_PREFIX "${ARG_PREFIX}")
    set_property(TARGET ${ARG_TARGET} PROPERTY GZH_LEGACY_CONFIGS "")
    get_property(_all GLOBAL PROPERTY GZH_ALL_LEGACY_TARGETS)
    list(APPEND _all ${ARG_TARGET})
    set_property(GLOBAL PROPERTY GZH_ALL_LEGACY_TARGETS "${_all}")

    # Register only projects with tracked implementation files. Empty
    # placeholders must not mask external vendor libraries with the same name.
    if(_has_compile_source)
        string(MAKE_C_IDENTIFIER "${ARG_ORIGINAL_NAME}" _map_key)
        string(TOLOWER "${_map_key}" _map_key)
        get_property(_existing GLOBAL PROPERTY "GZH_DSP_MAP_${ARG_PREFIX}_${_map_key}")
        if(NOT _existing)
            set_property(GLOBAL PROPERTY "GZH_DSP_MAP_${ARG_PREFIX}_${_map_key}" "${ARG_TARGET}")
        else()
            set_property(GLOBAL PROPERTY "GZH_DSP_MAP_${ARG_PREFIX}_${_map_key}" "AMBIGUOUS")
        endif()
        set_property(GLOBAL APPEND PROPERTY "GZH_PROJECTS_${ARG_PREFIX}" "${ARG_TARGET}")
    endif()
endfunction()

function(gzh_apply_legacy_config)
    cmake_parse_arguments(PARSE_ARGV 0 ARG
        ""
        "TARGET;CONFIG;RUNTIME"
        "DEFINITIONS;OPTIONS;LINKS;LINK_DIRS;LINK_OPTIONS"
    )
    if(NOT TARGET "${ARG_TARGET}")
        message(FATAL_ERROR "gzh_apply_legacy_config: unknown target ${ARG_TARGET}")
    endif()
    if(NOT ARG_CONFIG)
        message(FATAL_ERROR "gzh_apply_legacy_config: CONFIG is required")
    endif()

    get_target_property(_type ${ARG_TARGET} TYPE)
    if(_type STREQUAL "INTERFACE_LIBRARY")
        set(_scope INTERFACE)
    else()
        set(_scope PRIVATE)
    endif()

    foreach(_definition IN LISTS ARG_DEFINITIONS)
        target_compile_definitions(${ARG_TARGET} ${_scope}
            "$<$<CONFIG:${ARG_CONFIG}>:${_definition}>")
    endforeach()
    foreach(_option IN LISTS ARG_OPTIONS)
        if(MSVC)
            # Original Visual Studio projects enable /WX broadly. The 2003-era
            # code produces modern MSVC diagnostics that are not build blockers
            # during the initial port, so make warning-as-error opt-in.
            # Do not combine old optimized Debug flags with /RTC1.
            if(ARG_CONFIG STREQUAL "Debug" AND _option MATCHES "^/O")
                continue()
            endif()
            if(_option STREQUAL "/WX" AND NOT GZH_WARNINGS_AS_ERRORS)
                continue()
            endif()
            target_compile_options(${ARG_TARGET} ${_scope}
                "$<$<CONFIG:${ARG_CONFIG}>:${_option}>")
        endif()
    endforeach()
    foreach(_directory IN LISTS ARG_LINK_DIRS)
        target_link_directories(${ARG_TARGET} ${_scope}
            "$<$<CONFIG:${ARG_CONFIG}>:${_directory}>")
    endforeach()
    foreach(_option IN LISTS ARG_LINK_OPTIONS)
        if(MSVC)
            target_link_options(${ARG_TARGET} ${_scope}
                "$<$<CONFIG:${ARG_CONFIG}>:${_option}>")
        endif()
    endforeach()

    set_property(TARGET ${ARG_TARGET} APPEND PROPERTY GZH_LEGACY_CONFIGS "${ARG_CONFIG}")
    if(ARG_LINKS)
        set_property(TARGET ${ARG_TARGET} PROPERTY "GZH_LINKS_${ARG_CONFIG}" "${ARG_LINKS}")
    endif()
    if(ARG_RUNTIME)
        set_property(TARGET ${ARG_TARGET} PROPERTY "GZH_RUNTIME_${ARG_CONFIG}" "${ARG_RUNTIME}")
    endif()
endfunction()

function(gzh_resolve_legacy_dependencies prefix)
    get_property(_projects GLOBAL PROPERTY "GZH_PROJECTS_${prefix}")
    set(_suffixes debugw3d max4hybrid max4release profilee debuge internal profile debug hybrid german french spanish english d)

    foreach(_target IN LISTS _projects)
        get_target_property(_configs ${_target} GZH_LEGACY_CONFIGS)
        list(REMOVE_DUPLICATES _configs)
        get_target_property(_type ${_target} TYPE)
        if(_type STREQUAL "INTERFACE_LIBRARY")
            set(_scope INTERFACE)
        else()
            set(_scope PRIVATE)
        endif()

        foreach(_config IN LISTS _configs)
            get_target_property(_libraries ${_target} "GZH_LINKS_${_config}")
            if(_libraries AND NOT _libraries MATCHES "NOTFOUND")
                foreach(_library IN LISTS _libraries)
                get_filename_component(_library_name "${_library}" NAME)
                string(REGEX REPLACE "\\.lib$" "" _stem "${_library_name}")
                string(TOLOWER "${_stem}" _candidate)

                foreach(_suffix IN LISTS _suffixes)
                    string(LENGTH "${_candidate}" _candidate_len)
                    string(LENGTH "${_suffix}" _suffix_len)
                    if(_candidate_len GREATER _suffix_len)
                        math(EXPR _tail_pos "${_candidate_len} - ${_suffix_len}")
                        string(SUBSTRING "${_candidate}" ${_tail_pos} ${_suffix_len} _tail)
                        if(_tail STREQUAL _suffix)
                            string(SUBSTRING "${_candidate}" 0 ${_tail_pos} _candidate)
                            break()
                        endif()
                    endif()
                endforeach()

                string(MAKE_C_IDENTIFIER "${_candidate}" _lookup_key)
                string(TOLOWER "${_lookup_key}" _lookup_key)
                get_property(_dependency GLOBAL PROPERTY "GZH_DSP_MAP_${prefix}_${_lookup_key}")

                # The original DSP files named several separate GameSpy
                # import libraries (HTTP, Peer, GP, Stats, Presence, Patching).
                # The pinned SDK builds these modules behind one CMake target.
                if(_candidate MATCHES "^gamespy")
                    if(NOT TARGET gamespy::gamespy)
                        message(FATAL_ERROR "A legacy target requires GameSpy, but gamespy::gamespy is unavailable.")
                    endif()
                    target_link_libraries(${_target} ${_scope}
                        "$<$<CONFIG:${_config}>:gamespy::gamespy>")
                elseif(_dependency AND NOT _dependency STREQUAL "AMBIGUOUS" AND NOT _dependency STREQUAL _target)
                    target_link_libraries(${_target} ${_scope}
                        "$<$<CONFIG:${_config}>:${_dependency}>")
                elseif(GZH_LINK_EXTERNAL_LIBRARIES)
                    target_link_libraries(${_target} ${_scope}
                        "$<$<CONFIG:${_config}>:${_library}>")
                endif()
                endforeach()
            endif()
        endforeach()
    endforeach()
endfunction()

function(gzh_finalize_legacy_targets)
    get_property(_targets GLOBAL PROPERTY GZH_ALL_LEGACY_TARGETS)
    foreach(_target IN LISTS _targets)
        get_target_property(_type ${_target} TYPE)
        if(NOT MSVC OR _type STREQUAL "INTERFACE_LIBRARY")
            continue()
        endif()

        get_target_property(_configs ${_target} GZH_LEGACY_CONFIGS)
        list(REMOVE_DUPLICATES _configs)
        set(_runtime_expression "")
        foreach(_config IN LISTS _configs)
            get_target_property(_runtime ${_target} "GZH_RUNTIME_${_config}")
            string(TOUPPER "${_runtime}" _runtime)
            string(REPLACE "/" "" _runtime "${_runtime}")
            if(_runtime STREQUAL "MT")
                set(_crt "MultiThreaded")
            elseif(_runtime STREQUAL "MTD")
                set(_crt "MultiThreadedDebug")
            elseif(_runtime STREQUAL "MD")
                set(_crt "MultiThreadedDLL")
            elseif(_runtime STREQUAL "MDD")
                set(_crt "MultiThreadedDebugDLL")
            elseif(_config MATCHES "^Debug")
                set(_crt "MultiThreadedDebugDLL")
            else()
                set(_crt "MultiThreadedDLL")
            endif()
            string(APPEND _runtime_expression "$<$<CONFIG:${_config}>:${_crt}>")
        endforeach()
        if(_runtime_expression)
            set_property(TARGET ${_target} PROPERTY MSVC_RUNTIME_LIBRARY "${_runtime_expression}")
        endif()
    endforeach()
endfunction()
