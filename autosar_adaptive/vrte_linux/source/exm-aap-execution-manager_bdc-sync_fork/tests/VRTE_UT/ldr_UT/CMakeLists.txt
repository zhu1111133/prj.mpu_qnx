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
                LDR_Instance_UT.cpp
                LDR_StateMachine_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/Instance.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/LoaderDependency.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/StateMachine.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::LDR
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE ${GTEST_LIBS}
    PRIVATE test_support)
