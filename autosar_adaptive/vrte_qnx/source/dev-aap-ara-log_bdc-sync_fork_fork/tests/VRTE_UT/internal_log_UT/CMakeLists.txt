#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2023] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(TEST1_NAME "internal_log_UT")
set(TEST2_NAME "internal_logdisabled_UT")
set(TEST3_NAME "internal_logerr_UT")
set(TEST4_NAME "internal_logoff_UT")
set(TEST5_NAME "internal_logwarn_UT")

log_ut(NAME ${TEST1_NAME}
       SRC
            ${TEST1_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

log_ut(NAME ${TEST2_NAME}
       SRC
            ${TEST2_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

log_ut(NAME ${TEST3_NAME}
       SRC
            ${TEST3_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

log_ut(NAME ${TEST4_NAME}
       SRC
            ${TEST4_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)

log_ut(NAME ${TEST5_NAME}
       SRC
            ${TEST5_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
)
