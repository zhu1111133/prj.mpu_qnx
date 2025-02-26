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
		FGM_SetState_UT.cpp
                FGM_AppInstanceController_UT.cpp
                FGM_FuncGroup_UT.cpp
                FGM_FuncGroupContainer_UT.cpp
                FGM_GetExecutionError_UT.cpp
                FGM_GetState_UT.cpp
                FGM_GetTransitionErrorCause_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
                )

add_test(COMPONENT.FGM ${THIS_TEST_NAME})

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
