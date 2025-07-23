#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_bt(
    NAME
        test_application
    SRC_FILES
        main.cpp
    INCLUDES
        ${CMAKE_CURRENT_BINARY_DIR}
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}")

# The generated config.hpp contains the below defined values.
# By default, those values will be used by test_application binary if not explicitly altered via CLI flags.
set(SUPERVISED_ENTITIES 2)
set(CHECKPOINTS 2)
set(PROCESSES 2)
configure_file(config.hpp.in ${CMAKE_CURRENT_BINARY_DIR}/config.hpp)

# Generates the configuration for each test_application process and for the PHM
include(test_generation)

# Generate configuration with alive, deadline and logical supervisions
test_generation(
    ALIVE DEADLINE LOGICAL
    CONFIG_NAME stress_test_deployment
    SUPERVISED_ENTITIES ${SUPERVISED_ENTITIES}
    CHECKPOINTS ${CHECKPOINTS}
    PROCESSES ${PROCESSES}
    ALIVE_MIN 1
    ALIVE_MAX 4
    ALIVE_REF_CYCLE 500
    ALIVE_FAILED_CYCLE_TOLERANCE 10
    DEADLINE_MIN 0
    DEADLINE_MAX 20
    LOG_LEVEL 5
    CYCLE_TIMES 500
)
test_generation(
    CONFIG_NAME stress_scenario1_idle
    SUPERVISED_ENTITIES 0
    CHECKPOINTS 0
    PROCESSES 0
    LOG_LEVEL 3
    CYCLE_TIMES 10 25 50 100
    WDG_FILE /dev/watchdog
    WDG_MAX 100
)
test_generation(
    ALIVE
    CONFIG_NAME stress_scenario2_lowload
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 1
    PROCESSES 25
    ALIVE_MIN 1
    ALIVE_MAX 15
    ALIVE_REF_CYCLE 120
    ALIVE_FAILED_CYCLE_TOLERANCE 10
    LOG_LEVEL 3
    CYCLE_TIMES 10 25 50 100
    WDG_FILE /dev/watchdog
    WDG_MAX 100
)

test_generation(
    ALIVE DEADLINE
    CONFIG_NAME stress_scenario3_averageload
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 4
    PROCESSES 50
    DEADLINE_MIN 0
    DEADLINE_MAX 120
    ALIVE_MIN 1
    ALIVE_MAX 15
    ALIVE_REF_CYCLE 120
    ALIVE_FAILED_CYCLE_TOLERANCE 10
    LOG_LEVEL 3
    CYCLE_TIMES 10 25 50 100
    WDG_FILE /dev/watchdog
    WDG_MAX 100
    SUPERVISION_BUFFER_SIZE 300
)
test_generation(
    ALIVE DEADLINE LOGICAL
    CONFIG_NAME stress_scenario4_highload
    SUPERVISED_ENTITIES 2
    CHECKPOINTS 4
    PROCESSES 100
    DEADLINE_MIN 0
    DEADLINE_MAX 120
    ALIVE_MIN 1
    ALIVE_MAX 15
    ALIVE_REF_CYCLE 120
    ALIVE_FAILED_CYCLE_TOLERANCE 30
    LOG_LEVEL 3
    CYCLE_TIMES 10 25 50 100
    SUPERVISION_BUFFER_SIZE 300
)

# Install test_application also as independent application
install(
    TARGETS test_application
    DESTINATION test_application/bin
)

install(
    FILES ${PROJECT_SOURCE_DIR}/tests/resourcemeas/heaptrack_1.2.0-r0_core2-64.ipk ${PROJECT_SOURCE_DIR}/tests/resourcemeas/libunwind_1.3.1-r0_core2-64.ipk 
    DESTINATION test_application/bin
)
