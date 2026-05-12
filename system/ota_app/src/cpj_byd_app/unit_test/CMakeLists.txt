cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CPJ_BYD_APP_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(CPJ_BYD_APP_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(cpj_byd_app_diagprovider_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagprovider.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
)
target_include_directories(cpj_byd_app_diagprovider_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/stub
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/inc
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_DiagProvider_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagprovider_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagprovider.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
    LIBRARIES
        cpj_byd_app_diagprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_DiagProvider_unittest)

add_library(cpj_byd_app_bootchainprovider_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
)
target_include_directories(cpj_byd_app_bootchainprovider_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/BootChainProvider/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_BootChainProvider_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
    LIBRARIES
        cpj_byd_app_bootchainprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_BootChainProvider_unittest)

# --- FunctionManager (all files now in SOURCES_UNDER_TEST with COCO annotations for dead code) ---

add_library(cpj_byd_app_functionmanager_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/statemachine.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionbase.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionmanager.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkginfo.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcsync.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funccampaign.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcidle.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/datamgr.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcdownload.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
)
target_include_directories(cpj_byd_app_functionmanager_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/fm_stub
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/inc
)
target_compile_definitions(cpj_byd_app_functionmanager_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_FunctionManager_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/statemachine_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/functionbase_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/functionmanager_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/pkginfo_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcsync_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funccampaign_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcidle_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphases_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcdownload_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/statemachine.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionbase.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionmanager.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkginfo.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcsync.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funccampaign.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcidle.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/datamgr.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcdownload.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
    LIBRARIES
        cpj_byd_app_functionmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_FunctionManager_unittest)

# --- StmRequester ---

add_library(cpj_byd_app_stmrequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/StmRequester/src/stmrequester.cpp
)
target_include_directories(cpj_byd_app_stmrequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/StmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_StmRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/StmRequester/src/stmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/StmRequester/src/stmrequester.cpp
    LIBRARIES
        cpj_byd_app_stmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_StmRequester_unittest)

# --- SecRequester ---

add_library(cpj_byd_app_secrequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/SecRequester.cpp
)
target_include_directories(cpj_byd_app_secrequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_SecRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/SecRequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/SecRequester.cpp
    LIBRARIES
        cpj_byd_app_secrequester_ut_test
        int::unittest_settings
        z
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_SecRequester_unittest)

# --- SecRequester Security (decrypt + signatureverify) ---

add_library(cpj_byd_app_security_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
)
target_include_directories(cpj_byd_app_security_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_SecRequester_Security_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_decrypt_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_verify_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/SecRequester/src/crypto_stubs.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
    LIBRARIES
        cpj_byd_app_security_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_SecRequester_Security_unittest)

# --- McuCanFlash ---
add_library(cpj_byd_app_mcucanflash_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
)
target_include_directories(cpj_byd_app_mcucanflash_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/stub
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_McuCanFlash_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash_unittest.cpp
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/ipc_stubs.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
    LIBRARIES
        cpj_byd_app_mcucanflash_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_McuCanFlash_unittest)

# --- UcmmRequester ---

add_library(cpj_byd_app_ucmmrequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
)
target_include_directories(cpj_byd_app_ucmmrequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/UcmmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_UcmmRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
    LIBRARIES
        cpj_byd_app_ucmmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_UcmmRequester_unittest)

# --- VdaRequester ---

add_library(cpj_byd_app_vdarequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VdaRequester/src/vdarequester.cpp
)
target_include_directories(cpj_byd_app_vdarequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VdaRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_VdaRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VdaRequester/src/vdarequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VdaRequester/src/vdarequester.cpp
    LIBRARIES
        cpj_byd_app_vdarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_VdaRequester_unittest)

# --- VehicleDataRequester ---

add_library(cpj_byd_app_vehicledatarequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
)
target_include_directories(cpj_byd_app_vehicledatarequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VehicleDataRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_VehicleDataRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
    LIBRARIES
        cpj_byd_app_vehicledatarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_VehicleDataRequester_unittest)

# --- VsmRequester ---

add_library(cpj_byd_app_vsmrequester_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester.cpp
)
target_include_directories(cpj_byd_app_vsmrequester_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VsmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Components_VsmRequester_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester.cpp
    LIBRARIES
        cpj_byd_app_vsmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Components_VsmRequester_unittest)

# --- Executable / ComponentsManager ---

add_library(cpj_byd_app_componentsmanager_ut_test STATIC
    ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Executable/src/componentsmanager.cpp
)
target_include_directories(cpj_byd_app_componentsmanager_ut_test
    PUBLIC
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Executable/src/stub
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Executable/src
)

add_gtest_rabbit(
    NAME "ota_app_CpjByd_OtaClient_Executable_ComponentsManager_unittest"
    TEST_SOURCES
        ${CPJ_BYD_APP_UT_ROOT}/otaclient/Executable/src/componentsmanager_unittest.cpp
    SOURCES_UNDER_TEST
        ${CPJ_BYD_APP_SRC_ROOT}/otaclient/Executable/src/componentsmanager.cpp
    LIBRARIES
        cpj_byd_app_componentsmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_CpjByd_OtaClient_Executable_ComponentsManager_unittest)
