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

/// @file        ApplicationLauncher.cpp
/// @brief       Implementation of the ApplicationLauncher class
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#include "apl/ApplicationLauncher.hpp"
#include "Notifiers.hpp"
#include "log/ILog.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace apl
{

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
ApplicationLauncher::ApplicationLauncher(
        IAppInstPropertiesAccessor& propertiesAccessor_,
        IExecutor& executor_,
        rep::ICriticalError& criticalError_,
        rep::IApplicationError& appError_,
        utils::ITimeoutServer& timeoutServer_,
        ses::SesReporter& sesRep_)
        : IAppInstanceLauncher(),
          IProcess(),
          ITimeoutNotificator(),
          appContainer(),
          opContainer(),
          accessor( // PRQA S 2961 # Accessor ctor does not use apl parent reference
                  *this,
                  propertiesAccessor_,
                  executor_,
                  criticalError_,
                  appError_,
                  timeoutServer_,
                  appContainer,
                  opContainer),
          proc_notifier(),
          m_sesRep(sesRep_)
{
    static_cast<void>(opContainer);
    static_cast<void>(appContainer);
    // improve return value handling.
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    static_cast<void>(proc_notifier.Init());
}

StdReturnType ApplicationLauncher::StartAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator)
{
    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid Process Id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (nullptr == notificator)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid notificator");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    log::AppLog(Severity::INFO, appInstId, "Initiate a start request for");
    // Notifiers are instantiated on the local stack, so that they stay thread-safe.
    Notifiers StartNotifiers(appInstId);

    ApplicationInstance* app = nullptr;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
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

    app->SetProcessNotifier(&proc_notifier);

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    if (app->initiateStart(notificator, StartNotifiers, accessor, *op) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, appInstId, "StartAppInst() - Not possible to initiate the start of the application instance");
        return StdReturnType::GENERAL_ERROR;
    }

    // Here the "finished" notifier will never be called, it is only about calling the "cancel"
    // notifier, if needed. The "finished" notifier will be called when the app reports.
    StartNotifiers.Call(accessor);
    (void)accessor; // This non-const reference parameter is not further used within the function
    return StdReturnType::OK;
}

StdReturnType
ApplicationLauncher::StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceLauncherNotificator* const notificator)
{
    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid Process Id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (notificator == nullptr)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid notificator");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    log::AppLog(Severity::INFO, appInstId, "Initiate a checking for unexpected termination for");
    // Notifiers are instantiated on the local stack, so that they stay thread-safe.
    Notifiers UnexpectedTerminationNotifiers(appInstId);

    ApplicationInstance* app = nullptr;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    Operation* op = nullptr;

    if (accessor.appContainer.GetOrCreate(appInstId, &app) != StdReturnType::OK)
    {
        log::AppLog(
                Severity::ERROR, appInstId, "CheckingForUnexpectedTermination() - Fatal error during ApplicationInstance GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (app == nullptr)
    {
        log::AppLog(Severity::ERROR, appInstId, "CheckingForUnexpectedTermination() - Not possible to create a new application instance");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }
    if (opContainer.GetOrCreate(appInstId, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appInstId, "CheckingForUnexpectedTermination() - Fatal error during Operation GetOrCreate()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (op == nullptr)
    {
        log::AppLog(Severity::ERROR, appInstId, "CheckingForUnexpectedTermination() - Not possible to create a new operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as InitiateCheckingForUnexpectedTermination cannot be forced to fail. Uncovered route is reviewed to match the method design.>
    #    pragma CTC SKIP
    #endif
    if (app->InitiateCheckingForUnexpectedTermination(notificator, UnexpectedTerminationNotifiers, accessor, *op) != StdReturnType::OK)
    {
        log::AppLog(
                Severity::WARN,
                appInstId,
                "CheckingForUnexpectedTermination() - Not possible to initiate the checking for unexpected termination of the application "
                "instance");
        return StdReturnType::GENERAL_ERROR;
    }
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif    

    // Here the "finished" notifier will never be called, it is only about calling the "cancel"
    // notifier, if needed. The "finished" notifier will be called when the app reports.
    UnexpectedTerminationNotifiers.Call(accessor);
    (void)accessor; // This non-const reference parameter is not further used within the function
    return StdReturnType::OK;
}

StdReturnType ApplicationLauncher::StopAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator)
{
    if (appInstId < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid Process instance id");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else if (nullptr == notificator)
    {
        log::AppLog(Severity::WARN, appInstId, "Invalid notificator");
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        // nothing to do
    }

    log::AppLog(Severity::INFO, appInstId, "Initiate a stop request for");

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType ret = StdReturnType::OK;
    ApplicationInstance* app = nullptr;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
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
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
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

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
void ApplicationLauncher::ReportState(
        const AppInstId appid, const ApplicationInstance::State reportedState, const AppTermState status, const siginfo_t* const errorinfo)
{
    if (appid < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::ERROR, appid, "ReportState() - Invalid parameter");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return;
    }

    Notifiers notifiers(appid, status);
    ApplicationInstance* app = nullptr;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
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
    if (app->ChangeState(reportedState, status, errorinfo, notifiers, accessor, *op) != StdReturnType::OK)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Error while changing to state %s for",  ApplicationInstance::state_to_string(reportedState)));

        log::AppLog(Severity::WARN, appid, log_message.AsStr());
    }
    else
    {
        if (exm::apl::ApplicationInstance::State::RUNNING == reportedState)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "Successfully changed to state %s in %lu ms for", ApplicationInstance::state_to_string(reportedState), notifiers.GetOperationCompletionTime()));

            log::AppLog(Severity::INFO, appid, log_message.AsStr());
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Successfully changed to state %s for", ApplicationInstance::state_to_string(reportedState)));
            log::AppLog(Severity::INFO, appid, log_message.AsStr());
        }
    }

    SetCheckpointNotification(app);

    notifiers.Call(accessor);
    (void)accessor; // This non-const reference parameter is not further used within the function
}

void ApplicationLauncher::running(const AppInstId appid)
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    ReportState(appid, ApplicationInstance::State::RUNNING, AppTermState::TERM_SUCCESS, nullptr);
    log::Log(Severity::CT_DEBUG, "ApplicationLauncher::running successfully executed");
}

void ApplicationLauncher::terminating(const AppInstId appid)
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    ReportState(appid, ApplicationInstance::State::TERMINATING, AppTermState::TERM_SUCCESS, nullptr);
    log::Log(Severity::CT_DEBUG, "ApplicationLauncher::terminating successfully executed");
}

void ApplicationLauncher::terminated(const AppInstId appid, const AppTermState status, const siginfo_t* const errorinfo)
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    ReportState(appid, ApplicationInstance::State::TERMINATED, status, errorinfo);

    if (status != AppTermState::TERM_SUCCESS)
    {
        log::AppLog(Severity::WARN, appid, "terminated() - unexpected termination of app");
    }

    log::Log(Severity::CT_DEBUG, "ApplicationLauncher::terminated successfully executed");
}

void ApplicationLauncher::TimeoutNotification(void* const userData)
{
    if (nullptr == userData)
    {
        log::Log(Severity::ERROR, "TimeoutNotification() - invalid parameter");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return;
    }

    /* RULECHECKER_comment(1, 3, check_reinterpret_cast, "The use of reinterpret_cast does not lead to a foreseeable safety risk.", true) */
    ApplicationInstance* const app = reinterpret_cast<ApplicationInstance*>( // PRQA S 3103 # in this context, 'userData' is
                                                                             // always an application instance ID
            userData);

    Operation* op = nullptr;
    AppInstId appId = app->GetAppId();

    if (appId == AppInstId::INVALID)
    {
        log::AppLog(Severity::ERROR, appId, "TimeoutNotification() - Failed to get Application Id");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }

    if (opContainer.Get(appId, &op) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appId, "TimeoutNotification() - Fatal error during Operation Get()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return;
    }
    if (nullptr == op)
    {
        log::AppLog(Severity::ERROR, appId, "TimeoutNotification() - Not possible to find operation");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return;
    }

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    app->TimeoutNotification(accessor, *op);
    (void)accessor; // This non-const reference parameter is not further used within the function
}

uint8_t ApplicationLauncher::GetApplicationState(const AppInstId appid)
{
    if (appid < AppInstId::FIRST_VALID_ID)
    {
        log::AppLog(Severity::ERROR, appid, "GetApplicationState() - Invalid parameter");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return static_cast<uint8_t>(-1);
    }

    ApplicationInstance* app = nullptr;

    if (accessor.appContainer.Get(appid, &app) != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, appid, "GetApplicationState() - Fatal error during ApplicationInstance Get()");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return static_cast<uint8_t>(-1);
    }
    if (nullptr == app)
    {
        log::AppLog(Severity::ERROR, appid, "GetApplicationState() - Not able to find application");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return static_cast<uint8_t>(-1);
    }

    log::Log(Severity::CT_DEBUG, "ApplicationLauncher::GetApplicationState successfully executed");
    return static_cast<uint8_t>(app->GetState());
}

bool ApplicationLauncher::isRunChildProc()
{
    ApplicationInstance* appins = nullptr;
    bool runstate = false;

    for (uint32_t id = 0U; id < MAX_SUPPORTED_APP; id++)
    {
        if ((accessor.appContainer.GetElement(id, &appins) == StdReturnType::OK) && (appins != nullptr))
        {
            auto appState = appins->GetState();

            if ((appState != exm::apl::ApplicationInstance::State::IDLE) && (appState != exm::apl::ApplicationInstance::State::STARTING)
                && (appState != exm::apl::ApplicationInstance::State::TERMINATED))
            {
                // Spawned and considered running (INITIALIZING or RUNNING or TERMINATING)
                AppInstId runappId = appins->GetAppId();
                log::AppLog(Severity::INFO, runappId, "isRunChildProc() - Running process name:");

                runstate = true;
                break;
            }
        }
        else
        {
            // Instance reached unused area
            break;
        }
    }

    return runstate;
}

void ApplicationLauncher::SetCheckpointNotification(ApplicationInstance* app)
{
    if((app != nullptr) && (app->checkAppRolePHM()))
    {
        auto appState = app->GetState();

        if(appState == exm::apl::ApplicationInstance::State::RUNNING)
        {
            log::Log(Severity::INFO, "SetCheckpointNotification() - Start CheckPoint Notification");
            m_sesRep.enableNotification();
        }
        else if (
                (appState == exm::apl::ApplicationInstance::State::TERMINATING)
                || (appState == exm::apl::ApplicationInstance::State::TERMINATED))
        {
            log::Log(Severity::INFO, "SetCheckpointNotification() - Stop CheckPoint Notification");
            m_sesRep.disableNotification();
        }
        else
        {
            log::Log(Severity::INFO, "SetCheckpointNotification() - Not applicable for checkpoint notification settings");
        }
    }

    return;
}

} // namespace apl
} // namespace exm
