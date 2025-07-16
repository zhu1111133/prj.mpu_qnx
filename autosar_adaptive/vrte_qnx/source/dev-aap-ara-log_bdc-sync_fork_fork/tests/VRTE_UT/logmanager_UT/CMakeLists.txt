#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

message(STATUS "flatcfg-lib_INCLUDE_DIR=${flatcfg-lib_INCLUDE_DIR}")
log_ut(NAME ${NAME}
       SRC
            ${NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/config.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_semaphore.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RingBufferMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RemoteSinkMock.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/utility.cpp
            INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
       ADD_LOGMANAGER_CONFIG_MOCK
       INCLUDE_GENERATED_HEADER
)
