//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_config_default.h"
#undef private

using namespace bosch::vrte::log;
using ::testing::_;
using ::testing::Return;

/// @brief LogConfigDefault class Unit-Tests
///
/// @page LogConfigDefaultUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: log_config_default_UT
///    :id: TS_UT_LOGCONFIGDEFAULT
///    :status: accepted
///    :tests: SC_LOG_CONFIG
///    :satisfied_by: UT_TESTFILE_LOG_CONFIG_DEFAULT
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogConfigDefault` class and its members are tested for their logical correctness.
///    - This class refers to the default configuration for the LOG library, when a user-provided configuration is missing.
///    - The test checks & verifies the default values of the LOG configuration.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class log_config_default_UT : public ::testing::Test {
    public:
};

namespace log_config_default_ut {

TEST_F(log_config_default_UT, ctor) {
    LogConfigDefault* cfg = new LogConfigDefault{};
    EXPECT_NE(cfg, nullptr);
    delete cfg;
}

TEST_F(log_config_default_UT, GetAllLogChannelConfig_string) {
    LogConfigDefault cfg{};

    EXPECT_FALSE(cfg.GetAllLogChannelConfig("SOME").empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig("").empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig(std::string("SOME")).empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig(ara::core::String("SOME")).empty());
}

TEST_F(log_config_default_UT, GetDisableLogging) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetDisableLogging(), kLogDefaultDisableLogging);
}

TEST_F(log_config_default_UT, GetLibQueueSize) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetLibQueueSize(), kLogDefaultLibQueueSize);
}

TEST_F(log_config_default_UT, GetApplicationId) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetApplicationId(), kLogDefaultApplicationId);
}

TEST_F(log_config_default_UT, GetApplicationDescription) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetApplicationDescription(), kLogDefaultApplicationDescription);
}

TEST_F(log_config_default_UT, IsConsoleUsed) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsConsoleUsed(), true);
}

TEST_F(log_config_default_UT, IsDLTDUsed) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsDLTDUsed(), false);
}

TEST_F(log_config_default_UT, IsConfigLoaded_False_DefaultValue) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsConfigLoaded(), false);
}

TEST_F(log_config_default_UT, GetAllLogChannelConfig_ReturnsDefaultLogChannelMap) {
    // Arrange
    LogConfigDefault cfg{};
    const ara::core::String& ctid = "TEST_F";

    // Act
    auto log_channel_cfgs = cfg.GetAllLogChannelConfig(ctid);

    // Assert
    EXPECT_TRUE(log_channel_cfgs.size() == 1);

    auto default_channel = log_channel_cfgs.begin()->second.get();
    EXPECT_TRUE(default_channel != nullptr);
    EXPECT_TRUE(default_channel->GetDefaultLogLevel() == kLogDefaultChannelLogLevel);
    EXPECT_TRUE(default_channel->GetLogMode() == kLogDefaultChannelLogMode);
}

TEST_F(log_config_default_UT, GetLogChannelConfigWithMode_ReturnsLogChannelConfigWithGivenMode) {
    // Arrange
    LogConfigDefault cfg{};
    const ara::core::String& ctid = "TEST";
    const ara::log::LogMode mode = ara::log::LogMode::kRemote;

    // Act
    auto log_channel_cfg_ptr = cfg.GetLogChannelConfigWithMode(ctid, mode);

    // Assert
    EXPECT_TRUE(log_channel_cfg_ptr != nullptr);
    EXPECT_TRUE(log_channel_cfg_ptr->GetDefaultLogLevel() == kLogDefaultChannelLogLevel);
    EXPECT_TRUE(log_channel_cfg_ptr->GetLogMode() == kLogDefaultChannelLogMode);
}

} // namespace log_config_default_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
