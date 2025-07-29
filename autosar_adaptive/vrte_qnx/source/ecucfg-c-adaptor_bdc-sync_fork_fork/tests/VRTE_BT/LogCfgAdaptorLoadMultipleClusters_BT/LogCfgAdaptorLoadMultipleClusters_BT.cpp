//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gtest/gtest.h"
#include "log_cfg_adaptor.h"

/// @brief Binary Tests of LogCfgAdaptorLoadMultipleClusters
///
/// @page LogCfgAdaptorLoadMultipleClusters_Tests LogCfgAdaptorLoadMultipleClusters Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  .. test_spec:: BT_LogCfgAdaptorLoadMultipleClustersFixture
///      :id: TS_BT_LogCfgAdaptorLoadMultipleClusters
///      :status: accepted
///      :satisfied_by: BT_LOGCFGADAPTORLOADMULTIPLECLUSTERS_RESULTS
///      :tests: SWS_LOG_CFG_ADAPTOR_0001, SB_LOG-CFG-ADAPTOR, PUB_LOG_CFG_IFACE
///
///      **Test Scope**
///
///          log-cfg-adaptor should successfully load configuration with multiple software clusters defined.
///
///      **Test Design**
///
///          | Pytest framework is used to transfer the binary test to target and run the test. The flatcfg config files used for configuration
///          | are copied to the target and ECUCFG_ENV_VAR_ROOTFOLDER is set. The test is designed to read the configuration values
///          | in the daemon mode.
///
///      **Test Cases:**
///
///          .. doxygenpage:: LogCfgAdaptorLoadMultipleClusters_BT_Test_Cases
///              :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

/// @page LogCfgAdaptorLoadMultipleClusters_BT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verifies reading LOG backend configuration with multiple software clusters defined, LogCfgAdaptor supports loading configuration from all the LogSinks successfully when multiple software clusters are defined.
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0001`
///
/// **Expected Result:**
///   All test-cases must pass successfully, without any errors reported.
///
/// @endverbatim
/// @}

TEST(BT_LogCfgAdaptorLoadMultipleClustersFixture, LogCfgLoad_WithMultipleSWClustersDefined_LoadConfigCorrectly) {
    LogCfgResult ret = log_cfg_load();
    ASSERT_EQ(LogCfgResult::LOGCFG_RESULT_OK, ret);

    LogCfgLogAndTraceInstantiation outcfg;
    ret = log_cfg_load_daemon(&outcfg);
    EXPECT_EQ(LogCfgResult::LOGCFG_RESULT_OK, ret);

    EXPECT_EQ(30000, outcfg.vrte_offline_storage_cache_size);
    EXPECT_STREQ("_", outcfg.vrte_offline_log_storage_delimiter);
    EXPECT_EQ(0, outcfg.vrte_offline_log_storage_timestamp);
    EXPECT_STREQ("TECU", outcfg.ecu_id);
    EXPECT_EQ(3U, outcfg.num_log_sinks);

    LogCfgLogSink test_value[] = {
        {0, 0, LOGCFG_LOGSTORAGE_SYNC_ON_MSG, 0, "DISCARD_NEW", LogCfgLogLevel::LOGCFG_LOG_INFO, false, "",
         "TACI", "Context description for App_A", "LMCA", "DltApp_A for LogCfgAdaptorLoadMultipleClusters_BT",
         LOGCFG_LOG_MODE_REMOTE},
        {0, 0, LOGCFG_LOGSTORAGE_SYNC_ON_MSG, 0, "DISCARD_NEW", LogCfgLogLevel::LOGCFG_LOG_WARN, false, "",
         "TACI", "Context description for App_A", "LMCA", "DltApp_A for LogCfgAdaptorLoadMultipleClusters_BT",
         LOGCFG_LOG_MODE_CONSOLE},
        {0, 0, LOGCFG_LOGSTORAGE_SYNC_ON_MSG, 0, "DISCARD_NEW", LogCfgLogLevel::LOGCFG_LOG_ERROR, false, "PATH_B",
         "TBCI", "Context description for App_B", "LMCB", "DltApp_B for LogCfgAdaptorLoadMultipleClusters_BT",
         LOGCFG_LOG_MODE_FILE}};

    for (uint32_t i = 0U; i < outcfg.num_log_sinks; i++) {
        std::cout << "Verify config values for Sink: " << i << "\n";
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
