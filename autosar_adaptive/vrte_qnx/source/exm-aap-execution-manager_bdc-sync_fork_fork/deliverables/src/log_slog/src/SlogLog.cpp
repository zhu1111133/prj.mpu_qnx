//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      slogfLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Arnaud Riess
//====================================================================================
#include "log/Logger.hpp"

#include <stdio.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>

#define SLOG_EM_CODE _SLOG_SETCODE((_SLOGC_PRIVATE_START + 1000), 0)

namespace exm
{
namespace log
{

Logger::Logger() : ILog() {}

Logger::~Logger() {}

void Logger::LogStop()
{
    logStopFlg = true;
}

void Logger::Log(const Severity severity, const MessageString& message)
{
    if (!logStopFlg)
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
