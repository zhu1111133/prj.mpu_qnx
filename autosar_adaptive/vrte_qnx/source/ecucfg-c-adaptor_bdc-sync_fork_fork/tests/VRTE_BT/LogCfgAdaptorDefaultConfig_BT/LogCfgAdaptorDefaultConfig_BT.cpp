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
#include "LogAndTraceInstantiationCWrapper.c"

/// @brief Binary Tests of LogCfgAdaptorDefaultConfig
///
/// @page LogCfgAdaptorDefaultConfig_Tests LogCfgAdaptorDefaultConfig Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  .. test_spec:: BT_LogCfgAdaptorDefaultConfigFixture
///      :id: TS_BT_LogCfgAdaptorDefaultConfig
///      :status: accepted
///      :satisfied_by: BT_LOGCFGADAPTORDEFAULTCONFIG_RESULTS
///      :tests: SWS_LOG_CFG_ADAPTOR_0002, SWS_LOG_CFG_ADAPTOR_0003, SB_LOG-CFG-ADAPTOR, PUB_LOG_CFG_IFACE
///
///      **Test Scope**
///
///          | log-cfg-adaptor shall provide C-style wrapper interfaces around flatcfg.
///          | log-cfg-adaptor shall return default configuration values if the actual configuration cannot be read.
///
///      **Test Design**
///
///          | Pytest framework is used to transfer the binary test to target and run the test. The binary test is developed
///          | with a C file to verify that a C application can use the interface provided by log-cfg-adaptor.
///          | The bin file used for configuration is copied to the target and ECUCFG_ENV_VAR_ROOTFOLDER is set.
///          | The test is designed to output the default configuration values to console in the daemon mode.
///
///      **Test Cases:**
///
///          .. doxygenpage:: LogCfgAdaptorDefaultConfig_BT_Test_Cases
///              :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

/// @page LogCfgAdaptorDefaultConfig_BT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Read configuration successfully with C-style wrapper interfaces around flatcfg
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0002`, :need:`SWS_LOG_CFG_ADAPTOR_0003`
///
/// **Expected Result:**
///   | Loading configuration should run successfully, without any errors reported.
///
/// @endverbatim
/// @}
TEST(BT_LogCfgAdaptorDefaultConfigFixture, GetLogAndTraceInstantiation_DefaultConfiguration_Passed) {
    get_log_and_trace_instantiation();
    SUCCEED();
}
