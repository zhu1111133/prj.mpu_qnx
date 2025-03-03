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
# For EcuCfg & DSomeIp configuration files, it can create custom targets which can
# our cmake targets can then depend on for building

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

    if("${ARGS_FC}" STREQUAL "com")
        set(BIN_NAME com__SWCL_1_flatcfg.bin)
        set(DSL_CMD --dslfile ${COM_DSL_DIR}/COM.ecucfgdsl)
        set(SC SWCL_1)
    elseif("${ARGS_FC}" STREQUAL "log_swcl")
        set(BIN_NAME log_generic_process__SWCL_flatcfg.bin)
        set(DSL_CMD --dslfolder ${LOG_CFG_ADAPTOR_DSL_DIR})
        set(SC SWCL)
    else()
        message(FATAL_ERROR "Function cluster ˈ${ARGS_FC}' not supported!\n${usage}")
    endif()

    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    # generate header and bin
    add_custom_command(VERBATIM
        OUTPUT ${ARGS_GEN_DIR}/${BIN_NAME}
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs} flatc -bin -json -scopedEnums ${DSL_CMD} -o "${ARGS_GEN_DIR}"
        DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXE}"
        COMMENT "Generating flatcfg header, bin files & json files ${target_name} (fc ${ARGS_FC})"
    )

    add_custom_target("${target_name}" DEPENDS ${ARGS_GEN_DIR}/${BIN_NAME})

endfunction(add_vrte_flatcfg_config)

#[[.rst:
.. command::add_vrte_com_proc_flatcfg_config

    Adds a custom target for client flatcfg configuration. It will generate the
    flatcfg files and define a target including necessary dependencies::

        add_vrte_com_proc_flatcfg_config(<target_name> [VERBOSE]
            SWCL <swcl>
            ARXMLS <arxml_file>...
            PROCS  <procs>...
            [GEN_DIR <gen-src_dir>]
        )

    ``ARXMLS``
        A list of arxml files which contain the service interface descriptions
    ``SWCL``
        Software cluster
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``GEN_DIR``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to "src-gen" if not
        specified.
    ``PROCS``
        Process names defined in the arxml configuration

    Example:

    .. code-block:: cmake

        add_vrte_com_proc_flatcfg_config(texttransfer_server_client_flatcfg
            ARXMLS
                "arxml/MyManifest.arxml"
            SWCL
                SWCL_1
            PROCS
                app1
                app2
                app3
        )
        add_dependencies(texttransfer_server texttransfer_server_client_flatcfg)

#]]
function(add_vrte_com_proc_flatcfg_config target_name)
    set(usage [[
Usage:
    add_vrte_com_proc_flatcfg_config(<target_name> [VERBOSE]
        SWCL <swcl>
        ARXMLS <arxml_file>...
        PROCS  <procs>...
        [GEN_DIR <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_DIR SWCL)
    set(multiValueArgs ARXMLS PROCS)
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
        message(STATUS "Adding client flatc target...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Directory for generated files: ${ARGS_GEN_DIR}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
        message(STATUS "Procs files: ${ARGS_PROCS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_ARXMLS)
        message(FATAL_ERROR "Missing mandatory parameter ARXMLS\n${usage}")
    endif()
    if(NOT ARGS_PROCS)
        message(FATAL_ERROR "Missing mandatory parameter PROCS\n${usage}")
    endif()
    if(NOT ARGS_SWCL)
        message(FATAL_ERROR "Missing mandatory parameter SWCL\n${usage}")
    endif()


    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    unset(bin_files)
    foreach(proc IN LISTS ARGS_PROCS)
        list(APPEND bin_files "${ARGS_GEN_DIR}/${proc}/comclient_${proc}__${ARGS_SWCL}_flatcfg.bin")
    endforeach()

    string(TOLOWER ${ARGS_SWCL} lower_swcl)
    
    add_custom_command(VERBATIM
        OUTPUT ${bin_files}
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs} flatc -bin -json -scopedEnums --dslfile ${COM_CLIENT_DSL_DIR}/COMCLIENT.ecucfgdsl -o ${ARGS_GEN_DIR}
        COMMAND bash -c "proc_list=$(echo '${ARGS_PROCS}' | sed 's/;/ /g') ;  for proc in $proc_list ; do mkdir -p ${ARGS_GEN_DIR}/$proc ; mv ${ARGS_GEN_DIR}/${lower_swcl}/comclient_\"$proc\"__${ARGS_SWCL}_flatcfg.bin ${ARGS_GEN_DIR}/$proc ; mv ${ARGS_GEN_DIR}/${lower_swcl}/comclient_\"$proc\"__${ARGS_SWCL}_flatcfg.json ${ARGS_GEN_DIR}/$proc ; done ; rm -rf ${ARGS_GEN_DIR}/${lower_swcl}"
        DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXE}" ${COM_CLIENT_DSL_DIR}/COMCLIENT.ecucfgdsl
        COMMENT "Generating client flatcfg header, bin files & json files ${target_name}"
    )

    add_custom_target("${target_name}" DEPENDS ${bin_files})

endfunction(add_vrte_flatcfg_config)

#[[.rst:
.. command::add_vrte_dsomeip_config

    Adds a custom target for a dsomeip configuration. It will generate the
    dsomeip files and define a target for them::

        add_vrte_dsomeip_config(<target_name> [VERBOSE]
            ARXMLS <arxml_file>...
            [OUTPUT_FILES <output_file>...]
            [GEN_DIR <gen-src_dir>]
        )

    ``ARXMLS``
        A list of arxml files which contain the service interface descriptions
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``OUTPUT_FILES``
        A list of output files which are expected to be generated.
        This is required for incremental builds. If you don't set this, the dsomeip
        will always be regenerated.
    ``GEN_DIR``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to "src-gen" if not
        specified.

    Example:

    .. code-block:: cmake

        add_vrte_dsomeip_config(texttransfer_server_dsomeip
            ARXMLS
                "arxml/MyManifest.arxml"
            OUTPUT_FILES()
        )
        add_dependencies(texttransfer_server texttransfer_server_dsomeip)

#]]
function(add_vrte_dsomeip_config target_name)
    set(usage [[
Usage:
    add_vrte_dsomeip_config(<target_name> [VERBOSE]
        ARXMLS <arxml_file>...
        [OUTPUT_FILES <output_file>...]
        [GEN_DIR <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_DIR)
    set(multiValueArgs ARXMLS OUTPUT_FILES)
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
        message(STATUS "Adding dsomeip target...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Directory for generated files: ${ARGS_GEN_DIR}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_ARXMLS)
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

    if(ARGS_VERBOSE)
        message(STATUS "dsomeip files: ${ARGS_OUTPUT_FILES}")
    endif()

    # Create a list of output files to be used for custom_command if present
    if (ARGS_OUTPUT_FILES)

        set(custom_command_signature "OUTPUT ${output_paths}")
    # Otherwise generate the files always with the target
    else()
        set(custom_command_signature "OUTPUT ${output_paths}")
    endif()

    list(TRANSFORM ARGS_OUTPUT_FILES
    PREPEND "${ARGS_GEN_DIR}/"
    OUTPUT_VARIABLE output_paths)

    add_custom_target(${target_name} DEPENDS ${output_paths})

    if(ARGS_OUTPUT_FILES)        
        add_custom_command(VERBATIM
            OUTPUT ${output_paths}
            COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs}
                    dsomeip -o "${ARGS_GEN_DIR}"
            COMMAND "${CMAKE_COMMAND}" -E touch_nocreate "${output_paths}"
            DEPENDS ${ARGS_ARXMLS} "${VRTE_FS_PROCESSOR_CLI_EXE}"
            COMMENT "Generating dsomeip ${target_name}"
        )
    else()
        add_custom_command(VERBATIM
            TARGET ${target_name}
            PRE_BUILD
            COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs}
                    dsomeip -o "${ARGS_GEN_DIR}"
            COMMENT "Generating dsomeip ${target_name}"
        )
    endif()
endfunction(add_vrte_dsomeip_config)

#[[.rst:
.. command::add_vrte_iam_proc_flatcfg_config

    Adds a custom target for iam flatcfg configuration. It will generate the
    flatcfg files and define a target including necessary dependencies::

        add_vrte_iam_proc_flatcfg_config(<target_name> [VERBOSE]
            SWCL <swcl>
            ARXMLS <arxml_file>...
            [GEN_DIR <gen-src_dir>]
        )

    ``ARXMLS``
        A list of arxml files which contain the service interface descriptions
    ``SWCL``
        Software cluster
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
    ``GEN_DIR``
        Directory where the generated source code shall be stored. If a relative
        path is given it will be interpreted relative to
        :variable:`CMAKE_CURRENT_BINARY_DIR`. Defaults to "src-gen" if not
        specified.

    Example:

    .. code-block:: cmake

        add_vrte_iam_proc_flatcfg_config(texttransfer_server_client_flatcfg
            ARXMLS
                "arxml/MyManifest.arxml"
            SWCL
                SWCL_1
        )
        add_dependencies(texttransfer_server texttransfer_server_client_flatcfg)

#]]
function(add_vrte_iam_proc_flatcfg_config target_name)
    set(usage [[
Usage:
    add_vrte_iam_proc_flatcfg_config(<target_name> [VERBOSE]
        SWCL <swcl>
        ARXMLS <arxml_file>...
        [GEN_DIR <gen-src_dir>]
    )
]])
    set(options VERBOSE)
    set(oneValueArgs GEN_DIR SWCL)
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
        message(STATUS "Adding iam flatc target...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Directory for generated files: ${ARGS_GEN_DIR}")
        message(STATUS "Arxml files: ${ARGS_ARXMLS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_ARXMLS)
        message(FATAL_ERROR "Missing mandatory parameter ARXMLS\n${usage}")
    endif()
    if(NOT ARGS_SWCL)
        message(FATAL_ERROR "Missing mandatory parameter SWCL\n${usage}")
    endif()

    # Build up list of parameters to pass to vrte_fs for ARXML files
    unset(arxml_inputs)
    foreach(arxml IN LISTS ARGS_ARXMLS)
        get_filename_component(arxml "${arxml}"
            ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
        )
        list(APPEND arxml_inputs "-i" "${arxml}")
    endforeach()

    string(TOLOWER ${ARGS_SWCL} lower_swcl)

    set(bin_files "${ARGS_GEN_DIR}/iam__${ARGS_SWCL}_flatcfg.bin")

    # generate bin
    add_custom_command(VERBATIM
        OUTPUT ${bin_files}
        COMMAND "${VRTE_FS_PROCESSOR_CLI_EXE}" ${arxml_inputs} flatc -bin -json -scopedEnums --dslfile ${IAM_DSL_DIR}/IAM.ecucfgdsl -o ${ARGS_GEN_DIR}
        DEPENDS "${VRTE_FS_PROCESSOR_CLI_EXE}" ${IAM_DSL_DIR}/IAM.ecucfgdsl
        COMMENT "Generating iam flatcfg header, bin files & json files ${target_name}"
    )

    add_custom_target("${target_name}" DEPENDS ${bin_files})

endfunction(add_vrte_iam_proc_flatcfg_config)
