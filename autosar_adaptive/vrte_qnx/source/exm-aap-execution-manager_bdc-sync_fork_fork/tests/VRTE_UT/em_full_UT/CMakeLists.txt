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

if(UCM_TRIGGER)
set(UCM_TRIGGER_SOURCE "${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/UcmTriggerReceiver.cpp")
set(UCM_TRIGGER_TEST_SOURCE "UcmTriggerReceiver_UT.cpp")
else()
set(UCM_TRIGGER_SOURCE "")
set(UCM_TRIGGER_TEST_SOURCE "")
endif()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    StartupStateStarter_UT.cpp
    ${UCM_TRIGGER_TEST_SOURCE}
    ${EM_APPL}/deliverables/src/execution_manager_full/src/StartupStateStarter.cpp
    ${UCM_TRIGGER_SOURCE}

    # ${EM_APPL}/deliverables/src/execution_manager_full/src/ExecutionManagerFull.cpp #Compialtion fails when we try to include this in sources
    ${EM_APPL}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/execution_manager_full/inc
    ${EM_APPL}/deliverables/src/function_group_manager/inc
    ${EM_APPL}/deliverables/src/app_worker/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/function_group_controller/inc
    ${EM_APPL}/deliverables/src/function_group_channel/inc
    ${EM_APPL}/deliverables/src/machine_state_manager/inc
    ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
    ${EM_APPL}/deliverables/src/process_state_notifier/inc
    ${EM_APPL}/deliverables/src/ses_reporter/inc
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

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::EM
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
