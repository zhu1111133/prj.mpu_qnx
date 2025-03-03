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

#include "LogStreamStub.h"
#include "mocks/i_log_channel_mock.h"

#define private public
#include "core/log_message_data.h"
#undef private

using namespace bosch::vrte::log;
using ara::log::LogLevel;

using ::testing::_;
using ::testing::Return;

class LogMessageData_UT : public ::testing::Test {
   public:
    LogMessageData_UT() {
        /* Use UTC for localtime */
        setenv("TZ", "UTC", 1);
    }

    std::string cxtId = "LOG1";
    DltLogLevelType logLevel = static_cast<DltLogLevelType>(LogLevel::kWarn);
    char buffer[20] = "Test message";
    size_t bufSize = 20;
    std::int32_t argsNum = 1;
    std::chrono::steady_clock::time_point steadyTime = std::chrono::steady_clock::now();
    std::chrono::system_clock::time_point systemTime = std::chrono::system_clock::now();
};

TEST_F(LogMessageData_UT, SetLogMessageData) {
    LogMessageData lmd{};
    LogChannelMock lgr{};

    lmd.SetLogMessageData(&lgr, logLevel, buffer, bufSize, argsNum, steadyTime, systemTime);
    EXPECT_EQ(&lgr, lmd.logger);
    EXPECT_EQ(logLevel, lmd.logLevel);
    EXPECT_STREQ(buffer, lmd.buffer);
    EXPECT_EQ(bufSize, lmd.bufSize);
    EXPECT_EQ(argsNum, lmd.argsNum);
    EXPECT_EQ(steadyTime.time_since_epoch().count(), lmd.steadyTime.time_since_epoch().count());
    EXPECT_EQ(systemTime.time_since_epoch().count(), lmd.systemTime.time_since_epoch().count());
}

TEST_F(LogMessageData_UT, SetLogMessageData_no_buffer) {
    LogMessageData lmd{};
    LogChannelMock lgr{};

    lmd.SetLogMessageData(&lgr, logLevel, nullptr, bufSize, argsNum, steadyTime, systemTime);
    EXPECT_EQ(&lgr, lmd.logger);
    EXPECT_EQ(logLevel, lmd.logLevel);
    EXPECT_EQ(bufSize, lmd.bufSize);
    EXPECT_EQ(argsNum, lmd.argsNum);
    EXPECT_EQ(steadyTime.time_since_epoch().count(), lmd.steadyTime.time_since_epoch().count());
    EXPECT_EQ(systemTime.time_since_epoch().count(), lmd.systemTime.time_since_epoch().count());
}

TEST_F(LogMessageData_UT, SetLogMessageData_CopiesUptoSourceBufSize_SourceBufSizeLessThanDestinationBufSize) {
    // Arrange
    LogMessageData lmd{};
    const size_t src_size = 100;
    char src_buf[src_size];
    std::memset(src_buf, 'A', src_size);

    // Act
    lmd.SetLogMessageData(nullptr, logLevel, src_buf, src_size, argsNum, steadyTime, systemTime);

    // Assert
    EXPECT_EQ(lmd.bufSize, src_size);

    // Verify that the first src_size bytes of buffer are equal to the first src_size bytes of src_buf
    EXPECT_TRUE(std::memcmp(lmd.buffer, src_buf, src_size) == 0);

    // Verify that the remaining bytes of buffer are zeroed out
    EXPECT_TRUE(std::memcmp(lmd.buffer + src_size, std::string(ara::log::kLogBufMaxMsgSize - src_size, '\0').c_str(),
                            ara::log::kLogBufMaxMsgSize - src_size) == 0);
}

TEST_F(LogMessageData_UT, SetLogMessageData_CopiesUptoDestBufSize_SourceBufSizeGreaterThanDestinationBufSize) {
    // Arrange
    LogMessageData lmd{};
    const size_t extra_size = 100;
    const size_t src_size = ara::log::kLogBufMaxMsgSize + extra_size;
    char src_buf[src_size];
    std::memset(src_buf, 'A', src_size);

    // Act
    lmd.SetLogMessageData(nullptr, logLevel, src_buf, src_size, argsNum, steadyTime, systemTime);

    // Assert
    EXPECT_EQ(lmd.bufSize, ara::log::kLogBufMaxMsgSize);

    // Verify that only the first 300 bytes are copied
    EXPECT_TRUE(std::memcmp(lmd.buffer, src_buf, ara::log::kLogBufMaxMsgSize) == 0);
}
