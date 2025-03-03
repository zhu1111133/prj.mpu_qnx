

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

target_include_directories(dummy_mocks BEFORE PRIVATE ${EM_APPL}/deliverables/src/prd_base/inc)
target_include_directories(function_replacement BEFORE PRIVATE ${EM_APPL}/deliverables/src/prd_base/inc)
target_include_directories(test_common BEFORE PRIVATE ${EM_APPL}/deliverables/src/prd_base/inc)

add_subdirectory(exm_config_test)
add_subdirectory(mock_libs)

# add_subdirectory(aralogmock_example_UT)
if(TARGET exm_state_client)
    install(FILES mocks/Mock_IExecutionClientExt.hpp DESTINATION share/include COMPONENT exm_state_client)
endif()