cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UTILS_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(UTILS_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(utils_utl_ut_test STATIC
    ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
    ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
    ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
)
target_include_directories(utils_utl_ut_test
    PUBLIC
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/debug
)

add_gtest_rabbit(
    NAME "ota_app_Utils_Utl_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/utl/stringhelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/sourcelocation_unittest.cpp
        ${UTILS_UT_ROOT}/utl/fileUtility_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
        ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
        ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_Utils_Utl_Tests)