# @copyright 2023 Robert Bosch GmbH. All rights reserved.

#
# Helper function for data_vrte_fbs_to_cpp
# Adds dependency of generating header from flatbuffer schema to existing target.
#
# _data_vrte_fbs_to_cpp_opts(
#     [TARGET existing-target]
#     [FBS path path path ...]
#     [OPTS opts]
# )
#
# Required params: TARGET
# Optional params: FBS, OPTS
#
# Note: FBS path is relative to current source directory
#
function(_data_vrte_fbs_to_cpp_opts)
    cmake_parse_arguments(
        PARSE_ARGV 0
        ARGS
        ""
        "TARGET;OPTS"
        "FBS"
    )

    # Inputs check
    set(ARGS_VALID TRUE)

    if (NOT DEFINED ARGS_TARGET)
        message(WARNING "TARGET must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(ARGS_VALID FALSE)
    endif()

    if (NOT TARGET ${ARGS_TARGET})
        message(WARNING "TARGET must be an existing target when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(ARGS_VALID FALSE)
    endif()

    if (NOT ${ARGS_VALID})
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid parameters")
    endif()

    if (NOT DEFINED ARGS_OPTS)
        set(ARGS_OPTS "")
    endif()

    # Create unique suffix for dependency target
    set(ALPHA abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ)
    string(RANDOM LENGTH 5 ALPHABET ${ALPHA} NAME_SUFFIX)

    # Set up location variables
    set(GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen-include/")
    set(FLATC_EXE_PATH "${PROJECT_BINARY_DIR}/flatbuffers/flatc")

    if (DEFINED ARGS_FBS)

        # counter so each custom target in loop has unique name
        set(FBS_COUNT 0)

        # loop through all provided FBS paths
        foreach(FBS ${ARGS_FBS})

            # get name of directory so we can append it to output directory
            get_filename_component(RELATIVE_DIR ${FBS} DIRECTORY)

            # get name of output file (so we can tell CMake about it)
            string(REGEX REPLACE "\\.fbs$" "_generated.h" GEN_HEADER ${FBS})

            # increment counter
            math(EXPR FBS_COUNT "${FBS_COUNT}+1")

            # generate schema file
            # can't use compile_flatbuffers_schema_to_cpp directly because it's not flexible enough
            add_custom_target(
                ${ARGS_TARGET}_fbs_to_cpp_${NAME_SUFFIX}_${FBS_COUNT}
                COMMAND
                    "${FLATC_EXE_PATH}"
                    --cpp
                    ${ARGS_OPTS}
                    -o "${GEN_DIR}/${RELATIVE_DIR}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/${FBS}"
                BYPRODUCTS
                    "${GEN_DIR}/${RELATIVE_DIR}/${GEN_HEADER}"
                DEPENDS
                    flatc
                COMMENT
                    "Generate header file using flatc from schema file: ${CMAKE_CURRENT_SOURCE_DIR}/${FBS}"
                VERBATIM
            )

            # add as dependency
            add_dependencies(${ARGS_TARGET} ${ARGS_TARGET}_fbs_to_cpp_${NAME_SUFFIX}_${FBS_COUNT})

            # add path to include directory
            target_include_directories(
                ${ARGS_TARGET}
                PRIVATE
                "${GEN_DIR}"
            )

            # target now also depends on flatbuffer headers
            target_link_libraries(
                ${ARGS_TARGET}
                PRIVATE
                flatbuffers
            )

        endforeach()
    endif()

endfunction()

#
# Adds dependency of generating header from flatbuffer schema to existing target.
#
# data_vrte_fbs_to_cpp(
#     [TARGET existing-target]
#     [FBS path path path ...]
#     [FBS_EXT path path path ...]
# )
#
# Required params: TARGET
# Optional params: FBS, FBS_EXT
#
# Note: FBS and FBS_EXT paths are relative to the current source directory.
#
function(data_vrte_fbs_to_cpp)
    cmake_parse_arguments(
        PARSE_ARGV 0
        ARGS
        ""
        "TARGET"
        "FBS;FBS_EXT"
    )

    # Inputs check
    set(ARGS_VALID TRUE)

    if(NOT DEFINED ARGS_TARGET)
        message(WARNING "TARGET must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(ARGS_VALID FALSE)
    endif()

    if (NOT TARGET ${ARGS_TARGET})
        message(WARNING "TARGET must be an existing target when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(ARGS_VALID FALSE)
    endif()

    if (NOT ${ARGS_VALID})
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid parameters")
    endif()

    # add dependency for generating header files without extensions
    if (DEFINED ARGS_FBS)
        _data_vrte_fbs_to_cpp_opts(
            TARGET
                ${ARGS_TARGET}
            FBS
                ${ARGS_FBS}
        )
    endif()

    # add dependency from generating header files with extensions
    if (DEFINED ARGS_FBS_EXT)
        _data_vrte_fbs_to_cpp_opts(
            TARGET
                ${ARGS_TARGET}
            FBS
                ${ARGS_FBS_EXT}
            OPTS
                "--vrte-extension"
        )
    endif()

endfunction()
