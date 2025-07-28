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
#ifndef BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_H_
#define BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_H_

#include <ara/core/string.h>
#include <sys/uio.h>

#include <atomic>
#include <cstddef>
#include <tuple>
#include <type_traits>

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

class ILogTransportAppCtrl {
   public:
    /// Used to track the connection
    enum class State { RELEASED, ACQUIRED, ERROR, SHUTDOWN };

    ILogTransportAppCtrl() = default;

    ILogTransportAppCtrl(ILogTransportAppCtrl const &) = delete;

    ILogTransportAppCtrl(ILogTransportAppCtrl &&) = delete;

    virtual ~ILogTransportAppCtrl() = default;

    ILogTransportAppCtrl &operator=(ILogTransportAppCtrl const &) = delete;

    ILogTransportAppCtrl &operator=(ILogTransportAppCtrl &&) = delete;

    virtual State Read(void *buf, size_t count, std::atomic_bool *read_loop) = 0;
    virtual State ConnectReadOnly() = 0;
};

class ILogTransportLogMsg {
   public:
    ILogTransportLogMsg() = default;
    ILogTransportLogMsg(ILogTransportLogMsg const &) = delete;
    ILogTransportLogMsg(ILogTransportLogMsg &&) = delete;
    virtual ~ILogTransportLogMsg() = default;
    ILogTransportLogMsg &operator=(ILogTransportLogMsg const &) = delete;
    ILogTransportLogMsg &operator=(ILogTransportLogMsg &&) = delete;
    virtual bool Write(struct iovec (&iov)[2], ara::core::StringView msg) = 0;
    virtual bool ConnectIPC(std::atomic_bool *keepRunning, std::uint16_t waitTime) = 0;
};

/// Read from the fifo.
template <typename T, typename std::enable_if<std::is_trivial<T>::value, bool>::type = true>
T Read(ILogTransportAppCtrl &ft, std::atomic_bool *keep_running) {
    T t;

    auto s = ft.Read(&t, sizeof(T), keep_running);
    std::ignore = s;

    return t;
}

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_H_
