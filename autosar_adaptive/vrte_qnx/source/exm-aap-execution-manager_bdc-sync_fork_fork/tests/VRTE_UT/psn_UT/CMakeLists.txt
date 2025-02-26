
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================
setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    ProcessStateNotifier_UT.cpp
    ProcessDataBaseProvider_UT.cpp
    UnrecoverableStateAccessor_UT.cpp
    ${EM_APPL}/deliverables/src/process_state_notifier/src/ProcessDataBaseProvider.cpp
    ${EM_APPL}/deliverables/src/process_state_notifier/src/ProcessStateNotifier.cpp
    ${EM_APPL}/deliverables/src/process_state_notifier/inc/UnrecoverableStateAccessor.hpp
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    EXM::PSN
    vrte::pipc_sa
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)


target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE 
    inc/     
    ${EM_APPL}/deliverables/src/utils/inc/) 


target_include_directories(${THIS_TEST_NAME} PUBLIC 
    ${EM_APPL}/deliverables/src/process_state_notifier/inc/
    ${EM_APPL}/deliverables/src/process_state_client/inc/)
