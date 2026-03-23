cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FV_APP_TEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(FV_APP_SOURCE_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(fv_app_driveupdater_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/api_drive.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog.cpp
)
target_include_directories(fv_app_driveupdater_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_DriveUpdater_Tests"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/api_drive_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/api_drive.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog.cpp
    LIBRARIES
        fv_app_driveupdater_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_DriveUpdater_Tests)