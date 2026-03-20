cmake_minimum_required(VERSION 3.21)

set(FV_APP_TEST_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(FV_APP_SOURCE_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(fv_app_driveupdater_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/api_drive.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/driveupdaterprovider.cpp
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
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate_test_stubs.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdaterprovider_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/api_drive.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/driveupdaterprovider.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog.cpp
    LIBRARIES
        fv_app_driveupdater_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_DriveUpdater_Tests)

add_library(fv_app_pkgfunctionmanager_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionbase.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/funcidle.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionmanager.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkginfo.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgInfoTar.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgmgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/funccampaign.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasebase.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseupdating.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecancel.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecheck.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasereverting.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseswp.cpp
)
target_include_directories(fv_app_pkgfunctionmanager_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/inc
    ${FV_APP_SOURCE_ROOT}/../utils/app
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_PkgFunctionManager_Tests"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/functionbase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/funcidle_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/functionmanager_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkginfo_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgInfoTar_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgmgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/funccampaign_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasebase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseupdating_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecancel_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecheck_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasereverting_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseswp_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionbase.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/funcidle.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionmanager.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkginfo.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgInfoTar.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgmgr.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/funccampaign.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasebase.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseupdating.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecancel.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecheck.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasereverting.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseswp.cpp
    LIBRARIES
        fv_app_pkgfunctionmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_PkgFunctionManager_Tests)

add_library(fv_app_ucmprovider_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/UcmProvider/src/ucmprovider.cpp
)
target_include_directories(fv_app_ucmprovider_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Components/UcmProvider/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/UcmProvider/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/UcmProvider/inc
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_UcmProvider_Tests"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/UcmProvider/src/ucmprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/UcmProvider/src/ucmprovider.cpp
    LIBRARIES
        fv_app_ucmprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_UcmProvider_Tests)

add_library(fv_app_ucmmprovider_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmmProvider/src/ucmmprovider.cpp
)
target_include_directories(fv_app_ucmmprovider_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/stub
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_UcmmProvider_Tests"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/ucmmprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmmProvider/src/ucmmprovider.cpp
    LIBRARIES
        fv_app_ucmmprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_UcmmProvider_Tests)

add_library(fv_app_executable_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Executable/src/componentsmanager.cpp
)
target_include_directories(fv_app_executable_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Executable_Tests"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/componentsmanager_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/Exe_PkgManager_unittest.cpp
    SOURCES_UNDER_TEST
        ${FV_APP_SOURCE_ROOT}/Ucm/Executable/src/componentsmanager.cpp
        ${FV_APP_SOURCE_ROOT}/Ucm/Executable/src/Exe_PkgManager.cpp
    LIBRARIES
        fv_app_executable_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Executable_Tests)

if(TARGET test)
    add_dependencies(test
        ota_app_FvApp_Ucm_Components_DriveUpdater_Tests
        ota_app_FvApp_Ucm_Components_PkgFunctionManager_Tests
        ota_app_FvApp_Ucm_Components_UcmProvider_Tests
        ota_app_FvApp_Ucmm_Components_UcmmProvider_Tests
        ota_app_FvApp_Ucm_Executable_Tests
    )
endif()