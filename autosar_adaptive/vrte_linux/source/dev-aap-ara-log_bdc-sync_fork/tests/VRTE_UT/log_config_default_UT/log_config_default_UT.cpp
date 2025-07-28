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

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "core/log_config_default.h"
#undef private

using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

TEST(log_config_default_UT, ctor) {
    LogConfigDefault* cfg = new LogConfigDefault{};
    EXPECT_NE(cfg, nullptr);
    delete cfg;
}

TEST(log_config_default_UT, GetAllLogChannelConfig_string) {
    LogConfigDefault cfg{};

    EXPECT_FALSE(cfg.GetAllLogChannelConfig("SOME").empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig("").empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig(std::string("SOME")).empty());
    EXPECT_FALSE(cfg.GetAllLogChannelConfig(ara::core::String("SOME")).empty());
}

TEST(log_config_default_UT, GetDisableLogging) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetDisableLogging(), kLogDefaultDisableLogging);
}

TEST(log_config_default_UT, GetLibQueueSize) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetLibQueueSize(), kLogDefaultLibQueueSize);
}

TEST(log_config_default_UT, GetApplicationId) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetApplicationId(), kLogDefaultApplicationId);
}

TEST(log_config_default_UT, GetApplicationDescription) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.GetApplicationDescription(), kLogDefaultApplicationDescription);
}

TEST(log_config_default_UT, IsConsoleUsed) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsConsoleUsed(), true);
}

TEST(log_config_default_UT, IsDLTDUsed) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsDLTDUsed(), false);
}

TEST(log_config_default_UT, IsConfigLoaded_False_DefaultValue) {
    LogConfigDefault cfg{};
    EXPECT_EQ(cfg.IsConfigLoaded(), false);
}

TEST(log_config_default_UT, GetAllLogChannelConfig_ReturnsDefaultLogChannelMap) {
    // Arrange
    LogConfigDefault cfg{};
    const ara::core::String& ctid = "TEST";

    // Act
    auto log_channel_cfgs = cfg.GetAllLogChannelConfig(ctid);

    // Assert
    EXPECT_TRUE(log_channel_cfgs.size() == 1);

    auto default_channel = log_channel_cfgs.begin()->second.get();
    EXPECT_TRUE(default_channel != nullptr);
    EXPECT_TRUE(default_channel->GetDefaultLogLevel() == kLogDefaultChannelLogLevel);
    EXPECT_TRUE(default_channel->GetLogMode() == kLogDefaultChannelLogMode);
}

TEST(log_config_default_UT, GetLogChannelConfigWithMode_ReturnsLogChannelConfigWithGivenMode) {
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
