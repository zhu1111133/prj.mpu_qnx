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
//
/// @file      CoutLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    EXM PiNTeam
//====================================================================================

#include "log/Logger.hpp"
#include <iostream>
#include "utils/MutexGuard.hpp"

namespace exm
{
namespace log
{

Logger::Logger() noexcept : ILog() {}

void Logger::LogStop()
{
    logStopFlg = true;
}

void Logger::Log(const Severity severity, const MessageString& message)
{
    if (!logStopFlg)
    {
        const utils::MutexGuard guard(m_guard);
        switch (severity)
        {
            case Severity::DEBUG:
            {
                std::cout << "[DEBUG][" << message.AsStr() << "]" << std::endl;
            }
            break;

            case Severity::INFO:
            {
                std::cout << "[INFO][" << message.AsStr() << "]" << std::endl;
            }
            break;

            case Severity::WARN:
            {
                std::cout << "[WARN][" << message.AsStr() << "]" << std::endl;
            }
            break;

            case Severity::ERROR:
            default:
            {
                std::cout << "[ERROR][" << message.AsStr() << "]" << std::endl;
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
