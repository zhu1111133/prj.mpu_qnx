cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PHYTOOL_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(PHYTOOL_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(phytool_ut_test STATIC
    ${PHYTOOL_SRC_ROOT}/../phytool.c
    ${PHYTOOL_UT_ROOT}/mock_phytool.cpp
)
target_include_directories(phytool_ut_test
    PUBLIC
        ${PHYTOOL_SRC_ROOT/..}
)

add_gtest_rabbit(
    NAME "Phytool_Tests"
    TEST_SOURCES
        ${PHYTOOL_UT_ROOT}/phytool_unittest.cpp
    SOURCES_UNDER_TEST
        ${PHYTOOL_SRC_ROOT}/../phytool.c
    LIBRARIES
        phytool_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests Phytool_Tests)
add_definitions(-DUNIT_TEST)