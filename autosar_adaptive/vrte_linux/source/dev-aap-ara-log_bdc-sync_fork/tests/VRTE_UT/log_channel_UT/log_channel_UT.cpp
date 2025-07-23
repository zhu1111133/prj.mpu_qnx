//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// © [2022-2023] by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "core/log_channel.h"
#undef private

#include "LogStreamStub.h"
#include "mocks/i_log_factory_mock.h"
#include "mocks/i_log_sink_mock.h"

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;

class LogChannel_UT : public ::testing::Test {
   public:
};

TEST_F(LogChannel_UT, Register_RegisterContextSuccessfully_ChannelIsAlreadyRegistered) {
    // Arrange
    ::testing::DefaultValue<ara::core::Result<int32_t>>::Set(ara::core::Result<int32_t>(-1));
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    lc.is_registered_ = true;
    EXPECT_CALL(*sink_mock, RegisterContext(_, _, _)).Times(0);

    // Act & Assert
    lc.Register(sink_mock);
}

TEST_F(LogChannel_UT, Register_RegisterContextSuccessfully_ChannelIsNotRegistered) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    EXPECT_CALL(*sink_mock, RegisterContext(_, _, _)).Times(1);

    // Act & Assert
    lc.Register(sink_mock);
}

TEST_F(LogChannel_UT, SetOffset) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    std::int32_t offset = 2;

    // Act
    lc.SetOffset(offset);

    // Assert
    EXPECT_EQ(offset, lc.offset_);
}

TEST_F(LogChannel_UT, GetOffset) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    lc.offset_ = 2;

    // Act
    auto offset = lc.GetOffset();

    // Assert
    EXPECT_EQ(offset, lc.offset_);
}

TEST_F(LogChannel_UT, GetLogger_Dies_LoggerIsNull) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    lc.logger_ = nullptr;

    // Act & Assert
    EXPECT_DEATH({ lc.GetLogger(); }, "GetLogger failed since logger_ is nullptr!");
}

TEST_F(LogChannel_UT, SetFileLogLevel) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug, LogLevel::kDebug, LogLevel::kDebug}};

    // Act
    lc.SetFileLogLevel(LogLevel::kError);

    // Assert
    EXPECT_EQ(lc.file_level_, LogLevel::kError);
}

TEST_F(LogChannel_UT, GetFileLogLevel) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug, LogLevel::kDebug, LogLevel::kDebug}};

    // Act
    lc.file_level_ = LogLevel::kError;

    // Assert
    EXPECT_EQ(lc.GetFileLogLevel(), LogLevel::kError);
}
