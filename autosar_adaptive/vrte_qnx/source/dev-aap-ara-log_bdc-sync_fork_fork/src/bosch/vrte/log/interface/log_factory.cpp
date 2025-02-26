//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file     ar2111_log_factory.cpp
/// @brief    AR-21-11 Log factory
//=============================================================================

#include "interface/log_factory.h"

#include <memory>

#include "ara/log/logger.h"
#include "core/log_channel.h"

using ara::core::StringView;
using ara::log::LogLevel;

namespace bosch {
namespace vrte {
namespace log {

std::unique_ptr<ILogger> AR2111LogFactory::CreateLogger(ILogChannel *log_channel) {
    // RULECHECKER_comment(1, 1, check_new_operator, "Overloaded new operator is used to avoid heap allocation.", true)
    return std::unique_ptr<ILogger>(new (std::nothrow) ara::log::Logger{log_channel});
}

ara::log::LogStream AR2111LogFactory::CreateLogStream(ILogChannel *log_channel, LogLevel log_level) {
    return ara::log::LogStream(log_level, log_channel);
}

std::unique_ptr<ILogChannel> AR2111LogFactory::CreateLogChannel(StringView id, StringView description,
                                                                const ara::log::LogChannelLevel channel_levels) {
    // RULECHECKER_comment(1, 1, check_new_operator, "Overloaded new operator is used to avoid heap allocation.", true)
    auto lgr = new (std::nothrow) LogChannel{shared_from_this(), id, description, std::move(channel_levels)};
    return std::unique_ptr<ILogChannel>(lgr);
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
