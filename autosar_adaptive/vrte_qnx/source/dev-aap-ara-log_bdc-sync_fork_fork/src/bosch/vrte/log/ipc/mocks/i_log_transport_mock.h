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
#ifndef BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_MOCK_H_
#define BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_MOCK_H_

#include <gmock/gmock.h>

#include "../i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

/// @brief Mock for the ILogTransport interface
class LogTransportMock : public ILogTransportAppCtrl, public ILogTransportLogMsg {
   public:
    MOCK_METHOD3(Read, State(void *buf, const size_t count, std::atomic_bool *read_loop));
    MOCK_METHOD0(ConnectReadOnly, State());
    MOCK_METHOD2(Write, bool(struct iovec (&iov)[2], ara::core::StringView msg));
    MOCK_METHOD2(ConnectIPC, bool(std::atomic_bool *keepRunning, std::uint16_t waitTime));
};

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_MOCK_H_
