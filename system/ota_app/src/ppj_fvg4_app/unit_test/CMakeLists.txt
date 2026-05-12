cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PPJ_FVG4_APP_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(PPJ_FVG4_APP_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

if(NOT DEFINED REPO_ROOT_DIR OR REPO_ROOT_DIR STREQUAL "")
    set(REPO_ROOT_DIR "${CMAKE_SOURCE_DIR}")
endif()

add_library(ppj_fvg4_app_diagprovider_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagprovider.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
)
target_include_directories(ppj_fvg4_app_diagprovider_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/stub
        ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/DiagProvider/inc
        ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_DiagProvider_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/serviceconditioncheck_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diaghandlerbase_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdeletehandler_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diaguploadhandler_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloaddid_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagprovider_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadhandler_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrequester_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagdownloadrid_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/DiagProvider/src/diagresumehandler_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/serviceconditioncheck.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diaghandlerbase.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagdeletehandler.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diaguploadhandler.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagdownloadhandler.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagdownloadrequester.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagdownloadrid.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagdownloaddid.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagprovider.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/DiagProvider/src/diagresumehandler.cpp
    LIBRARIES
        ppj_fvg4_app_diagprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_DiagProvider_unittest)

add_library(ppj_fvg4_app_bootchainprovider_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
)
target_include_directories(ppj_fvg4_app_bootchainprovider_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/BootChainProvider/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_BootChainProvider_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/BootChainProvider/src/bootchainprovider_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/BootChainProvider/src/bootchainprovider.cpp
    LIBRARIES
        ppj_fvg4_app_bootchainprovider_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_BootChainProvider_unittest)

# --- FunctionManager (all files now in SOURCES_UNDER_TEST with COCO annotations for dead code) ---

add_library(ppj_fvg4_app_functionmanager_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/statemachine.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionbase.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/functionmanager.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkginfo.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcsync.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funccampaign.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcidle.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/datamgr.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/funcdownload.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
)
target_include_directories(ppj_fvg4_app_functionmanager_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/fm_stub
        ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/FunctionManager/inc
)
target_compile_definitions(ppj_fvg4_app_functionmanager_ut_test PUBLIC UNIT_TEST)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_FunctionManager_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/statemachine_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/functionbase_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/functionmanager_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/pkginfo_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/pkgmgr_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcsync_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funccampaign_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcidle_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphasebase_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/campaignphases_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/FunctionManager/src/funcdownload_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/statemachine.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/functionbase.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/functionmanager.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/pkginfo.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/funcsync.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/funccampaign.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/funcidle.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphasebase.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphasecheck.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphaseswp.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphaseupdating.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphaseactivate.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphasecancel.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphaserevert.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphasefinish.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/pkgmgr.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/datamgr.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/funcdownload.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/FunctionManager/src/campaignphasevp.cpp
    LIBRARIES
        ppj_fvg4_app_functionmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_FunctionManager_unittest)

# --- StmRequester ---

add_library(ppj_fvg4_app_stmrequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/StmRequester/src/stmrequester.cpp
)
target_include_directories(ppj_fvg4_app_stmrequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/StmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_StmRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/StmRequester/src/stmrequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/StmRequester/src/stmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_stmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_StmRequester_unittest)

# --- SecRequester ---

add_library(ppj_fvg4_app_secrequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/SecRequester.cpp
)
target_include_directories(ppj_fvg4_app_secrequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_SecRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/SecRequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/SecRequester/src/SecRequester.cpp
    LIBRARIES
        ppj_fvg4_app_secrequester_ut_test
        int::unittest_settings
        z
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_SecRequester_unittest)

# --- SecRequester Security (decrypt + signatureverify) ---

add_library(ppj_fvg4_app_security_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
)
target_include_directories(ppj_fvg4_app_security_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_SecRequester_Security_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_decrypt_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/security_verify_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/SecRequester/src/crypto_stubs.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/SecRequester/src/security_otacontainer_decrypt.cpp
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/SecRequester/src/security_otacontainer_signatureverify.cpp
    LIBRARIES
        ppj_fvg4_app_security_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_SecRequester_Security_unittest)

# --- McuCanFlash ---
add_library(ppj_fvg4_app_mcucanflash_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
)
target_include_directories(ppj_fvg4_app_mcucanflash_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/stub
        ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Common
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_McuCanFlash_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/McuCanFlash_unittest.cpp
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/McuCanFlash/src/ipc_stubs.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/McuCanFlash/src/McuCanFlash.cpp
    LIBRARIES
        ppj_fvg4_app_mcucanflash_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_McuCanFlash_unittest)

# --- UcmmRequester ---

add_library(ppj_fvg4_app_ucmmrequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
)
target_include_directories(ppj_fvg4_app_ucmmrequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/UcmmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_UcmmRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/UcmmRequester/src/ucmmrequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/UcmmRequester/src/ucmmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_ucmmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_UcmmRequester_unittest)

# --- VdaRequester ---

add_library(ppj_fvg4_app_vdarequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/VdaRequester/src/vdarequester.cpp
)
target_include_directories(ppj_fvg4_app_vdarequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VdaRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VdaRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VdaRequester/src/vdarequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/VdaRequester/src/vdarequester.cpp
    LIBRARIES
        ppj_fvg4_app_vdarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VdaRequester_unittest)

# --- VehicleDataRequester ---

add_library(ppj_fvg4_app_vehicledatarequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
)
target_include_directories(ppj_fvg4_app_vehicledatarequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VehicleDataRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VehicleDataRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VehicleDataRequester/src/vehicledatarequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/VehicleDataRequester/src/vehicledatarequester.cpp
    LIBRARIES
        ppj_fvg4_app_vehicledatarequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VehicleDataRequester_unittest)

# --- VsmRequester ---

add_library(ppj_fvg4_app_vsmrequester_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester.cpp
)
target_include_directories(ppj_fvg4_app_vsmrequester_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VsmRequester/src/stub
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Components_VsmRequester_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Components/VsmRequester/src/vsmrequester_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Components/VsmRequester/src/vsmrequester.cpp
    LIBRARIES
        ppj_fvg4_app_vsmrequester_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Components_VsmRequester_unittest)

# --- Executable / ComponentsManager ---

add_library(ppj_fvg4_app_componentsmanager_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Executable/src/componentsmanager.cpp
)
target_include_directories(ppj_fvg4_app_componentsmanager_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Executable/src/stub
        ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Executable/src
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Executable_ComponentsManager_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Executable/src/componentsmanager_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Executable/src/componentsmanager.cpp
    LIBRARIES
        ppj_fvg4_app_componentsmanager_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Executable_ComponentsManager_unittest)

add_library(ppj_fvg4_app_exe_otaclient_ut_test STATIC
    ${PPJ_FVG4_APP_SRC_ROOT}/otaclient/Executable/src/Exe_OTAClient.cpp
)
target_include_directories(ppj_fvg4_app_exe_otaclient_ut_test
    PUBLIC
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Executable/src/exe_stub
)
target_compile_definitions(ppj_fvg4_app_exe_otaclient_ut_test
    PRIVATE
        COMPONENTSMANAGER_HPP
        main=Exe_OTAClient_main
)
target_compile_options(ppj_fvg4_app_exe_otaclient_ut_test
    PRIVATE
        -include
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Executable/src/exe_stub/exe_types.hpp
)

add_gtest_rabbit(
    NAME "ota_app_PpjFvg4_OtaClient_Executable_ExeOTAClient_unittest"
    TEST_SOURCES
        ${PPJ_FVG4_APP_UT_ROOT}/otaclient/Executable/src/exe_otaclient_unittest.cpp
    SOURCES_UNDER_TEST
       ${REPO_ROOT_DIR}/system/ota_app/src/ppj_fvg4_app/otaclient/Executable/src/Exe_OTAClient.cpp
    LIBRARIES
        ppj_fvg4_app_exe_otaclient_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_PpjFvg4_OtaClient_Executable_ExeOTAClient_unittest)
