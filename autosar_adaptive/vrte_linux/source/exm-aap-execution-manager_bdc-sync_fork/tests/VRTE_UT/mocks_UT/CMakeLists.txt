#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
if (${AR_VERSION} STREQUAL "R1911")

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                mocks_UT.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_COMMON
        PRIVATE test_support)

target_include_directories(${THIS_TEST_NAME} PUBLIC  ${EM_APPL}/deliverables/inc/R1911/)

endif()
