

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

/// @file         src/lib/log/logchannel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <unistd.h>
#include "logchannel.hpp"
#include "logcontextcapturer.hpp"
#include "logger.hpp"
#include "timehelper.hpp"
#include <iomanip>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
LogChannel::LogChannel(const String& name, const LogLevel level)
    : m_channelName{name}
    , m_logLevel{level}
{
}
void LogChannel::setLogLevel(LogLevel logLevel)
{
    m_logLevel = logLevel;
}

const String& LogChannel::getChannelName() const&
{
    return m_channelName;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void LogChannel::format(const Logger& logger, std::ostream& ost, const std::shared_ptr<LogContext>& ctx, Bool enableColor, Bool enableDetail)
{
    std::ignore = logger;
    if (!enableDetail && ctx->str().empty()) {
        return;
    }

    const std::ios::fmtflags ostFlag(ost.flags());
    if (enableColor) {
        ost << std::get<1>(LogContext::getColorTable(ctx->getLogLevel()));
    }
    ost << ctx->getTimeStamp() << " ";

    ost << std::get<2>(LogContext::getColorTable(ctx->getLogLevel()));
    ost << " (" << ctx->getThreadName() << ")";
    ost << " " << std::setw(15) << std::left << ctx->getModule();
    ost << " | ";

    if (enableDetail) {
        ost << ctx->getModule() << "[" << getpid() << "-" << ctx->getThreadName();
        ost << "] " << ctx->getFile() << ":" << ctx->getLine() << " " << ctx->getFunction() << " | ";
    }

    ost << ctx->str();

    if (enableColor) {
        // clear color
        ost << CLEAR_COLOR;
    }
    ost << std::endl;
    std::ignore = ost.flags(ostFlag);
}

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
