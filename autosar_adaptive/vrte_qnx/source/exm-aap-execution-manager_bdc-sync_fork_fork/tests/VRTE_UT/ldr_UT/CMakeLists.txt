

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
    LDR_Instance_UT.cpp
    LDR_StateMachine_UT.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/Instance.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/LoaderDependency.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/src/StateMachine.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/inc
)
target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::LDR
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE ${GTEST_LIBS}
    PRIVATE test_support)
