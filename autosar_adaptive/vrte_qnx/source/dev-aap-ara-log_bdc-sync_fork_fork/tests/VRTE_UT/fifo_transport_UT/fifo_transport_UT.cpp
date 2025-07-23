//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

#include "i_log_sink.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <fcntl.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <fstream>
#include <thread>

#include "core/pool_allocator.h"
#include "system_calls_mock/system_calls_mock.h"
EXCLUDE_COVERAGE_END

#define private public
#include "ipc/fifo_transport.h"
#undef private

using bosch::vrte::log::dlt::FifoTransport;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::Read;
using namespace bosch::vrte::log;

/// @brief FIFOTransport class Unit-Tests
///
/// @page FIFOTransportUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FIFOTransport_UT
///    :id: TS_UT_FIFOTransport
///    :status: accepted
///    :tests: SC_LOG_DLT_MGR
///    :satisfied_by: UT_TESTFILE_FIFO_TRANSPORT
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::dlt::FifoTransport` API provided by the ara-log library is tested from the back-end perspective.
///    - Create a loop to perform IPC FIFO connection. If Connection is successful, then break connecting loop and raise a flag to avoid re-entering loop.
///    - If Connection is failed, then thread sleeps for a predefined test value of ``waitTime`` ms and tries to reconnect.
///    - Connect the base on enviroment variable to create file descriptor for ipc fifo. The "Application Control FIFO" is read, and it will be used by DLT Daemon to send control messages back to the test.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string and state of the fifo connection must be ``active``.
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

std::shared_ptr<std::atomic_bool> g_keep_running = std::make_shared<std::atomic_bool>(true);

std::unique_ptr<SysCallsMock> bosch::vrte::log::system_call_mock;

class FIFOTransport_UT : public ::testing::Test {
   public:
   protected:
    void SetUp() override {
        system_call_mock = std::make_unique<SysCallsMock>();

        // Setup default expectations for success cases
        ON_CALL(*system_call_mock, OsSignal(::testing::_, ::testing::_)).WillByDefault(::testing::Return(nullptr));
        ON_CALL(*system_call_mock, OsUmask(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsUnlink(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsMkfifo(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsMkdir(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsStat(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsChown(::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsClose(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));
    }

    void TearDown() override {
        system_call_mock.reset();
    }
};

namespace fifo_transport_ut {

TEST_F(FIFOTransport_UT, Ctor_WithValidPath_Succeeds) {
    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_OsSignalError_GetFIFOErrState) {
    // arrange
    EXPECT_CALL(*system_call_mock, OsSignal(::testing::_, ::testing::_)).WillOnce(::testing::Return(SIG_ERR));
    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_MkfifoFailure_SetsErrorState) {
    // arrange
    EXPECT_CALL(*system_call_mock, OsMkfifo(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_MkfifoFailureENOENT_SetsErrorState) {
    // arrange
    EXPECT_CALL(*system_call_mock, OsMkfifo(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    EXPECT_CALL(*system_call_mock, OsMkdir(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    errno = ENOENT;

    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_OnNonExistingFifoPath_Succeeds) {
    // arrange
    // initial call to mkfifo will return error
    EXPECT_CALL(*system_call_mock, OsMkfifo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(-1))
        .WillOnce(::testing::Return(0));
    // unlink signals that the path does not exist
    EXPECT_CALL(*system_call_mock, OsUnlink(::testing::_)).WillOnce(::testing::Return(-1));
    errno = ENOENT;

    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_OnExistingFifoPath_Succeeds) {
    // arrange
    // initial call to mkfifo will return error
    EXPECT_CALL(*system_call_mock, OsMkfifo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(-1))
        .WillOnce(::testing::Return(0));
    // unlink signals that the path existed and was removed successfully
    EXPECT_CALL(*system_call_mock, OsUnlink(::testing::_)).WillOnce(::testing::Return(0));
    errno = ENOENT;

    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_OnEmptyPath_LogsError) {
    testing::internal::CaptureStderr();
    FifoTransport ft("");
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find(
                    "Configured FIFO path_ variable is empty! Change state in log framework to State::ERROR") !=
                std::string::npos);
    // ASSERT_EQ(ft.active_fifo_state_.load(std::memory_order_relaxed)->Id(), ILogTransportAppCtrl::State::ERROR);
    ASSERT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Ctor_StatFailure_SetsReleasedState) {
    // arrange
    EXPECT_CALL(*system_call_mock, OsStat(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::RELEASED);
}

TEST_F(FIFOTransport_UT, Ctor_ChownFailure_SetsRreleasedState) {
    // arrange
    EXPECT_CALL(*system_call_mock, OsChown(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::RELEASED);
}

TEST_F(FIFOTransport_UT, Dtor_OnUnlinkFailure_LogsError) {
    // arrange
    // Secound unlink signals failure
    EXPECT_CALL(*system_call_mock, OsUnlink(::testing::_))
        // unlink message fifo on ctor
        .WillOnce(::testing::Return(0))
        // unlink message fifo on dtor
        .WillOnce(::testing::Return(-1));
    testing::internal::CaptureStderr();

    // act
    {
        FifoTransport ft("./lol");
        ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    }

    // assert
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("could not unlink control FIFO:") != std::string::npos);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_WithExistingFifoPath_Succeeds) {
    // arrange
    FifoTransport ft("./test");
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_WithoutExistingFifoPath_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);
    EXPECT_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_))
        // open fails for message fifo
        .WillOnce(::testing::Return(-1));

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_InInvalidStae_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ERROR);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Read_WithNullPtrBuffer_ReturnsErrorState) {
    // arrange
    FifoTransport ft{"./lol"};

    // act and assert
    EXPECT_EQ(ft.Read(nullptr, 10, g_keep_running.get()), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Read_WithValidState_Succeeds) {
    // arrange
    int i;
    FifoTransport ft{"./lol"};
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        // sizeof(i) bytes can be read.
        .WillOnce(::testing::Return(sizeof(i)));
    // provide file descriptor
    int fds[2];
    std::ignore = pipe(fds);

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    // act and assert
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running.get()), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST_F(FIFOTransport_UT, Read_InErrorStateState_ReturnsError) {
    // arrange
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ERROR);
    int i;

    // act and assert
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running.get()), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Read_read_loop_false) {
    // arrange
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    int i;
    std::atomic_bool g_keep_running_false{false};

    // act and assert
    EXPECT_EQ(ft.Read(&i, sizeof(i), &g_keep_running_false), ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST_F(FIFOTransport_UT, Read_read_error) {
    // arrange
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    ft.fd_ = -1;
    int i;

    // act and assert
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running.get()), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Read_OnEINTR_ReturnsStateShutdown) {
    // arrange
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(-1));
    ft.fd_ = -1;
    std::atomic_bool g_keep_running_change{true};
    int i;
    ILogTransportAppCtrl::State res = ILogTransportAppCtrl::State::ACQUIRED;
    std::thread thr([&]() {
        errno = EINTR;
        res = ft.Read(&i, sizeof(i), &g_keep_running_change);
    });
    usleep(100000);
    g_keep_running_change.store(false, std::memory_order_relaxed);
    thr.join();

    // act and assert
    EXPECT_EQ(res, ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST_F(FIFOTransport_UT, Read_read_error_EAGAIN) {
    // arrange
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(-1));
    ft.fd_ = -1;
    std::atomic_bool g_keep_running_change{true};
    int i;
    ILogTransportAppCtrl::State res = ILogTransportAppCtrl::State::ACQUIRED;
    std::thread thr([&]() {
        errno = EAGAIN;
        res = ft.Read(&i, sizeof(i), &g_keep_running_change);
    });
    usleep(100000);
    g_keep_running_change.store(false, std::memory_order_relaxed);
    thr.join();

    // act and assert
    EXPECT_EQ(res, ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST_F(FIFOTransport_UT, Read_read_nonblock) {
    // arrange
    FifoTransport ft{"./lol"};
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(0));

    int fds[2];
    std::ignore = pipe(fds);
    std::atomic_bool g_keep_running_change{true};

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    std::thread t(
        [&](int fd) {
            close(fd);
            usleep(200 * 1000 * 10);
            g_keep_running_change.store(false, std::memory_order_relaxed);
        },
        fds[1]);

    int i;
    ILogTransportAppCtrl::State res = ft.Read(&i, sizeof(i), &g_keep_running_change);
    t.join();
    // act and assert
    EXPECT_EQ(res, ILogTransportAppCtrl::State::SHUTDOWN);
}

std::shared_ptr<std::atomic_bool> g_keep_running_change_2 = std::make_shared<std::atomic_bool>(true);
ssize_t set_atomic_shared_ptr_false(int fd, void *buf, size_t count) {
    (void)fd;
    (void)buf;
    (void)count;
    g_keep_running_change_2->store(false, std::memory_order_relaxed);
    return 0;
}

TEST_F(FIFOTransport_UT, Read_terminate_after_first_read) {
    // arrange
    FifoTransport ft{"./lol"};
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Invoke(set_atomic_shared_ptr_false));

    int fds[2];
    std::ignore = pipe(fds);

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    int i;

    // act and assert
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change_2.get()), ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST_F(FIFOTransport_UT, Read_Uint32_Succeeds) {
    // arrange
    FifoTransport ft{"./lol"};
    int fds[2];
    std::ignore = pipe(fds);

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    EXPECT_CALL(*system_call_mock, OsRead(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(1));
    ft.fd_ = fds[0];

    // act
    Read<std::uint32_t>(ft, g_keep_running.get());

    // assert
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST_F(FIFOTransport_UT, Write_WithValidState_Succeeds) {
    // arrange
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};
    char buf[] = "data";
    vecs[0].iov_base = &buf;
    vecs[0].iov_len = sizeof(buf);

    EXPECT_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(vecs[0].iov_len));

    // act
    auto rt = ft.Write(vecs, "ut");

    // assert
    EXPECT_EQ(rt, true);
}

TEST_F(FIFOTransport_UT, Write_OnEPIPE_Fails) {
    // arrange
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    // SetReturn<int> mock_writev{&g_writev_ret, -1};
    EXPECT_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    errno = EPIPE;

    // act
    auto rt = ft.Write(vecs, "ut");

    // assert
    EXPECT_EQ(rt, false);
    EXPECT_EQ(ft.is_connected_, false);
}

TEST_F(FIFOTransport_UT, Write_OnEAGAIN_Fails) {
    // arrange
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    EXPECT_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    errno = EAGAIN;

    // act
    auto rt = ft.Write(vecs, "ut");

    // assert
    EXPECT_EQ(rt, false);
}

TEST_F(FIFOTransport_UT, Write_OnIndistinctError_Fails) {
    // arrange
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    EXPECT_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));
    // This should be indistinct enough
    errno = EPIPE + EAGAIN;

    // act
    auto rt = ft.Write(vecs, "ut");

    // assert
    EXPECT_EQ(rt, false);
}

TEST_F(FIFOTransport_UT, Write_OnSizeMismatch_Fails) {
    // arrange
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};
    char buf[] = "data";
    vecs[0].iov_base = &buf;
    vecs[0].iov_len = sizeof(buf);

    EXPECT_CALL(*system_call_mock, OsWritev(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(vecs[0].iov_len - 1));

    // act
    auto rt = ft.Write(vecs, "ut");

    // assert
    EXPECT_EQ(rt, false);
}

TEST_F(FIFOTransport_UT, ConnectIPC_WithFIFOAvailable_Succeeds) {
    // arrange
    const char *fifo = "./test";
    std::uint16_t waiting_time = 500;
    std::shared_ptr<std::atomic_bool> running_status = std::make_shared<std::atomic_bool>(true);
    FifoTransport ft{fifo};

    // act and assert
    EXPECT_TRUE(ft.ConnectIPC(running_status.get(), waiting_time));
}

TEST_F(FIFOTransport_UT, ConnectIPC_AlreadyConnectedToIPC_Succeeds) {
    // arrange
    const char *fifo = "./test";
    std::uint16_t waiting_time = 500;
    std::shared_ptr<std::atomic_bool> running_status = std::make_shared<std::atomic_bool>(true);
    FifoTransport ft{fifo};
    ft.is_connected_ = true;

    // act and assert
    EXPECT_TRUE(ft.ConnectIPC(running_status.get(), waiting_time));
}

TEST_F(FIFOTransport_UT, ConnectIPC_AfterInitialWait_Succeeds) {
    // arrange
    const char *fifo = "./test_with_wait";
    std::uint16_t waiting_time = 10;
    std::shared_ptr<std::atomic_bool> running_status = std::make_shared<std::atomic_bool>(true);
    FifoTransport ft{fifo};

    EXPECT_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_))
        // open fails for message fifo
        .WillOnce(::testing::Return(-1))
        .WillOnce(::testing::Return(0));

    // act and assert
    EXPECT_TRUE(ft.ConnectIPC(running_status.get(), waiting_time));
}

TEST_F(FIFOTransport_UT, Connect_WithFIFOAvailable_Succeeds) {
    // arrange
    const char *fifo = "./test";
    FifoTransport ft{fifo};

    // act and assert
    EXPECT_TRUE(ft.Connect(fifo));
}

TEST_F(FIFOTransport_UT, Connect_WithFIFONotAvailable_Fails) {
    // arrange
    const char *fifo = "./test_again";
    FifoTransport ft{fifo};
    EXPECT_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_))
        // open fails for message fifo
        .WillOnce(::testing::Return(-1));

    // act & assert
    EXPECT_FALSE(ft.Connect(fifo));
}

TEST_F(FIFOTransport_UT, ConnectIPC_Fails_ConsumerThreadRunningStatusSetToFalse) {
    // arrange
    const char *fifo = "";
    std::uint16_t waiting_time = 500;
    std::shared_ptr<std::atomic_bool> running_status = std::make_shared<std::atomic_bool>(false);
    FifoTransport ft{fifo};
    bool expected_result = false;

    EXPECT_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_))
        // open fails for message fifo
        .WillOnce(::testing::Return(-1));

    // act
    bool result = ft.ConnectIPC(running_status.get(), waiting_time);

    // assert
    EXPECT_EQ(expected_result, result);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_SetStateDefault_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(static_cast<ILogTransportAppCtrl::State>(10));

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_SetStateRelease_Succeeds) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    // ft.active_fifo_state_.store(&(ft.state_acquired_), std::memory_order_relaxed);
    // ft.active_fifo_state_.store(&(ft.state_acquired_), std::memory_order_relaxed);
    ft.active_fifo_state_ = &(ft.state_acquired_);
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);
    EXPECT_CALL(*system_call_mock, OsOpen(::testing::_, ::testing::_))
        // open fails for message fifo
        .WillOnce(::testing::Return(-1));

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Dispose_FailOnClose_Fails) {
    // arrange
    testing::internal::CaptureStderr();
    EXPECT_CALL(*system_call_mock, OsClose(::testing::_)).WillOnce(::testing::Return(-1));
    // act
    {
        FifoTransport ft{"./lol_something_cant_close"};
        ft.fd_ = -1234;
        ft.Dispose();
    }
    // assert
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("close control FIFO failed:") != std::string::npos);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_StateShutdown_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::SHUTDOWN);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST_F(FIFOTransport_UT, ConnectReadOnly_StateAccquired_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST_F(FIFOTransport_UT, Read_StateShutdown_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::SHUTDOWN);

    // act and assert
    std::atomic_bool g_keep_running_change{true};
    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), &g_keep_running_change), ILogTransportAppCtrl::State::ERROR);
}

TEST_F(FIFOTransport_UT, Read_StateAccquiredEmptyBuf_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);

    // act and assert
    std::atomic_bool g_keep_running_change{true};
    EXPECT_EQ(ft.Read(nullptr, 32, &g_keep_running_change), ILogTransportAppCtrl::State::ERROR);
}

} //namespace fifo_transport_ut

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
