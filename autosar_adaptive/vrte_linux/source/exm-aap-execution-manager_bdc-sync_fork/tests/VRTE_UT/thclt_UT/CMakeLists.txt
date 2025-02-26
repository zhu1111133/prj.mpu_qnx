#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
        PRIVATE
        main.cpp
        ThreadClient_UT.cpp
        ThreadAttr_UT.cpp
        ThreadAttrParser_UT.cpp
        ThreadAttrParserUtility_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttrParser.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttrParserUtility.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/Thread.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/thclt/src/ThreadAttr.cpp
        )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::THCLT
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
