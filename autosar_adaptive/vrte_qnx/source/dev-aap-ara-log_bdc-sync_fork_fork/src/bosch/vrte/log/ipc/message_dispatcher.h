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

#ifndef BOSCH_VRTE_LOG_IPC_MESSAGE_DISPATCHER_H_
#define BOSCH_VRTE_LOG_IPC_MESSAGE_DISPATCHER_H_

#include <memory>
#include <unordered_map>

#include "i_message_dispatcher.h"

namespace bosch {
namespace vrte {
namespace log {
namespace dlt {

/// @brief Identify next message on the transport and call the associated handler
class MessageDispatcher : public IMessageDispatcher {
   public:
    /// @brief Add a handler for a message id
    void RegisterHandler(std::uint32_t id, std::unique_ptr<IMessageHandler> handler) override;

    /// @brief Identify message and lookup handler
    void Dispatch(dlt::ILogTransportAppCtrl & transport, std::atomic_bool *keep_running) override;

   private:
    std::unordered_map<std::uint32_t, std::unique_ptr<IMessageHandler>> handler_{};
};

}  // namespace dlt
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_MESSAGE_DISPATCHER_H_
