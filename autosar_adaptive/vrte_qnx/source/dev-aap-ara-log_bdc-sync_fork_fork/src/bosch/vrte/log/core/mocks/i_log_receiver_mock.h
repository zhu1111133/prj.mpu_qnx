//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_MOCK_H_

#include <gmock/gmock.h>

#include <memory>

#include "core/i_log_receiver.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @brief Mock for the log receiver (thread)
struct LogReceiverMock : ILogReceiver {
    MOCK_METHOD0(Start, void());
    MOCK_METHOD0(Stop, void());
    MOCK_METHOD0(Setup, void());
    MOCK_METHOD1(SetControlTransport, void(std::unique_ptr<dlt::ILogTransportAppCtrl>& transport));
    MOCK_METHOD1(SetControlDispatcher, void(std::unique_ptr<IMessageDispatcher>& dispatcher));
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_MOCK_H_
