//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      PrintfLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @author    Arnaud Riess
//=============================================================================
#include "log/Logger.hpp"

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
