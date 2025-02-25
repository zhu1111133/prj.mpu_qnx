set(BETTER_NUM_DIR ${STM_CORE_DIR}/tools/better_enum)

find_program(BETTER_NUM NAMES better_enum PATHS ${BETTER_NUM_DIR} NO_DEFAULT_PATH)

if(NOT BETTER_NUM)
    message(FATAL_ERROR "better_enum binary not found.")
endif()

if(UNIX)
    file(CHMOD "${BETTER_NUM}" FILE_PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ)
endif()

function(generate_py_enum)
    cmake_parse_arguments(
        ARG                                 # Prefix
        ""                                  # Options
        "INPUT_DIR;DEFAULT_NS"              # Single value parameters
        ""                                  # Multi value parameters
        ${ARGN})

    # Validate arguments.
    if(NOT ARG_INPUT_DIR)
        message(FATAL_ERROR "Please provide input directory for parsing python enum files")
    endif()

    if(NOT ARG_DEFAULT_NS)
        message(FATAL_ERROR "Please provide default namespace, like stm")
    endif()

    # Create output directory.
    file(MAKE_DIRECTORY "${PY_ENUM_GEN_DIR}")

    execute_process(
        COMMAND ${BETTER_NUM} --input_dir=${ARG_INPUT_DIR} --output_dir=${PY_ENUM_GEN_DIR} --default_namespaces=${ARG_DEFAULT_NS}
        WORKING_DIRECTORY "${PY_ENUM_GEN_DIR}"
        RESULT_VARIABLE RESULT)

    if(NOT RESULT EQUAL "0")
        message(WARNING "${BETTER_NUM} failed with \"${RESULT}\".")
    endif()

endfunction()
