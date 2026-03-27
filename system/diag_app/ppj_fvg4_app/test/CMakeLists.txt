cmake_minimum_required(VERSION 3.21)

add_library(diag_app_test STATIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x85/diag_app_controldtcsetting.cpp
)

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
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_controldtcsetting_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.h
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../0x85/diag_app_controldtcsetting.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x85/diag_app_controldtcsetting.cpp
    LIBRARIES
        diag_app_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)
