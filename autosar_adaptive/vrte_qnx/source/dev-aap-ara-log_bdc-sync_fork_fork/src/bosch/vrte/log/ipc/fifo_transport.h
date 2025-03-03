//=========================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=========================================================================================

#ifndef BOSCH_VRTE_LOG_IPC_FIFO_TRANSPORT_H_
#define BOSCH_VRTE_LOG_IPC_FIFO_TRANSPORT_H_

#include <sys/uio.h>

#include <atomic>

#include "ara/core/string.h"
#include "ara/core/extension/mutex.h"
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
// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "ILogTransportAppCtrl and ILogTransportLogMsg are interface abstract-base classes so they can be derived from, see PWI 64184", false)
class FifoTransport : public ILogTransportAppCtrl, public ILogTransportLogMsg {
   public:
    /// Creates a fifo pipe at the path. If a file already exists
    /// it will be cleaned up before.
    explicit FifoTransport(const ara::core::String& path, bool is_app_ctrl = true);

    FifoTransport() = delete;

    FifoTransport(const FifoTransport&) = delete;

    FifoTransport(FifoTransport&&) = delete;

    FifoTransport& operator=(const FifoTransport&) = delete;

    FifoTransport& operator=(FifoTransport&&) = delete;

    /// Cleanup the fifo pipe
    ~FifoTransport() override;

    /// Attach to the fifo and wait until somebody is on the other side
    State ConnectReadOnly() override;

    /// Read from the fifo, abort when the loop should be exited.
    State Read(void* buf, size_t count, std::atomic_bool *read_loop) override;

    /// Write to the LogMsgFifo
    /// @param[in] iov pointer to the first address of sending data
    /// @param[in] msg contains message type, which is used to print in case of error
    /// @param[out] return write status
    bool Write(struct iovec (&iov)[2], ara::core::StringView msg) override;

    /// @brief loop to do IPC FIFO connecting. If connecting is successful, then
    /// break connecting loop and rise a flag to avoid re-entering connecting loop.
    /// If connecting is failed, then sleeps the thread for a waitTime ms and
    /// reconnect
    /// @param[in] keepRunning indicate running status of consumerThread
    /// @param[in] waitTime time interval (ms) before retry connect
    /// @param[out] return connect status
    bool ConnectIPC(std::atomic_bool *keepRunning, std::uint16_t waitTime) override;

    /// @brief base on enviroment varible to create file descriptor for ipc
    /// unix or ipc fifo. For ipc fifo, the "Application Control FIFO" is read,
    /// and it will be used by DLT Daemon to send control messages back to log from
    /// a specific application. Creating the "Log Message FIFO" is done by
    /// dlt daemon, and later ara::log will use it to send log message to the application
    /// @param[in] addr_ address of IPC FIFO
    /// @param[out] return connect status
    bool Connect(ara::core::StringView addr_);

    void JudgeErrorNumberOsWrite(int32_t eno, ara::core::StringView& msg);
   private:
    class IFifoState : public ILogTransportAppCtrl {
       public:
        explicit IFifoState(FifoTransport& fifo_transport) : ILogTransportAppCtrl(), fifo_transport_(fifo_transport) {
        }

        IFifoState(IFifoState const& ) = delete;

        IFifoState(IFifoState&& )  = delete;

        IFifoState& operator=(IFifoState&& ) = delete;

        IFifoState& operator=(const IFifoState& ) = delete;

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

        FifoStateReleased(FifoStateReleased const& ) = delete;

        FifoStateReleased(FifoStateReleased&& ) = delete;

        ~FifoStateReleased() override = default;

        FifoStateReleased& operator=(FifoStateReleased&& ) = delete;

        FifoStateReleased& operator=(const FifoStateReleased& ) =  delete;

        void Dispose() override;
        State Id() const override {
            return State::RELEASED;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, const size_t count, std::atomic_bool *read_loop) override;
        void CreateFifoDirectory(State& state, int32_t err_num);
        void CheckFifoStatus();
    };

    class FifoStateAcquired final : public IFifoState {
       public:
        FifoStateAcquired() = delete;
        using IFifoState::IFifoState;

        FifoStateAcquired(FifoStateAcquired const& ) = delete;

        FifoStateAcquired(FifoStateAcquired&& ) = delete;

        ~FifoStateAcquired() override = default;

        FifoStateAcquired& operator=(FifoStateAcquired&& ) = delete;

        FifoStateAcquired& operator=(const FifoStateAcquired& ) = delete;

        void Dispose() override;
        State Id() const override {
            return State::ACQUIRED;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, std::atomic_bool *read_loop) override;
        bool ResultCheckOsRead(ssize_t rt, int32_t err_num, std::atomic_bool *read_loop);
        bool JudgeErrorNumber(int32_t err_num);
        bool JudgeReadLoopFlag(std::atomic_bool *read_loop);
    };

    class FifoStateError final : public IFifoState {
       public:
        FifoStateError() = delete;
        using IFifoState::IFifoState;

        FifoStateError(FifoStateError const& ) = delete;

        FifoStateError(FifoStateError&& ) = delete;

        ~FifoStateError() override = default;

        FifoStateError& operator=(FifoStateError&& ) = delete;

        FifoStateError& operator=(const FifoStateError& ) =  delete;

        void Dispose() override;
        State Id() const override {
            return State::ERROR;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, std::atomic_bool *read_loop) override;
    };

    class FifoStateShutdown final : public IFifoState {
       public:
        FifoStateShutdown() = delete;
        using IFifoState::IFifoState;

        FifoStateShutdown(FifoStateShutdown const& ) = delete;

        FifoStateShutdown(FifoStateShutdown && ) = delete;

        ~FifoStateShutdown() override = default;

        FifoStateShutdown& operator=(FifoStateShutdown&& ) = delete;

        FifoStateShutdown& operator=(const FifoStateShutdown& ) =  delete;

        void Dispose() override;
        State Id() const override {
            return State::SHUTDOWN;
        }
        State ConnectReadOnly() override;
        State Read(void* buf, size_t count, std::atomic_bool *read_loop) override;
    };

    void SetState(State state);
    void Dispose();

    /// @brief get message log fifo path
    static ara::core::String GetLogMsgFiFoPath(ara::core::String path);

    /// fifo filesystem path
    ara::core::String path_;

    /// fifo os file descriptor
    std::atomic_int fd_{-1};

    /// @brief remote sink file descriptor, at which dlt messages will be sent.
    /// Type of file descriptor depends on environment variable. It is created by
    /// dlt daemon. For UNIX socket, it is bi-directional.
    std::atomic_int fd_log_msg_{-1};

    /// @brief IPC connect status
    std::atomic_bool is_connected_{false};

    /// @brief Pointer to active fifostate instance (always valid)
    IFifoState* active_fifo_state_ = &state_released_;
    mutable ara::core::extension::Mutex mut_;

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
