#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
#
# @file      cmake/eventNameGenerator.cmake
# @brief     CMake function to trigger the event parser Python script
# @copyright Robert Bosch GmbH 2018-2022
# @author    VRTE StM Team
#
#==============================================================================

function(generate_event_names)
    cmake_parse_arguments(
        ARG                                     # Prefix
        ""                                      # Options
        "STM_TYPE;PARSER_DIRECTORY;OUTPUT_DIR"  # Single value parameters
        "EVENT_CONFIG_FILES"                    # Multi value parameters
        ${ARGN})

    set(GENERATED_SOURCES "")
    list(APPEND GENERATED_SOURCES "${ARG_OUTPUT_DIR}/bosch/vrte/stm/eventids.hpp")
    list(APPEND GENERATED_SOURCES "${ARG_OUTPUT_DIR}/bosch/vrte/stm/eventnamesgenerated.hpp")

    if(${ARG_STM_TYPE} MATCHES "GENERIC")
        set(CONSTANTS_OPTION "--constants")
        list(APPEND GENERATED_SOURCES "${ARG_OUTPUT_DIR}/bosch/vrte/stm/eventconstants.hpp")
    elseif(${ARG_STM_TYPE} MATCHES "PROJECT")
        set(CONSTANTS_OPTION "")
    else()
        message(FATAL_ERROR "generate_event_names() parameter STM_TYPE must be GENERIC or PROJECT")
    endif()

    set(EVENT_CONFIG_FILES "")
    foreach(EVENT_CONFIG_FILE IN LISTS ARG_EVENT_CONFIG_FILES)
        if(NOT EXISTS "${EVENT_CONFIG_FILE}")
            message(FATAL_ERROR "Event config file \"${EVENT_CONFIG_FILE}\" does not exist.")
        endif()

        list(APPEND EVENT_CONFIG_FILES "${EVENT_CONFIG_FILE}")
    endforeach()

    add_custom_command(
        OUTPUT ${GENERATED_SOURCES}
        COMMAND python3 ${ARG_PARSER_DIRECTORY}/eventparser.py --debug ${CONSTANTS_OPTION} --outputdir ${ARG_OUTPUT_DIR} --eventfiles ${EVENT_CONFIG_FILES}
        COMMAND ${CMAKE_COMMAND} -E echo "Event name generation finished."
        DEPENDS ${ARG_EVENT_CONFIG_FILES}
        COMMENT "Generating event names to ${GENERATED_SOURCES}")

    add_custom_target(event_name_generator DEPENDS ${GENERATED_SOURCES})
endfunction()
