#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

add_compile_definitions(__PHM_ACTIVATED__)
target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                SesReporter_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ses_reporter/src/SesReporter.cpp
                )

target_include_directories(${THIS_TEST_NAME}
    BEFORE PRIVATE
    ${PROJECT_BINARY_DIR}/tests/VRTE_UT/SesReporter_UT
    ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc
    ${PROJECT_BINARY_DIR}/_gen#/
    ./inc/
    ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc
    ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc
    ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc
    ${PROJECT_SOURCE_DIR}/deliverables/inc
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    EXM::SES_REPORTER
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT
)
