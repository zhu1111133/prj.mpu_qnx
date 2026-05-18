cmake_minimum_required(VERSION 3.21)

add_library(diag_app_test STATIC ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp)

# Make sure stub directory is included for both compilation and includes
target_include_directories(diag_app_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)
target_compile_definitions(diag_app_test PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_read_test.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_test_mocks.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.h
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.cpp
    LIBRARIES
        diag_app_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)

add_library(diag_app_mcu_service_handlers_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_mcu_service_handlers.cpp
)

target_include_directories(diag_app_mcu_service_handlers_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_compile_definitions(diag_app_mcu_service_handlers_test PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppMcuServiceHandlersTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_mcu_service_handlers_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_mcu_service_handlers.h
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_mcu_service_handlers.cpp
    LIBRARIES
        diag_app_mcu_service_handlers_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppMcuServiceHandlersTest)

add_library(diag_app_mcu_generic_receiver_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_mcu_generic_receiver.cpp
)

target_include_directories(diag_app_mcu_generic_receiver_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_compile_definitions(diag_app_mcu_generic_receiver_test PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppMcuGenericReceiverTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_mcu_generic_receiver_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_mcu_generic_receiver.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_ipc.h
    LIBRARIES
        diag_app_mcu_generic_receiver_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppMcuGenericReceiverTest)

add_library(diag_app_exe_ipc_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../Exe_Diag_App.cpp
)

target_include_directories(diag_app_exe_ipc_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x11
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x14
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x19
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x22
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x27
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x28
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x2F
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x85
    ${CMAKE_CURRENT_SOURCE_DIR}/../stm
    ${CMAKE_SOURCE_DIR}/system/security/unit_test/stub
)

target_compile_definitions(diag_app_exe_ipc_test PRIVATE SIOCGDRVSPEC=0x89F0 main=DiagAppExeMainForUnitTestOnly)
target_compile_options(diag_app_exe_ipc_test PRIVATE -include cstring)

add_gtest_rabbit(
    NAME "DiagAppExeIpcTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_exe_ipc_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../Exe_Diag_App.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_ipc.h
    LIBRARIES
        diag_app_exe_ipc_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppExeIpcTest)
