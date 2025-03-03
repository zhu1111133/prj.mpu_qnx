//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        Reporter.cpp
/// @brief       Error reporting for ExM
/// @copyright   Robert Bosch GmbH 2018
/// @author

#include "rep/Reporter.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace rep
{

Reporter::Reporter(prd::IExecInstanceStaticDataAccessor& stat, utils::IMutex& fdslock_):
IApplicationError(),
ICriticalError(),
istatDataAccessor(stat),
fdsLock(fdslock_)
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
        log::Log(Severity::WARN, "An application error is reported for app - %s with appId = %d error type %s", AppInstName.AsStr(), static_cast<int32_t> (appid), IApplicationError::errorToString(errortype));
        ErrorApp(errortype, appid, errordata, fdsLock);
    }
}

void Reporter::report(const CriticalError errortype)
{
    log::Log(Severity::ERROR, "a critical error is reported with error type %s", ICriticalError::errorToString(errortype));
    ErrorCritical(errortype, fdsLock);
}

}
}
