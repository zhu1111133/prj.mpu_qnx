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
/// @file      PrintfLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Arnaud Riess
//====================================================================================
#include "log/Logger.hpp"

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
                printf("[DEBUG][%s]\n", message.AsStr());
            }
            break;

            case Severity::INFO:
            {
                printf("[INFO][%s]\n", message.AsStr());
            }
            break;

            case Severity::WARN:
            {
                printf("[WARN][%s]\n", message.AsStr());
            }
            break;

            case Severity::ERROR:
            default:
            {
                printf("[ERROR][%s]\n", message.AsStr());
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
