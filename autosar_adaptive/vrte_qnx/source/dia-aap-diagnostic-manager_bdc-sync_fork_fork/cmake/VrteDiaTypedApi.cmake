# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#[[.rst:
VrteDiaTypedApi
-----------------------------

Generates code for typed interfaces and defines a target including all dependencies.

Result variables
^^^^^^^^^^^^^^^^

This module will set the following variables in your project:

``VrteDiaTypedApi_FOUND``
    If false, do not try to use VrteDiaTypedApi.

#]]

cmake_minimum_required(VERSION 3.13)

# Use find_module_dependency(VrteFsProcessorCli) from vrteb
find_package(VrteFsProcessorCli)

if(VrteFsProcessorCli_FOUND)
    message(STATUS "VRTE_FS_PROCESSOR_CLI_EXECUTABLE=${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}")
endif()

# Check if we have everything we need for VrteDiaTypedApi
if(VrteFsProcessorCli_FOUND AND DEFINED dia-diagnostic-manager_FTL_DIR)
    set(dia-diagnostic-manager_FTL_FILES
        "${dia-diagnostic-manager_FTL_DIR}/DataElementTypedInterface.cpp.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/DataElementTypedInterface.h.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/DataIdentifierTypedInterface.cpp.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/DataIdentifierTypedInterface.h.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/HelperMacros.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/RoutineTypedInterface.cpp.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/RoutineTypedInterface.h.ftl"
        "${dia-diagnostic-manager_FTL_DIR}/TypedInterfaceSerializerUtil.h.ftl"
    )
    set(VrteDiaTypedApi_FOUND TRUE)
else()
    if(NOT DEFINED dia-diagnostic-manager_FTL_DIR)
        message(WARNING "Variable dia-diagnostic-manager_FTL_DIR not set")
    endif()
    if(NOT VrteFsProcessorCli_FOUND)
        message(WARNING "VrteDiaTypedApi not usable because we did not find VrteFsProcessorCli")
    endif()
endif()


#[[.rst:
.. command::add_vrte_diagapi_library

    Adds a target for typed interfaces to your project. It will generate the
    code and define a target including necessary dependencies:

        add_vrte_diagapi_library(<target_name> [VERBOSE]
            TYPED_IFS <typed_interface_name>...
            ARXMLS <arxml_file>...
            [GEN_SRC <gen-src_dir>]
        )

    ``TYPED_IFS``
        A list of typed interfaces which should be added to the generated library.
        Format for a single typed interface name: <namespace>/<lowercase_typed_interface_name>
    ``ARXMLS``
        A list of arxml files which contain the typed interface descriptions
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``GEN_SRC``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to `CMAKE_CURRENT_BINARY_DIR`, if not
        specified.

    Example:

    .. code-block:: cmake

        add_vrte_diagapi_library(Routine_Typed_Interface_UT_lib VERBOSE
            TYPED_IFS "routine_typed_interface_ut/routine_typed_interface_ut"
            ARXMLS "${CMAKE_CURRENT_SOURCE_DIR}/arxml/Routine_Typed_Interface_UT.arxml"
            GEN_SRC "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src-gen/Routine_Typed_Interface_UT")
#]]
function(add_vrte_diagapi_library target_name)
    # Process arguments
    set(usage [[
Usage:
    add_vrte_diagapi_library(<target_name> [VERBOSE]
        TYPED_IFS <typed_interface_name>...
        ARXMLS <arxml_file>...
        [GEN_SRC <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_SRC)
    set(multiValueArgs TYPED_IFS ARXMLS)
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
        set(ARGS_GEN_SRC "${CMAKE_CURRENT_BINARY_DIR}")
    endif()
    get_filename_component(ARGS_GEN_SRC "${ARGS_GEN_SRC}"
        ABSOLUTE BASE_DIR "${CMAKE_CURRENT_BINARY_DIR}"
    )

    if(ARGS_VERBOSE)
        message(STATUS "Generating typed interface library ...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Directory for generated code: ${ARGS_GEN_SRC}")
        message(STATUS "Typed interfaces: ${ARGS_TYPED_IFS}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_TYPED_IFS)
        message(FATAL_ERROR "Missing mandatory parameter TYPED_IFS\n${usage}")
    elseif(NOT ARGS_ARXMLS)
        message(FATAL_ERROR "Missing mandatory parameter ARXMLS\n${usage}")
    endif()

    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    # Build up lists of generated files
    list(TRANSFORM ARGS_TYPED_IFS
        PREPEND "${ARGS_GEN_SRC}/"
        OUTPUT_VARIABLE typed_ifs_paths
    )
    list(TRANSFORM typed_ifs_paths
        APPEND ".cpp"
        OUTPUT_VARIABLE typed_ifs_cpps
    )
    list(TRANSFORM typed_ifs_paths
        APPEND ".h"
        OUTPUT_VARIABLE typed_ifs_hs
    )

    set(output_files ${typed_ifs_cpps} ${typed_ifs_hs} "${ARGS_GEN_SRC}/ara/diag/internal/typed_interface/typed_interface_serializer_util.h")
    if(ARGS_VERBOSE)
        message(STATUS "Typed interfaces output files:")
        foreach(output_file IN LISTS output_files)
            message(STATUS "   ${output_file}")
        endforeach()
    endif()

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
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}" ${arxml_inputs}
                diagen -ftl "${dia-diagnostic-manager_FTL_DIR}" -o "${ARGS_GEN_SRC}"
        ${touch_output_files}
        DEPENDS ${ARGS_ARXMLS} ${dia-diagnostic-manager_FTL_FILES} "${VRTE_FS_PROCESSOR_CLI_EXECUTABLE}"
        COMMENT "Generating typed interface lib ${target_name} from ${ARGS_ARXMLS}"
    )

    add_library("${target_name}" OBJECT EXCLUDE_FROM_ALL ${typed_ifs_cpps})
    target_include_directories("${target_name}"
        PUBLIC
            "$<BUILD_INTERFACE:${ARGS_GEN_SRC}>"
    )

    target_link_libraries("${target_name}"
        PUBLIC
            dia-diagnostic-manager::rb-diag
    )

    if (BUILD_COVERAGE STREQUAL "ctc")
        coverage_instrument_targets (
            TARGETS ${target_name}
        )
    endif ()

endfunction(add_vrte_diagapi_library)
