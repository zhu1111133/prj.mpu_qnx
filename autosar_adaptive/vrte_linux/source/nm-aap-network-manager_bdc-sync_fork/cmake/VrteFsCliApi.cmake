#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# This file contains helper functions for integratin the VRTE FS CLI into cmake

# Use find_module_dependency(VrteFsProcessorCli) from vrteb
find_package(VrteFsProcessorCli REQUIRED)

#[[.rst:
.. command::add_vrte_flatcfg_config

    Adds a custom target for an flatcfg configuration. It will generate the
    flatcfg files and define a target including necessary dependencies::

        add_vrte_flatcfg_config(<target_name> [VERBOSE]
            ARXMLS <arxml_file>...
            FC <function_cluster>
            [GEN_DIR <gen-src_dir>]
        )

    ``ARXMLS``
        A list of arxml files which contain the service interface descriptions
    ``FC``
        Function cluster for which to generate files
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``GEN_DIR``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to "src-gen" if not
        specified.

    Example:

    .. code-block:: cmake

        add_vrte_flatcfg_config(texttransfer_server_flatcfg
            ARXMLS
                "arxml/MyManifest.arxml"
            FC
                com
        )
        add_dependencies(texttransfer_server texttransfer_server_flatcfg)

#]]
function(add_vrte_flatcfg_config target_name)
    set(usage [[
Usage:
    add_vrte_flatcfg_config(<target_name> [VERBOSE]
        ARXMLS <arxml_file>...
        FC <function_cluster>
        [GEN_DIR <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_DIR FC)
    set(multiValueArgs ARXMLS)
    cmake_parse_arguments(PARSE_ARGV 1 ARGS
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )

    if(DEFINED ARGS_UNPARSED_ARGUMENTS)
        message(WARNING "Unrecognized arguments: ${ARGS_UNPARSED_ARGUMENTS}\n${usage}")
    endif()

    # Get absolute directory for generated source
    if(NOT DEFINED ARGS_GEN_DIR)
        set(ARGS_GEN_DIR "src-gen")
    endif()
    get_filename_component(ARGS_GEN_DIR "${ARGS_GEN_DIR}"
        ABSOLUTE BASE_DIR "${CMAKE_CURRENT_BINARY_DIR}"
    )

    if(ARGS_VERBOSE)
        message(STATUS "Adding ecucfg target...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Directory for generated files: ${ARGS_GEN_DIR}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_ARXMLS)
        message(FATAL_ERROR "Missing mandatory parameter ARXMLS\n${usage}")
    endif()

    if("${ARGS_FC}" STREQUAL "nm")
        set(SCHEMA_NAME rb_nm_flatcfg.fbs)
        set(JSON_NAME rb_nm__SWCL_flatcfg.json)
        set(BIN_NAME rb_nm__SWCL_1_flatcfg.bin)
        set(SC SWCL_1)
    elseif("${ARGS_FC}" STREQUAL "log")
        set(SCHEMA_NAME log_flatcfg.fbs)
        set(JSON_NAME swcl/log_generic_process__SWCL_flatcfg.json)
        set(BIN_NAME log_generic_process__SWCL_flatcfg.bin)
        set(SC SWCL)
    else()
        message(FATAL_ERROR "Function cluster not supported!\n${usage}")
    endif()

    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    # generate json and schema
    if("${ARGS_FC}" STREQUAL "nm")
        # For nm config
        if(ARGS_VERBOSE)
            message(STATUS "generate json and schema(nm) COMMAND=${VRTE_FS_PROCESSOR_CLI_EXE} ${arxml_inputs} flatbuffers --softwarecluster ${SC} -o ${ARGS_GEN_DIR} --dslfile ${NM_DSL_DIR}/NM.ecucfgdsl")
        endif()
        execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} ${arxml_inputs} flatbuffers --softwarecluster ${SC} -o ${ARGS_GEN_DIR} --dslfile ${NM_DSL_DIR}/NM.ecucfgdsl)
    else()
        # for logging
        if(ARGS_VERBOSE)
            message(STATUS "generate json and schema(log) COMMAND=${VRTE_FS_PROCESSOR_CLI_EXE} ${arxml_inputs} flatbuffers --softwarecluster ${SC} -o ${ARGS_GEN_DIR} --dslfolder ${LOG_CFG_ADAPTOR_DSL_DIR}")
        endif()
        execute_process (COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} ${arxml_inputs} flatbuffers --softwarecluster ${SC} -o ${ARGS_GEN_DIR} --dslfolder ${LOG_CFG_ADAPTOR_DSL_DIR})
    endif()

    # generate header and bin
    if(ARGS_VERBOSE)
        message(STATUS "generate header and bin COMMAND=${FLATBUFFERS_FLATC_EXECUTABLE} -o ${ARGS_GEN_DIR} -b -c ${ARGS_GEN_DIR}/${SCHEMA_NAME} ${ARGS_GEN_DIR}/${JSON_NAME}")
    endif()
    execute_process (COMMAND ${FLATBUFFERS_FLATC_EXECUTABLE} -o ${ARGS_GEN_DIR} -b -c --vrte-extension ${ARGS_GEN_DIR}/${SCHEMA_NAME} ${ARGS_GEN_DIR}/${JSON_NAME})

    add_custom_target("${target_name}" DEPENDS ${ARGS_GEN_DIR}/${BIN_NAME})

endfunction(add_vrte_flatcfg_config)
