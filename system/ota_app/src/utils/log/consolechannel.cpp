

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/log/consolechannel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "consolechannel.hpp"
#include "logger.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void ConsoleChannel::write(const std::shared_ptr<LogContext>& ctx)
{
    if (m_logLevel > ctx->getLogLevel()) {
        return;
    }
    const std::lock_guard<std::mutex> lock(m_logMutex);
    format(*Logger::get(), std::cout, ctx);
}
ConsoleChannel::ConsoleChannel(const String& name, LogLevel level)
    : LogChannel{name, level}
{
}
}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
