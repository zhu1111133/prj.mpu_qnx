# @copyright 2023 Robert Bosch GmbH. All rights reserved.

include("${PROJECT_SOURCE_DIR}/cmake/VrtebGenerateFlatcfg.cmake")


# ---- Generate FlatCfg Binaries ----

# Creates a flatcfg.bin from the provided information, using vrteb_generate_ecucfg.
#
# Look at the implementation of this function and documentation of vrteb_generate_ecucfg
#   to see how relative paths are handled.
#
# data_vrte_generate_flatcfg(
#     TARGET <target>
#     ARXML <path>...
#     [HADL <path>...]
#     [CONFIGURE_ARXML_WITH_NAME <name>]
#     SWCL_NAME <name>
#     [OUTDIR <path>]
#     [PROCESS_NAME <name>]
#     [VERBOSE]
# )
function(data_vrte_generate_flatcfg)

    # setup what arguments we expect

    cmake_parse_arguments(
        "ARG"
        "VERBOSE"
        "TARGET;SWCL_NAME;OUTDIR;PROCESS_NAME;CONFIGURE_ARXML_WITH_NAME"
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
    if(NOT ARG_SWCL_NAME)
        message(WARNING "'SWCL_NAME' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(NOT ARG_ARXML)
        message(WARNING "'ARXML' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()
    if(NOT ARG_OUTDIR)
        message(WARNING "'OUTDIR' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(DEFINED ARG_PROCESS_NAME AND NOT ${ARG_PROCESS_NAME} STREQUAL "")
        if(NOT ${ARG_PROCESS_NAME} MATCHES "^([a-z0-9](_?[a-z0-9])*)$")
            message(WARNING "'PROCESS_NAME' option must match regex ^([a-z0-9](_?[a-z0-9])*)$ if a non-empty value is provided when invoking '${CMAKE_CURRENT_FUNCTION}'")
            set(args_valid FALSE)
        endif()
    endif()

    if(DEFINED ARG_UNPARSED_ARGUMENTS)
        message(WARNING "The following arguments were not recognised when invoking '${CMAKE_CURRENT_FUNCTION}': ${ARG_UNPARSED_ARGUMENTS}")
        set(args_valid FALSE)
    endif()

    if(NOT args_valid)
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid arguments")
    endif()


    # set optional inputs to default values if not provided

    if(NOT DEFINED ARG_PROCESS_NAME)
        set(ARG_PROCESS_NAME "")
    endif()
    if(NOT DEFINED ARG_HADL)
        set(ARG_HADL "")
    endif()

    # configure arxml template files

    if(ARG_CONFIGURE_ARXML_WITH_NAME)
        set(template_file_list "execution_manifest.arxml.in;machine_manifest.arxml.in;software_cluster.arxml.in")

        foreach(template IN LISTS template_file_list)
            get_filename_component(template_name "${template}" NAME_WE)
            set(output_file "${ARG_OUTDIR}/arxml/${template_name}.arxml")
            configure_file(
                "${PROJECT_SOURCE_DIR}/tests/cmake/in/${template}"
                "${output_file}"
                @ONLY
            )
            list(APPEND ARG_ARXML "${output_file}")
        endforeach()
    endif()


    # generate files

    vrteb_generate_flatcfg(
        BINARY
        TARGET         ${ARG_TARGET}
        DSL           "${PROJECT_SOURCE_DIR}/studioartifacts/dsls/STR.ecucfgdsl"
        BINARY_OUTDIR "${ARG_OUTDIR}"
        ARXML         "${ARG_ARXML}"
        HADL          "${ARG_HADL}"
        SWCL_NAME     "${ARG_SWCL_NAME}"
        PROCESS_NAME  "${ARG_PROCESS_NAME}"
    )
endfunction()
