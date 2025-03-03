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
#include "core/receiver_thread.h"
#undef private

#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_message_dispatcher_mock.h"

using bosch::vrte::log::IMessageDispatcher;
using bosch::vrte::log::MessageDispatcherMock;
using bosch::vrte::log::core::ReceiverThread;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;

TEST(ReceiverThread_UT, ctor) {
    ReceiverThread recv{};
}

TEST(ReceiverThread_UT, start) {
    ReceiverThread recv{};
    recv.Start();
}

TEST(ReceiverThread_UT, Stop) {
    ReceiverThread recv{};
    recv.Start();
    recv.Stop();
}

TEST(ReceiverThread_UT, Stop_Successfully_WithThreadIsNullPtr) {
    // Arrange
    ReceiverThread recv{};
    recv.thread_ = nullptr;

    // Act & Assert
    recv.Stop();
}

TEST(ReceiverThread_UT, Setup_DoesNothing_IfSetupIsDoneAlready) {
    // Arrange
    ReceiverThread recv{};
    recv.setup_done_ = true;

    // Act & Assert
    recv.Setup();
}

TEST(ReceiverThread_UT, Setup_Fails_WithThreadIsNullPtr) {
    // Arrange
    ReceiverThread recv{};
    recv.transport_ = nullptr;

    // Act
    recv.Setup();

    // Assert
    EXPECT_FALSE(recv.setup_done_);
}

TEST(ReceiverThread_UT, Setup_Fails_FIFOConnectionFails) {
    // Arrange
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ERROR));

    // Act
    recv.Setup();

    // Assert
    EXPECT_FALSE(recv.setup_done_);
}

TEST(ReceiverThread_UT, Setup_Succeeds_FIFOConnectionSucceeds) {
    // Arrange
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED));

    // Act
    recv.Setup();

    // Assert
    EXPECT_TRUE(recv.setup_done_);
}

TEST(ReceiverThread_UT, SetControlTransport) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
}

TEST(ReceiverThread_UT, SetControlDispatcher) {
    ReceiverThread recv{};
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);
}

TEST(ReceiverThread_UT, run_exit_while) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);

    recv.keep_running_ = false;

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED));
    recv.run();
}

TEST(ReceiverThread_UT, run_no_dispatch) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    recv.keep_running_ = false;

    recv.run();
}

struct DltUserHeaderHalf {
    char pattern[4];
} DLT_PACKED;

ACTION(NoRunning) {
    arg2 = false;
}

TEST(ReceiverThread_UT, run_abort_read_half_no_duh) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED));
    EXPECT_CALL(*lt, Read(_, _, _))
        .WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED))
        .WillOnce(DoAll(NoRunning(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    recv.run();
}

ACTION(CreateHalfHdr) {
    auto hhdr = static_cast<DltUserHeaderHalf*>(arg0);
    hhdr->pattern[0] = 'D';
    hhdr->pattern[1] = 'U';
    hhdr->pattern[2] = 'H';
    hhdr->pattern[3] = 1;
}

TEST(ReceiverThread_UT, run) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    auto md = new MessageDispatcherMock{};
    EXPECT_CALL(*md, Dispatch(_, _)).Times(1);
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED));
    DltUserHeaderHalf hhdr = {
        {'D', 'U', 'H', 1},
    };
    (void)hhdr;
    EXPECT_CALL(*lt, Read(_, _, _))
        .WillOnce(DoAll(CreateHalfHdr(), Return(ILogTransportAppCtrl::State::ACQUIRED)))
        .WillOnce(DoAll(NoRunning(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    recv.run();
}

TEST(ReceiverThread_UT, run_invalid_state) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::SHUTDOWN));  // invalid state
    recv.run();
}
