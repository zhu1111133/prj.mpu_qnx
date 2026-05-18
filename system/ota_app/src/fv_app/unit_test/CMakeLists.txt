cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED REPO_ROOT_DIR OR REPO_ROOT_DIR STREQUAL "")
    set(REPO_ROOT_DIR "${CMAKE_SOURCE_DIR}")
endif()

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
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/DriveUpdater/inc
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_DriveUpdater_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/api_drive_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate_test_stubs.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdate_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/driveupdaterprovider_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/DriveUpdater/src/printremotelog_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/DriveUpdater/src/api_drive.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/DriveUpdater/src/driveupdate.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/DriveUpdater/src/driveupdaterprovider.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/DriveUpdater/src/printremotelog.cpp
    LIBRARIES
        fv_app_driveupdater_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_DriveUpdater_unittest)

add_library(fv_app_pkgfunctionmanager_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionbase.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/funcidle.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/functionmanager.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkginfo.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgInfoTar.cpp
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
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_PkgFunctionManager_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgfunctionmanager_test_pkgmgr_stub.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/functionbase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/funcidle_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/functionmanager_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkginfo_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgInfoTar_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/funccampaign_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasebase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseupdating_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecancel_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasecheck_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphasereverting_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/campaignphaseswp_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/functionbase.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/funcidle.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/functionmanager.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/pkginfo.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/pkgInfoTar.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/funccampaign.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphasebase.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphaseupdating.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphaseactivating.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphasecancel.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphasecheck.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphasereverting.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/campaignphaseswp.cpp
    LIBRARIES
        fv_app_pkgfunctionmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_PkgFunctionManager_unittest)

add_library(fv_app_pkgmgr_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgmgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
)
target_include_directories(fv_app_pkgmgr_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
        ${FV_APP_SOURCE_ROOT}/Ucm/Components/PkgFunctionManager/inc
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Components_PkgMgr_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/pkgmgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/datamgr_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/pkgmgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/PkgFunctionManager/src/datamgr.cpp
    LIBRARIES
        fv_app_pkgmgr_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_PkgMgr_unittest)

add_library(fv_app_executable_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Executable/src/componentsmanager.cpp
)
target_include_directories(fv_app_executable_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Executable_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/componentsmanager_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Executable/src/componentsmanager.cpp
    LIBRARIES
        fv_app_executable_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Executable_unittest)

add_library(fv_app_exe_pkgmanager_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucm/Executable/src/Exe_PkgManager.cpp
)
target_include_directories(fv_app_exe_pkgmanager_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/exe_stub
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/exe_stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_options(fv_app_exe_pkgmanager_ut_test
    PRIVATE
    -fkeep-inline-functions
        -include
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/exe_stub/exe_types.hpp
)
target_compile_definitions(fv_app_exe_pkgmanager_ut_test
    PRIVATE
        main=Exe_PkgManager_main
        COMPONENTSMANAGER_HPP
        sleep=exe_stub_sleep
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucm_Executable_ExePkgManager_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Executable/src/Exe_PkgManager_main_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Executable/src/Exe_PkgManager.cpp
    LIBRARIES
        fv_app_exe_pkgmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Executable_ExePkgManager_unittest)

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
    NAME "ota_app_FvApp_Ucm_Components_UcmProvider_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucm/Components/UcmProvider/src/ucmprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucm/Components/UcmProvider/src/ucmprovider.cpp
    LIBRARIES
        fv_app_ucmprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucm_Components_UcmProvider_unittest)

add_library(fv_app_ucmmprovider_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmmProvider/src/ucmmprovider.cpp
)
target_include_directories(fv_app_ucmmprovider_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/stub
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_ucmmprovider_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_UcmmProvider_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmmProvider/src/ucmmprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/UcmmProvider/src/ucmmprovider.cpp
    LIBRARIES
        fv_app_ucmmprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_UcmmProvider_unittest)

add_library(fv_app_ucmRequester_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmRequester/src/proxymanager.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmRequester/src/ucmrequester.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/UcmRequester/src/ucmrequestermanager.cpp
)
target_include_directories(fv_app_ucmRequester_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/stub
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_UcmRequester_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/proxymanager_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/ucmrequester_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/ucmrequestermanager_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/UcmRequester/src/ucmrequester_test_globals.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/UcmRequester/src/proxymanager.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/UcmRequester/src/ucmrequester.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/UcmRequester/src/ucmrequestermanager.cpp
    LIBRARIES
        fv_app_ucmRequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_UcmRequester_unittest)

add_library(fv_app_vdaprovider_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VdaProvider/src/vdaprovider.cpp
)
target_include_directories(fv_app_vdaprovider_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VdaProvider/src/stub
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VdaProvider/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_vdaprovider_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VdaProvider_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VdaProvider/src/vdaprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VdaProvider/src/vdaprovider.cpp
    LIBRARIES
        fv_app_vdaprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VdaProvider_unittest)

add_library(fv_app_vsmprovider_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VsmProvider/src/vsmprovider.cpp
)
target_include_directories(fv_app_vsmprovider_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VsmProvider/src/stub
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VsmProvider/src/stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VsmProvider_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VsmProvider/src/vsmprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VsmProvider/src/vsmprovider.cpp
    LIBRARIES
        fv_app_vsmprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VsmProvider_unittest)


add_library(fv_app_vpkgfunctionmanager_campaign_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/functionbase.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funcidle.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funchistory.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funccampaign.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasebase.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphaseactivate.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasecancel.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasefinish.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphaseswp.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasevp.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/transfermgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/vehiclepackage.cpp
    # Support sources required by VPkg, but excluded from this target's coverage filter.
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/manifestparser.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/jsonstore.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/datamgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_campaign_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_vpkgfunctionmanager_campaign_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Campaign_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/functionmanager_stubs.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/functionbase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funcidle_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funchistory_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/funccampaign_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasebase_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphaseactivate_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasecancel_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasefinish_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphaseswp_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/campaignphasevp_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/transfermgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/vehiclepackage_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/functionbase.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/funcidle.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/funchistory.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/funccampaign.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphasebase.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphaseactivate.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphasecancel.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphasefinish.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphaseswp.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/campaignphasevp.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/transfermgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/vehiclepackage.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_campaign_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Campaign_unittest)

add_library(fv_app_vpkgfunctionmanager_manifestparser_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/manifestparser.cpp
    # Support sources required by ManifestParser, but covered by their own targets.
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/jsonstore.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_manifestparser_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_vpkgfunctionmanager_manifestparser_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_ManifestParser_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/manifestparser_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/manifestparser.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_manifestparser_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_ManifestParser_unittest)

add_library(fv_app_vpkgfunctionmanager_jsonstore_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/jsonstore.cpp
    # Support source required by JsonStorer singleton storage.
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_jsonstore_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_vpkgfunctionmanager_jsonstore_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_JsonStore_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/jsonstore_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/jsonstore.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_jsonstore_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_JsonStore_unittest)

add_library(fv_app_vpkgfunctionmanager_dataconfig_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/datamgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_dataconfig_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_definitions(fv_app_vpkgfunctionmanager_dataconfig_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_DataConfig_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/datamgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/configstorer_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/datamgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_dataconfig_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_DataConfig_unittest)

add_library(fv_app_vpkgfunctionmanager_mgr_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/pkgmgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stepmgr.cpp
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/submgr.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_mgr_ut_test
    PUBLIC
        ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/inc
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Manager_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/pkgmgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stepmgr_unittest.cpp
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/submgr_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/pkgmgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/stepmgr.cpp
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/submgr.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_mgr_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Manager_unittest)

add_library(fv_app_vpkgfunctionmanager_fm_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Components/VpkgFunctionManager/src/functionmanager.cpp
)
target_include_directories(fv_app_vpkgfunctionmanager_fm_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_FuncMgr_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Components/VpkgFunctionManager/src/functionmanager_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Components/VpkgFunctionManager/src/functionmanager.cpp
    LIBRARIES
        fv_app_vpkgfunctionmanager_fm_ut_test
        fv_app_vpkgfunctionmanager_campaign_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_FuncMgr_unittest)

add_library(fv_app_ucmm_executable_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Executable/src/componentsmanager.cpp
)
target_include_directories(fv_app_ucmm_executable_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/stub
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
        ${FV_APP_SOURCE_ROOT}/Ucmm/Executable/src
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Executable_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/componentsmanager_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Executable/src/componentsmanager.cpp
    LIBRARIES
        fv_app_ucmm_executable_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Executable_unittest)

add_library(fv_app_exe_vpkgmanager_ut_test STATIC
    ${FV_APP_SOURCE_ROOT}/Ucmm/Executable/src/Exe_VpkgManager.cpp
)
target_include_directories(fv_app_exe_vpkgmanager_ut_test
    PUBLIC
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/exe_stub
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/exe_stub/ara
        ${FV_APP_TEST_ROOT}/Ucm/Components/PkgFunctionManager/src/stub
)
target_compile_options(fv_app_exe_vpkgmanager_ut_test
    PRIVATE
        -include
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/exe_stub/exe_types.hpp
)
target_compile_definitions(fv_app_exe_vpkgmanager_ut_test
    PRIVATE
        main=Exe_VpkgManager_main
        COMPONENTSMANAGER_HPP
        sleep=exe_stub_sleep
)

add_gtest_rabbit(
    NAME "ota_app_FvApp_Ucmm_Executable_ExeVpkgManager_unittest"
    TEST_SOURCES
        ${FV_APP_TEST_ROOT}/Ucmm/Executable/src/Exe_VpkgManager_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/ota_app/src/fv_app/Ucmm/Executable/src/Exe_VpkgManager.cpp
    LIBRARIES
        fv_app_exe_vpkgmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_FvApp_Ucmm_Executable_ExeVpkgManager_unittest)

if(TARGET test)
    add_dependencies(test
        ota_app_FvApp_Ucm_Components_DriveUpdater_unittest
        ota_app_FvApp_Ucm_Components_PkgFunctionManager_unittest
        ota_app_FvApp_Ucm_Components_PkgMgr_unittest
        ota_app_FvApp_Ucm_Components_UcmProvider_unittest
        ota_app_FvApp_Ucmm_Components_UcmmProvider_unittest
        ota_app_FvApp_Ucmm_Components_UcmRequester_unittest
        ota_app_FvApp_Ucmm_Components_VdaProvider_unittest
        ota_app_FvApp_Ucmm_Components_VsmProvider_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Campaign_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_ManifestParser_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_JsonStore_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_DataConfig_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_Manager_unittest
        ota_app_FvApp_Ucmm_Components_VpkgFunctionManager_FuncMgr_unittest
        ota_app_FvApp_Ucm_Executable_unittest
        ota_app_FvApp_Ucm_Executable_ExePkgManager_unittest
        ota_app_FvApp_Ucmm_Executable_unittest
        ota_app_FvApp_Ucmm_Executable_ExeVpkgManager_unittest
    )
endif()
