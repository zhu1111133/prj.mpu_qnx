#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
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
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/log_stream.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_stream_impl.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/remote_sink.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/LogSemaphoreMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/LogMessageMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RingBufferMock.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/utility.cpp
            INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/interface/log_stream.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_stream_impl.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/remote_sink.cpp
       ADD_LOGMANAGER_CONFIG_MOCK
       INCLUDE_GENERATED_HEADER
)
