//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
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
    MOCK_METHOD3(Read, State(void*, const size_t, bool&));
    MOCK_METHOD0(ConnectReadOnly, State());
    MOCK_METHOD2(Write, bool(struct iovec*, ara::core::StringView));
    MOCK_METHOD2(ConnectIPC, bool(volatile bool*, std::uint16_t));
};

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_I_LOG_TRANSPORT_MOCK_H_
