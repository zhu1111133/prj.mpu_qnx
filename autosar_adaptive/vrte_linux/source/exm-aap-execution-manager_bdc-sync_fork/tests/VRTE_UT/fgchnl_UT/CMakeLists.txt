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
                FG_Channel_UT.cpp
                FG_Messages_UT.cpp
                FG_ManipulativeMessages_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/FuncGroupMessage.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/SetStateRequestMsg.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/GetStateRequestMsg.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_channel/src/StateResponseMsg.cpp
                )

add_test(COMPONENT.FGCHNL ${THIS_TEST_NAME})

set_tests_properties(COMPONENT.FGCHNL
        PROPERTIES
        TIMEOUT 120)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FGCHNL
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT)
