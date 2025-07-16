//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef BOSCH_VRTE_LOG_IPC_FIFO_TRANSPORT_H_
#define BOSCH_VRTE_LOG_IPC_FIFO_TRANSPORT_H_

#include <sys/uio.h>

#include "ara/core/string.h"
#include "ipc/i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

/// Creates and opens a fifo for reading
///
/// Example Uses:
/// - Used to create the control fifo in dltpipes/ to receive commans from
///   the logging backend.
///
/// Example Code:
///
///     FifoTransport ft{"./dlt1239"};
///     ft.ConnectReadOnly();
///     auto i = Read<std::uint32_t>(&ft);
class FifoTransport : public ILogTransportAppCtrl, public ILogTransportLogMsg {
   public:
    /// Creates a fifo pipe at the path. If a file already exists
    /// it will be cleaned up before.
    explicit FifoTransport(const ara::core::String& path, bool is_app_ctrl = true);

    FifoTransport() = delete;
    FifoTransport(const FifoTransport&) = delete;
    FifoTransport& operator=(const FifoTransport&) = delete;

    /// Cleanup the fifo pipe
    ~FifoTransport() override;

    /// Attach to the fifo and wait until somebody is on the other side
    State ConnectReadOnly() override;

    /// Read from the fifo, abort when the loop should be exited.
    State Read(void* buf, size_t count, bool& read_loop) override;

    /// Write to the LogMsgFifo
    /// @param[in] iov pointer to the first address of sending data
    /// @param[in] msg contains message type, which is used to print in case of error
    /// @param[out] return write status
    bool Write(struct iovec* iov, ara::core::StringView msg) override;

    /// @brief loop to do IPC FIFO connecting. If connecting is successful, then
    /// break connecting loop and rise a flag to avoid re-entering connecting loop.
    /// If connecting is failed, then sleeps the thread for a wait_time_ ms and
    /// reconnect
    /// @param[in] keepRunning_ indicate running status of consumerThread
    /// @param[in] wait_time_ time interval (ms) before retry connect
    /// @param[out] return connect status
    bool ConnectIPC(volatile bool* keepRunning_, std::uint16_t wait_time_) override;

    /// @brief base on enviroment varible to create file descriptor for ipc
    /// unix or ipc fifo. For ipc fifo, the "Application Control FIFO" is read,
    /// and it will be used by DLT Daemon to send control messages back to log from
    /// a specific application. Creating the "Log Message FIFO" is done by
    /// dlt daemon, and later ara::log will use it to send log message to the application
    /// @param[in] addr_ address of IPC FIFO
    /// @param[out] return connect status
    bool Connect(ara::core::String addr_);

   private:
    class IFifoState : public ILogTransportAppCtrl {
       public:
        explicit IFifoState(FifoTransport& fifo_transport) : fifo_transport_(fifo_transport) {
        }
        virtual void Dispose() = 0;
        virtual State Id() const = 0;
        virtual ~IFifoState() override = default;

       protected:
        FifoTransport& fifo_transport_;
    };

    class FifoStateReleased final : public IFifoState {
       public:
        FifoStateReleased() = delete;
        FifoStateReleased(FifoTransport& fifo_transport, bool is_app_ctrl);
        ~FifoStateReleased() override = default;
        void Dispose() override;
        State Id() const override {
            return State::RELEASED;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, bool& read_loop) override;
    };

    class FifoStateAcquired final : public IFifoState {
       public:
        FifoStateAcquired() = delete;
        explicit FifoStateAcquired(FifoTransport& fifo_transport) : IFifoState(fifo_transport) {
        }
        ~FifoStateAcquired() override = default;
        void Dispose() override;
        State Id() const override {
            return State::ACQUIRED;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, bool& read_loop) override;
    };

    class FifoStateError final : public IFifoState {
       public:
        FifoStateError() = delete;
        explicit FifoStateError(FifoTransport& fifo_transport) : IFifoState(fifo_transport) {
        }
        ~FifoStateError() override = default;
        void Dispose() override;
        State Id() const override {
            return State::ERROR;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, bool& read_loop) override;
    };

    class FifoStateShutdown final : public IFifoState {
       public:
        FifoStateShutdown() = delete;
        explicit FifoStateShutdown(FifoTransport& fifo_transport) : IFifoState(fifo_transport) {
        }
        ~FifoStateShutdown() override = default;
        void Dispose() override;
        State Id() const override {
            return State::SHUTDOWN;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, bool& read_loop) override;
    };

    void SetState(State state);
    void Dispose();

    /// @brief get message log fifo path
    static ara::core::String GetLogMsgFiFoPath(ara::core::String path);

    /// fifo filesystem path
    ara::core::String path_;

    /// fifo os file descriptor
    int fd_ = -1;

    /// @brief remote sink file descriptor, at which dlt messages will be sent.
    /// Type of file descriptor depends on environment variable. It is created by
    /// dlt daemon. For UNIX socket, it is bi-directional.
    int fd_log_msg_;

    /// @brief IPC connect status
    bool is_connected_;

    /// @brief Pointer to active fifostate instance (always valid)
    IFifoState* active_fifo_state_ = &state_released_;

    FifoStateAcquired state_acquired_;
    FifoStateError state_error_;
    FifoStateShutdown state_shutdown_;
    // This is declared as the last state, since in its ctor, it is
    // changing states to one of the above
    FifoStateReleased state_released_;
};

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_FIFO_TRANSPORT_H_
