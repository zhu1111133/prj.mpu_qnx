//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "message_dispatcher.h"

#include <sstream>
#include <utility>

#include "core/internal_log.h"

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

void MessageDispatcher::RegisterHandler(std::uint32_t id, std::unique_ptr<IMessageHandler> handler) {
    (void)handler_.emplace(id, std::move(handler));
}

void MessageDispatcher::Dispatch(dlt::ILogTransportAppCtrl *transport, bool &keep_running) {
    if (transport == nullptr) {
        ERROR_LOG("transport is nullptr!");
        return;
    }
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("Dispatch a control message");
#endif  // DEBUG_CONTROL_THREAD
    auto id = Read<std::uint32_t>(*transport, keep_running);

#ifdef DEBUG_CONTROL_THREAD
    std::stringstream ss;
    ss << "Control Message Type: " << id;
    DEBUG_LOG(ss.str());
#endif  // DEBUG_CONTROL_THREAD

    if (!keep_running) {
        return;
    }

    auto it = handler_.find(id);
    if (it != handler_.end()) {
        it->second->Handle(*transport, keep_running);
    } else {
        std::stringstream ss;
        ss << "No handler for  DLT User Control Message with ID=" << id;
        WARN_LOG(ss.str());
    }
}

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch
