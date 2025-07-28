//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      AppInstanceController.cpp
/// @brief     Function Group Container Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupContainer.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "log/Debug.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/Try.hpp"
#include "apl/IProcess.hpp"

namespace exm
{
namespace fgm
{

AppInstanceController::AppInstanceController(
    IAppInstanceWorker& appInstanceLnchr,
    fga::IFuncGroupStaticDataAccessor& staticDataAccssr,
    FuncGroupContainer& funcGroupCntnr,
    rep::ICriticalError& setErrorReporter)
    : IAppInstanceWorkerNotificator(), appInstanceLauncher(appInstanceLnchr), staticDataAccessor(staticDataAccssr), funcGroupContainer(funcGroupCntnr), appInstanceCounters(), nextFreeAppInstanceCounter(0U), counterGuard(), errorReporter(setErrorReporter)
{

    for (uint32_t i = 0U; i < config::noOfSupportedApplicationInstances; i++)
    {
        appInstanceCounters[i].appInstId = AppInstId::INVALID;
        appInstanceCounters[i].noOfFuncGroupRequesters = 0U;
        appInstanceCounters[i].appInstIdIsRunning = false;
    }
}

AppInstanceController::~AppInstanceController()
{
    // intentionally left empty
}

StdReturnType AppInstanceController::StartAppInst(const AppInstId& appInstId, bool* const alreadyStarted)
{
    uint32_t index = 0U;
    log::Log(Severity::DEBUG,"FGM::AppInstanceController::StartAppInst(app=%d)", static_cast<Integer>(appInstId));

    if (nullptr == alreadyStarted)
    {
        log::Log(Severity::WARN, "FGM::AppInstanceController::StartAppInst(app=%d) - alreadyStarted is nullptr", static_cast<Integer>(appInstId));
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (AppInstId::INVALID == appInstId)
    {
        log::Log(Severity::WARN, "FGM::AppInstanceController::StartAppInst(app=%d) - appInstId is INVALID", static_cast<Integer>(appInstId));
        return StdReturnType::INVALID_ARGUMENTS;
    }

    LOCK_REPORT(counterGuard, errorReporter, StdReturnType::FATAL_ERROR, "FGM::AppInstanceController::StartAppInst(app=%d) - Mutex lock failed.", static_cast<Integer>(appInstId));

    TRY_MSG(GetOrCreateIndexOfAppInstCounter(appInstId, &index), "FGM::AppInstanceController::StartAppInst(app=%d) - GetIndexOfAppInstCounter failed", static_cast<Integer>(appInstId));

    if (true == appInstanceCounters[index].appInstIdIsRunning)
    {
        log::Log(Severity::DEBUG,"FGM::AppInstanceController::StartAppInst - already running");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
        *alreadyStarted = true;
    }
    else if (0U < appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        log::Log(Severity::DEBUG,"FGM::AppInstanceController::StartAppInst - not running but already requested");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
    }
    else
    {
        log::Log(Severity::DEBUG,"FGM::AppInstanceController::StartAppInst - request start from app launcher");
        appInstanceCounters[index].noOfFuncGroupRequesters++;
        *alreadyStarted = false;
        return appInstanceLauncher.StartAppInst(appInstId, this);
    }

    return StdReturnType::OK;
}

StdReturnType AppInstanceController::StopAppInst(const AppInstId& appInstId, bool* const alreadyStopped)
{
    uint32_t index = 0U;

    log::Log(Severity::DEBUG,"FGM::AppInstanceController::StopAppInst(app=%d,noOfFuncGroupRequesters=%d,numberOfRestarts=%d)",
             static_cast<Integer>(appInstId), appInstanceCounters[index].noOfFuncGroupRequesters, appInstanceCounters[index].numberOfRestarts);

    if (nullptr == alreadyStopped)
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::StopAppInst(app=%d) - alreadyStopped is nullptr", static_cast<Integer>(appInstId));
        errorReporter.report(
            rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }
    if (AppInstId::INVALID == appInstId)
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::StopAppInst(app=%d) - appInstId is INVALID", static_cast<Integer>(appInstId));
        errorReporter.report(
            rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }

    LOCK_REPORT(counterGuard, errorReporter, StdReturnType::FATAL_ERROR, "FGM::AppInstanceController::StopAppInst(app=%d) - Mutex lock failed.", static_cast<Integer>(appInstId));

    TRY_MSG(GetOrCreateIndexOfAppInstCounter(appInstId, &index), "FGM::AppInstanceController::StopAppInst(app=%d) - GetIndexOfAppInstCounter failed", static_cast<Integer>(appInstId));

    if (0U == appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        // Stopping an app was requested, but no one is associated with starting the app.
        // May happen during error recovery, therefore, do not throw critical error.
        log::Log(Severity::ERROR, "FGM::AppInstanceController::StopAppInst(app=%d) - noOfFuncGroupRequesters is already zero", static_cast<Integer>(appInstId));
        return StdReturnType::GENERAL_ERROR;
    }
    if (1u < appInstanceCounters[index].noOfFuncGroupRequesters)
    {
        log::Log(Severity::DEBUG,"FGM::AppInstanceController::StopAppInst - keep running");
        appInstanceCounters[index].noOfFuncGroupRequesters--;
        *alreadyStopped = true;
    }
    else
    {
        appInstanceCounters[index].noOfFuncGroupRequesters = 0U;
        appInstanceCounters[index].appInstIdIsRunning = false;
        *alreadyStopped = false;
        return appInstanceLauncher.StopAppInst(appInstId, this);
    }

    return StdReturnType::OK;
}

void AppInstanceController::AppInstStatusChanged(const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState)
{
    FuncGroupIds funcGroupIdList;
    FuncGroup* group = nullptr;
    uint32_t index = 0U;

    log::Log(Severity::DEBUG,"FGM::AppInstanceController::AppInstStatusChanged(app=%d, status=%d)", static_cast<Integer>(appInstId), static_cast<Integer>(appInstStatus));

    if (StdReturnType::OK != staticDataAccessor.GetListOfFuncGroupIdsByAppId(appInstId, funcGroupIdList))
    {
        log::Log(Severity::WARN, "FGM::AppInstanceController::AppInstStatusChanged - no related function group found");
        return;
    }
    if (StdReturnType::OK != counterGuard.Lock())
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex lock failed.");
        errorReporter.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return;
    }

    if (StdReturnType::OK
        != GetOrCreateIndexOfAppInstCounter(appInstId, &index))
    {
        //Indicates a fatal error, an unknown application changed state.
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - GetIndexOfAppInstCounter failed");
        errorReporter.report(
            rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        if (StdReturnType::OK != counterGuard.Unlock())
        {
            log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex unlock failed.");
            errorReporter.report(
                rep::ICriticalError::CriticalError::POSIX_ERROR);
        }
        return;
    }

    if (AppInstStatus::RUNNING == appInstStatus)
    {
        appInstanceCounters[index].appInstIdIsRunning = true;
    }
    else
    {
        // intentionally left empty
    }

    if (StdReturnType::OK != counterGuard.Unlock())
    {
        log::Log(Severity::ERROR, "FGM::AppInstanceController::AppInstStatusChanged - Mutex unlock failed.");
        errorReporter.report(
            rep::ICriticalError::CriticalError::POSIX_ERROR);
    }
    else
    {
        // ok
    }

    log::Log(Severity::DEBUG,"FGM::AppInstanceController::AppInstStatusChanged() - Notifying %d groups", funcGroupIdList.size());

    for (uint32_t i = 0U; i < funcGroupIdList.size(); i++)
    {
        // Index is by definition inside valid range
        StdReturnType rv = funcGroupContainer.GetFuncGroupInstance(funcGroupIdList[i], &group);
        if (rv != StdReturnType::OK)
        {
            // Nominal, as an existing FunctionGroup may not have been started yet.
            log::Log(Severity::DEBUG,"FGM::AppInstanceController::AppInstStatusChanged() - Group %d not (yet) in FuncGroupContainer.", static_cast<int32_t>(funcGroupIdList[i]));
        }
        else
        {
            group->AppInstStatusChanged(appInstId, appInstStatus, termState);
        }
    }

}

StdReturnType AppInstanceController::GetOrCreateIndexOfAppInstCounter(
    const AppInstId& appInstId, uint32_t* const index)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    for (uint32_t i = 0U; i < config::noOfSupportedApplicationInstances; i++)
    {
        if (appInstanceCounters[i].appInstId == appInstId)
        {
            *index = i;
            rv = StdReturnType::OK;
            break;
        }
    }

    if (StdReturnType::OK != rv)
    {
        rv = CreateAppInstCounter(appInstId, index);
    }

    return rv;
}

StdReturnType AppInstanceController::CreateAppInstCounter(
    const AppInstId& appInstId, uint32_t* const index)
{
    StdReturnType rv = StdReturnType::INSUFFICIENT_RESOURCES;

    if (nextFreeAppInstanceCounter >= config::noOfSupportedApplicationInstances)
    {
        log::Log(Severity::WARN, "FGM::AppInstanceController::CreateAppInstCounter() - number of available instance counters already reached");
    }
    else
    {
        *index = nextFreeAppInstanceCounter;
        appInstanceCounters[nextFreeAppInstanceCounter].appInstId = appInstId;
        appInstanceCounters[nextFreeAppInstanceCounter].noOfFuncGroupRequesters = 0U;

        uint32_t numberOfRestarts = 0;
        // improve return value handling.
        static_cast<void>(staticDataAccessor.GetNumberOfRestartAttempts(appInstId, numberOfRestarts));
        appInstanceCounters[nextFreeAppInstanceCounter].numberOfRestarts = numberOfRestarts;

        nextFreeAppInstanceCounter++;
        rv = StdReturnType::OK;
    }

    return rv;
}

} /* namespace fgm */
} /* namespace exm */
