//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      DummyLog.cpp
/// @brief     Dummy Log interface file
/// @author    Jyothi Kuntegowda
//=============================================================================
#ifndef _DUMMYLOG_HPP_INCLUDED
#define _DUMMTLOG_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "log/Debug.hpp"

#define FORMATED_STRING_SIZE 1024

#include <stdarg.h>

namespace exm
{
namespace testing
{
class DummyLog: public log::ILog
{
public:
    void LogToDummyAraLog(const Severity& severity, const char* message)
    {
    switch(severity)
    {
        case Severity::DEBUG:
        {
             DEBUG_INFO_F("%s", message);
        }
        break;

        case Severity::INFO:
        {
            DEBUG_INFO_F("%s", message);
        }
        break;

        case Severity::WARN:
        {
            DEBUG_WARNING_F("%s", message);
        }
        break;

        case Severity::ERROR:
        default:
        {
             DEBUG_ERROR_F("%s", message);
        }
        break;
    }
}

    void AppLog(const Severity& severity, const AppInstId& appId , const char *format, ... )
    {
        char formatted_string[FORMATED_STRING_SIZE];

        //Generate format string for the var arguments
        if(nullptr == format)
        {
             return;
        }
        va_list args;
        va_start (args, format);
        vsnprintf (formatted_string,sizeof(formatted_string),format, args);
        va_end (args);

        char message[FORMATED_STRING_SIZE];
        snprintf(message, sizeof(message), "Process with appId=%d: %s", static_cast<int32_t>(appId), formatted_string);
        LogToDummyAraLog(severity, message);
    }

    void FunGroupLog(const Severity& severity, const FuncGroupId& funcGroupId, const FuncGroupStateId& funcGroupStateId, const char *format, ... )
    {
        char formatted_string[FORMATED_STRING_SIZE];

        //Generate format string for the var arguments
        if(nullptr == format)
        {
            return;
        }
        va_list args;
        va_start (args, format);
        vsnprintf (formatted_string,sizeof(formatted_string),format, args);
        va_end (args);

        char message[FORMATED_STRING_SIZE];
        snprintf(message, sizeof(message),"FG %d with state = %d - %s\n",static_cast<int32_t>(funcGroupId), static_cast<int32_t>(funcGroupStateId), formatted_string);
        LogToDummyAraLog(severity, message);

    }

    void Log(const Severity& severity, const char* format, ... )
    {
        char formatted_string[FORMATED_STRING_SIZE];

        //Generate format string for the var arguments
        if(nullptr == format)
        {
            return;
        }
        va_list args;
        va_start (args, format);
        vsnprintf (formatted_string,sizeof(formatted_string),format, args);
        va_end (args);
        LogToDummyAraLog(severity, formatted_string);
    }
};

} //namespace testing
} //namespace exm

#endif
