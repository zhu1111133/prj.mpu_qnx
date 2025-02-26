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
                ProcessDriverBase_UT.cpp
                ExecInfo_UT.cpp
                StateNotification_UT.cpp
                StateReporter_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/ExecInfo.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/ProcessDriverBase.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/StateNotification.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/StateReporter.cpp
                )
target_include_directories(${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::PRD_BASE
    PRIVATE EXM::ARA_EXEC
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
