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
/// @file      AraLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Jyothi Kuntegowda
//====================================================================================
#include "utils/PrimaryConfig.hpp"
#include "utils/String.hpp"
#include "log/Logger.hpp"
#include <ara/log/logger.h>
#include "utils/MutexGuard.hpp"

namespace exm
{
namespace log
{

Logger::Logger() noexcept : ILog(), aralogger(nullptr), m_guard()
{
    const char EXM_CTX_ID[] = "EXM";
    aralogger = &ara::log::CreateLogger(EXM_CTX_ID, "VRTE:EXM: Context for error/warning/info logging from exm daemon");
}

void Logger::LogStop()
{
    logStopFlg = true;
}

void Logger::Log(const Severity severity, const MessageString& message)
{
    if (!logStopFlg)
    {
        const utils::MutexGuard mutex(m_guard);
        switch (severity)
        {
            case Severity::DEBUG:
            {
                aralogger->LogDebug() << message.AsStr(); // PRQA S 3803 #Function invocation involves an overloaded operator
            }
            break;

            case Severity::INFO:
            {
                aralogger->LogInfo() << message.AsStr(); // PRQA S 3803 #Function invocation involves an overloaded operator
            }
            break;

            case Severity::WARN:
            {
                aralogger->LogWarn() << message.AsStr(); // PRQA S 3803 #Function invocation involves an overloaded operator
            }
            break;

            case Severity::ERROR:
            default:
            {
                aralogger->LogError() << message.AsStr(); // PRQA S 3803 #Function invocation involves an overloaded operator
            }
            break;
        }
    }
}

StdReturnType Logger::Lock()
{
    // We had an unofficial mutex which provided a lock, preventing fd leak from dlt to spawn of processes. This was a temporary fix for
    // Defect 446345. Presently the linkage from aralog to dlt is removed, so mutex is removed from our side
    return StdReturnType::OK;
}

StdReturnType Logger::Unlock()
{
    // We had an unofficial mutex which provided a lock, preventing fd leak from dlt to spawn of processes. This was a temporary fix for
    // Defect 446345. Presently the linkage from aralog to dlt is removed, so mutex is removed from our side
    return StdReturnType::OK;
}

} // namespace log
} // namespace exm
