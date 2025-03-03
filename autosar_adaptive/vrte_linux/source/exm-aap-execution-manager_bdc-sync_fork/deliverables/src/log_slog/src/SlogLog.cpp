//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      slogfLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Arnaud Riess
//=============================================================================
#include "log/Logger.hpp"

#include <stdio.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

#define SLOG_EM_CODE   _SLOG_SETCODE((_SLOGC_PRIVATE_START + 1000), 0)

namespace exm
{
namespace log
{

Logger::Logger(): ILog()
{
}

Logger::~Logger()
{
}

void Logger::Log(const Severity severity, const MessageString& message)
{
    switch (severity)
    {
        case Severity::DEBUG:
        {

            (void)slogf(SLOG_EM_CODE, _SLOG_DEBUG1, message.AsStr());
        }
        break;

        case Severity::INFO:
        {
            (void)slogf(SLOG_EM_CODE, _SLOG_INFO, message.AsStr());
        }
        break;

        case Severity::WARN:
        {
            (void)slogf(SLOG_EM_CODE, _SLOG_WARNING, message.AsStr());
        }
        break;

        case Severity::ERROR:
        default:
        {
            (void)slogf(SLOG_EM_CODE, _SLOG_ERROR, message.AsStr());
        }
        break;
    }
}

StdReturnType Logger::Lock()
{
    return StdReturnType::OK;
}

StdReturnType Logger::Unlock()
{
    return StdReturnType::OK;
}

} // namespace log
} // namespace exm
