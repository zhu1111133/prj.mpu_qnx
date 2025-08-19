#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

file(GLOB SOMEIPLOGGER_UT_SOURCES *.cpp ${CMAKE_SOURCE_DIR}/source/someip/logger/*.cpp) 

target_sources(${THIS_TEST_NAME}
    PRIVATE
    ${SOMEIPLOGGER_UT_SOURCES}
)

target_include_directories(${THIS_TEST_NAME} BEFORE 
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Stubs
    ${CMAKE_SOURCE_DIR}/source/someip/logger/include/
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)