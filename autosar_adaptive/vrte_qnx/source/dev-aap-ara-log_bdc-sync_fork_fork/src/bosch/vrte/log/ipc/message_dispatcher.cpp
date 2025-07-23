//========================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------
// [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//========================================================================================

#include "message_dispatcher.h"

#include <sstream>
#include <utility>

#include "core/internal_log.h"
#ifdef DEBUG_CONTROL_THREAD
#include <dlt/dlt_user_shared_cfg.h>
#endif  // DEBUG_CONTROL_THREAD

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

void MessageDispatcher::RegisterHandler(std::uint32_t id, std::unique_ptr<IMessageHandler> handler) {
    (void)handler_.emplace(id, std::move(handler));
}

void MessageDispatcher::Dispatch(dlt::ILogTransportAppCtrl & transport, std::atomic_bool *keep_running) {
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("Dispatch a control message");
#endif  // DEBUG_CONTROL_THREAD
    if (keep_running == nullptr) {
        return;
    }
    auto id = Read<std::uint32_t>(transport, keep_running);

#ifdef DEBUG_CONTROL_THREAD
    switch (id) {
        case static_cast<std::uint32_t>(DLT_USER_MESSAGE_LOG_LEVEL):
            DEBUG_LOG("Received Control Message from dlt-daemon Type : " << id << " " << "DLT_USER_MESSAGE_LOG_LEVEL");
            break;
        case static_cast<std::uint32_t>(DLT_USER_MESSAGE_LOG_STATE):
            DEBUG_LOG("Received Control Message from dlt-daemon Type : " << id << " " << "DLT_USER_MESSAGE_LOG_STATE");
            break;
        default:
            DEBUG_LOG("Received Control Message from dlt-daemon Type : " << id << " " << "Unused message type");
            break;
    }
#endif  // DEBUG_CONTROL_THREAD
    if (!keep_running->load(std::memory_order_acquire)) {
        return;
    }

    auto it = handler_.find(id);
    if (it != handler_.end()) {
        it->second->Handle(transport, keep_running);
    } else {
        WARN_LOG("No handler for  DLT User Control Message with ID=" << id);
    }
}

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch
