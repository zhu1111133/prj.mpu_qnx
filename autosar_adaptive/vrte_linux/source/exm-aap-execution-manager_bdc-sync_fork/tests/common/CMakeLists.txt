# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

# test_common library
add_library(test_common
    ErrorMonitor.cpp
    ErrorReporter.cpp
)

# function_replacement library
add_library(function_replacement

    function_replacement/CondVar.cpp
    function_replacement/Fcntl.cpp
    function_replacement/Mutex.cpp
    function_replacement/Pipe.cpp
    function_replacement/Process.cpp
    function_replacement/RLimit.cpp
    function_replacement/Signal.cpp
    function_replacement/Sched.cpp
    function_replacement/Stdio.cpp
    $<$<STREQUAL:${TARGET},QNX>:function_replacement/SchedCtl.cpp>
    function_replacement/SysConf.cpp
    function_replacement/Thread.cpp
    function_replacement/Time.cpp
    function_replacement/Unistd.cpp
    function_replacement/Wait.cpp
)

target_link_libraries(test_common
    ${GTEST_LIBS})

set_target_properties(test_common PROPERTIES POSITION_INDEPENDENT_CODE TRUE)
set_target_properties(function_replacement PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_include_directories(test_common PUBLIC .)
target_include_directories(test_common PUBLIC ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(test_common PUBLIC ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(test_common PUBLIC ${EM_APPL}/deliverables/src/log/inc)
target_include_directories(test_common PUBLIC ${EM_APPL}/deliverables/inc)
target_include_directories(test_common PUBLIC ${CMAKE_SOURCE_DIR}/deliverables/inc/R2111)

target_include_directories(function_replacement PUBLIC .)
target_include_directories(function_replacement PUBLIC ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(function_replacement PUBLIC ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(function_replacement PUBLIC ${CMAKE_SOURCE_DIR}/deliverables/inc/R2111)

add_library(EXM::TEST_COMMON ALIAS test_common)
add_library(EXM::TEST_FCT_REPLACEMENT ALIAS function_replacement)

# security_policy_library
if(${TARGET} STREQUAL "QNX")
    add_library(security_policy SecurityPolicy.cpp)
    target_link_libraries(security_policy EXM::UTILS secpol)
    set_property(TARGET security_policy PROPERTY POSITION_INDEPENDENT_CODE True)
    add_library(EXM::TEST_SECPOL_IMPL ALIAS security_policy)
    target_include_directories(security_policy PUBLIC .)
else()
    target_link_libraries(test_common dl)
    target_link_libraries(function_replacement dl)
endif()

# dummy_mocks library
add_library(dummy_mocks
    DummyMocks.cpp)

target_include_directories(dummy_mocks PUBLIC ${EM_APPL}/deliverables/inc
    ${EM_APPL}/deliverables/inc/${AR_VERSION})

if(${AR_VERSION} STREQUAL "R1810")
# No R1810-specific mocks currently
elseif(${AR_VERSION} STREQUAL "R1911")
    target_include_directories(dummy_mocks PUBLIC $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>)
endif()

add_subdirectory(exm_config_test)
add_subdirectory(mock_libs)

# add_subdirectory(aralogmock_example_UT)
if(TARGET exm_state_client)
    install(FILES mocks/Mock_IExecutionClient_R1911.hpp DESTINATION share/include COMPONENT exm_state_client)
    install(FILES mocks/Mock_IStateClient_R2011.hpp DESTINATION share/include COMPONENT exm_state_client)
    install(FILES mocks/Mock_IExecutionClientExt.hpp DESTINATION share/include COMPONENT exm_state_client)
endif()