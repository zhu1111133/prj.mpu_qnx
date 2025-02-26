#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

log_ut(NAME ${NAME}
       SRC
            ${NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/config.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/utility.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/LogSemaphoreMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RingBufferMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RemoteSinkMock.cpp
       INCLUDE_GENERATED_HEADER
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager_base.cpp
)

target_compile_definitions(${NAME}
     PRIVATE
          CFG_GOOD=/tmp/etc/${NAME}/cfg_good/
)
