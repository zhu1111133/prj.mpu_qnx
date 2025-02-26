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
#include "core/log_state_change_handler.h"

#include "core/internal_log.h"
#include "dlt/dlt_user_shared.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

LogStateChangeHandler::LogStateChangeHandler(ILogManager &manager) : IMessageHandler(), manager_{&manager} {
}

void LogStateChangeHandler::Handle(dlt::ILogTransportAppCtrl &transport, std::atomic_bool *keep_running) {
    if (keep_running == nullptr) {
        return;
    }

    auto msg = dlt::Read<DltUserControlMsgLogState>(transport, keep_running);

    if (!keep_running->load(std::memory_order_acquire)) {
        return;
    }

    auto client_state = static_cast<ara::log::ClientState>(msg.log_state);
    manager_->LogStateChange(client_state);
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
