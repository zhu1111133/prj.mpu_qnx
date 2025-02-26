#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                FuncGroupController_UT.cpp
                FuncGroupRequest_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/FuncGroupMessage.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/SetStateRequestMsg.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/GetStateRequestMsg.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/StateResponseMsg.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequest.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequestContainer.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
                )

add_test(COMPONENT.FGCTRL ${THIS_TEST_NAME})

set_tests_properties(COMPONENT.FGCTRL
        PROPERTIES
        TIMEOUT 120)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FGCHNL
    PRIVATE EXM::FGCTRL
    PRIVATE EXM::FGM
    PRIVATE EXM::UTILS
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT)
