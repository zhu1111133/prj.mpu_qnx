//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#include "ipc/fifo_transport.h"

#include <fcntl.h>
#include <libgen.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <cerrno>
#include <chrono>
#include <climits>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <thread>

#include "core/config.h"
#include "core/internal_log.h"
#include "core/system_calls.h"
#include "core/utility.h"

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

FifoTransport::FifoStateReleased::FifoStateReleased(FifoTransport& fifo_transport, bool is_app_ctrl)
    : IFifoState(fifo_transport) {
    // RULECHECKER_comment(1, 1, check_c_style_cast, "The POSIX API requires using a C-style cast.", true)
    if (SIG_ERR == OsSignal(static_cast<int>(SIGPIPE), SIG_IGN)) {  // Needed for EPIPE handling
        ERROR_LOG("FifoStateReleased::Init(): OsSignal() failed: " << std::strerror(errno));
    }
    if (!is_app_ctrl) {
        return;
    }

    if (fifo_transport_.path_.empty()) {
        ERROR_LOG("Configured FIFO path_ variable is empty! Change state in log framework to State::ERROR");
        fifo_transport_.SetState(State::ERROR);
        return;
    }

    if (OsUnlink(fifo_transport_.path_.c_str()) == 0) {
        INFO_LOG("Cleanup of old log message FIFO was needed");
    }

    State state = Id();

    /* Prohibits all guest user operations. umask() always succeeds. */
    mode_t old_umask = OsUmask(static_cast<mode_t>(S_IRWXO));
    while (state != State::ERROR) {
        auto rt = OsMkfifo(fifo_transport_.path_.c_str(),
                           static_cast<std::uint32_t>(S_IRUSR) | static_cast<std::uint32_t>(S_IWGRP));
        if (rt == -1) {
            CreateFifoDirectory(state, errno);
        } else {
            CheckFifoStatus();
            break;
        }
    }
    /* Revert the umask value. */
    (void)OsUmask(old_umask);
    INFO_LOG("Change state in log framework to " << static_cast<uint32_t>(state));
    fifo_transport_.SetState(state);
}

void FifoTransport::FifoStateReleased::CreateFifoDirectory(State& state, int32_t err_num) {
    if (err_num == ENOENT) {
        // The path could have up to 4096 chars. An object this large should not be allocated on the stack
        ara::log::internal::PoolAllocator<char, ara::log::internal::MP_TAG> alloc;
        // coverity[autosar_cpp14_a4_7_1_violation] The path has at most 4096 chars, so this addition will never wrap
        std::size_t path_len = fifo_transport_.path_.length() + 1U;  // +1 for "null termination".
        char* path_str = alloc.allocate(path_len);
        (void)std::memset(path_str, 0, path_len);
        strncpy(path_str, fifo_transport_.path_.c_str(), fifo_transport_.path_.length());

        auto parent_dir = dirname(path_str);
        // coverity[cert_mem52_cpp_violation] The POSIX API "dirname()" is not checked because it always returns a pointer to a null-terminated string, which can never be a nullptr.
        auto rt = OsMkdir(parent_dir, static_cast<mode_t>(S_IRWXU));
        if (rt == -1) {
            // coverity[cert_mem52_cpp_violation] The POSIX API "dirname()" is not checked because it always returns a pointer to a null-terminated string, which can never be a nullptr.
            ERROR_LOG("mkdir(" << parent_dir << ") failed:" << std::strerror(errno));
            state = State::ERROR;
        }
        alloc.deallocate(path_str, path_len);
    } else {
        ERROR_LOG("mkfifo(" << fifo_transport_.path_ << ") failed: " << std::strerror(err_num));
        state = State::ERROR;
    }
}

void FifoTransport::FifoStateReleased::CheckFifoStatus() {
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("Application Control FIFO is created successfully");
#endif  // DEBUG_CONTROL_THREAD
    // RULECHECKER_comment(1, 1, check_union_object, "struct stat is posix interface. It must be used. ", true)
    struct stat stat_info = {};

    ara::log::internal::StringType msg_path{};
    msg_path = bosch::vrte::log::kLogIPCBasePath + "/dlt";

    auto rt_stat = OsStat(msg_path.c_str(), &stat_info);
    if (rt_stat == -1) {
        WARN_LOG("stat(" << msg_path.c_str()
                         << ") for log message FIFO failed:" << std::strerror(errno));
    } else {
        auto rt_chown = OsChown(fifo_transport_.path_.c_str(), static_cast<uid_t>(-1), stat_info.st_gid);
        if (rt_chown == -1) {
            WARN_LOG("chown(" << msg_path.c_str()
                              << ") for control fifo failed:" << std::strerror(errno));
        }
    }
}

void FifoTransport::FifoStateReleased::Dispose() {
}

ILogTransportAppCtrl::State FifoTransport::FifoStateReleased::ConnectReadOnly() {
    int fd = OsOpen(fifo_transport_.path_.c_str(),
               static_cast<int>(static_cast<std::uint32_t>(O_RDONLY) | static_cast<std::uint32_t>(O_NONBLOCK)));
    fifo_transport_.fd_.store(fd, std::memory_order_relaxed);
    if (fd == -1) {
        ERROR_LOG("open(" << fifo_transport_.path_.c_str() << ") failed: " << std::strerror(errno));
        fifo_transport_.SetState(State::ERROR);
    } else {
#ifdef DEBUG_CONTROL_THREAD
        DEBUG_LOG("State Acquired for Control FIFO");
#endif  // DEBUG_CONTROL_THREAD
        fifo_transport_.SetState(State::ACQUIRED);
    }

    return fifo_transport_.active_fifo_state_->Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateReleased::Read(void* buf, size_t count, std::atomic_bool *read_loop) {
    (void)buf;
    (void)count;
    (void)read_loop;
    ERROR_LOG("is never supposed to be called");
    return State::ERROR;
}

void FifoTransport::FifoStateAcquired::Dispose() {
    fifo_transport_.Dispose();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateAcquired::ConnectReadOnly() {
    WARN_LOG("FifoStateAcquired::ConnectReadOnly(): Called in unexpeced state");
    return Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateAcquired::Read(void* buf, size_t count, std::atomic_bool *read_loop) {
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("FifoStateAcquired::Read(): Reading from control fifo...");
#endif  // DEBUG_CONTROL_THREAD
    if (buf == nullptr || read_loop == nullptr) {
        ERROR_LOG("Address of FIFO for communication with DLT or read flag is nullptr");
        return State::ERROR;
    }
    size_t bytes_read = 0U;

    std::uint8_t tmp_buf[kLogInjectionMsgMaxSize];
    (void)std::memset(tmp_buf, 0, count);
    while (bytes_read != count) {
        if (read_loop->load(std::memory_order_relaxed) == false) {
            fifo_transport_.SetState(State::SHUTDOWN);
            INFO_LOG("Change state in log framework to State::SHUTDOWN");
            break;
        }
        auto rt = OsRead(fifo_transport_.fd_.load(std::memory_order_relaxed), &(tmp_buf[bytes_read]), count - bytes_read);
        if (rt > 0) {
            bytes_read += static_cast<size_t>(rt);
        } else {
            if (ResultCheckOsRead(rt, errno, read_loop)) {
                continue;
            } else {
                break;
            }
        }
    }
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("FifoStateAcquired::Read(): " << bytes_read << " bytes from control FIFO");
#endif  // DEBUG_CONTROL_THREAD
    std::memcpy(buf, &(tmp_buf[0]), count);
    return fifo_transport_.active_fifo_state_->Id();
}

bool FifoTransport::FifoStateAcquired::ResultCheckOsRead(ssize_t rt, int32_t err_num, std::atomic_bool *read_loop) {
    if (rt < 0) {
        return JudgeErrorNumber(err_num);
    } else {
        return JudgeReadLoopFlag(read_loop);
    }
}

bool FifoTransport::FifoStateAcquired::JudgeErrorNumber(int32_t err_num) {
    if (err_num == EINTR) {
        WARN_LOG("Interrupted by a signal before any data was read. Continue reading FIFO buffer.");
        return true;
    } else if (err_num == EAGAIN) {
        std::this_thread::sleep_for(kLogUserFifoAgainWait);
        DEBUG_LOG("Reading AppCtrl FIFO buffer failed because resource was temporarily unavailable, continue reading FIFO buffer ...");
        return true;
    } else {
        ERROR_LOG("Read failed: " << std::strerror(err_num) << " Change state in log framework to State::ERROR");
        fifo_transport_.SetState(State::ERROR);
        return false;
    }
}

bool FifoTransport::FifoStateAcquired::JudgeReadLoopFlag(std::atomic_bool *read_loop) {
    if ((read_loop != nullptr) && (read_loop->load(std::memory_order_acquire) == false)) {
        INFO_LOG("Change state in log framework to State::SHUTDOWN");
        fifo_transport_.SetState(State::SHUTDOWN);
        return false;
    } else {
        std::this_thread::sleep_for(kLogUserFifoLoopWait);
        return true;
    }
}

void FifoTransport::FifoStateError::Dispose() {
    fifo_transport_.Dispose();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateError::ConnectReadOnly() {
    ERROR_LOG("FifoStateError::ConnectReadOnly(): Should never be called");
    return Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateError::Read(void* buf, size_t count, std::atomic_bool *read_loop) {
    (void)buf;
    (void)count;
    (void)read_loop;
    ERROR_LOG("FifoStateError::Read(): reading in an illegal state");
    return State::ERROR;
}

void FifoTransport::FifoStateShutdown::Dispose() {
    fifo_transport_.Dispose();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateShutdown::ConnectReadOnly() {
    ERROR_LOG("FifoStateShutdown::ConnectReadOnly(): Called in unexpeced state");
    return Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateShutdown::Read(void* buf, size_t count, std::atomic_bool *read_loop) {
    (void)buf;
    (void)count;
    (void)read_loop;
    ERROR_LOG("FifoStateShutdown::Read(): reading in an illegal state");
    return State::ERROR;
}

// clang-format off
// RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "fd_log_msg_ and is_connected_ are already initialized in the header.", true)
// clang-format on
FifoTransport::FifoTransport(const ara::core::String& path, bool is_app_ctrl)
    : ILogTransportAppCtrl(),
      ILogTransportLogMsg(),
      path_{path},
      state_acquired_(*this),
      state_error_(*this),
      state_shutdown_(*this),
      state_released_(*this, is_app_ctrl) {
}

FifoTransport::~FifoTransport() {
    active_fifo_state_->Dispose();
}

void FifoTransport::Dispose() {
    if (fd_.load(std::memory_order_relaxed) != -1) {
        auto rt = OsClose(fd_.load(std::memory_order_relaxed));
        if (rt == -1) {
            ERROR_LOG("close control FIFO failed: " << std::strerror(errno));
        }
    }
    if (OsUnlink(path_.c_str()) != 0) {
        WARN_LOG("could not unlink control FIFO: " << std::strerror(errno));
    }
}

void FifoTransport::SetState(State state) {
    if (state == active_fifo_state_->Id()) {
        return;
    }

    switch (state) {
        case State::RELEASED:
            active_fifo_state_ = &state_released_;
            break;
        case State::ACQUIRED:
            active_fifo_state_ = &state_acquired_;
            break;
        case State::ERROR:
            active_fifo_state_ = &state_error_;
            break;
        case State::SHUTDOWN:
            active_fifo_state_ = &state_shutdown_;
            break;
        default:
            // coverity[autosar_cpp14_a0_1_1_violation] The assigned value is used during error handling.
            ERROR_LOG("FifoTransport::SetState() : Unknown state identifier!");
            active_fifo_state_ = &state_error_;
            break;
    }
}

ILogTransportAppCtrl::State FifoTransport::ConnectReadOnly() {
    std::lock_guard<ara::core::extension::Mutex> lock(mut_);
    return active_fifo_state_->ConnectReadOnly();
}

/// Read from the fifo.
ILogTransportAppCtrl::State FifoTransport::Read(void* buf, size_t count, std::atomic_bool *read_loop) {
    // Note: std::lock_guardara::core::extension::Mutex lock(mut_) here will cause sporadic deadlock for some BTs
    // std::lock_guard<ara::core::extension::Mutex> lock(mut_);
    return active_fifo_state_->Read(buf, count, read_loop);
}

bool FifoTransport::ConnectIPC(std::atomic_bool *keepRunning_, std::uint16_t waitTime) {
    if (is_connected_.load(std::memory_order_relaxed)) {
        return true;
    }

    do {
        // Wait until LogMsgFIFO is created, or break the loop when terminate signal is sent to ConsumerThread
        bool connect_status = Connect(path_);
        if (connect_status) {
#ifdef DEBUG_REMOTE_SINK
            INFO_LOG("FIFO connect successful");
#endif
            is_connected_.store(true, std::memory_order_relaxed);
            return true;
        }
#ifdef DEBUG_REMOTE_SINK
        WARN_LOG("FIFO connect failed. Wait and retry connect ...");
#endif
        std::this_thread::sleep_for(std::chrono::milliseconds(waitTime));
    } while ((keepRunning_ != nullptr) && (keepRunning_->load(std::memory_order_acquire)));
#ifdef DEBUG_REMOTE_SINK
    INFO_LOG("Terminating signal is received");
#endif
    return is_connected_.load(std::memory_order_relaxed);
}

bool FifoTransport::Connect(ara::core::StringView addr_) {
    fd_log_msg_.store(OsOpen(addr_.data(), O_WRONLY), std::memory_order_relaxed);  // open Log Message FIFO. Dlt daemon supposed to create it
    if (fd_log_msg_.load(std::memory_order_relaxed) == -1) {
#ifdef DEBUG_REMOTE_SINK
        ERROR_LOG("Open " << addr_.data() << " failed: " << std::strerror(errno));
#endif
        return false;
    }
    return true;
}

/// Write to the fifo.
bool FifoTransport::Write(struct iovec (&iov)[2], ara::core::StringView msg) {
    auto sz = OsWritev(fd_log_msg_.load(std::memory_order_relaxed), iov, 2);
#ifdef DEBUG_REMOTE_SINK
    DEBUG_LOG("write to FIFO for dlt-daemon written size: " << sz
                                                            << " expected size: " << (iov[0].iov_len + iov[1].iov_len));
#endif
    bool ret = true;
    if (sz == -1) {
        JudgeErrorNumberOsWrite(errno, msg);
        ret = false;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_pointer_arithmetic_with_non_final, "This struct is OS supplied and cannot be given final.", true)
    // clang-format on
    // The max size of iov[0].iov_len + iov[1].iov_len is sizeof(DLTHeader)[32 bytes] + kLogBufMaxMsgSize = 332 bytes
    // coverity[autosar_cpp14_a4_7_1_violation] iov[0].iov_len + iov[1].iov_len never wraps by design.
    if (sz != static_cast<ssize_t>(iov[0].iov_len + iov[1].iov_len)) {
        // clang-format off
        // RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "This struct is OS supplied and cannot be given final.", true)
        // clang-format on
        ERROR_LOG(msg << ": write (sz(" << sz << ") != len(" << static_cast<ssize_t>(iov[0].iov_len + iov[1].iov_len)
                      << "))");
        ret = false;
    }

    return ret;
}

void FifoTransport::JudgeErrorNumberOsWrite(int32_t eno, ara::core::StringView& msg) {
    if (eno == EAGAIN) {
        ERROR_LOG(msg << ": write AGAIN, could not send, try sending again");
    } else if (eno == EPIPE) {
        WARN_LOG(msg << ": write EPIPE, transport was disconnected");
        is_connected_.store(false, std::memory_order_relaxed);
    } else {
        ERROR_LOG(msg << ": write failed with eno " << eno);
    }
}

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch
