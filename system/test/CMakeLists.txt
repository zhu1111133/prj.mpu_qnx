cmake_minimum_required(VERSION 3.16)
project(system_test)


add_library(diag_app_read
    ${CMAKE_SOURCE_DIR}/system/diag_app/diag_app_read.cpp
)
target_include_directories(diag_app_read PUBLIC ${CMAKE_SOURCE_DIR}/system/diag_app)

add_gtest(
    NAME diag_app_read_unittest
    TEST_SOURCES
        ${CMAKE_SOURCE_DIR}/system/test/diag_app_read_test.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_SOURCE_DIR}/system/diag_app/diag_app_read.cpp
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/system/diag_app
        ${CMAKE_SOURCE_DIR}/system
    LIBRARIES
        diag_app_read
        GTest::gtest
        GTest::gtest_main
    BUILD_ONLY OFF
)
