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

/// @file        Reporter.cpp
/// @brief       Error reporting for ExM
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#include "rep/Reporter.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "ara/core/string.h"

namespace exm
{
namespace rep
{

Reporter::Reporter(prd::IExecInstanceStaticDataAccessor& stat, utils::IMutex& fdslock_)
        : IApplicationError(), ICriticalError(), istatDataAccessor(stat), fdsLock(fdslock_)
{
}

void Reporter::report(const ApplicationError errortype, const AppInstId appid, const void* const errordata)
{
    // get the executable name and validate
    utils::exeString AppInstName;
    if (istatDataAccessor.GetExecutableName(appid, AppInstName) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "An error has occurred while creating an error report");
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "An application error is reported for app - %s with appId = %d error type %s",
                AppInstName.AsStr(),
                static_cast<int32_t>(appid),
                IApplicationError::errorToString(errortype)));

        log::Log(Severity::WARN, log_message.AsStr());
        ErrorApp(errortype, appid, errordata, fdsLock);
    }
}

void Reporter::report(const CriticalError errortype)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "a critical error is reported with error type %s", ICriticalError::errorToString(errortype)));

    log::Log(Severity::ERROR, log_message.AsStr());
    ErrorCritical(errortype, fdsLock);
}

} // namespace rep
} // namespace exm
