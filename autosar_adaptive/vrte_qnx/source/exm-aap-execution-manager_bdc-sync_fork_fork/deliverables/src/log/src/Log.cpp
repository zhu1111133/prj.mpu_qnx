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
/// @file      ILog.cpp
/// @brief     Declaration/Definition of ILog
/// @author    Jyothi Kuntegowda
//====================================================================================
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

void ILog::SetLogger(
        log::ILog& logger_, log::ILogStaticDataAccessor& istatDataAccessor_, fga::IFuncGroupUniqueIdTranslator& funcIdtranslator_)
{
    attributes.logger = &logger_;
    attributes.processAccessor = &istatDataAccessor_;
    attributes.funcGroupAccessor = &funcIdtranslator_;
}

void ILog::ClearLogger()
{
    attributes.logger = nullptr;
    attributes.processAccessor = nullptr;
    attributes.funcGroupAccessor = nullptr;
}

void ILog::SetLogLevel(const Severity severity)
{
    attributes.LogSeverityLevel = severity;
}

static void FormatAppLog(
        const Severity severity,
        const AppInstId appId,
        const char* const msg) // PRQA S 4119 #Cannot make va_list as const as it is used by vsnprintf
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    if (nullptr == attributes.processAccessor)
    {
        return;
    }

    char* AppInstName = nullptr;
    const StdReturnType res = attributes.processAccessor->GetProcessName(appId, &AppInstName);
    if ((res != StdReturnType::OK) || (nullptr == AppInstName))
    { // PRQA S 4113 #notTranslatable is assigned to AppInstName which is subsequently used below for printing, so defining static in a
      // nested scope
        static char notTranslatable[] = "'Unknown Process'";
        AppInstName = notTranslatable;
    }

    MessageString postfix;
    const char* const formatSpec = " Process %s with id=%d";
    (void)postfix.TryPrintIntoAsFarAsPossible(formatSpec, AppInstName, static_cast<int32_t>(appId));

    MessageString message;
    (void)message.TryAppendStr(msg);

    (void)message.TryAppendStr(postfix);

    attributes.logger->Log(severity, message);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
static void FormatFunGroupLog(
        const Severity severity,
        const FuncGroupId funcGroupId,
        const FuncGroupStateId funcGroupStateId,
        const char* const msg) // PRQA S 4119 #Cannot make va_list as const as it is used by vsnprintf
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    if (nullptr == attributes.funcGroupAccessor)
    {
        return;
    }

    fga::FuncGroupStateArPath fgStateName;

    const char unknownFGState[] = "'Undefined Function Group State'";

    const char* funcGroupStateName = unknownFGState;

    if (StdReturnType::OK != attributes.funcGroupAccessor->GetFuncGroupState(funcGroupId, funcGroupStateId, fgStateName))
    {
        // do nothing
    }
    else
    {
        funcGroupStateName = fgStateName.AsStr();
    }

    MessageString postfix;
    const char* const formatSpec = " %s ";
    (void)postfix.TryPrintIntoAsFarAsPossible(formatSpec, funcGroupStateName);

    MessageString message;

    (void)message.TryAppendStr(msg);

    (void)message.TryAppendStr(postfix);

    attributes.logger->Log(severity, message);
}

static void FormatLog(const Severity severity, const char* const msg)
{
    if (nullptr == attributes.logger)
    {
        return;
    }

    MessageString message;

    (void)message.TryAppendStr(msg);

    attributes.logger->Log(severity, message);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

void AppLog(const Severity severity, const AppInstId appId, const char* msg)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == msg)
    {
        return;
    }

    FormatAppLog(severity, appId, msg);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
void FunGroupLog(const Severity severity, const FuncGroupId funcGroupId, const FuncGroupStateId funcGroupStateId, const char* msg)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == msg)
    {
        return;
    }

    FormatFunGroupLog(severity, funcGroupId, funcGroupStateId, msg);
}

void Log(const Severity severity, const char* msg)
{
    if (severity < attributes.LogSeverityLevel)
    {
        return;
    }

    if (nullptr == msg)
    {
        return;
    }

    FormatLog(severity, msg);
}

void LogStop()
{
    if (nullptr != attributes.logger)
    {
        return attributes.logger->LogStop();
    }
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
