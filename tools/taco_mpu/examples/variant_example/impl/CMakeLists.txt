cmake_minimum_required(VERSION 3.21)

add_library(ut_example STATIC ${CMAKE_CURRENT_LIST_DIR}/src/example.cpp)

add_gtest_rabbit(
    NAME "UT_EXAMPLE"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/test/example_ut.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/src/example.cpp
    LIBRARIES
        ut_example
        GTest::gtest
        GTest::gtest_main
)
