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

#ifndef BOSCH_VRTE_LOG_CORE_LOG_STATE_CHANGE_HANDLER_H_
#define BOSCH_VRTE_LOG_CORE_LOG_STATE_CHANGE_HANDLER_H_

#include "i_log_manager.h"
#include "i_message_handler.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @brief Handler for LogStateChange messages from the backend
///
/// The handler is associated with a LogManager instance that
/// stores the new state.
/// The message payload is read from the transport.
class LogStateChangeHandler : public IMessageHandler {
   public:
    explicit LogStateChangeHandler(bosch::vrte::log::ILogManager &manager);

    void Handle(bosch::vrte::log::dlt::ILogTransportAppCtrl &transport, std::atomic_bool *keep_running) override;

   private:
    bosch::vrte::log::ILogManager *manager_;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_STATE_CHANGE_HANDLER_H_
