//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationLauncher.cpp
/// @brief       Implementation of the ApplicationLauncher class
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "apl/ApplicationLauncher.hpp"
#include "GenerateId.hpp"
#include "Notifiers.hpp"
#include "log/ILog.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace apl
{

ApplicationLauncher::ApplicationLauncher(
    IAppInstPropertiesAccessor& propertiesAccessor_,
    IExecutor& executor_,
    rep::ICriticalError& criticalError_,
    rep::IApplicationError& appError_,
    utils::ITimeoutServer& timeoutServer_)
    : IAppInstanceLauncher()
    , IProcess()
    , ITimeoutNotificator()
    , appContainer()
    , opContainer()
    , accessor( // PRQA S 2961 # Accessor ctor does not use apl parent reference
          *this,
          propertiesAccessor_,
          executor_,
          criticalError_,
          appError_,
          timeoutServer_,
          appContainer,
          opContainer)
    , proc_notifier()
{
    static_cast<void>(opContainer);
    static_cast<void>(appContainer);
    // improve return value handling.
    static_cast<void>(proc_notifier.Init());
}

ApplicationLauncher::~ApplicationLauncher()
{
    // intentionally left empy
}

StdReturnType ApplicationLauncher::StartAppInst(
    const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator)
{
    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::WARN, appInstId, "%s", "Invalid Process Id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (nullptr == notificator)
    {
        log::AppLog(Severity::WARN, appInstId, "%s", "Invalid notificator");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    log::AppLog(Severity::INFO, appInstId, "%s", "Initiate a start request for");
    // Notifiers are instantiated on the local stack, so that they stay thread-safe.
    Notifiers StartNotifiers(appInstId);

    ApplicationInstance* app = nullptr;
    Operation* op = nullptr;

    if (accessor.appContainer.GetOrCreate(appInstId, &app) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appInstId, "StartAppInst() - Fatal error during ApplicationInstance GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == app)
    {
        log::AppLog(Severity::ERROR, appInstId, "StartAppInst() - Not possible to create a new application instance");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }
    if (opContainer.GetOrCreate(appInstId, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appInstId, "StartAppInst() - Fatal error during Operation GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == op)
    {
        log::AppLog(Severity::ERROR, appInstId, "StartAppInst() - Not possible to create a new operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }
    if (app->initiateStart(notificator, StartNotifiers, accessor, *op) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, appInstId, "StartAppInst() - Not possible to initiate the start of the application instance");
        return StdReturnType::GENERAL_ERROR;
    }

    utils::ApplicationInfo appInfo;

    // improve return value handling.
    static_cast<void>(accessor.propertiesAccessor.GetAppInfo(appInstId, appInfo));

    if ((appInfo.isOneShot == false) && (appInfo.isReporting == true))
    {
        FuncGroupStateId funcGroupStateId;
        FuncGroupId funcGroupId;

        if (accessor.propertiesAccessor.GetProcessState(appInstId, funcGroupStateId) != StdReturnType::OK)
        {
            log::AppLog(Severity::WARN, appInstId, "Failed to get Function Group State id");
        }

        if (accessor.propertiesAccessor.GetProcessRegisteredFuncGroup(appInstId, funcGroupId) != StdReturnType::OK)
        {
            log::AppLog(Severity::WARN, appInstId, "Failed to get Function Group id");
        }

        exm::apl::ApplicationInstance::State state = app->GetState();
        // improve return value handling.
        static_cast<void>(notifyProcessUpdate(static_cast<int16_t>(appInstId), state, static_cast<int16_t>(funcGroupId), static_cast<int16_t>(funcGroupStateId)));
    }

    // Here the "finished" notifier will never be called, it is only about calling the "cancel"
    // notifier, if needed. The "finished" notifier will be called when the app reports.
    StartNotifiers.Call(accessor);
    (void)accessor; // This non-const reference parameter is not further used within the function
    return StdReturnType::OK;
}

StdReturnType ApplicationLauncher::StopAppInst(
    const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator)
{
    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::WARN, appInstId, "%s", "Invalid Process instance id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else if (nullptr == notificator)
    {
        log::AppLog(Severity::WARN, appInstId, "%s", "Invalid notificator");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        // nothing to do
    }

    log::AppLog(Severity::INFO, appInstId, "%s", "Initiate a stop request for");

    StdReturnType ret = StdReturnType::OK;
    ApplicationInstance* app = nullptr;
    Operation* op = nullptr;

    // Notifiers are instantiated on the local stack, so that they stay thread-safe.
    Notifiers StopNotifiers(appInstId);

    if (accessor.appContainer.GetOrCreate(appInstId, &app) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appInstId, "StopAppInst() - Fatal error during ApplicationInstance GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);

        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == app)
    {
        log::AppLog(Severity::ERROR, appInstId, "StopAppInst() - Not able to find application)");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    if (opContainer.GetOrCreate(appInstId, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appInstId, "StopAppInst() - Fatal error during Operation GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (nullptr == op)
    {
        log::AppLog(Severity::ERROR, appInstId, "StopAppInst() - Not possible to find operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }
    if (app->initiateStop(notificator, StopNotifiers, accessor, *op) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, appInstId, "Not possible to initiate the stop of the application instance");
        ret = StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Here the "finished" notifier will never be called, it is only about calling the "cancel"
        // notifier, if needed. The "finished" notifier will be called when the app terminates.
        StopNotifiers.Call(accessor);
        (void)accessor; // This non-const reference parameter is not further used within the function
    }

    return ret;
}

void ApplicationLauncher::ReportState(
    const AppInstId appid,
    const ApplicationInstance::State reportedState,
    const AppTermState status,
    const siginfo_t* const errorinfo)
{
    if (appid < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::ERROR, appid, "%s", "ReportState() - Invalid parameter");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return;
    }

    Notifiers notifiers(appid, status);
    ApplicationInstance* app = nullptr;
    Operation* op = nullptr;

    if (accessor.appContainer.Get(appid, &app) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appid, "StartAppInst() - Fatal error during ApplicationInstance Get()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }
    if (nullptr == app)
    {
        log::AppLog(Severity::ERROR, appid, "ReportState() - Not able to find application");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return;
    }
    if (opContainer.Get(appid, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appid, "ReportState() - Fatal error during Operation Get()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }
    if (nullptr == op)
    {
        log::AppLog(Severity::ERROR, appid, "ReportState() - Not possible to find operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return;
    }
    if (
        app->ChangeState(reportedState, status, errorinfo, notifiers, accessor, *op)
        != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, appid, "Error while changing to state %s for", ApplicationInstance::state_to_string(reportedState));
    }
    else
    {
        if (exm::apl::ApplicationInstance::State::RUNNING == reportedState)
        {
            log::AppLog(Severity::INFO, appid, "Successfully changed to state %s in %lu ms for", ApplicationInstance::state_to_string(reportedState), notifiers.GetOperationCompletionTime());
        }
        else
        {
            log::AppLog(Severity::INFO, appid, "Successfully changed to state %s for", ApplicationInstance::state_to_string(reportedState));
        }

        utils::ApplicationInfo appInfo;

        // improve return value handling.
        static_cast<void>(accessor.propertiesAccessor.GetAppInfo(appid, appInfo));

        if ((appInfo.isOneShot == false) && (appInfo.isReporting == true))
        {
            FuncGroupStateId funcGroupStateId;
            FuncGroupId funcGroupId;

            if (accessor.propertiesAccessor.GetProcessState(appid, funcGroupStateId) != StdReturnType::OK)
            {
                log::AppLog(Severity::WARN, appid, "Failed to get Function Group State id");
            }

            if (accessor.propertiesAccessor.GetProcessRegisteredFuncGroup(appid, funcGroupId) != StdReturnType::OK)
            {
                log::AppLog(Severity::WARN, appid, "Failed to get Function Group id");
            }

            // improve return value handling.
            static_cast<void>(notifyProcessUpdate(static_cast<int16_t>(appid), reportedState, static_cast<int16_t>(funcGroupId), static_cast<int16_t>(funcGroupStateId)));
        }
    }
    notifiers.Call(accessor);
    (void)accessor; // This non-const reference parameter is not further used within the function
}

void ApplicationLauncher::running(const AppInstId appid)
{
    ReportState(appid, ApplicationInstance::State::RUNNING, AppTermState::TERM_SUCCESS, nullptr);
}

void ApplicationLauncher::terminating(const AppInstId appid)
{
    ReportState(
        appid, ApplicationInstance::State::TERMINATING, AppTermState::TERM_SUCCESS, nullptr);
}

void ApplicationLauncher::terminated(
    const AppInstId appid, const AppTermState status, const siginfo_t* const errorinfo)
{
    ReportState(appid, ApplicationInstance::State::TERMINATED, status, errorinfo);

    if (status != AppTermState::TERM_SUCCESS)
    {
        log::AppLog(Severity::WARN, appid, "%s", "terminated() - unexpected termination of app");
    }
}

void ApplicationLauncher::TimeoutNotification(void* const userData)
{
    if (nullptr == userData)
    {
        log::Log(Severity::ERROR, "TimeoutNotification() - invalid parameter");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return;
    }

    ApplicationInstance* const app
        = reinterpret_cast<ApplicationInstance*>( // PRQA S 3103 # in this context, 'userData' is
                                                  // always an application instance ID
            userData);

    Operation* op = nullptr;
    AppInstId appId = app->GetAppId();

    if (appId == AppInstId::INVALID)
    {
        log::AppLog(Severity::ERROR, appId, "%s", "TimeoutNotification() - Failed to get Application Id");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }

    if (opContainer.Get(appId, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appId, "%s", "TimeoutNotification() - Fatal error during Operation Get()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }
    if (nullptr == op)
    {
        log::AppLog(Severity::ERROR, appId, "%s", "TimeoutNotification() - Not possible to find operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return;
    }

    app->TimeoutNotification(accessor, *op);
    (void)accessor; // This non-const reference parameter is not further used within the function
}

StdReturnType ApplicationLauncher::notifyProcessUpdate(int16_t id, exm::apl::ApplicationInstance::State processStateId, int16_t funcGroupId, int16_t funcGroupStateId)
{
    struct timespec tp;

    if (clock_gettime(CLOCK_MONOTONIC, &tp) != 0)
    {
        log::Log(Severity::ERROR, "Now() - clock_gettime() failed");
        return StdReturnType::GENERAL_ERROR;
    }

    const exm::psc::PosixProcess proc = { id, exm::apl::State(processStateId), generateId::GenerateId(funcGroupId, funcGroupStateId), tp, false };

    // improve return value handling.
    static_cast<void>(proc_notifier.QueuePosixProcess(proc));

    return StdReturnType::OK;
}

} // namespace apl
} // namespace exm
