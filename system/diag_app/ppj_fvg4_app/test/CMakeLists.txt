cmake_minimum_required(VERSION 3.21)

if(NOT DEFINED REPO_ROOT_DIR)
    get_filename_component(REPO_ROOT_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../.." ABSOLUTE)
endif()

add_library(diag_app_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
)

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
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_read.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_read.cpp
    LIBRARIES
        diag_app_test
        int::unittest_settings
    GMOCK
)

add_library(diag_app_mcu_service_handlers_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_mcu_service_handlers.cpp
)
target_compile_features(diag_app_test PUBLIC cxx_std_17)

target_include_directories(diag_app_mcu_service_handlers_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)
target_compile_definitions(diag_app_mcu_service_handlers_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppMcuServiceHandlersTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_mcu_service_handlers_test.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_mcu_service_handlers.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_mcu_service_handlers.cpp
    LIBRARIES
        diag_app_mcu_service_handlers_test_lib
        int::unittest_settings
    GMOCK
)

target_compile_features(DiagAppTest PRIVATE cxx_std_17)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppMcuServiceHandlersTest)

add_library(diag_app_mcu_generic_receiver_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_mcu_generic_receiver.cpp
)

target_include_directories(diag_app_mcu_generic_receiver_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)
target_compile_definitions(diag_app_mcu_generic_receiver_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppMcuGenericReceiverTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_mcu_generic_receiver_test.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_mcu_generic_receiver.cpp
    LIBRARIES
        diag_app_mcu_generic_receiver_test_lib
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppMcuGenericReceiverTest)