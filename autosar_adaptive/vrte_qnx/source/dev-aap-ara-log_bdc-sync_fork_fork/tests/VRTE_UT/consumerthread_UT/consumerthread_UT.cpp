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

#include "i_log_sink.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <thread>
#include "mocks/i_log_channel_mock.h"
#include "mocks/i_log_sink_mock.h"
#include "mocks/i_log_manager_mock.h"
#include "ara/log/common.h"
#include "LogStreamStub.h"
#include "core/mocks/i_log_buffer_mock.h"
#include "ipc/mocks/i_log_transport_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/consumer_thread.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Assign;
using ::testing::AtLeast;
using ::testing::Return;

/// @brief ConsumerThread class Unit-Tests
///
/// @page ConsumerThreadUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ConsumerThread_UT
///    :id: TS_UT_CONSUMERTHREAD
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER
///    :satisfied_by: UT_TESTFILE_CONSUMERTHREAD
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///
///    - The :cpp:class:`bosch::vrte::log::ConsumerThread` class provided by the ara-log library is tested for its interfaces and logical correctness
///    - The log consumer is implemented as a thread, isolates the message processing and forwarding from the threads using the logging framework.
///    - The consumer thread in the log module is tasked with consuming the error logged messages and processing them according to their severity levels or other criteria.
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

class ConsumerThread_UT : public ::testing::Test {
   public:
};

namespace consumer_thread_ut {

TEST_F(ConsumerThread_UT, Start_Thread) {
    ConsumerThread cons{};
    cons.keep_running_.store(false, std::memory_order_relaxed);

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
    cons.keep_running_.store(false, std::memory_order_relaxed);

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
    cons.keep_running_.store(true, std::memory_order_relaxed);

    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(*buf, WaitForNewLogMessageData).Times(2).WillOnce(Return(false)).WillOnce(Return(true));
    cons.run(nullptr);
}

TEST_F(ConsumerThread_UT, run_process_msg) {
    ConsumerThread cons{};
    cons.keep_running_.store(false, std::memory_order_relaxed);
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    cons.SetLogBuffer(sbuf);

    LogMessageData data{};
    data.logger_ = nullptr;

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
    data.logger_ = &lgr;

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
    data.logger_ = &lgr;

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
    consumer.keep_running_.store(false, std::memory_order_relaxed);
    auto buf = new LogBufferMock{};
    auto sbuf = std::shared_ptr<ILogBuffer>(buf);
    consumer.SetLogBuffer(sbuf);

    EXPECT_CALL(*buf, IsLogMessageAvailable).Times(1).WillOnce(Return(false));
    EXPECT_CALL(lm, SecondInit());
    EXPECT_CALL(lm, SecondDeinit());

    // Act & Assert
    consumer.run(&lm);
}

} // namespace consumer_thread_ut
