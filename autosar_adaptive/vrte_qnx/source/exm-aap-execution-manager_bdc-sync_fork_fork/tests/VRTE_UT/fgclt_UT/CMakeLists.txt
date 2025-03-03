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
    FGCLT_StateClient_UT.cpp
    FuncGroupClient_UT.cpp
    FuncGroupClientRequestHandler_UT.cpp
    FuncGroupClientResponseHandler_UT.cpp
    FuncGroupJob_UT.cpp
    VersionInfo_UT.cpp
    ${EM_APPL}/deliverables/src/function_group_client/src/FuncGroupClientRequestHandler.cpp
    ${EM_APPL}/deliverables/src/function_group_client/src/FuncGroupClientResponseHandler.cpp
)
target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_client/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/state_client/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ses_reporter/inc
)
target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::UTILS
    PRIVATE EXM::FGCLT
    PRIVATE EXM::TEST_FCT_REPLACEMENT

    PRIVATE EXM::ARA_EXEC_STATE_CLIENT_SHARED
    PRIVATE ${GTEST_LIBS}
    PRIVATE test_support)