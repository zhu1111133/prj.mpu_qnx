# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# Replacement of real function from vrteb_fs_cli.cmake with Ninja support.
# Creates a target that will create the requested files.
# All generated files are added to the target's sources.
# Note: this will NOT add HEADER_DIR to the target's include directories.
#
# vrteb_generate_flatcfg(
#     {SCHEMA HEADER BINARY}
#     TARGET <name>
#     DSL <path>
#     [PROCESS_NAME <name>]
#     [SCWL_NAME <name>]
#     [ARXML <path>...]
#     [SCHEMA_OUTDIR <path>]
#     [HEADER_OUTDIR <path>]
#     [BINARY_OUTDIR <path>]
# )
function(vrteb_generate_flatcfg)

    # setup what arguments we expect

    cmake_parse_arguments(
        "ARG"
        "VERBOSE;SCHEMA;HEADER;BINARY"
        "TARGET;DSL;PROCESS_NAME;SWCL_NAME;SCHEMA_OUTDIR;HEADER_OUTDIR;BINARY_OUTDIR"
        "ARXML"
        ${ARGN}
    )


    # validate arguments

    set(args_valid TRUE)

    if(NOT ARG_TARGET)
        message(WARNING "'TARGET' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    elseif(TARGET ${ARG_TARGET})
        message(WARNING "'TARGET' option must not be an existing target when invoking '${CMAKE_CURRENT_FUNCTION}', was passed: ${ARG_TARGET}")
        set(args_valid FALSE)
    endif()
    if(NOT ARG_DSL)
        message(WARNING "'DSL' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(NOT ARG_SCHEMA AND NOT ARG_HEADER AND NOT ARG_BINARY)
        message(WARNING "At least one of the options '{SCHEMA HEADER BINARY}' must be enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(ARG_SCHEMA AND NOT ARG_SCHEMA_OUTDIR)
        message(WARNING "'SCHEMA_OUTDIR' option must be specified if 'SCHEMA' option is enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(ARG_HEADER AND NOT ARG_HEADER_OUTDIR)
        message(WARNING "'HEADER_OUTDIR' option must be specified if 'HEADER' option is enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(ARG_BINARY AND NOT ARG_BINARY_OUTDIR)
        message(WARNING "'BINARY_OUTDIR' option must be specified if 'BINARY' option is enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(ARG_BINARY AND NOT ARG_ARXML)
        message(WARNING "'ARXML' option must be specified if 'BINARY' option is enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(ARG_BINARY AND NOT ARG_SWCL_NAME)
        message(WARNING "'SWCL_NAME' option must be specified if 'BINARY' option is enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(ARG_PROCESS_NAME AND NOT "${ARG_PROCESS_NAME}" MATCHES "^([a-z0-9](_?[a-z0-9])*)$")
        message(WARNING "'PROCESS_NAME' option must match '^([a-z0-9](_?[a-z0-9])*)$' regex when invoking '${CMAKE_CURRENT_FUNCTION}', was passed: ${ARG_PROCESS_NAME}")
        set(args_valid FALSE)
    endif()

    if(DEFINED ARG_UNPARSED_ARGUMENTS)
        message(WARNING "The following arguments were not recognised when invoking '${CMAKE_CURRENT_FUNCTION}': ${ARG_UNPARSED_ARGUMENTS}")
        set(args_valid FALSE)
    endif()

    if(NOT args_valid)
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid arguments")
    endif()


    # get other variables

    # environment variable pointing to vrte_fs
    if(NOT DEFINED ENV{VRTEB_FS_PROCESSOR_CLI_HOME})
        message(FATAL_ERROR "Environment variable 'VRTEB_FS_PROCESSOR_CLI_HOME' not set")
    endif()
    set(vrte_fs_command  "$ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs")

    # flatc executable
    find_package(Flatbuffers REQUIRED)
    set(flatc_command "flatbuffers::flatc")

    # prefix used for generated files (i.e. 'STR.ecucfgdsl' will make 'str_flatcfg.fbs', so prefix is 'str')
    get_filename_component(fc_name "${ARG_DSL}" NAME_WE)
    string(TOLOWER "${fc_name}" fc_name)


    # create output target

    add_library(${ARG_TARGET} INTERFACE)


    # generate binary file if BINARY is enabled

    set(temp_dir "${CMAKE_CURRENT_BINARY_DIR}/vbtemp/${ARG_TARGET}")
    set(temp_schema_path "${temp_dir}/${fc_name}_flatcfg.fbs")

    if(ARG_BINARY)

        # all paths we need
        string(TOLOWER "${ARG_SWCL_NAME}" swcl_name_lower)
        set(binary_path "${ARG_BINARY_OUTDIR}/${fc_name}_${ARG_PROCESS_NAME}_")
        set(temp_json_path "${temp_dir}/${swcl_name_lower}/${fc_name}_${ARG_PROCESS_NAME}_")
        if(ARG_PROCESS_NAME)
            string(APPEND binary_path    "_")
            string(APPEND temp_json_path "_")
        endif()
        string(APPEND binary_path    "${ARG_SWCL_NAME}_flatcfg.bin")
        string(APPEND temp_json_path "${ARG_SWCL_NAME}_flatcfg.json")

        # manually build up args for command because it's dynamic
        set(arxml_args "")
        foreach(arxml IN LISTS ARG_ARXML)
            list(APPEND arxml_args "-i" "${arxml}")
        endforeach()
        list(APPEND arxml_args "flatbuffers" "-dsl" "${ARG_DSL}" "-o" "${temp_dir}")

        add_custom_command(
            OUTPUT     "${temp_schema_path}" "${temp_json_path}"
            DEPENDS     ${ARG_ARXML}
            COMMAND    "${vrte_fs_command}"
            ARGS        ${arxml_args}
            VERBATIM
        )

        add_custom_command(
            OUTPUT  "${binary_path}"
            DEPENDS "${temp_schema_path}" "${temp_json_path}"
            COMMAND "${flatc_command}"
            ARGS    -b --vrte-extension --force-defaults -o "${ARG_BINARY_OUTDIR}" "${temp_schema_path}" "${temp_json_path}"
            VERBATIM
        )

        add_custom_target(
            ${ARG_TARGET}-binary
            DEPENDS "${binary_path}"
            DEPENDS "${binary_path}"
        )

        add_dependencies(${ARG_TARGET} ${ARG_TARGET}-binary)

    endif()


    # generate schema file in temporary directory if not already generated

    if(NOT ARG_BINARY)

        add_custom_command(
            OUTPUT  "${temp_schema_path}"
            DEPENDS "${ARG_DSL}"
            COMMAND "${vrte_fs_command}"
            ARGS    flatbuffers -dsl "${ARG_DSL}" -o "${temp_dir}"
            VERBATIM
        )

    endif()


    # copy over schema file if SCHEMA is enabled

    if(ARG_SCHEMA)

        set(schema_path "${ARG_SCHEMA_OUTDIR}/${fc_name}_flatcfg.fbs")
        add_custom_command(
            OUTPUT  "${schema_path}"
            DEPENDS "${temp_schema_path}"
            COMMAND "${CMAKE_COMMAND}"
            ARGS    -E copy "${temp_schema_path}" "${schema_path}"
            VERBATIM
        )

        add_custom_target(
            ${ARG_TARGET}-schema
            DEPENDS "${schema_path}"
            SOURCES "${schema_path}"
        )

        add_dependencies(${ARG_TARGET} ${ARG_TARGET}-schema)

    endif()


    # generate header file if HEADER is enabled

    if(ARG_HEADER)

        set(header_path "${ARG_HEADER_OUTDIR}/${fc_name}_flatcfg_generated.h")
        add_custom_command(
            OUTPUT  "${header_path}"
            DEPENDS "${temp_schema_path}"
            COMMAND "${flatc_command}"
            ARGS    --cpp --vrte-extension -o "${ARG_HEADER_OUTDIR}" "${temp_schema_path}"
            VERBATIM
        )

        add_custom_target(
            ${ARG_TARGET}-header
            DEPENDS "${header_path}"
            SOURCES "${header_path}"
        )

        add_dependencies(${ARG_TARGET} ${ARG_TARGET}-header)

    endif()

endfunction()
