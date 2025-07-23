// ==============================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------
// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ==============================================================================

#ifndef BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_H_
#define BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_H_

#include "ipc/i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief Control Message Handling Interface
///
/// Example Use:
/// - LogLevelChange Messages processing
/// - Registration in Dispatcher
class IMessageHandler {
   public:
    IMessageHandler() = default;

    IMessageHandler(IMessageHandler const&) = delete;

    IMessageHandler(IMessageHandler&&) = delete;

    virtual ~IMessageHandler() = default;

    IMessageHandler& operator=(IMessageHandler const&) = delete;

    IMessageHandler& operator=(IMessageHandler&&) = delete;

    /// Read and process the payload from the transport
    virtual void Handle(dlt::ILogTransportAppCtrl &transport, std::atomic_bool *keep_running) = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_MESSAGE_HANDLER_H_
