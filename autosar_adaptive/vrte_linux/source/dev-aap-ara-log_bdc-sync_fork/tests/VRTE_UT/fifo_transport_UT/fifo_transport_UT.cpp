//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
/// @copyright (c) 2022-2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

#include <fcntl.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <fstream>
#include <thread>

#define private public
#include "ipc/fifo_transport.h"
#undef private

using bosch::vrte::log::dlt::FifoTransport;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::Read;
using namespace std::chrono_literals;

bool g_keep_running = true;

template <typename T>
struct SetReturn {
    SetReturn(T *addr, T val) : addr_{addr} {
        old_ = std::exchange(*addr, val);
    }
    ~SetReturn() {
        *addr_ = old_;
    }
    T old_;
    T *addr_;
};

int g_mkfifo_ret = 0;
int mkfifo(const char *path, mode_t mode) {
    std::ignore = path;
    std::ignore = mode;
    return g_mkfifo_ret;
}

int g_mkdir_ret = 0;
int g_mkdir_call_count = 0;
int mkdir(const char *path, mode_t mode) {
    std::ignore = path;
    std::ignore = mode;
    ++g_mkdir_call_count;
    return g_mkdir_ret;
}

int g_read_ret = 0;
std::unique_ptr<bool> running_flag_to_terminate;  // if this flag pointer exist, then read will set this flag to false.
                                                  // This is used to signal temination
ssize_t read(int fd, void *buf, size_t count) {
    std::ignore = fd;
    std::ignore = buf;
    std::ignore = count;
    if (running_flag_to_terminate) {
        std::cout << "running_flag_to_terminate is set\n";
        *running_flag_to_terminate = false;
    }
    return g_read_ret;
}

int g_writev_ret = 0;
ssize_t writev(int /*filedes*/, const iovec * /*iov*/, int /*nparts*/) {
    return g_writev_ret;
}

int g_unlink_ret = 0;
int unlink(const char *path) {
    std::ignore = path;
    return g_unlink_ret;
}

TEST(FifoTransport, Ctor_WithValidPath_Succeeds) {
    FifoTransport ft("./lol");

    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Ctor_MkfifoFailure_SetsErrorState) {
    SetReturn<int> mock{&g_mkfifo_ret, -1};
    FifoTransport ft("./lol");

    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Ctor_MkfifoFailureENOENT_SetsErrorState) {
    SetReturn<int> mock{&g_mkfifo_ret, -1};
    SetReturn<int> mock_mkdir{&g_mkdir_ret, -1};
    errno = ENOENT;
    FifoTransport ft("./lol");

    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Ctor_OnNonExistingFifoPath_Succeeds) {
    // arrange
    // initial call to mkfifo will return error
    g_mkfifo_ret = -1;
    // call to mkdir returns success
    g_mkdir_ret = 0;
    // unlink signals that the path does not exist
    g_unlink_ret = 1;
    g_mkdir_call_count = 0;
    errno = ENOENT;
    std::thread thr([&]() {
        // sleep until mkdir_has been called
        while (!g_mkdir_call_count) {
            usleep(1);
        }
        // follow-up call to mkfifo now signals success
        g_mkfifo_ret = 0;
    });
    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
    thr.join();
}

TEST(FifoTransport, Ctor_OnExistingFifoPath_Succeeds) {
    // arrange
    // initial call to mkfifo will return error
    g_mkfifo_ret = -1;
    // call to mkdir returns success
    g_mkdir_ret = 0;
    // unlink signals that the path existed and was removed successfully
    g_unlink_ret = 0;
    g_mkdir_call_count = 0;
    errno = ENOENT;
    std::thread thr([&]() {
        // sleep until mkdir_has been called
        while (!g_mkdir_call_count) {
            usleep(1);
        }
        // follow-up call to mkfifo now signals success
        g_mkfifo_ret = 0;
    });
    // act
    FifoTransport ft("./lol");

    // assert
    EXPECT_NE(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
    thr.join();
}

TEST(FifoTransport, Ctor_OnEmptyPath_LogsError) {
    testing::internal::CaptureStderr();
    FifoTransport ft("");
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("path_ is empty!") != std::string::npos);
    ASSERT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Dtor_OnUnlinkFailure_LogsError) {
    // arrange
    // call to mkfifo will succeed
    g_mkfifo_ret = 0;
    // call to mkdir returns success
    g_mkdir_ret = 0;
    // unlink signals failure
    g_unlink_ret = 1;
    testing::internal::CaptureStderr();
    // act
    {
        FifoTransport ft("./lol");
        ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    }
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("could not unlink fifo") != std::string::npos);
}

TEST(FifoTransport, ConnectReadOnly_WithExistingFifoPath_Succeeds) {
    // arrange
    FifoTransport ft("./test");
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);

    open("./test", O_CREAT, S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP);
    std::fstream test{"./test"};
    test << "lol" << std::endl;

    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST(FifoTransport, ConnectReadOnly_WithoutExistingFifoPath_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, ConnectReadOnly_InInvalidStae_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ERROR);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Read_WithNullPtrBuffer_ReturnsErrorState) {
    // arrange
    FifoTransport ft{"./lol"};

    // act and assert
    EXPECT_EQ(ft.Read(nullptr, 10, g_keep_running), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Read_WithValidState_Succeeds) {
    SetReturn<int> mock_read{&g_read_ret, 1};
    FifoTransport ft{"./lol"};

    int fds[2];
    std::ignore = pipe(fds);

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST(FifoTransport, Read_InErrorStateState_ReturnsError) {
    SetReturn<int> mock_read{&g_read_ret, -1};
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ERROR);

    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Read_read_loop_false) {
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);

    int i;
    bool g_keep_running_false = false;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_false), ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST(FifoTransport, Read_read_error) {
    SetReturn<int> mock_read{&g_read_ret, -1};
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = -1;

    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Read_OnEINTR_ReturnsStateShutdown) {
    SetReturn<int> mock_read{&g_read_ret, -1};
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = -1;

    bool g_keep_running_change = true;
    int i;
    errno = EINTR;
    std::thread thr([&]() {
        usleep(1);
        g_keep_running_change = false;
    });
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change), ILogTransportAppCtrl::State::SHUTDOWN);
    thr.join();
}

TEST(FifoTransport, Read_read_error_EAGAIN) {
    bool g_keep_running_change = true;
    SetReturn<int> mock_read{&g_read_ret, -1};
    FifoTransport ft{"./lol"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = -1;

    int i;
    errno = EAGAIN;
    std::thread thr([&]() {
        usleep(1);
        g_keep_running_change = false;
    });
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change), ILogTransportAppCtrl::State::SHUTDOWN);
    thr.join();
}

TEST(FifoTransport, Read_read_nonblock) {
    SetReturn<int> mock_read{&g_read_ret, 0};
    FifoTransport ft{"./lol"};

    int fds[2];
    std::ignore = pipe(fds);
    bool g_keep_running_change = true;

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    std::thread t(
        [&](int fd) {
            close(fd);
            usleep(200 * 1000 * 10);
            g_keep_running_change = false;
        },
        fds[1]);

    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change), ILogTransportAppCtrl::State::SHUTDOWN);

    t.join();
}

TEST(FifoTransport, Read_terminate_after_first_read) {
    SetReturn<int> mock_read{&g_read_ret, 0};
    FifoTransport ft{"./lol"};

    int fds[2];
    std::ignore = pipe(fds);
    bool g_keep_running_change = true;

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    int i;
    running_flag_to_terminate.reset(&g_keep_running_change);
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change), ILogTransportAppCtrl::State::SHUTDOWN);
    running_flag_to_terminate
        .release();  // need to release the object since it will be delete in hte end of the UT case
}

TEST(FifoTransport, Read_Uint32_Succeeds) {
    SetReturn<int> mock_read{&g_read_ret, 1};
    FifoTransport ft{"./lol"};

    int fds[2];
    std::ignore = pipe(fds);

    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);
    ft.fd_ = fds[0];

    Read<std::uint32_t>(ft, g_keep_running);
    EXPECT_EQ(ft.active_fifo_state_->Id(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST(FifoTransport, Write_WithValidState_Succeeds) {
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};
    char buf[] = "data";
    vecs[0].iov_base = &buf;
    vecs[0].iov_len = sizeof(buf);

    SetReturn<int> mock_writev{&g_writev_ret, static_cast<signed>(vecs[0].iov_len)};
    auto rt = ft.Write(vecs, "ut");

    EXPECT_EQ(rt, true);
}

TEST(FifoTransport, Write_OnEPIPE_Fails) {
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    SetReturn<int> mock_writev{&g_writev_ret, -1};
    errno = EPIPE;
    auto rt = ft.Write(vecs, "ut");

    EXPECT_EQ(rt, false);
    EXPECT_EQ(ft.is_connected_, false);
}

TEST(FifoTransport, Write_OnEAGAIN_Fails) {
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    SetReturn<int> mock_writev{&g_writev_ret, -1};
    errno = EAGAIN;
    auto rt = ft.Write(vecs, "ut");

    EXPECT_EQ(rt, false);
}

TEST(FifoTransport, Write_OnIndistinctError_Fails) {
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};

    SetReturn<int> mock_writev{&g_writev_ret, -1};
    // This should be indistinct enough
    errno = EPIPE + EAGAIN;
    auto rt = ft.Write(vecs, "ut");

    EXPECT_EQ(rt, false);
}

TEST(FifoTransport, Write_OnSizeMismatch_Fails) {
    FifoTransport ft{"./lol", false};
    ft.fd_log_msg_ = 1;
    ft.is_connected_ = true;
    struct iovec vecs[2] = {};
    char buf[] = "data";
    vecs[0].iov_base = &buf;
    vecs[0].iov_len = sizeof(buf);

    SetReturn<int> mock_writev{&g_writev_ret, static_cast<signed>(vecs[0].iov_len) - 1};
    auto rt = ft.Write(vecs, "ut");

    EXPECT_EQ(rt, false);
}

TEST(FifoTransport, Write_OnInvalidIov_Fails) {
    FifoTransport ft{"./lol", false};

    auto rt = ft.Write(nullptr, "ut");
    EXPECT_EQ(rt, false);
}

TEST(FifoTransport, ConnectIPC_WithFIFOAvailable_Succeeds) {
    // Arrange
    const char *fifo = "./test";
    std::uint16_t waiting_time = 500;
    volatile bool running_status{true};
    FifoTransport ft{fifo};

    std::fstream test{fifo};
    test << "lol" << std::endl;

    // Act & Assert
    EXPECT_TRUE(ft.ConnectIPC(&running_status, waiting_time));
}

TEST(FifoTransport, ConnectIPC_AlreadyConnectedToIPC_Succeeds) {
    // Arrange
    const char *fifo = "./test";
    std::uint16_t waiting_time = 500;
    volatile bool running_status{true};
    FifoTransport ft{fifo};
    ft.is_connected_ = true;

    // Act & Assert
    EXPECT_TRUE(ft.ConnectIPC(&running_status, waiting_time));
}

TEST(FifoTransport, ConnectIPC_AfterInitialWait_Succeeds) {
    // Arrange
    const char *fifo = "./test_with_wait";
    std::uint16_t waiting_time = 10;
    volatile bool running_status{true};
    FifoTransport ft{fifo};

    // spawn thread to toggle return value of open after a short while
    std::thread thr([&]() {
        usleep(500000);
        // open in ft.Connect succeeds now, signaling dltd has created the fifo
        open(fifo, O_CREAT, S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP);
        std::fstream test(fifo);
        test << "lol" << std::endl;
    });
    // Act & Assert
    EXPECT_TRUE(ft.ConnectIPC(&running_status, waiting_time));
    thr.join();
}

TEST(FifoTransport, Connect_WithFIFOAvailable_Succeeds) {
    // Arrange
    const char *fifo = "./test";
    FifoTransport ft{fifo};
    open(fifo, O_CREAT, S_IRUSR | S_IWUSR | S_IWGRP | S_IRGRP);
    std::fstream test{fifo};
    test << "lol" << std::endl;

    // Act & Assert
    EXPECT_TRUE(ft.Connect(fifo));
}

TEST(FifoTransport, Connect_WithFIFONotAvailable_Fails) {
    // Arrange
    const char *fifo = "./test_again";
    FifoTransport ft{fifo};

    // Act & Assert
    EXPECT_FALSE(ft.Connect(fifo));
}

TEST(FifoTransport, ConnectIPC_Fails_ConsumerThreadRunningStatusSetToFalse) {
    const char *fifo = "";
    std::uint16_t waiting_time = 500;
    volatile bool running_status{false};
    FifoTransport ft{fifo};
    bool expected_result = false;

    bool result = ft.ConnectIPC(&running_status, waiting_time);
    EXPECT_EQ(expected_result, result);
}

TEST(FifoTransport, ConnectReadOnly_SetStateDefault_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(static_cast<ILogTransportAppCtrl::State>(10));

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, ConnectReadOnly_SetStateRelease_Succeeds) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.active_fifo_state_ = &(ft.state_acquired_);
    ft.SetState(ILogTransportAppCtrl::State::RELEASED);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Dispose_FailOnClose_Fails) {
    // arrange
    testing::internal::CaptureStderr();
    // act
    {
        FifoTransport ft{"./lol_something_cant_close"};
        ft.fd_ = -1234;
        ft.Dispose();
    }
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("FifoTransport::Dispose(): close failed:") != std::string::npos);
}

TEST(FifoTransport, ConnectReadOnly_StateShutdown_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::SHUTDOWN);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::SHUTDOWN);
}

TEST(FifoTransport, ConnectReadOnly_StateAccquired_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);

    // act and assert
    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ACQUIRED);
}

TEST(FifoTransport, Read_StateShutdown_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::SHUTDOWN);

    // act and assert
    bool g_keep_running_change = true;
    int i;
    EXPECT_EQ(ft.Read(&i, sizeof(i), g_keep_running_change), ILogTransportAppCtrl::State::ERROR);
}

TEST(FifoTransport, Read_StateAccquiredEmptyBuf_Fails) {
    // arrange
    FifoTransport ft{"./lol_rdonly"};
    ft.SetState(ILogTransportAppCtrl::State::ACQUIRED);

    // act and assert
    bool g_keep_running_change = true;
    EXPECT_EQ(ft.Read(nullptr, 32, g_keep_running_change), ILogTransportAppCtrl::State::ERROR);
}
