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
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_message_dispatcher_mock.h"
EXCLUDE_COVERAGE_END
#define private public
#include "core/receiver_thread.h"
#undef private

using bosch::vrte::log::IMessageDispatcher;
using bosch::vrte::log::MessageDispatcherMock;
using bosch::vrte::log::core::ReceiverThread;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;

/// @brief ReceiverThread class Unit-Tests
///
/// @page ReceiverThreadUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ReceiverThread_UT
///    :id: TS_UT_ReceiverThread
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER
///    :satisfied_by: UT_TESTFILE_RECIEVER_THREAD
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::core::ReceiverThread` class and its members are validated for the logical correctness of their implementation.
///    - Create instance of ReceiverThread and set various parameters of it. Check for the correctness of the returned value.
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

class ReceiverThread_UT : public ::testing::Test {
   public:
};

namespace receiver_thread_ut {

TEST_F(ReceiverThread_UT, ctor) {
    ReceiverThread recv{};
}

TEST_F(ReceiverThread_UT, start) {
    ReceiverThread recv{};
    recv.Start();
}

TEST_F(ReceiverThread_UT, Stop) {
    ReceiverThread recv{};
    recv.Start();
    recv.Stop();
}

TEST_F(ReceiverThread_UT, Stop_Successfully_WithThreadIsNullPtr) {
    // Arrange
    ReceiverThread recv{};
    recv.thread_ = nullptr;

    // Act & Assert
    recv.Stop();
}

TEST_F(ReceiverThread_UT, Setup_DoesNothing_IfSetupIsDoneAlready) {
    // Arrange
    ReceiverThread recv{};
    recv.setup_done_ = true;

    // Act & Assert
    recv.Setup();
}

TEST_F(ReceiverThread_UT, Setup_Fails_WithThreadIsNullPtr) {
    // Arrange
    ReceiverThread recv{};
    recv.transport_ = nullptr;

    // Act
    recv.Setup();

    // Assert
    EXPECT_FALSE(recv.setup_done_);
}

TEST_F(ReceiverThread_UT, Setup_Fails_FIFOConnectionFails) {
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

TEST_F(ReceiverThread_UT, Setup_Succeeds_FIFOConnectionSucceeds) {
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

TEST_F(ReceiverThread_UT, SetControlTransport) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
}

TEST_F(ReceiverThread_UT, SetControlDispatcher) {
    ReceiverThread recv{};
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);
}

TEST_F(ReceiverThread_UT, run_exit_while) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    auto md = new MessageDispatcherMock{};
    auto umd = std::unique_ptr<IMessageDispatcher>(md);
    recv.SetControlDispatcher(umd);

    recv.keep_running_ =  std::make_shared<std::atomic_bool>(false);

    EXPECT_CALL(*lt, ConnectReadOnly()).WillOnce(Return(ILogTransportAppCtrl::State::ACQUIRED));
    recv.run();
}

TEST_F(ReceiverThread_UT, run_no_dispatch) {
    ReceiverThread recv{};
    auto lt = new LogTransportMock{};
    auto ult = std::unique_ptr<ILogTransportAppCtrl>(lt);
    recv.SetControlTransport(ult);
    recv.keep_running_ =  std::make_shared<std::atomic_bool>(false);


    recv.run();
}

struct DltUserHeaderHalf {
    char pattern[4];
} DLT_PACKED;

ACTION(NoRunning) {
    arg2->store(false, std::memory_order_relaxed);
}

TEST_F(ReceiverThread_UT, run_abort_read_half_no_duh) {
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

TEST_F(ReceiverThread_UT, run) {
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

TEST_F(ReceiverThread_UT, run_invalid_state) {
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

} //namespace receiver_thread_ut
