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
        ProcessDriverQNX_UT.cpp
        ProcessLimitDriverQNX_UT.cpp
        ResourceGroupMgmtQNX_UT.cpp
        RobustCallQNX_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessDriver.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessLimitDriver.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ResourceGroupMgmt.cpp
       )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::PRD_BASE
    PRIVATE EXM::PRD
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support
    PRIVATE secpol)

target_include_directories(${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/src/prd_qnx/inc)
