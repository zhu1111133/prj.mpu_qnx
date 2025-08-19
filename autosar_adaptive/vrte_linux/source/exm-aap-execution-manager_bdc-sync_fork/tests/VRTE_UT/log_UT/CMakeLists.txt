#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

if (${LOGGER_TYPE} STREQUAL "ARALOG")
    target_sources(${THIS_TEST_NAME}
                PRIVATE
                Logger_UT.cpp
                main.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log/src/Log.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log_aralog/src/AraLog.cpp
                )

elseif (${LOGGER_TYPE} STREQUAL "PRINTF")
    target_sources(${THIS_TEST_NAME}
                PRIVATE
                Logger_UT.cpp
                main.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log/src/Log.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log_printf/src/PrintfLog.cpp
                )

elseif (${LOGGER_TYPE} STREQUAL "SLOGGER")
    target_sources(${THIS_TEST_NAME}
                PRIVATE
                Logger_UT.cpp
                main.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log/src/Log.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log_slog/src/SlogLog.cpp
                )

elseif (${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    target_sources(${THIS_TEST_NAME}
                PRIVATE
                Logger_UT.cpp
                main.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log/src/Log.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/log_cout/src/CoutLog.cpp
                )
endif()

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::LOG
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)

if (${LOGGER_TYPE} STREQUAL "ARALOG")
    target_link_libraries( ${THIS_TEST_NAME} PRIVATE EXM::LOG_ARALOG)
elseif (${LOGGER_TYPE} STREQUAL "PRINTF")
    target_link_libraries( ${THIS_TEST_NAME} PRIVATE EXM::LOG_PRINTF)
elseif (${LOGGER_TYPE} STREQUAL "SLOGGER")
    target_link_libraries( ${THIS_TEST_NAME} PRIVATE EXM::LOG_SLOG)
elseif (${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    target_link_libraries( ${THIS_TEST_NAME} PRIVATE EXM::LOG_STD_OUT_STREAM)
else()
    message (FATAL_ERROR "error: logger '${LOGGER_TYPE}' not supported")
endif()
