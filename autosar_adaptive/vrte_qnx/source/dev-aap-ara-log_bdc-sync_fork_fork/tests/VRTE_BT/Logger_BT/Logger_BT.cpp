//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/log_stream.h>
#include <ara/log/logger.h>
#include <dlt/dlt.h>
#include <dlt/dlt_common.h>
#include <err.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <unistd.h>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using namespace ara::log;

class LoggerTest : public ::testing::Test {};

/// @traceid{SWS_LOG_00018}
TEST_F(LoggerTest, LogLevelEnum) {
    EXPECT_TRUE((std::is_enum<LogLevel>::value));
    EXPECT_EQ(0, static_cast<int>(LogLevel::kOff));
    EXPECT_EQ(1, static_cast<int>(LogLevel::kFatal));
    EXPECT_EQ(2, static_cast<int>(LogLevel::kError));
    EXPECT_EQ(3, static_cast<int>(LogLevel::kWarn));
    EXPECT_EQ(4, static_cast<int>(LogLevel::kInfo));
    EXPECT_EQ(5, static_cast<int>(LogLevel::kDebug));
    EXPECT_EQ(6, static_cast<int>(LogLevel::kVerbose));
}

/// @traceid{SWS_LOG_00019}
TEST_F(LoggerTest, LogModeEnum) {
    EXPECT_TRUE((std::is_enum<LogMode>::value));
    EXPECT_EQ(1, static_cast<int>(LogMode::kRemote));
    EXPECT_EQ(2, static_cast<int>(LogMode::kFile));
    EXPECT_EQ(4, static_cast<int>(LogMode::kConsole));
    EXPECT_EQ(static_cast<int>(LogMode::kRemote), 7 & static_cast<int>(LogMode::kRemote));
    EXPECT_EQ(static_cast<int>(LogMode::kFile), 7 & static_cast<int>(LogMode::kFile));
    EXPECT_EQ(static_cast<int>(LogMode::kConsole), 7 & static_cast<int>(LogMode::kConsole));
    EXPECT_EQ(3, static_cast<int>(LogMode::kRemote) | static_cast<int>(LogMode::kFile));
    EXPECT_EQ(5, static_cast<int>(LogMode::kRemote) | static_cast<int>(LogMode::kConsole));
    EXPECT_EQ(6, static_cast<int>(LogMode::kFile) | static_cast<int>(LogMode::kConsole));
    EXPECT_EQ(7, static_cast<int>(LogMode::kRemote) | static_cast<int>(LogMode::kFile) | static_cast<int>(LogMode::kConsole));
}

/// @traceid{SWS_LOG_00098}
TEST_F(LoggerTest, ClientStateEnum) {
    EXPECT_TRUE((std::is_enum<ClientState>::value));
    EXPECT_EQ(-1, static_cast<int>(ClientState::kUnknown));
    EXPECT_EQ(0, static_cast<int>(ClientState::kNotConnected));
    EXPECT_EQ(1, static_cast<int>(ClientState::kConnected));
}

TEST_F(LoggerTest, CreateLoggerAPI) {
    const Logger& ctx0 = CreateLogger("CTX0", "test context 0");
    EXPECT_EQ(ctx0.GetId(), "CTX0");

    const Logger& ctx1 = CreateLogger("CTX1", "test context 1");
    EXPECT_EQ(ctx1.GetId(), "CTX1");
    EXPECT_NE(&ctx0, &ctx1);

    const Logger& ctx2 = CreateLogger("CTX2", "test context 2", LogLevel::kError);
    EXPECT_EQ(ctx2.GetId(), "CTX2");
    EXPECT_NE(&ctx0, &ctx2);
    EXPECT_NE(&ctx1, &ctx2);
}

/// @traceid{SWS_LOG_00070}
TEST_F(LoggerTest, IsEnabled_True_LogLevelSatisfiedConfiguredLogLevel) {
    const Logger& logger = CreateLogger("ILET", "Testing IsEnabled_True", LogLevel::kError);
    EXPECT_TRUE(logger.IsEnabled(LogLevel::kFatal));
}

/// @traceid{SWS_LOG_00070}
TEST_F(LoggerTest, IsEnabled_False_LogLevelUnSatisfiedConfiguredLogLevel) {
    const Logger& logger = CreateLogger("ILEF", "Testing IsEnabled_False", LogLevel::kError);
    EXPECT_FALSE(logger.IsEnabled(LogLevel::kInfo));
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();

    auto x = RUN_ALL_TESTS();


    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return x;
}
