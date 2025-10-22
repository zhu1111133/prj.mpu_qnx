cmake_minimum_required(VERSION 3.21)

add_library(diag_app_test STATIC ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp)
target_include_directories(diag_app_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

add_gtest_rabbit(
    NAME "DiagAppTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_read_test.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.h
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.cpp
    LIBRARIES
        diag_app_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)
