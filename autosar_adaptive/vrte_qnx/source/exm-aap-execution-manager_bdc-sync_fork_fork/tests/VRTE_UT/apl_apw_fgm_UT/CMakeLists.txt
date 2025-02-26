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
    APL_APW_FGM_UT.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationInstance.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationLauncher.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Notifiers.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Timeout.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Operation.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorker.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorkerRequest.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ses_reporter/inc
)
target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FGM
    PRIVATE EXM::APW
    PRIVATE EXM::APL
    PRIVATE EXM::REP
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
