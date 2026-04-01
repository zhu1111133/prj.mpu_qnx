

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

/// @file         src/lib/log/aralogchannel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <sstream>
#include "aralogchannel.hpp"
#include "logger.hpp"

// PRQA S 4211 EOF # 4211 inline function definition in included header

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void AralogChannel::write(const std::shared_ptr<LogContext>& ctx)
{
    if (m_logLevel > ctx->getLogLevel()) {
        return;
    }
    // WORKAROUND for dlt only supports up to 180 characters for one line case aralog crash
    const std::size_t moduleLength = ctx->getModule().size();
    const std::size_t strLength = ctx->str().size();
    const std::size_t maxStrLength = m_maxLineSize - moduleLength - 1;  // 1 for while space between module and str
    if (strLength > maxStrLength) {
        std::size_t start = 0;
        while (start < strLength) {
            const std::size_t subLength = std::min(maxStrLength, strLength - start);
            write(ctx->getModule(), ctx->getLogLevel(), ctx->str().substr(start, subLength));
            start += subLength;
        }
    }
    else {
        write(ctx->getModule(), ctx->getLogLevel(), ctx->str());
    }
}

void AralogChannel::write(const String& module, LogLevel level, const String& str)
{
    std::stringstream ss;
    ss << module << str;
    switch (level) {
    case LogLevel::LInfo: {
        m_logger.LogInfo() << ss.str();
        break;
    }
    case LogLevel::LError: {
        m_logger.LogError() << ss.str();
        break;
    }
    case LogLevel::LWarn: {
        m_logger.LogWarn() << ss.str();
        break;
    }
    case LogLevel::LDebug: {
        m_logger.LogDebug() << ss.str();
        break;
    }
    case LogLevel::LTrace: {
        m_logger.LogVerbose() << ss.str();
        break;
    }
    default: {
        break;
    }
    }
}

AralogChannel::AralogChannel(const String& ctxID, const String& name, LogLevel level, UInt16 maxLineSize)
    : LogChannel{name, level}
    , m_logger{ara::log::CreateLogger(ctxID, name)}
    , m_maxLineSize{maxLineSize}
{
}

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
