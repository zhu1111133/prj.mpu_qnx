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

#ifndef BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CHANGE_HANDLER_H_
#define BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CHANGE_HANDLER_H_

#include "i_log_manager.h"
#include "i_message_handler.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @brief Handler for LogLevelChange messages from the backend
///
/// The handler is associated with a LogManager instance that
/// forwards the level change to the appropriate channel.
/// The message payload is read from the transport.
///
/// Example Uses:
/// - As handler for DLT SetConsoleLogLevel/SetRemoteLoglevel messages (service id 0x00000001 [PRS_Dlt_00194])
class LogLevelChangeHandler : public IMessageHandler {
   public:
    explicit LogLevelChangeHandler(bosch::vrte::log::ILogManager &manager);

    void Handle(bosch::vrte::log::dlt::ILogTransportAppCtrl &transport, std::atomic_bool *keep_running) override;

   private:
    bosch::vrte::log::ILogManager *manager_;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_LEVEL_CHANGE_HANDLER_H_
