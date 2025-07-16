//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
#ifndef BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_H_
#define BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_H_

#include <ara/core/string.h>

#include <cstddef>
#include <tuple>
#include <type_traits>

struct iovec;

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

class ILogTransportAppCtrl {
   public:
    /// Used to track the connection
    enum class State { RELEASED, ACQUIRED, ERROR, SHUTDOWN };

    virtual ~ILogTransportAppCtrl() {
    }
    virtual State Read(void *buf, size_t count, bool &read_loop) = 0;
    virtual State ConnectReadOnly() = 0;
};

class ILogTransportLogMsg {
   public:
    virtual ~ILogTransportLogMsg() {
    }
    virtual bool Write(struct iovec *iov, ara::core::StringView msg) = 0;
    virtual bool ConnectIPC(volatile bool *keepRunning_, std::uint16_t wait_time_) = 0;
};

/// Read from the fifo.
template <typename T, typename std::enable_if<std::is_trivial<T>::value, bool>::type = true>
T Read(ILogTransportAppCtrl &ft, bool &keep_running) {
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
