//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gtest/gtest.h"
#include "log_cfg_adaptor.h"

/// @brief Binary Tests of LogCfgAdaptorDaemonMode
///
/// @page LogCfgAdaptorDaemonModeBT LogCfgAdaptorDaemonMode Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  .. test_spec:: BT_LogCfgAdaptorDaemonModeFixture
///      :id: TS_BT_LogCfgAdaptorDaemonMode
///      :status: accepted
///      :satisfied_by: BT_LOGCFGADAPTORDAEMONMODE_RESULTS
///      :tests: SWS_LOG_CFG_ADAPTOR_0001, SB_LOG-CFG-ADAPTOR, PUB_LOG_CFG_IFACE
///
///      **Test Scope**
///
///          log-cfg-adaptor shall provide access to the LOG backend configuration.
///
///      **Test Design**
///
///          Pytest framework is used to transfer the binary test to target and run the test. The bin file used for configuration
///          is copied to the target and ECUCFG_ENV_VAR_ROOTFOLDER is set. The test is designed to read the configuration values
///          in the daemon mode and output the same to console.
///
///      **Test Cases:**
///
///          .. doxygenpage:: LogCfgAdaptorDaemonModeBTCases
///              :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

/*
 * In order to success BT, generated bin file should be copied to ECUCFG_ENV_VAR_ROOTFOLDER path before testing BT.
 * ECUCFG_ENV_VAR_ROOTFOLDER is a environment variable to set path for generated bin.
 * If ECUCFG_ENV_VAR_ROOTFOLDER is not set, /tmp path is used.
 */

/// @page LogCfgAdaptorDaemonModeBTCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** load LOG backend configuration in the daemon mode successfully with log_cfg_load_daemon() interface provided by log-cfg-adaptor
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///   All test-cases must pass successfully, without any errors reported.
///
/// @endverbatim
/// @}
TEST(BT_LogCfgAdaptorDaemonModeFixture, LogCfgLoadDaemon_AllCfgSet_SuccessfullLoaded) {
    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(LogCfgResult::LOGCFG_RESULT_OK, ret);

    LogCfgLogAndTraceInstantiation outcfg;
    ret = log_cfg_load_daemon(&outcfg);
    EXPECT_EQ(LogCfgResult::LOGCFG_RESULT_OK, ret);

    EXPECT_EQ(30000, outcfg.vrte_offline_storage_cache_size);
    EXPECT_STREQ("_", outcfg.vrte_offline_log_storage_delimiter);
    EXPECT_EQ(0, outcfg.vrte_offline_log_storage_timestamp);
    EXPECT_STREQ("ECU1", outcfg.ecu_id);
    EXPECT_EQ(3, outcfg.num_log_sinks);

    LogCfgLogSink test_value[] = {
        {512, 4, LOGCFG_LOGSTORAGE_SYNC_ON_DEMAND, 8192, "DISCARD_OLD", LogCfgLogLevel::LOGCFG_LOG_VERBOSE, false, "./",
         "TSNM", "Test", "DIAG", "dia-aap-diagnostic-manager", LOGCFG_LOG_MODE_FILE},
        {0, 0, LOGCFG_LOGSTORAGE_SYNC_ON_MSG, 0, "DISCARD_NEW", LogCfgLogLevel::LOGCFG_LOG_VERBOSE, false, "",
         "<NULL>", "<NULL>", "NMAp", "UdpNm logger", LOGCFG_LOG_MODE_CONSOLE},
        {0, 0, LOGCFG_LOGSTORAGE_SYNC_ON_MSG, 0, "DISCARD_NEW", LogCfgLogLevel::LOGCFG_LOG_VERBOSE, false, "",
         "<NULL>", "<NULL>", "NMAp", "UdpNm logger", LOGCFG_LOG_MODE_REMOTE}};

    for (uint32_t i = 0; i < outcfg.num_log_sinks; i++) {
        EXPECT_EQ(test_value[i].vrte_specific_size, outcfg.log_sinks[i].vrte_specific_size);

        EXPECT_EQ(test_value[i].vrte_max_no_files, outcfg.log_sinks[i].vrte_max_no_files);

        EXPECT_EQ(test_value[i].vrte_sync_behavior, outcfg.log_sinks[i].vrte_sync_behavior);

        EXPECT_EQ(test_value[i].vrte_max_file_size, outcfg.log_sinks[i].vrte_max_file_size);

        EXPECT_STREQ(test_value[i].vrte_overwrite_strategy, outcfg.log_sinks[i].vrte_overwrite_strategy);

        EXPECT_EQ(test_value[i].dls_default_log_threshold, outcfg.log_sinks[i].dls_default_log_threshold);

        EXPECT_EQ(test_value[i].dls_non_verbose_mode, outcfg.log_sinks[i].dls_non_verbose_mode);

        EXPECT_STREQ(test_value[i].dls_path, outcfg.log_sinks[i].dls_path);

        EXPECT_STREQ(test_value[i].dls_context_id, outcfg.log_sinks[i].dls_context_id);

        EXPECT_STREQ(test_value[i].dls_context_description, outcfg.log_sinks[i].dls_context_description);

        EXPECT_STREQ(test_value[i].dls_application_id, outcfg.log_sinks[i].dls_application_id);

        EXPECT_STREQ(test_value[i].dls_application_description, outcfg.log_sinks[i].dls_application_description);

        EXPECT_EQ(test_value[i].log_category, outcfg.log_sinks[i].log_category);
    }

    log_cfg_unload_daemon(&outcfg);
}
