# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# Replacement of real function from vrteb_fs_cli.cmake with Ninja support.
# Creates a target that will create the requested files.
# All generated files are added to the target's sources.
#
# Note: this will NOT add HEADER_DIR to the target's include directories.
# Note: relative input paths will be taken as relative to CMAKE_CURRENT_SOURCE_DIR and
#       relative output paths will be taken as relative to CMAKE_CURRENT_BINARY_DIR.
#
# vrteb_generate_flatcfg(
#     {HEADER BINARY}
#     TARGET <name>
#     DSL <path>
#     [PROCESS_NAME <name>]
#     [SCWL_NAME <name>]
#     [ARXML <path>...]
#     [HADL <path>...]
#     [HEADER_OUTDIR <path>]
#     [BINARY_OUTDIR <path>]
# )
function(vrteb_generate_flatcfg)

    # setup what arguments we expect

    cmake_parse_arguments(
        "ARG"
        "VERBOSE;HEADER;BINARY"
        "TARGET;DSL;PROCESS_NAME;SWCL_NAME;HEADER_OUTDIR;BINARY_OUTDIR"
        "ARXML;HADL"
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
    if(NOT ARG_HEADER AND NOT ARG_BINARY)
        message(WARNING "At least one of the options '{HEADER BINARY}' must be enabled when invoking '${CMAKE_CURRENT_FUNCTION}'")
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


    # convert paths to absolute if relative

    if(ARG_DSL)
        get_filename_component(ARG_DSL "${ARG_DSL}" ABSOLUTE "${CMAKE_CURRENT_SOURCE_DIR}")
    endif()
    if(ARG_HEADER_OUTDIR)
        get_filename_component(ARG_HEADER_OUTDIR "${ARG_HEADER_OUTDIR}" ABSOLUTE "${CMAKE_CURRENT_BINARY_DIR}")
    endif()
    if(ARG_BINARY_OUTDIR)
        get_filename_component(ARG_BINARY_OUTDIR "${ARG_BINARY_OUTDIR}" ABSOLUTE "${CMAKE_CURRENT_BINARY_DIR}")
    endif()

    if(ARG_ARXML)
        set(abs_list "")
        foreach(arxml IN LISTS ARG_ARXML)
            get_filename_component(arxml_abs "${arxml}" ABSOLUTE "${CMAKE_CURRENT_SOURCE_DIR}")
            list(APPEND abs_list "${arxml_abs}")
        endforeach()
        set(ARG_ARXML "${abs_list}")
    endif()

    if(ARG_HADL)
        set(abs_list "")
        foreach(hadl IN LISTS ARG_HADL)
            get_filename_component(hadl_abs "${hadl}" ABSOLUTE "${CMAKE_CURRENT_SOURCE_DIR}")
            list(APPEND abs_list "${hadl_abs}")
        endforeach()
        set(ARG_HADL "${abs_list}")
    endif()


    # get other variables

    # environment variable pointing to vrte_fs
    # this is technically a public option, but should not be set by the user via CMake (hence the leading underscore)
    set(_ARA_PER_VRTEB_FS_PROCESSOR_CLI_HOME "$ENV{VRTEB_FS_PROCESSOR_CLI_HOME}" CACHE PATH "")
    mark_as_advanced(_ARA_PER_VRTEB_FS_PROCESSOR_CLI_HOME)
    if(NOT _ARA_PER_VRTEB_FS_PROCESSOR_CLI_HOME)
        # unset on error so that user can set it correctly when re-running
        unset(_ARA_PER_VRTEB_FS_PROCESSOR_CLI_HOME CACHE)
        message(FATAL_ERROR "Environment variable 'VRTEB_FS_PROCESSOR_CLI_HOME' not set")
    endif()
    set(vrte_fs_command "${_ARA_PER_VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs")

    # prefix used for generated files (i.e. 'STR.ecucfgdsl' will make 'str_flatcfg.fbs', so prefix is 'str')
    get_filename_component(fc_name "${ARG_DSL}" NAME_WE)
    string(TOLOWER "${fc_name}" fc_name)


    # create output target

    add_library(${ARG_TARGET} INTERFACE)


    # generate binary file if BINARY is enabled

    set(temp_dir "${CMAKE_CURRENT_BINARY_DIR}/vbtemp/${ARG_TARGET}")

    if(ARG_BINARY)

        # Need the path to the binary + the name of the file.
        string(TOLOWER "${ARG_SWCL_NAME}" swcl_name_lower)
        set(binary_name "${fc_name}_${ARG_PROCESS_NAME}_")
        if(ARG_PROCESS_NAME)
            string(APPEND binary_name "_")
        endif()
        string(APPEND binary_name "${ARG_SWCL_NAME}_flatcfg.bin")
        set(binary_path "${ARG_BINARY_OUTDIR}/${binary_name}")

        set(temp_bin "${temp_dir}/${swcl_name_lower}/${binary_name}")

        # dynamically build up args list to generate arxml files from hadl files
        set(hadl_args "")
        set(generated_arxml_paths "")
        foreach(hadl IN LISTS ARG_HADL)
            list(APPEND hadl_args "-i" "${hadl}")
            get_filename_component(hadl_name "${hadl}" NAME_WE)
            list(APPEND generated_arxml_paths "${temp_dir}/${hadl_name}.arxml")
        endforeach()
        list(APPEND hadl_args "adesign" "-o" "${temp_dir}")

        # dynamically build up args list to generate flatcfg.bin & header files
        set(arxml_args "")
        foreach(arxml IN LISTS ARG_ARXML generated_arxml_paths)
            list(APPEND arxml_args "-i" "${arxml}")
        endforeach()
        
        # generates the arxml from hadl files
        if(ARG_HADL)
            add_custom_command(
                OUTPUT   ${generated_arxml_paths}
                DEPENDS  ${ARG_HADL}
                COMMAND "${vrte_fs_command}"
                ARGS     ${hadl_args} "||" "exit" "0"
                VERBATIM
            )
        endif()

        # vrte_fs flatc generates bin files seperated into subdirs based on
        # the swc name, so need to use a temporary directory to then copy
        # all files to the correct place
        add_custom_command(
            OUTPUT  "${temp_bin}"
            DEPENDS  ${ARG_ARXML} ${generated_arxml_paths}
            COMMAND "${vrte_fs_command}"
            ARGS     ${arxml_args} flatc -bin -json -dsl "${ARG_DSL}" -o "${temp_dir}"
            VERBATIM
        )

        add_custom_command(
            OUTPUT  "${binary_path}"
            DEPENDS  ${temp_bin}
            COMMAND "${CMAKE_COMMAND}"
            ARGS     -E copy "${temp_bin}" "${binary_path}"
            VERBATIM
        )

        add_custom_target(
            ${ARG_TARGET}-binary
            DEPENDS "${binary_path}"
            SOURCES "${binary_path}"
        )


        add_dependencies(${ARG_TARGET} ${ARG_TARGET}-binary)

    endif()


    # generate header file if HEADER is enabled

    if(ARG_HEADER)

        set(header_path "${ARG_HEADER_OUTDIR}/${fc_name}_flatcfg_generated.h")

        # TODO: Make it so that schema files are generated when 
        # set(header_command "")
        # list(APPEND header_command "flatc" "--cpp" "-o" ${ARG_HEADER_OUTDIR} "-dsl" ${ARG_DSL})
        # if (NOT ARG_BINARY)
        #     list(APPEND ${header_command} "-fbs")
        # endif()

        add_custom_command(
            OUTPUT  "${header_path}"
            DEPENDS "${ARG_DSL}"
            COMMAND "${vrte_fs_command}"
            ARGS flatc --cpp -scopedEnums -o  "${ARG_HEADER_OUTDIR}" -dsl "${ARG_DSL}"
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
