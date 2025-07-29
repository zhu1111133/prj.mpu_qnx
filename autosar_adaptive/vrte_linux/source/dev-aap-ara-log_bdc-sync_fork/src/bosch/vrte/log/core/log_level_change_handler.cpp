// ==============================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ==============================================================================
#include "core/log_level_change_handler.h"

#include "core/internal_log.h"
#include "dlt/dlt_user_shared.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

LogLevelChangeHandler::LogLevelChangeHandler(ILogManager &manager) : manager_{&manager} {
}

void LogLevelChangeHandler::Handle(dlt::ILogTransportAppCtrl &transport, bool &keep_running) {
    auto msg = dlt::Read<DltUserControlMsgLogLevel>(transport, keep_running);

    if (!keep_running) {
        return;
    }

    manager_->LogLevelChange(msg.log_level_pos, msg.log_level, msg.trace_status);
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
