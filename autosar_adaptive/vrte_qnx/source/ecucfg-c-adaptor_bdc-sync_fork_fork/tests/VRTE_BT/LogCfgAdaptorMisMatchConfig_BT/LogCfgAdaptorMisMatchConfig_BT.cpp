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

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "log_cfg_adaptor.h"

using testing::HasSubstr;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;

/// @brief Binary Tests of LogCfgAdaptorMisMatchConfig
///
/// @page LogCfgAdaptorMisMatchConfig_Tests LogCfgAdaptorMisMatchConfig Binary Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  .. test_spec:: BT_LogCfgAdaptorMisMatchConfigFixture
///      :id: TS_BT_LogCfgAdaptorMisMatchConfig
///      :status: accepted
///      :satisfied_by: BT_LOGCFGADAPTORMISMATCHCONFIG_RESULTS
///      :tests: SWS_LOG_CFG_ADAPTOR_0004, SB_LOG-CFG-ADAPTOR, PUB_LOG_CFG_IFACE
///
///      **Test Scope**
///
///          | log-cfg-adaptor should restrict loading configuration, if the deployed configuration function cluster
///          | name or version information is unexpected.
///
///      **Test Design**
///
///          | Pytest framework is used to transfer the binary test to target and run the test. A config file is generated from different
///          | function cluster other than LOG. The config file is copied to the target and ECUCFG_ENV_VAR_ROOTFOLDER is set.
///          | The test is designed to load the configuration and check if a loading error is raised.
///
///      **Test Cases:**
///
///      .. doxygenpage:: LogCfgAdaptorMisMatchConfig_BT_Test_Cases
///          :project: log-cfg-adaptor
///
/// @endverbatim
/// @}

/// @page LogCfgAdaptorMisMatchConfig_BT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verifies access restriction with invalid machine name. log-cfg-adaptor should raise an error when configuration
/// associated with function cluster other than LOG is loaded.
///
/// **Verifies:** :need:`SWS_LOG_CFG_ADAPTOR_0004`
///
/// **Expected Result:**
///   All test-cases must pass successfully, without any errors reported.
///
/// @endverbatim
/// @}

TEST(BT_LogCfgAdaptorMisMatchConfigFixture, LogCfgLoad_WithInvalidMachineName_LoadingError) {
    // Arrange
    const std::string expected_message =
        "FlatCfg::load failed, cannot load machine config. Error: Unexpected function cluster name";
    CaptureStderr();

    // Act
    LogCfgResult ret = log_cfg_load();

    // Assert
    ASSERT_EQ(LogCfgResult::LOGCFG_RESULT_ERR_LOAD, ret);
    ASSERT_THAT(GetCapturedStderr(), HasSubstr(expected_message));
}
