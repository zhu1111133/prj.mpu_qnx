//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "core/log_channel_config_default.h"
#undef private

#include "core/mocks/i_log_config_mock.h"

using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;

TEST(LogChannelDefaultConfig_UT, ctor) {
    LogConfigMock cm{};
    ILogChannelConfig *cfg = new LogChannelConfigDefault<LogConfigMock>{&cm};
    EXPECT_NE(cfg, nullptr);
    delete cfg;
}

TEST(LogChannelDefaultConfig_UT, GetNonVerboseMode) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetNonVerboseMode(), kLogDefaultChannelNonVerboseMode);
}

TEST(LogChannelDefaultConfig_UT, GetSessionId) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetSessionId(), kLogDefaultChannelSessionId);
}

TEST(LogChannelDefaultConfig_UT, GetLogLevel) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetDefaultLogLevel(), kLogDefaultChannelLogLevel);
}

TEST(LogChannelDefaultConfig_UT, GetContextId) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetContextId(), kLogDefaultChannelContextId);
}

TEST(LogChannelDefaultConfig_UT, GetContextDescription) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetContextDescription(), kLogDefaultChannelContextDescription);
}

TEST(LogChannelDefaultConfig_UT, GetLogMode) {
    LogConfigMock lc{};
    LogChannelConfigDefault<LogConfigMock> cc{&lc};
    EXPECT_EQ(cc.GetLogMode(), kLogDefaultChannelLogMode);
}
