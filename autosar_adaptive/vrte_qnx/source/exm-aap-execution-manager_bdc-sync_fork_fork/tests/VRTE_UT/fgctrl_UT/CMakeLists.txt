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
        FuncGroupController_UT.cpp
        FuncGroupRequest_UT.cpp
        FuncGroupRequestContainer_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequest.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequestContainer.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
)

add_test(COMPONENT.FGCTRL ${THIS_TEST_NAME})

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${CMAKE_SOURCE_DIR}/deliverables/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/machine_state_manager/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/log/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_notifier/inc
)

set_tests_properties(COMPONENT.FGCTRL
        PROPERTIES
        TIMEOUT 120)

target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::FGCTRL
        PRIVATE EXM::FGM
        PRIVATE EXM::UTILS
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::TEST_SUPPORT)
