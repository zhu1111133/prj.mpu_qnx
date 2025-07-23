# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# load vrte_fs cmake library for ecucfg gen
include(vrteb_fs_cli)

find_package(Flatbuffers REQUIRED)

# Create the necessary files to be able to include the configuration into the software.
# 
# This function runs vrte_fs followed by flatc to generate the header and flatbuffer-binary from the arxml.
# 
# Arguments:
#     TARGET:  The name of the target to generate.
#     AXML:    The list of ARXML-files to generate the configuration for.
#     SWCL:    Name of the SoftwareCluster to generate the config for.
#     FC_NAME: Name of the FC to generate the config for.
#     PROCESS_NAME: [optional] Name of the process on the target
#
# Output:
#     Header and config-binary are generated to: ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${ARGS_TARGET}/
#
# Example:
#     flatcfg_generator(
#         TARGET
#             my_generated_config
#         PROCESS_NAME 
#             example_app
#         FC_NAME
#             STR
#         SWCL
#             SWCL_1
#         ARXML  
#             config_1.arxml
#             config_2.arxml
#     )
# 
#     target_link_libraries(my_executable
#         PRIVATE my_generated_config
#     )
#
function(flatcfg_generator)
    # Parse function arguments.
    set(options) # Arguments without value
    set(one_value_args # Arguments with one value
        "TARGET"
        "PROCESS_NAME"
        "FC_NAME"
        "SWCL")
    set(multi_value_args # Arguments with multiple values
        "ARXML")
    cmake_parse_arguments(
        PARSE_ARGV 0
        ARGS
        "${options}"
        "${one_value_args}"
        "${multi_value_args}")

    # Input check

    set(argumentsValid TRUE)
    if (NOT DEFINED ARGS_TARGET)
        message(WARNING "TARGET needs to be specified when invoking 'flatcfg_generator'")
        set(argumentsValid FALSE)
    endif()
    if(TARGET ${ARGS_TARGET})
        message(WARNING "TARGET (${ARGS_TARGET}) already exists as a target. This is not allowed, please select a unique name for TARGET when invoking 'flatcfg_generator'")
        set(argumentsValid FALSE)
    endif()

    if (NOT DEFINED ARGS_SWCL)
        message(WARNING "SWCL needs to be specified when invoking 'flatcfg_generator'")
        set(argumentsValid FALSE)
    endif()

    if (NOT DEFINED ARGS_FC_NAME)
        message(WARNING "FC_NAME needs to be specified when invoking 'flatcfg_generator'")
        set(argumentsValid FALSE)
    endif()

    if (NOT DEFINED ARGS_ARXML)
        message(WARNING "ARXML needs to be specified when invoking 'flatcfg_generator'")
        set(argumentsValid FALSE)
    endif()
   
    # If at least one parameter is invalid, error out
    if(NOT ${argumentsValid})
        message(FATAL_ERROR "Aborting 'flatcfg_generator' due to invalid parameters")
    endif() 
 
    # Do the work...

    set(VRTEB_OUTDIR "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${ARGS_TARGET}")
    set(FLATC_OUTDIR "${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${ARGS_TARGET}")

    # Create targets for running the vrte_fs
    vrteb_generate_ecucfg(
        ECUCFG_LIB 
            "${ARGS_TARGET}_vrte_fs"
        ARXML 
            ${ARGS_ARXML}
        OTHER_TOOL_OPTIONS 
            "-sc" "${ARGS_SWCL}"
            "-fc" "${ARGS_FC_NAME}"
        ECUCFG_COMMAND 
            "flatbuffers"
        OUTDIR 
            "${VRTEB_OUTDIR}"
    )

    # vrteb_generate_ecucfg does not return any information about the generated files,
    # so this has to be assumed here - and probably will fail in future
    
    # SWCL and FC-name are needed in lowercase
    string(TOLOWER ${ARGS_SWCL} SWCL_LC)
    string(TOLOWER ${ARGS_FC_NAME} FC_NAME_LC)

    # If process name was given, it has to be prepended with "_"
    if (DEFINED ARGS_PROCESS_NAME)
        if ("${ARGS_PROCESS_NAME}" STREQUAL "")
            # no process name
            set(PROC_NAME_LC "")
        else()
            # process name availabe, make it lowercase and prepend "_"
            string(TOLOWER ${ARGS_PROCESS_NAME} PROC_NAME_LC)
            set(PROC_NAME_LC "_${PROC_NAME_LC}")
        endif()
    else()
        # no process name
        set(PROC_NAME_LC "")
    endif()

    # Set the files "manually" as they are not available from the vrteb_generate_ecucfg
    set(VRTEB_RESULT_FBS "${VRTEB_OUTDIR}/${FC_NAME_LC}_flatcfg.fbs")
    set(VRTEB_RESULT_JSON "${VRTEB_OUTDIR}/${SWCL_LC}/${FC_NAME_LC}${PROC_NAME_LC}__${ARGS_SWCL}_flatcfg.json")

    # Create the header(s)
    flatbuffers_generate_headers(
        TARGET
            "${ARGS_TARGET}_gen_headers"
        SCHEMAS
            ${VRTEB_RESULT_FBS}
        OUTPUT_DIR
            ${FLATC_OUTDIR}
    )

    # Create the binary config file(s)
    flatbuffers_generate_binary_files(
        TARGET
            "${ARGS_TARGET}_gen_cfg_bins"
        SCHEMA
            ${VRTEB_RESULT_FBS}
        JSON_FILES
            ${VRTEB_RESULT_JSON}
        OUTPUT_DIR
            ${FLATC_OUTDIR}
    )

    # Add dependencies from the flatc-targets to the vrte_fs-target, so vrte_fs surely runs first
    add_dependencies(
       "${ARGS_TARGET}_gen_headers_generate"
       "${ARGS_TARGET}_vrte_fs"
    )

    add_dependencies(
       "${ARGS_TARGET}_gen_cfg_bins_generate"
       "${ARGS_TARGET}_vrte_fs"
    )

    # Set up interface library
    add_library(${ARGS_TARGET} INTERFACE)

    # Add the generated targets (interface libraries) to the binary
    target_link_libraries(
        ${ARGS_TARGET}
        INTERFACE
        "${ARGS_TARGET}_vrte_fs"
        "${ARGS_TARGET}_gen_headers"
        "${ARGS_TARGET}_gen_cfg_bins"
    )

    # Add include path to the generated headers
    target_include_directories(
        ${ARGS_TARGET}
        INTERFACE
        ${FLATC_OUTDIR}
    )

endfunction(flatcfg_generator)

