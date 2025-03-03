// ==============================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------
// @copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ==============================================================================

#ifndef BOSCH_VRTE_LOG_I_MESSAGE_DISPATCHER_H_
#define BOSCH_VRTE_LOG_I_MESSAGE_DISPATCHER_H_

#include <memory>

#include "i_message_handler.h"
#include "ipc/i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief Identify next message on the transport and call the associated handler
///
/// Example Usage:
/// - In the ReceiverThread to handle DLT user control messages
/// - Setup in `ara_core_fcinit`
class IMessageDispatcher {
   public:
    IMessageDispatcher() = default;

    IMessageDispatcher(IMessageDispatcher const&) = delete;

    IMessageDispatcher(IMessageDispatcher&&) = delete;

    virtual ~IMessageDispatcher() = default;

    IMessageDispatcher& operator=(IMessageDispatcher const&) = delete;

    IMessageDispatcher& operator=(IMessageDispatcher&&) = delete;

    /// @brief Add a handler for a message id and takes over the ownership
    virtual void RegisterHandler(std::uint32_t id, std::unique_ptr<IMessageHandler> handler) = 0;

    /// @brief Identify message and lookup handler
    virtual void Dispatch(dlt::ILogTransportAppCtrl & transport, std::atomic_bool *keep_running) = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_MESSAGE_DISPATCHER_H_
