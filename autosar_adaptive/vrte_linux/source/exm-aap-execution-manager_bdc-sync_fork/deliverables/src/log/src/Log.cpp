//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ILog.cpp
/// @brief     Declaration/Definition of ILog
/// @author    Jyothi Kuntegowda
//=============================================================================
#include "log/ILog.hpp"
#include "log/Logger.hpp"

namespace exm
{
namespace log
{

struct Attributes
{
    log::ILog* logger = nullptr;
    log::ILogStaticDataAccessor* processAccessor = nullptr;
    fga::IFuncGroupUniqueIdTranslator* funcGroupAccessor = nullptr;
    Severity LogSeverityLevel = Severity::INFO;
};

static Attributes attributes;

void ILog::SetLogger(log::ILog& logger_, log::ILogStaticDataAccessor& istatDataAccessor_, fga::IFuncGroupUniqueIdTranslator& funcIdtranslator_)
{
    attributes.logger = &logger_;
    attributes.processAccessor = &istatDataAccessor_;
    attributes.funcGroupAccessor = &funcIdtranslator_;
}

void ILog::SetLogLevel(const Severity severity)
{
    attributes.LogSeverityLevel = severity;
}

static void FormatAppLog(const Severity severity, const AppInstId appId, const char* const format, va_list argp) //PRQA S 4119 #Cannot make va_list as const as it is used by vsnprintf
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    char* AppInstName = nullptr;
    const StdReturnType res = attributes.processAccessor->GetProcessName(appId, &AppInstName);
    char notTranslatable[] = "'Unknown Process'";
    if ((res != StdReturnType::OK) || (nullptr == AppInstName))
    { //PRQA S 4113 #notTranslatable is assigned to AppInstName which is subsequently used below for printing, hence cannot be declared in nested scope
        AppInstName = notTranslatable;
    }

    MessageString postfix;
    const char* const formatSpec = " Process %s with id=%d";
    (void)postfix.TryPrintIntoAsFarAsPossible(formatSpec, AppInstName, static_cast<int32_t>(appId));

    MessageString message;
    (void)message.TryPrintIntoAsFarAsPossibleWithVaList(format, argp);

    (void)message.TryAppendStr(postfix);

    attributes.logger->Log(severity, message);
}

static void FormatFunGroupLog(const Severity severity, const FuncGroupId funcGroupId, const FuncGroupStateId funcGroupStateId, const char* const format, va_list argp) //PRQA S 4119 #Cannot make va_list as const as it is used by vsnprintf
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    const char unknownFG[] = "'Unknown FG'";
    fga::FuncGroupName fgName;
    const char* funcGroupName = unknownFG;
    if (StdReturnType::OK != attributes.funcGroupAccessor->GetFuncGroup(funcGroupId, fgName))
    {
        // do nothing
    }
    else
    {
        funcGroupName = fgName.AsStr();
    }

    fga::FuncGroupStateName fgStateName;

    const char unknownFGState[] = "'Undefined Function Group State'";

    const char* funcGroupStateName = unknownFGState;

    if (StdReturnType::OK != attributes.funcGroupAccessor->GetFuncGroupState(funcGroupId, funcGroupStateId, fgStateName))
    {
        //do nothing
    }
    else
    {
        funcGroupStateName = fgStateName.AsStr();
    }

    MessageString postfix;
    const char* const formatSpec = " Function Group State %s::%s";
    (void)postfix.TryPrintIntoAsFarAsPossible(formatSpec, funcGroupName, funcGroupStateName);

    MessageString message;

    (void)message.TryPrintIntoAsFarAsPossibleWithVaList(format, argp);

    (void)message.TryAppendStr(postfix);

    attributes.logger->Log(severity, message);
}

static void FormatLog(const Severity severity, const char* const format, va_list argp) //PRQA S 4119 #Cannot make va_list as const as it is used by vsnprintf
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    MessageString message;

    (void)message.TryPrintIntoAsFarAsPossibleWithVaList(format, argp);

    attributes.logger->Log(severity, message);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

void AppLog(const Severity severity, const AppInstId appId, const char* format, ...)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == format)
    {
        return;
    }

    va_list argp;           // PRQA S 4101 #va_list is only declared here, actual arguments will follow
    va_start(argp, format); //PRQA S 3902 #initialization of va_list done here
    FormatAppLog(severity, appId, format, argp);
    va_end(argp); //PRQA S 2983  #executed before the above function returns //PRQA S 3902 #it is not a sub expression
}

void FunGroupLog(const Severity severity, const FuncGroupId funcGroupId, const FuncGroupStateId funcGroupStateId, const char* format, ...)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == format)
    {
        return;
    }

    va_list argp;           // PRQA S 4101 #va_list is only declared here, actual arguments will follow
    va_start(argp, format); //PRQA S 3902 #initialization of va_list done here
    FormatFunGroupLog(severity, funcGroupId, funcGroupStateId, format, argp);
    va_end(argp); //PRQA S 2983  #executed before the above function returns //PRQA S 3902 #it is not a sub expression
}

void Log(const Severity severity, const char* format, ...)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == format)
    {
        return;
    }

    va_list argp;           // PRQA S 4101 #va_list is only declared here, actual arguments will follow
    va_start(argp, format); //PRQA S 3902 #initialization of va_list done here
    FormatLog(severity, format, argp);
    va_end(argp); //PRQA S 2983  #executed before the above function returns //PRQA S 3902 #it is not a sub expression
}

StdReturnType LockLogger()
{
    if (nullptr != attributes.logger)
    {
        return attributes.logger->Lock();
    }

    return StdReturnType::OK;
}

StdReturnType UnlockLogger()
{
    if (nullptr != attributes.logger)
    {
        return attributes.logger->Unlock();
    }

    return StdReturnType::OK;
}
} // namespace log
} // namespace exm
