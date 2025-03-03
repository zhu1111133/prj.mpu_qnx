#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2021 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ProcessStateClient_UT.cpp
                ProcessDataBaseClient_UT.cpp
                ${EM_APPL}/deliverables/src/process_state_client/src/ProcessDataBaseClient.cpp
                ${EM_APPL}/deliverables/src/process_state_client/src/ProcessStateClient.cpp
                )

target_link_libraries(${THIS_TEST_NAME} PRIVATE
                 EXM::PSC
                 EXM_PHM::PIPC
                 EXM::APL
                 ${GTEST_LIBS}
                 EXM::TEST_COMMON
                 EXM::TEST_FCT_REPLACEMENT
                 test_support)


target_include_directories(${THIS_TEST_NAME}  PUBLIC ${EM_APPL}/deliverables/src/process_state_client/inc/ ${EM_APPL}/deliverables/app_launcher/inc)

