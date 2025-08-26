//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      AraLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Jyothi Kuntegowda
//=============================================================================
#include "utils/PrimaryConfig.hpp"
#include "utils/String.hpp"
#include "log/Logger.hpp"
#include <ara/log/logger.h>

namespace exm
{
namespace log
{

Logger::Logger(): ILog()
{
    const char EXM_CTX_ID[] = "EXM";
    aralogger = &ara::log::CreateLogger(EXM_CTX_ID, "VRTE:EXM: Context for error/warning/info logging from exm daemon");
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
            aralogger->LogDebug() <<  message.AsStr(); //PRQA S 3803 #Function invocation involves an overloaded operator
        }
        break;

        case Severity::INFO:
        {
            aralogger->LogInfo() <<  message.AsStr(); //PRQA S 3803 #Function invocation involves an overloaded operator
        }
        break;

        case Severity::WARN:
        {
            aralogger->LogWarn() <<  message.AsStr(); //PRQA S 3803 #Function invocation involves an overloaded operator
        }
        break;

        case Severity::ERROR:
        default:
        {
            aralogger->LogError() <<  message.AsStr(); //PRQA S 3803 #Function invocation involves an overloaded operator
        }
        break;
    }
}

StdReturnType Logger::Lock()
{
//We had an unofficial mutex which provided a lock, preventing fd leak from dlt to spawn of processes. This was a temporary fix for Defect 446345.
//Presently the linkage from aralog to dlt is removed, so mutex is removed from our side
    return StdReturnType::OK;
}

StdReturnType Logger::Unlock()
{
//We had an unofficial mutex which provided a lock, preventing fd leak from dlt to spawn of processes. This was a temporary fix for Defect 446345.
//Presently the linkage from aralog to dlt is removed, so mutex is removed from our side
    return StdReturnType::OK;
}

} // namespace log
} // namespace exm
