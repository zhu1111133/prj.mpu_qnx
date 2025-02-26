#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020-2023 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

log_ut(NAME ${NAME}
       SRC
            ${NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/config.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/logging.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/logger.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/log_factory.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/utility.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/LogMessageMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RemoteSinkMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RingBufferMock.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_semaphore.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       INCLUDE_GENERATED_HEADER
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/logging.cpp
)
