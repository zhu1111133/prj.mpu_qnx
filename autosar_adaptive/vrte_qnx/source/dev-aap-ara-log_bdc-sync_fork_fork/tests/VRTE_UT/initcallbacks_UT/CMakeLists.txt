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
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/consumer_thread.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_manager.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/init_callbacks.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/receiver_thread.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_level_change_handler.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_state_change_handler.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel_config_flatcfg.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/stream_sink.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/system_calls.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/utility.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/fifo_transport.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/ipc/message_dispatcher.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RemoteSinkMock.cpp
            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/src/RingBufferMock.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_semaphore.cpp
       INCLUDES
            ${PROJECT_SOURCE_DIR}/include
       INCLUDE_GENERATED_HEADER
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/init_callbacks.cpp
)
