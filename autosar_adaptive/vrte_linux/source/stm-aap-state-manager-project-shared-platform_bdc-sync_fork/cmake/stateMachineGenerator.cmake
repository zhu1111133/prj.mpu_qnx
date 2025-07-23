#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


if(DEFINED PINTEAM_LINUX)
    # The location of the smc-4.6.1-x86-linux64 differs using the PiNTeam Linux SDK.
    find_program(SMC NAMES smc-4.6.1-x86-linux64 PATHS ${MISC_ROOT_DIR} NO_DEFAULT_PATH)
else()
    find_program(SMC NAMES smc-x86-linux64 PATHS $ENV{SMC_GENERATOR_PATH} ${MISC_ROOT_DIR}/smc-generator NO_DEFAULT_PATH)
endif()
if(NOT SMC)
    message(FATAL_ERROR "State machine generator binary not found.")
endif()
# Make smc binary executable on unix systems.
if(UNIX)
    file(CHMOD "${SMC}" FILE_PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ)
endif()

function(generate_state_machine)
    cmake_parse_arguments(
        ARG        # Prefix
        ""         # Options
        "NAME;FSM" # Single value parameters
        ""         # Multi value parameters
        ${ARGN})

    # Validate arguments.
    if(NOT ARG_NAME)
        message(FATAL_ERROR "Please provide a target name for the library to create.")
    endif()

    if(NOT ARG_FSM)
        message(FATAL_ERROR "Please provide an input fsm file.")
    endif()

    get_filename_component(FSM_FILENAME "${ARG_FSM}" NAME)

    # Extract FSM base name (remove "".fsm").
    string(REPLACE ".fsm" "" FSM_BASENAME "${FSM_FILENAME}")

    # Create output directory.
    set(OUT "${PROJECT_SOURCE_DIR}/extras/plugins/src-gen/${FSM_BASENAME}")
    file(MAKE_DIRECTORY "${OUT}")

    # Create FSM path relative to project root.
    get_filename_component(FSM_ABS ${ARG_FSM} ABSOLUTE)
    file(RELATIVE_PATH FSM_REL ${OUT} ${FSM_ABS})
    #message(STATUS "FSM_ABS = ${FSM_ABS}")
    if(NOT EXISTS "${OUT}/${FSM_REL}")
        message(FATAL_ERROR "FSM file \"${OUT}/${FSM_REL}\" does not exist.")
    endif()

    message(STATUS "Generate FSM ${FSM_REL}")
    #message(STATUS "${SMC} -c \"${FSM_REL}\" --use-enum-classes --use_factory_method")
    execute_process(
        COMMAND ${SMC} -c "${FSM_REL}" --use-enum-classes --use_factory_method
        WORKING_DIRECTORY "${OUT}"
        OUTPUT_VARIABLE SMC_OUTPUT
        RESULT_VARIABLE SMC_RESULT)

    #message(STATUS "${SMC_OUTPUT}")

    if(NOT SMC_RESULT EQUAL "0")
        message(WARNING "${SMC} failed with \"${SMC_RESULT}\".")
    endif()

    string(REPLACE ".fsm" ".cpp" SRC_FILE "${OUT}/${FSM_FILENAME}")

    if(NOT EXISTS "${SRC_FILE}")
        message(FATAL_ERROR "Did not generate \"${SRC_FILE}\".")
    endif()

    execute_process(
        COMMAND python3 ${PROJECT_SOURCE_DIR}/scripts/smc_postprocess_remove_unused_struct.py
        WORKING_DIRECTORY ${OUT})

    add_library(${ARG_NAME} STATIC "${SRC_FILE}")
    target_include_directories(${ARG_NAME} PUBLIC "${OUT}")
endfunction()
