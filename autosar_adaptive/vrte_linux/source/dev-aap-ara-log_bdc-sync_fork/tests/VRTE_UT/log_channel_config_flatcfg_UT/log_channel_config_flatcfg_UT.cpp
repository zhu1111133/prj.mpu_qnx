//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "core/internal_log.h"
#define private public
#include "core/log_channel_config_flatcfg.h"
#include "core/log_config_flatcfg.h"
#undef private

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::HasSubstr;

using namespace ara::core;
using namespace ara::log;
using namespace bosch::vrte::log;
using bosch::vrte::log::core::LogChannelConfigFlatcfg;
using bosch::vrte::log::core::LogConfigFlatcfg;

class ParseFlatcfgLogLevelParameterizedTestFixture
    : public ::testing::TestWithParam<std::tuple<std::int32_t, LogLevel>> {
   protected:
    ParseFlatcfgLogLevelParameterizedTestFixture() {
    }

    ~ParseFlatcfgLogLevelParameterizedTestFixture() override = default;
};

class ParseFlatcfgLogModeParameterizedTestFixture : public ::testing::TestWithParam<std::tuple<std::int32_t, LogMode>> {
   protected:
    ParseFlatcfgLogModeParameterizedTestFixture() {
    }

    ~ParseFlatcfgLogModeParameterizedTestFixture() override = default;
};

TEST(LogChannelConfigFlatcfg_UT, GetNonVerboseMode_HasValue_FlatBufferIsLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    const LogConfigFlatcfg cfg{};

    auto cc_map = cfg.GetAllLogChannelConfig(ctx_id);
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        // Act
        auto result = cc->GetNonVerboseMode();

        // Assert
        ASSERT_TRUE(result.HasValue());
        ASSERT_TRUE(result.Value());
    }
}

TEST(LogChannelConfigFlatcfg_UT, GetNonVerboseMode_HasError_FlatBufferIsNotLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetNonVerboseMode();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST(LogChannelConfigFlatcfg_UT, GetSessionId_HasError_NotSupported) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetSessionId();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST(LogChannelConfigFlatcfg_UT, GetContextId_HasValue_FlatBufferIsLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    const LogConfigFlatcfg cfg{};

    auto cc_map = cfg.GetAllLogChannelConfig(ctx_id);
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        // Act
        auto result = cc->GetContextId();

        // Assert
        ASSERT_TRUE(result.HasValue());
        ASSERT_TRUE(result.Value() == ctx_id);
    }
}

TEST(LogChannelConfigFlatcfg_UT, GetContextId_HasError_FlatBufferIsNotLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetContextId();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST(LogChannelConfigFlatcfg_UT, GetContextDescription_HasValue_FlatBufferIsLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    String ctx_desc = "DLC_contextDescription";
    const LogConfigFlatcfg cfg{};

    auto cc_map = cfg.GetAllLogChannelConfig(ctx_id);
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        // Act
        auto result = cc->GetContextDescription();

        // Assert
        ASSERT_TRUE(result.HasValue());
        ASSERT_TRUE(result.Value() == ctx_desc);
    }
}

TEST(LogChannelConfigFlatcfg_UT, GetContextDescription_HasError_FlatBufferIsNotLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetContextDescription();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST(LogChannelConfigFlatcfg_UT, GetDefaultLogLevel_HasValue_FlatBufferIsLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    const LogConfigFlatcfg cfg{};

    auto cc_map = cfg.GetAllLogChannelConfig(ctx_id);
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        // Act
        auto result = cc->GetDefaultLogLevel();

        // Assert
        ASSERT_TRUE(result.HasValue());
        ASSERT_EQ(result.Value(), LogLevel::kVerbose);
    }
}

TEST(LogChannelConfigFlatcfg_UT, GetDefaultLogLevel_HasError_FlatBufferIsNotLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetDefaultLogLevel();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST(LogChannelConfigFlatcfg_UT, GetLogMode_HasValue_FlatBufferIsLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    String ctx_id = "LTOF";
    const LogConfigFlatcfg cfg{};

    auto cc_map = cfg.GetAllLogChannelConfig(ctx_id);
    ASSERT_FALSE(cc_map.empty());

    for (auto mode_it : cc_map) {
        auto cc = mode_it.second;
        ASSERT_NE(cc, nullptr);

        // Act
        auto result = cc->GetLogMode();

        // Assert
        ASSERT_TRUE(result.HasValue());
        ASSERT_TRUE(result.Value() == LogMode::kRemote);
    }
}

TEST(LogChannelConfigFlatcfg_UT, GetLogMode_HasError_FlatBufferIsNotLoaded) {
    // Arrange
    char path[] = "ECUCFG_ENV_VAR_ROOTFOLDER=" xstr(CFG_GOOD);
    putenv(path);
    const LogConfigFlatcfg cfg{};
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(cfg.buffer_.get());
    auto sinks = log_cfg->dltSinksUser();
    auto cc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(cfg, *(sinks->Get(0)));
    cc->is_load_success_ = false;

    // Act
    auto result = cc->GetLogMode();

    // Assert
    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(result.Error().Value(), static_cast<ErrorDomain::CodeType>(CoreErrc::kInvalidArgument));
}

TEST_P(ParseFlatcfgLogLevelParameterizedTestFixture, ParseFlatcfgLogLevel_ReturnsLogLevel_WithInteger) {
    // Arrange
    std::int32_t lvl_int = std::get<0>(GetParam());

    // Act
    LogLevel loglevel = core::ParseFlatcfgLogLevel(lvl_int);

    // Assert
    ASSERT_TRUE(loglevel == std::get<1>(GetParam()));
}

INSTANTIATE_TEST_CASE_P(ParseFlatcfgLogLevelTests, ParseFlatcfgLogLevelParameterizedTestFixture,
                        //                        Given loglevel integer, Expected LogLevel
                        ::testing::Values(std::make_tuple(0, LogLevel::kOff), std::make_tuple(1, LogLevel::kFatal),
                                          std::make_tuple(2, LogLevel::kError), std::make_tuple(3, LogLevel::kWarn),
                                          std::make_tuple(4, LogLevel::kInfo), std::make_tuple(5, LogLevel::kDebug),
                                          std::make_tuple(6, LogLevel::kVerbose), std::make_tuple(-1, LogLevel::kWarn),
                                          std::make_tuple(99, LogLevel::kWarn)));

TEST_P(ParseFlatcfgLogModeParameterizedTestFixture, ParseFlatcfgLogMode_ReturnsLogMode_WithInteger) {
    // Arrange
    std::int32_t mode_int = std::get<0>(GetParam());

    // Act
    LogMode logmode = core::ParseFlatcfgLogMode(mode_int);

    // Assert
    ASSERT_TRUE(logmode == std::get<1>(GetParam()));

    // added for code coverage
    std::stringstream ss;
    ss << logmode;
}

INSTANTIATE_TEST_CASE_P(ParseFlatcfgLogModeTests, ParseFlatcfgLogModeParameterizedTestFixture,
                        //                        Given logmode integer, Expected LogMode
                        ::testing::Values(std::make_tuple(1, LogMode::kConsole), std::make_tuple(2, LogMode::kFile),
                                          std::make_tuple(4, LogMode::kRemote), std::make_tuple(8, LogMode::kRemote),
                                          std::make_tuple(99, LogMode::kConsole)));
