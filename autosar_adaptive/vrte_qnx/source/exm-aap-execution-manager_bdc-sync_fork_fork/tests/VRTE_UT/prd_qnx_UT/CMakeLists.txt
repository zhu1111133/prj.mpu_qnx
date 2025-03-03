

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
    ProcessDriverQNX_UT.cpp
    ProcessLimitDriverQNX_UT.cpp
    ResourceGroupMgmtQNX_UT.cpp
    RobustCallQNX_UT.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessDriver.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessLimitDriver.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/prd_qnx/src/ResourceGroupMgmt.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/prd_qnx/inc
    ${EM_APPL}/deliverables/src/fds/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/tests/common/mocks
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/log/inc
    ${EM_APPL}/deliverables/src/process_state_notifier/inc
    ${EM_APPL}/deliverables/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::PRD_BASE
    PRIVATE EXM::PRD
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support
    PRIVATE secpol)
