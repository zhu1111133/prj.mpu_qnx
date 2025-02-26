// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      CoutLog.cpp
/// @brief     Declaration/Definition of AraLog
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "log/Logger.hpp"
#include <iostream>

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
            std::cout<<"[DEBUG]["<<message.AsStr()<<"]"<<std::endl;
        }
        break;

        case Severity::INFO:
        {
            std::cout<<"[INFO]["<<message.AsStr()<<"]"<<std::endl;
        }
        break;

        case Severity::WARN:
        {
            std::cout<<"[WARN]["<<message.AsStr()<<"]"<<std::endl;
        }
        break;

        case Severity::ERROR:
        default:
        {
            std::cout<<"[ERROR]["<<message.AsStr()<<"]"<<std::endl;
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
