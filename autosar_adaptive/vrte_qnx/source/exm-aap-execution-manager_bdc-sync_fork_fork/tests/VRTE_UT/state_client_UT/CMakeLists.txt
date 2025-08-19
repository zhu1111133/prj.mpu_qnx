# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================
setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    ErrorConversion_UT.cpp
    FunctionGroup_UT.cpp
    FunctionGroupState_UT.cpp
    CallbackStateClient_UT.cpp
    StateClientImpl_UT.cpp
    StateClientNotificator_UT.cpp
    StateClientR2111_UT.cpp
    FcInit_UT.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/FcInit.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/StateClientR2111.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/FunctionGroup.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/StateClientImpl.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/StateClientNotificator.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/CallbackStateClient.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/FunctionGroupState.cpp
    ${EM_APPL}/deliverables/src/ara_exec_state_client/src/ErrorConversionR2111.cpp
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    EXM::ARA_EXEC_STATE_CLIENT_SHARED
    EXM::EXCLT
    EXM::EM
    EXM::ARA_EXEC_SHARED
    EXM::THCLT
    EXM::MFE
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)

target_include_directories(${THIS_TEST_NAME}
    BEFORE PRIVATE ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
    ${EM_APPL}/deliverables/src/exclt/inc
    ${EM_APPL}/deliverables/src/execution_manager_full/inc
    ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc
    ${EM_APPL}/deliverables/src/function_group_channel/inc
    ${EM_APPL}/deliverables/src/config_loader/inc
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/function_group_client/inc
    ${EM_APPL}/deliverables/src/function_group_manager/inc
    ${EM_APPL}/deliverables/src/function_group_controller/inc
    ${EM_APPL}/deliverables/src/app_worker/inc
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg
    ${EM_APPL}/deliverables/src/machine_state_manager/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/inc/${AR_VERSION}
)

if("${TARGET}" STREQUAL "QNX")
    target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_qnx/inc
    )
else()
    target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_linux/inc
    )
endif()
