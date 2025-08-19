#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

log_ut(NAME ${NAME}
       SRC
            ${NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/consumer_thread.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_channel.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_semaphore.cpp
            INCLUDES
            ${PROJECT_SOURCE_DIR}/include
            ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR}/../include
            ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR}/../share/include
       TEST_FILES
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/consumer_thread.cpp
)
