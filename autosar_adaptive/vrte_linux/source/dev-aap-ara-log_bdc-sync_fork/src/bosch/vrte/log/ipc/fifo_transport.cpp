//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ipc/fifo_transport.h"

#include <fcntl.h>
#include <libgen.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <thread>

#include "core/config.h"
#include "core/internal_log.h"

#undef INFO_LOG
#define INFO_LOG (void)

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

FifoTransport::FifoStateReleased::FifoStateReleased(FifoTransport& fifo_transport, bool is_app_ctrl)
    : IFifoState(fifo_transport) {
    (void)signal(SIGPIPE, SIG_IGN);  // Needed for EPIPE handling
    if (!is_app_ctrl) {
        return;
    }

    if (fifo_transport_.path_.empty()) {
        ERROR_LOG("FifoStateReleased::Init(): path_ is empty!");
        fifo_transport_.SetState(State::ERROR);
        return;
    }

    if (unlink(fifo_transport_.path_.c_str()) == 0) {
        INFO_LOG("FifoStateReleased::Init(): cleanup of old fifo was needed");
    }

    State state = Id();

    while (state != State::ERROR) {
        auto rt = mkfifo(fifo_transport_.path_.c_str(), static_cast<std::uint32_t>(S_IRUSR) | static_cast<std::uint32_t>(S_IWUSR) | static_cast<std::uint32_t>(S_IWGRP) | static_cast<std::uint32_t>(S_IRGRP));
        if (rt == -1) {
            if (errno == ENOENT) {
                // !! this is doing a malloc !!
                auto path_str = strdup(fifo_transport_.path_.c_str());  // Needed because dirname() can change it
                auto parent_dir = dirname(path_str);
                rt = mkdir(parent_dir, static_cast<mode_t>(S_IRWXU));
                if (rt == -1) {
                    std::stringstream ss;
                    ss << "FifoStateReleased::Init(): mkdir(" << parent_dir << ") failed:" << std::strerror(errno);
                    ERROR_LOG(ss.str());
                    state = State::ERROR;
                }
                free(path_str);
            } else {
                std::stringstream ss;
                ss << "FifoStateReleased::Init(): mkfifo(" << fifo_transport_.path_
                   << ") failed: " << std::strerror(errno);
                ERROR_LOG(ss.str());
                state = State::ERROR;
            }
        } else {
#ifdef DEBUG_CONTROL_THREAD
            DEBUG_LOG("Application Control FIFO is created successfully");
#endif  // DEBUG_CONTROL_THREAD
            break;
        }
    }

    fifo_transport_.SetState(state);
}

void FifoTransport::FifoStateReleased::Dispose() {
}

ILogTransportAppCtrl::State FifoTransport::FifoStateReleased::ConnectReadOnly() {
    fifo_transport_.fd_ = open(fifo_transport_.path_.c_str(),
                        static_cast<int>(static_cast<std::uint32_t>(O_RDONLY) | static_cast<std::uint32_t>(O_NONBLOCK)));
    if (fifo_transport_.fd_ == -1) {
        std::stringstream ss;
        ss << "FifoTransport::FifoStateReleased(): open failed: " << std::strerror(errno);
        ERROR_LOG(ss.str());
        fifo_transport_.SetState(State::ERROR);
    } else {
#ifdef DEBUG_CONTROL_THREAD
        DEBUG_LOG("FifoTransport::FifoStateReleased(): State Acquired for Control FIFO");
#endif  // DEBUG_CONTROL_THREAD
        fifo_transport_.SetState(State::ACQUIRED);
    }

    return fifo_transport_.active_fifo_state_->Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateReleased::Read(void* buf, size_t count, bool& read_loop) {
    (void)buf;
    (void)count;
    (void)read_loop;
    ERROR_LOG("FifoStateReleased::Read() is never supposed to be called");
    return State::ERROR;
}

void FifoTransport::FifoStateAcquired::Dispose() {
    fifo_transport_.Dispose();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateAcquired::ConnectReadOnly() {
    WARN_LOG("FifoStateAcquired::ConnectReadOnly(): Called in unexpeced state");
    return Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateAcquired::Read(void* buf, size_t count, bool& read_loop) {
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("FifoStateAcquired::Read(): Reading from control fifo...");
#endif  // DEBUG_CONTROL_THREAD
    if (buf == nullptr) {
        ERROR_LOG("buf is nullptr!");
        return State::ERROR;
    }
    size_t bytes_read = 0U;
    while (bytes_read != count) {
        if (read_loop == false) {
            fifo_transport_.SetState(State::SHUTDOWN);
            break;
        }
        auto rt = read(fifo_transport_.fd_, reinterpret_cast<std::uint8_t*>(buf) + bytes_read, count - bytes_read);
        if (rt < 0) {
            if (errno == EINTR) {
                continue;
            } else if (errno == EAGAIN) {
                std::this_thread::sleep_for(kLogUserFifoAgainWait);
                continue;
            } else {
                std::stringstream ss;
                ss << "FifoStateAcquired::Read(): read failed: " << std::strerror(errno);
                ERROR_LOG(ss.str());
                fifo_transport_.SetState(State::ERROR);
                break;
            }
        } else {
            if (rt == 0) {
                if (read_loop == false) {
                    fifo_transport_.SetState(State::SHUTDOWN);
                    break;
                }
                std::this_thread::sleep_for(kLogUserFifoLoopWait);
                continue;
            }
            bytes_read += static_cast<size_t>(rt);
        }
    }
#ifdef DEBUG_CONTROL_THREAD
    std::stringstream ss;
    ss << "FifoStateAcquired::Read(): " << bytes_read << " bytes from control FIFO";
    DEBUG_LOG(ss.str());
#endif  // DEBUG_CONTROL_THREAD
    return fifo_transport_.active_fifo_state_->Id();
}

void FifoTransport::FifoStateError::Dispose() {
    fifo_transport_.Dispose();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateError::ConnectReadOnly() {
    ERROR_LOG("FifoStateError::ConnectReadOnly(): Should never be called");
    return Id();
}

ILogTransportAppCtrl::State FifoTransport::FifoStateError::Read(void* buf, size_t count, bool& read_loop) {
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

ILogTransportAppCtrl::State FifoTransport::FifoStateShutdown::Read(void* buf, size_t count, bool& read_loop) {
    (void)buf;
    (void)count;
    (void)read_loop;
    ERROR_LOG("FifoStateShutdown::Read(): reading in an illegal state");
    return State::ERROR;
}

FifoTransport::FifoTransport(const ara::core::String& path, bool is_app_ctrl)
    : path_{path},
      is_connected_{false},
      state_acquired_(*this),
      state_error_(*this),
      state_shutdown_(*this),
      state_released_(*this, is_app_ctrl) {
}

FifoTransport::~FifoTransport() {
    active_fifo_state_->Dispose();
}

void FifoTransport::Dispose() {
    if (fd_ != -1) {
        auto rt = close(fd_);
        if (rt == -1) {
            std::stringstream ss;
            ss << "FifoTransport::Dispose(): close failed: " << std::strerror(errno);
            ERROR_LOG(ss.str());
        }
    }
    if (unlink(path_.c_str()) != 0) {
        std::stringstream ss;
        ss << "FifoTransport::Dispose(): could not unlink fifo: " << std::strerror(errno);
        WARN_LOG(ss.str());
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
            ERROR_LOG("FifoTransport::SetState() : Unknown state identifier!");
            active_fifo_state_ = &state_error_;
            break;
    }
}

ILogTransportAppCtrl::State FifoTransport::ConnectReadOnly() {
    return active_fifo_state_->ConnectReadOnly();
}

/// Read from the fifo.
ILogTransportAppCtrl::State FifoTransport::Read(void* buf, size_t count, bool& read_loop) {
    return active_fifo_state_->Read(buf, count, read_loop);
}

bool FifoTransport::ConnectIPC(volatile bool* keepRunning_, std::uint16_t wait_time_) {
    ara::core::String addr_;
    if (!is_connected_) {
#ifdef DEBUG_REMOTE_SINK
        std::stringstream ss;
#endif
        do {
            // Wait until LogMsgFIFO is created, or break the loop when terminate signal is sent to ConsumerThread
            bool connect_status = Connect(path_);
            if (connect_status) {
#ifdef DEBUG_REMOTE_SINK
                ss << "FIFO connect successful\n";
                INFO_LOG(ss.str());
#endif
                is_connected_ = true;
                return is_connected_;
            }
#ifdef DEBUG_REMOTE_SINK
            ss << "FIFO connect failed. Wait and retry connect ...\n";
            WARN_LOG(ss.str());
#endif
            std::this_thread::sleep_for(std::chrono::milliseconds(wait_time_));
        } while ((keepRunning_ != nullptr) && (*keepRunning_));
#ifdef DEBUG_REMOTE_SINK
        ss << "Terminating signal is received\n";
        INFO_LOG(ss.str());
#endif
    }
    return is_connected_;
}

bool FifoTransport::Connect(ara::core::String addr_) {
    fd_log_msg_ = open(addr_.data(), O_WRONLY, 0644);  // open Log Message FIFO. Dlt daemon supposed to create it

    if (fd_log_msg_ == -1) {
#ifdef DEBUG_REMOTE_SINK
        std::stringstream ss;
        ss << "FifoTransport::Connect(): Open " << addr_.data() << " failed.";
        ERROR_LOG(ss.str());
#endif
        return false;
    }
    return true;
}

/// Write to the fifo.
bool FifoTransport::Write(struct iovec* iov, ara::core::StringView msg) {
    if (iov == nullptr) {
        std::stringstream ss;
        ss << "iov is nullptr!";
        ERROR_LOG(ss.str());
        return false;
    }
    auto sz = writev(fd_log_msg_, iov, 2);
    bool ret = true;
    if (sz == -1) {
        auto eno = errno;
        std::stringstream ss;
        if (eno == EAGAIN) {
            ss << msg << ": write AGAIN, could not send";
            ERROR_LOG(ss.str());
        } else if (eno == EPIPE) {
            ss << msg << ": write EPIPE, transport was disconnected";
            WARN_LOG(ss.str());
            is_connected_ = false;
        } else {
            ss << msg << ": write failed with eno " << eno;
            ERROR_LOG(ss.str());
        }
        ret = false;
    }

    if (sz != static_cast<ssize_t>(iov[0].iov_len + iov[1].iov_len)) {
        std::stringstream ss;
        ss << msg << ": write (sz(" << sz << ") != len(" << static_cast<ssize_t>(iov[0].iov_len + iov[1].iov_len)
           << "))";
        ERROR_LOG(ss.str());
        ret = false;
    }

    return ret;
}

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch
