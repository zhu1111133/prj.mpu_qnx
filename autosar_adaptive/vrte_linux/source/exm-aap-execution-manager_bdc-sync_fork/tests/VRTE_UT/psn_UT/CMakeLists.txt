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
                ProcessStateNotifier_UT.cpp
                ProcessDataBaseProvider_UT.cpp
                ${EM_APPL}/deliverables/src/process_state_notifier/src/ProcessDataBaseProvider.cpp
                ${EM_APPL}/deliverables/src/process_state_notifier/src/ProcessStateNotifier.cpp
                )

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    EXM::PSN
    EXM_PHM::PIPC
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)

target_include_directories(${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/src/process_state_notifier/inc/
                                                 ${EM_APPL}/deliverables/src/process_state_client/inc/)


