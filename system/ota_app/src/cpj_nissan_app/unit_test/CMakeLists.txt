cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(ppj_fvg4_app_diagprovider_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagprovider.cpp
    ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
)
target_include_directories(ppj_fvg4_app_diagprovider_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/stub
        ${SRC_ROOT}/otaclient/Components/DiagProvider/inc
        ${SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_DiagProvider_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagprovider_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid_unittest.cpp
        ${UT_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagprovider.cpp
        ${SRC_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
    LIBRARIES
        ppj_fvg4_app_diagprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_DiagProvider_unittest)

add_library(ppj_fvg4_app_bootchainprovider_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
)
target_include_directories(ppj_fvg4_app_bootchainprovider_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/BootChainProvider/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_BootChainProvider_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
    LIBRARIES
        ppj_fvg4_app_bootchainprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_BootChainProvider_unittest)

# --- FunctionManager (all files now in SOURCES_UNDER_TEST with COCO annotations for dead code) ---

add_library(ppj_fvg4_app_functionmanager_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/statemachine.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/functionbase.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/functionmanager.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkginfo.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcsync.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funccampaign.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcidle.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/datamgr.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcdownload.cpp
    ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
)
target_include_directories(ppj_fvg4_app_functionmanager_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/fm_stub
        ${SRC_ROOT}/otaclient/Components/FunctionManager/inc
)
target_compile_definitions(ppj_fvg4_app_functionmanager_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_FunctionManager_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/statemachine_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/functionbase_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/functionmanager_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/pkginfo_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/funcsync_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/funccampaign_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/funcidle_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphases_unittest.cpp
        ${UT_ROOT}/otaclient/Components/FunctionManager/src/funcdownload_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/statemachine.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/functionbase.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/functionmanager.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkginfo.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcsync.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funccampaign.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcidle.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/datamgr.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/funcdownload.cpp
        ${SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
    LIBRARIES
        ppj_fvg4_app_functionmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_FunctionManager_unittest)

# --- StmRequester ---

add_library(ppj_fvg4_app_stmrequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/StmRequester/src/stmrequester.cpp
)
target_include_directories(ppj_fvg4_app_stmrequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/StmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_StmRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/StmRequester/src/stmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/StmRequester/src/stmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_stmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_StmRequester_unittest)

# --- SecRequester ---

add_library(ppj_fvg4_app_secrequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/SecRequester/src/SecRequester.cpp
)
target_include_directories(ppj_fvg4_app_secrequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/SecRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_SecRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/SecRequester/src/SecRequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/SecRequester/src/SecRequester.cpp
    LIBRARIES
        ppj_fvg4_app_secrequester_ut_test
        int::unittest_settings
        z
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_SecRequester_unittest)

# --- SecRequester Security (decrypt + signatureverify) ---

add_library(ppj_fvg4_app_security_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
    ${SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
)
target_include_directories(ppj_fvg4_app_security_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/SecRequester/src/security_stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_SecRequester_Security_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/SecRequester/src/security_decrypt_unittest.cpp
        ${UT_ROOT}/otaclient/Components/SecRequester/src/security_verify_unittest.cpp
        ${UT_ROOT}/otaclient/Components/SecRequester/src/crypto_stubs.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
        ${SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
    LIBRARIES
        ppj_fvg4_app_security_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_SecRequester_Security_unittest)

# --- McuCanFlash ---
add_library(ppj_fvg4_app_mcucanflash_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
)
target_include_directories(ppj_fvg4_app_mcucanflash_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/McuCanFlash/src/stub
        ${SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_McuCanFlash_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash_unittest.cpp
        ${UT_ROOT}/otaclient/Components/McuCanFlash/src/ipc_stubs.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
    LIBRARIES
        ppj_fvg4_app_mcucanflash_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_McuCanFlash_unittest)

# --- UcmmRequester ---

add_library(ppj_fvg4_app_ucmmrequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
)
target_include_directories(ppj_fvg4_app_ucmmrequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/UcmmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_UcmmRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_ucmmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_UcmmRequester_unittest)

# --- VdaRequester ---

add_library(ppj_fvg4_app_vdarequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/VdaRequester/src/vdarequester.cpp
)
target_include_directories(ppj_fvg4_app_vdarequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/VdaRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VdaRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/VdaRequester/src/vdarequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/VdaRequester/src/vdarequester.cpp
    LIBRARIES
        ppj_fvg4_app_vdarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VdaRequester_unittest)

# --- VehicleDataRequester ---

add_library(ppj_fvg4_app_vehicledatarequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
)
target_include_directories(ppj_fvg4_app_vehicledatarequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/VehicleDataRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VehicleDataRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
    LIBRARIES
        ppj_fvg4_app_vehicledatarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VehicleDataRequester_unittest)

# --- VsmRequester ---

add_library(ppj_fvg4_app_vsmrequester_ut_test STATIC
    ${SRC_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester.cpp
)
target_include_directories(ppj_fvg4_app_vsmrequester_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Components/VsmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VsmRequester_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_vsmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VsmRequester_unittest)

# --- Executable / ComponentsManager ---

add_library(ppj_fvg4_app_componentsmanager_ut_test STATIC
    ${SRC_ROOT}/otaclient/Executable/src/componentsmanager.cpp
)
target_include_directories(ppj_fvg4_app_componentsmanager_ut_test
    PUBLIC
        ${UT_ROOT}/otaclient/Executable/src/stub
        ${SRC_ROOT}/otaclient/Executable/src
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Executable_ComponentsManager_unittest"
    TEST_SOURCES
        ${UT_ROOT}/otaclient/Executable/src/componentsmanager_unittest.cpp
    SOURCES_UNDER_TEST
        ${SRC_ROOT}/otaclient/Executable/src/componentsmanager.cpp
    LIBRARIES
        ppj_fvg4_app_componentsmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Executable_ComponentsManager_unittest)
