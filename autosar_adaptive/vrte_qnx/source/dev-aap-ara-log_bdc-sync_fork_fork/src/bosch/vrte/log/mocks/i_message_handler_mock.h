// =========================================================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------------------------------------
// @copyright (c) [2022-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =========================================================================================================

#ifndef BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_MOCK_H_
#define BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_MOCK_H_

#include <gmock/gmock.h>

#include "i_message_handler.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief Mock for IMessageHandler
struct MessageHandlerMock : IMessageHandler {
    MOCK_METHOD2(Handle, void(dlt::ILogTransportAppCtrl &transport, std::atomic_bool *keep_running));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_MOCK_H_
