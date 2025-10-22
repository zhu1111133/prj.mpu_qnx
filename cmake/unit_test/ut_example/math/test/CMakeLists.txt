cmake_minimum_required(VERSION 3.21)

add_library(ut_example_math_test STATIC ${CMAKE_CURRENT_SOURCE_DIR}/../src/math.cpp)
target_include_directories(ut_example_math_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../inc
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

add_gtest_rabbit(
    NAME "MathTests"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/math_test.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../inc/math.hpp
        ${CMAKE_CURRENT_LIST_DIR}/../src/math.cpp
    LIBRARIES
        ut_example_math_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests MathTests)
