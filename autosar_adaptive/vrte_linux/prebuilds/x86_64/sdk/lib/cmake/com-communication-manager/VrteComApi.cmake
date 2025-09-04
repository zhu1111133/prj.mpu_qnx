#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017-18 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#[[.rst:
VrteComApi
--------------

Provide the ara::com API and its dependencies and provide functions to
dynamically create targets for it.

Result variables
^^^^^^^^^^^^^^^^

This module will set the following variables in your project:

``VrteComApi_FOUND``
    If false, do not try to use VrteComApi.
``VrteComApi_VERSION``
    the version of the VRTE ara::com library found
#]]

cmake_minimum_required(VERSION 3.13)

# Use find_module_dependency(VrteFsProcessorCli) from vrteb
#find_package(VrteFsProcessorCli REQUIRED)


# Determine version
if(VrteFsProcessorCli_FOUND AND VrteComApi_FIND_VERSION)
    execute_process(COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" --versions
        RESULT_VARIABLE _vrte_fs_return
        OUTPUT_VARIABLE _vrte_fs_stdout
    )
    if(NOT _vrte_fs_return EQUAL 0)
        message(WARNING "Could not determine version of VrteComApi: ${_vrte_fs_return}")
    elseif(NOT _vrte_fs_stdout MATCHES "^(.*\n)*[\t ]*comapi[\t ]*:[\t ]*(([0-9]+\.)+[0-9]+)")
        message(WARNING "Could not parse version of VrteComApi.")
    else()
        set(VrteComApi_VERSION "${CMAKE_MATCH_2}")
    endif()
endif()


# Handle find_package() standard arguments
# include(FindPackageHandleStandardArgs)
# find_package_handle_standard_args(VrteComApi
#     REQUIRED_VARS
#         com-communication-manager_FOUND
#         VrteFsProcessorCli_FOUND
#         VRTE_FS_PROCESSOR_CLI_EXE
#     VERSION_VAR VrteComApi_VERSION
# )

#[[.rst:
.. command::add_vrte_comapi_library

    Adds a target for the comapi to your project. It will generate the
    code and define a target including necessary dependencies::

        add_vrte_comapi_library(<target_name> [VERBOSE]
            [SKELETONS <service_name>...]
            [PROXIES <service_name>...]
            ARXMLS <arxml_file>...
            [GEN_SRC <gen-src_dir>]
        )

    ``SKELETONS``
        A list of fully qualified service interfaces for which the skeletons
        should be added to the generated library.
    ``PROXIES``
        A list of fully qualified service interfaces for which the proxies
        should be added to the generated library.
    ``ARXMLS``
        A list of arxml files which contain the service interface descriptions
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``GEN_SRC``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to "src-gen" if not
        specified.
    ``LIB_TYPE``
        Type of the generated library (OBJECT|STATIC|SHARED).
        Defaults to "OBJECT" if not specified.

    Example:

    .. code-block:: cmake

        add_vrte_comapi_library(texttransfer_server_comapi
            SKELETONS
                "com/bosch/vss/demonstrator/texttransfer"
            ARXMLS
                "arxml/TextTransfer_ServiceManifest.arxml"
        )
        target_link_libraries(texttransfer_server
            texttransfer_server_comapi
        )

        add_vrte_comapi_library(texttransfer_client_comapi
            PROXIES
                "com/bosch/vss/demonstrator/texttransfer"
            ARXMLS
                "arxml/TextTransfer_ServiceManifest.arxml"
        )
        target_link_libraries(texttransfer_client
            texttransfer_client_comapi
        )
#]]
function(add_vrte_comapi_library target_name)
    # TODO: Missing features:
    #   - com_sipgw support
    #   - Platform_Types lookup

    # Process arguments
    set(usage [[
Usage:
    add_vrte_comapi_library(<target_name> [VERBOSE]
        [SKELETONS <service_name>...]
        [PROXIES <service_name>...]
        ARXMLS <arxml_file>...
        [GEN_SRC <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_SRC LIB_TYPE)
    set(multiValueArgs SKELETONS PROXIES ARXMLS)
    cmake_parse_arguments(PARSE_ARGV 1 ARGS
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )
    if(DEFINED ARGS_UNPARSED_ARGUMENTS)
        message(WARNING "Unrecognized arguments: ${ARGS_UNPARSED_ARGUMENTS}\n${usage}")
    endif()

    # Get absolute directory for generated source
    if(NOT DEFINED ARGS_GEN_SRC)
        set(ARGS_GEN_SRC "src-gen")
    endif()
    get_filename_component(ARGS_GEN_SRC "${ARGS_GEN_SRC}"
        ABSOLUTE BASE_DIR "${CMAKE_CURRENT_BINARY_DIR}"
    )

    if(NOT DEFINED ARGS_LIB_TYPE)
        set(ARGS_LIB_TYPE "OBJECT")
    endif()

    if(ARGS_VERBOSE)
        message(STATUS "Adding comapi library...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Library type: ${ARGS_LIB_TYPE}")
        message(STATUS "Directory for generated code: ${ARGS_GEN_SRC}")
        message(STATUS "Skeletons: ${ARGS_SKELETONS}")
        message(STATUS "Proxies: ${ARGS_PROXIES}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_SKELETONS AND NOT ARGS_PROXIES)
        message(FATAL_ERROR "At least one of the parameters SKELETONS or "
            "PROXIES must be specified.\n${usage}"
        )
    elseif(NOT ARGS_ARXMLS)
        message(FATAL_ERROR "Missing mandatory parameter ARXMLS\n${usage}")
    endif()

    # Convert proxies & skeletons from dot notation to slash notation
    list(TRANSFORM ARGS_SKELETONS
        REPLACE "\\." "/"
    )
    list(TRANSFORM ARGS_PROXIES
        REPLACE "\\." "/"
    )

    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    # Build up lists of generated files
    list(TRANSFORM ARGS_SKELETONS
        PREPEND "${ARGS_GEN_SRC}/"
        OUTPUT_VARIABLE skeleton_paths
    )
    list(TRANSFORM skeleton_paths
        APPEND "_skeleton.cpp"
        OUTPUT_VARIABLE skeleton_cpps
    )
    list(TRANSFORM skeleton_paths
        APPEND "_skeleton.h"
        OUTPUT_VARIABLE skeleton_hs
    )

    list(TRANSFORM ARGS_PROXIES
        PREPEND "${ARGS_GEN_SRC}/"
        OUTPUT_VARIABLE proxy_paths
    )
    list(TRANSFORM proxy_paths
        APPEND "_proxy.cpp"
        OUTPUT_VARIABLE proxy_cpps
    )
    list(TRANSFORM proxy_paths
        APPEND "_proxy.h"
        OUTPUT_VARIABLE proxy_hs
    )

    set(common_paths ${skeleton_paths})
    list(APPEND common_paths ${proxy_paths})
    list(REMOVE_DUPLICATES common_paths)
    list(TRANSFORM common_paths
        APPEND "_common.h"
        OUTPUT_VARIABLE common_hs
    )
    set(common_cpps)
    list(TRANSFORM common_paths
        APPEND "_factory.h"
        OUTPUT_VARIABLE factory_hs
    )
    list(TRANSFORM common_paths
        APPEND "_factory.cpp"
        OUTPUT_VARIABLE factory_cpps
    )
    list(TRANSFORM common_paths
        APPEND "_mapping.h"
        OUTPUT_VARIABLE mapping_hs
    )
    list(TRANSFORM common_paths
        APPEND "_serializer.h"
        OUTPUT_VARIABLE serializer_hs
    )
    list(APPEND common_hs ${factory_hs} ${mapping_hs} ${serializer_hs})
    list(APPEND common_cpps ${factory_cpps})

    if(ARGS_VERBOSE)
        message(STATUS "Skeleton cpps: ${skeleton_cpps}")
        message(STATUS "Skeleton headers: ${skeleton_hs}")
        message(STATUS "Proxy cpps: ${proxy_cpps}")
        message(STATUS "Proxy headers: ${proxy_hs}")
        message(STATUS "Common headers: ${common_hs}")
        message(STATUS "Common cpps: ${common_cpps}")
    endif()

    set(output_files ${skeleton_cpps} ${skeleton_hs} ${proxy_cpps} ${proxy_hs} ${common_cpps} ${common_hs})

    # Need to limit the touch_nocreate to a certain amount of files because
    # otherwise the command line becomes too long
    set(touch_output_files)
    list(LENGTH output_files output_files_length)
    foreach(index RANGE 0 ${output_files_length} 100)
        list(SUBLIST output_files ${index} 100 output_files_chunk)
        list(APPEND touch_output_files COMMAND "${CMAKE_COMMAND}" -E touch_nocreate ${output_files_chunk})
    endforeach()

    add_custom_command(VERBATIM
        OUTPUT ${output_files}
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs}
                comapi -o "${ARGS_GEN_SRC}" ${COM_FTL_ARG}
        ${touch_output_files}
        DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXE}" ${ARGS_ARXMLS} ${COM_FTL_FILES}
        COMMENT "Generating comapi ${target_name}"
    )

    add_library("${target_name}" ${ARGS_LIB_TYPE}
        EXCLUDE_FROM_ALL
        ${skeleton_cpps} ${proxy_cpps} ${common_cpps})
    
    target_include_directories("${target_name}"
        PUBLIC
            $<BUILD_INTERFACE:${ARGS_GEN_SRC}>
    )

    target_link_libraries("${target_name}"
        PUBLIC
            COM::com-communication-manager
    )
endfunction(add_vrte_comapi_library)
