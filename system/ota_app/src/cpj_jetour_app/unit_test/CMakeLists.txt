cmake_minimum_required(VERSION 3.21)

set(CPJ_JETOUR_APP_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(CPJ_JETOUR_APP_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(cpj_jetour_app_diagprovider_ut_test STATIC
    ${CPJ_JETOUR_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
    ${CPJ_JETOUR_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
)
target_include_directories(cpj_jetour_app_diagprovider_ut_test
    PUBLIC
        ${CPJ_JETOUR_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/stub
        ${CPJ_JETOUR_APP_SRC_ROOT}/otaclient/Components/DiagProvider/inc
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_DiagProvider_Tests"
    TEST_SOURCES
        ${CPJ_JETOUR_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck_unittest.cpp
        ${CPJ_JETOUR_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_JETOUR_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
        ${CPJ_JETOUR_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
    LIBRARIES
        cpj_jetour_app_diagprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_DiagProvider_Tests)