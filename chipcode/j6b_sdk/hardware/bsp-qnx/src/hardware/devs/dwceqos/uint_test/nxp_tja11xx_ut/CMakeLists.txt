cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TJA11XX_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(TJA11XX_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(tja11xx_ut_test STATIC
    ${TJA11XX_SRC_ROOT}/../nxp_tja11xx.c
    ${TJA11XX_UT_ROOT}/mock_nxp_tja11xx.cpp
)
target_include_directories(tja11xx_ut_test
    PUBLIC
        ${TJA11XX_SRC_ROOT/..}
)

add_gtest_rabbit(
    NAME "TJA11XX_Tests"
    TEST_SOURCES
        ${TJA11XX_UT_ROOT}/nxp_tja11xx_unittest.cpp
    SOURCES_UNDER_TEST
        ${TJA11XX_SRC_ROOT}/../nxp_tja11xx.c
    LIBRARIES
        tja11xx_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests TJA11XX_Tests)
add_definitions(-DUNIT_TEST)