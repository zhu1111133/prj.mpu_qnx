//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <iostream>
#include <thread>

#include "LogStreamStub.h"
#include "core/mocks/i_log_buffer_mock.h"
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_log_channel_mock.h"
#include "mocks/i_log_sink_mock.h"
#include "mocks/i_log_manager_mock.h"

#define private public
#include "core/consumer_thread.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Assign;
using ::testing::AtLeast;
using ::testing::Return;

class ConsumerThread_UT : public ::testing::Test {
   public:
};

TEST_F(ConsumerThread_UT, Start_Thread) {
    ConsumerThread cons{};
    cons.keepRunning_ = false;

    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    cons.Start(nullptr);
    cons.DrainLogBufferAndStop();
}

TEST_F(ConsumerThread_UT, Start_without_buffer) {
    ConsumerThread cons{};
    cons.Start(nullptr);
    cons.DrainLogBufferAndStop();
}

TEST_F(ConsumerThread_UT, DrainLogBufferAndStop_without_Start) {
    ConsumerThread cons{};
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, NotifyBufferIsDrained()).Times(1);
    cons.DrainLogBufferAndStop();
}

TEST_F(ConsumerThread_UT, run_empty) {
    ConsumerThread cons{};
    cons.keepRunning_ = false;

    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(1).WillOnce(Return(false));
    cons.run(nullptr);
}

TEST_F(ConsumerThread_UT, run_stop) {
    ConsumerThread cons{};
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*buf, WaitForNewLogMessageData).Times(1).WillOnce(Return(true));
    cons.run(nullptr);
}

TEST_F(ConsumerThread_UT, run_loop) {
    ConsumerThread cons{};
    cons.keepRunning_ = true;

    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*buf, WaitForNewLogMessageData).Times(2).WillOnce(Return(false)).WillOnce(Return(true));
    cons.run(nullptr);
}

TEST_F(ConsumerThread_UT, run_process_msg) {
    ConsumerThread cons{};
    cons.keepRunning_ = false;
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    LogMessageData data{};
    data.logger = nullptr;

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*buf, Dequeue).Times(1).WillOnce(Return(data));
    cons.run(nullptr);
}

TEST_F(ConsumerThread_UT, SendMessage) {
    ConsumerThread cons{};
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    LogMessageData data{};
    LogChannelMock lgr;
    data.logger = &lgr;

    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    EXPECT_CALL(*buf, Dequeue).Times(1).WillOnce(Return(data));
    EXPECT_CALL(lgr, GetSink()).Times(1).WillOnce(Return(sink));
    EXPECT_CALL(*sink_mock, SendMessage(_)).Times(1);
    cons.SendMessage();
}

TEST_F(ConsumerThread_UT, SendMessage_no_sink) {
    ConsumerThread cons{};
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    LogMessageData data{};
    LogChannelMock lgr;
    data.logger = &lgr;

    EXPECT_CALL(*buf, Dequeue).Times(1).WillOnce(Return(data));
    EXPECT_CALL(lgr, GetSink()).Times(1).WillOnce(Return(nullptr));
    cons.SendMessage();
}

TEST_F(ConsumerThread_UT, SetLogSink) {
    ConsumerThread cons{};
    std::shared_ptr<LogSinkMock> rs = std::make_shared<LogSinkMock>();
    cons.SetLogSink(rs);
    EXPECT_EQ(rs.get(), cons.remote_sink_.get());
}

TEST_F(ConsumerThread_UT, SetLogMsgTransport_TransportIsSetSuccessfully) {
    // Arrange
    ConsumerThread consumer{};
    std::shared_ptr<dlt::ILogTransportLogMsg> transport = std::make_shared<dlt::LogTransportMock>();

    // Act
    consumer.SetLogMsgTransport(transport);

    // Assert
    EXPECT_TRUE(consumer.transport_ != nullptr);
}

TEST_F(ConsumerThread_UT, run_StartSecondInit_WithValidLogManagerPtr) {
    // Arrange
    ConsumerThread consumer{};
    LogManagerMock lm{};
    consumer.keepRunning_ = false;
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    consumer.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(1).WillOnce(Return(false));
    EXPECT_CALL(lm, SecondInit());
    EXPECT_CALL(lm, SecondDeinit());

    // Act & Assert
    consumer.run(&lm);
}
