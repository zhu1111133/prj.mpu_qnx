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
                FGCLT_General_UT.cpp
                FGCLT_RequestResponse_UT.cpp
                FGCLT_StateClient_UT.cpp
                FuncGroupClient_UT.cpp
                FuncGroupClientRequestHandler_UT.cpp
                FuncGroupJob_UT.cpp
                VersionInfo_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/src/FuncGroupClient.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/src/FuncGroupClientRequestHandler.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/src/FuncGroupClientResponseHandler.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/src/FuncGroupJob.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/state_client/src/StateClient.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/state_client/src/VersionInfo_LibrbStateClient.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::UTILS
    PRIVATE EXM::FGCLT
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE EXM::FGCHNL
    PRIVATE EXM::STATE_CLIENT
    PRIVATE ${GTEST_LIBS}
    PRIVATE test_support)

target_link_directories(${THIS_TEST_NAME}
    PRIVATE ${CMAKE_SOURCE_DIR}/deliverables/src/state_client/inc)