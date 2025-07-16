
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
    ProcessStateClient_UT.cpp
    ProcessDataBaseClient_UT.cpp
    ProcessStateClientErrorCodes_UT.cpp
    common_UT.cpp
    Psc_FcInit_UT.cpp
    ${EM_APPL}/deliverables/src/process_state_client/src/Psc_FcInit.cpp
    ${EM_APPL}/deliverables/src/process_state_client/src/ProcessDataBaseClient.cpp
    ${EM_APPL}/deliverables/src/process_state_client/src/ProcessStateClient.cpp
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    EXM::PSC
    vrte::pipc_sa
    EXM::APL
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    inc/
    ${EM_APPL}/deliverables/src/utils/inc/
    ${EM_APPL}/deliverables/src/process_state_client/inc/
    ${EM_APPL}/deliverables/app_launcher/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_notifier/inc
)
