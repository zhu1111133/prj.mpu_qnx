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
        FGM_SetState_UT.cpp
        FGM_AppInstanceController_UT.cpp
        FGM_FuncGroup_UT.cpp
        FGM_FuncGroupContainer_UT.cpp
        FGM_GetExecutionError_UT.cpp
        FGM_GetState_UT.cpp
        FGM_GetTransitionErrorCause_UT.cpp
        FGM_GetMachineFGStartupErrorCause_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupSocket.cpp
)

add_test(COMPONENT.FGM ${THIS_TEST_NAME})

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src//ara_exec_state_client/inc
        ${CMAKE_SOURCE_DIR}/deliverables/inc
)

set_tests_properties(COMPONENT.FGM
        PROPERTIES
        TIMEOUT 120)

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::UTILS
        PRIVATE EXM::FGM
        PRIVATE EXM::APW
        PRIVATE EXM::REP
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support)
