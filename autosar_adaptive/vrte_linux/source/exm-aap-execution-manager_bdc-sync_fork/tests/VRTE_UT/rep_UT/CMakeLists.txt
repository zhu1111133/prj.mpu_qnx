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

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                Reporter_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/rep/src/Reporter.cpp
                )

target_include_directories(${THIS_TEST_NAME}
    PUBLIC
    ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc
    ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::UTILS # mocks?
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT)

