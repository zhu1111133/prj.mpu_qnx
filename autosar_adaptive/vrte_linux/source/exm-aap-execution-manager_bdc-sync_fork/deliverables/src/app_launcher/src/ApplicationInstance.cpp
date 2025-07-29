//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationInstance.cpp
/// @brief       Abstract interface between APL and PRT
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#include "apl/ApplicationInstance.hpp"
#include "Notifiers.hpp"
#include "apl/ApplicationLauncher.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"

namespace exm
{
namespace apl
{

ApplicationInstance::ApplicationInstance()
    : AppContainerElement()
    , guard()
    , nOfDependencies(0U)
    , nOfResolvers(0U)
    , dependencies()
    , resolvers()
    , dependencyTypes()
    , resolverTypes()
    , app_id(AppInstId::INVALID)
    , appInfo()
    , state(State::IDLE) // SWS_EM_01002
    , restartFlag(false)
    , isSelfTerminated(false)
    , dependencyErrorOcurred(false)
    , doDependencyCheck(false)
    , currentlyBeingRestarted(false)
{
}

ApplicationInstance::State ApplicationInstance::GetState() const { return state; }

ApplicationInstance::~ApplicationInstance()
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

bool ApplicationInstance::isMatching(const AppInstId app_id_) { return (app_id == app_id_); }

void ApplicationInstance::setAppId(const AppInstId app_id_) { app_id = app_id_; }

StdReturnType ApplicationInstance::initiateStart(
    IAppInstanceLauncherNotificator* const notificator,
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{
    doDependencyCheck = true;

    if (nullptr == notificator)
    {
        log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStart() - notificator is a nullptr!");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }

    {
        LOCK_REPORT(
            guard,
            accessor.criticalError,
            StdReturnType::FATAL_ERROR,
            "ApplicationInstance::initiateStart() - Not able to lock!");
        if (operation.Initialize(accessor.timeoutServer) != StdReturnType::OK)
        {
            accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
            return StdReturnType::FATAL_ERROR;
        }
        else
        {
            TRY(initiateStartOperation(notificator, notifiers, accessor, operation));
        }
    }
    return StdReturnType::OK;
}

StdReturnType ApplicationInstance::initiateStartOperation(
    IAppInstanceLauncherNotificator* const notificator,
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{
    const IOperation::Type cancelled_operation = operation.Get();
    IOperation::Type new_operation = IOperation::Type::STARTING;

    if (cancelled_operation == IOperation::Type::STOPPING)
    {
        // If the last operation was STOPPING, then we have now to restart the app by continuing the
        // stop until the termination. After that the start can be re-initiated using the
        // restartFlag, see also ChangeStateToIdle().

        restartFlag = true;
        new_operation = IOperation::Type::STOPPING;
    }

    StdReturnType ret = StdReturnType::OK;
    // We always cancel the last operation, even if no operation was on-going.
    // In that case no cancellation notifier would be called.
    if (operation.Cancel(notifiers, restartFlag) != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else if (operation.Initiate(new_operation, notificator) != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR; // Not covered: Initiate() always returns
                                          // StdReturnType::OK
    }
    else if (new_operation == IOperation::Type::STARTING)
    {
        ret = initiateStartInternal(notifiers, accessor, operation);

        // if initiateStartInternal() returns FATAL_ERROR then we need to report a critical error
        if (StdReturnType::FATAL_ERROR == ret)
        {
            accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        }
    }
    else
    {
        // nothing to do
    }

    return ret;
}

StdReturnType ApplicationInstance::accessAppConfig(AplAccessor& accessor)
{
    if (currentlyBeingRestarted)
    {
        return StdReturnType::OK;
    }

    if (accessor.propertiesAccessor.GetAppInfo(app_id, appInfo) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, app_id, "accessAppConfig() - Not possible to get the appInfo");
        return StdReturnType::GENERAL_ERROR;
    }

    ++appInfo.numberOfRestartAttempts;
    Operation* op = nullptr;
    TRY_MSG(
        accessor.opContainer.Get(app_id, &op),
        "ApplicationInstance::accessAppConfig() - impossible to get the requested operation");

    op->SetReportingFlag(appInfo.isReporting);

    DependenciesWithAppId AplDependencies;

    if (accessor.propertiesAccessor.GetAppDependencies(app_id, AplDependencies) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, app_id, "accessAppConfig() - Not possible to get the dependencies");
        return StdReturnType::GENERAL_ERROR;
    }

    nOfDependencies = AplDependencies.size();

    ResolversWithAppId AplResolvers;

    if (accessor.propertiesAccessor.GetAppResolvers(app_id, AplResolvers) != StdReturnType::OK)
    {
        log::AppLog(Severity::WARN, app_id, "accessAppConfig() - Not possible to get the resolvers");
        return StdReturnType::GENERAL_ERROR;
    }

    nOfResolvers = AplResolvers.size();

    StdReturnType ret = StdReturnType::OK;

    for (uint32_t i = 0U; i < nOfDependencies; i++)
    {
        // Index is by definition inside valid range
        if (accessor.appContainer.GetOrCreate(AplDependencies[i].app, &dependencies[i]) != StdReturnType::OK)
        {
            log::AppLog(Severity::WARN, app_id, "accessAppConfig() - Not possible to convert the dependent Process");
            ret = StdReturnType::GENERAL_ERROR;
            break;
        }
        (void)&dependencies[i]; // Unused output parameter
        dependencyTypes[i] = AplDependencies[i].type;
    }

    for (uint32_t i = 0U; i < nOfResolvers; i++)
    {
        // Index is by definition inside valid range
        if (accessor.appContainer.GetOrCreate(AplResolvers[i].app, &resolvers[i])
            != StdReturnType::OK)
        {
            log::AppLog(Severity::WARN, app_id, "accessAppConfig() - Not possible to convert the dependent Process");
            ret = StdReturnType::GENERAL_ERROR;
            break;
        }
        (void)&resolvers[i]; // Unused output parameter
        resolverTypes[i] = AplResolvers[i].type;
    }

    DEBUG_INFO_F(
        "accessAppConfig() - Properties of applications of app with id=%d --> nOfDependencies=%u, "
        "nOfResolvers=%u, isReporting=%d, isOneShot=%d",
        static_cast<int32_t>(app_id),
        nOfDependencies,
        nOfResolvers,
        static_cast<Integer>(appInfo.isReporting),
        static_cast<Integer>(appInfo.isOneShot));

    return ret;
}

StdReturnType ApplicationInstance::initializeIfPossible(
    Notifiers& notifiers, AplAccessor& accessor, IOperation& operation)
{
    doDependencyCheck = false;
    LOCK(guard, "ApplicationInstance::initiateStart() - Not able to lock!", StdReturnType::FATAL_ERROR);
    return initializeIfPossibleInternal(notifiers, accessor, operation);
}

StdReturnType ApplicationInstance::initializeIfPossibleInternal(
    Notifiers& notifiers, AplAccessor& accessor, IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    const PossibleRetType setInitRetVal = setStateInitializingIfPossible(accessor); // SWS_EM_01001

    if (PossibleRetType::POSSIBLE == setInitRetVal)
    {
        if (operation.StartTimeout(appInfo.start_timeout, accessor.apl, this) != StdReturnType::OK)
        {
            // Here we won't report an error on purpose (OK returned). Instead, we will notify with
            // an error.
            if (operation.Complete(notifiers, AppInstStatus::ERROR) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "initializeIfPossibleInternal() - Not possible to cancel the operation!");

                // by returning FATAL_ERROR, we will call an critical error reporting at the
                // caller's side.
                ret = StdReturnType::FATAL_ERROR;
            }
            log::AppLog(Severity::WARN, app_id, "initializeIfPossibleInternal() - Not able to start timeout");

            // In error case, go back to IDLE
            state = State::IDLE;
        }

        else if (StdReturnType::OK != accessor.executor.spawn(app_id, appInfo.isReporting))
        {
            // Any critical error would have been reported in the EXE::spawn() method call --> this
            // is only a warning. Here we won't report an error on purpose (OK returned). Instead,
            // we will notify with an error.
            if (operation.Complete(notifiers, AppInstStatus::ERROR) != StdReturnType::OK)
            {
                log::AppLog(
                    Severity::ERROR,
                    app_id,
                    "%s",
                    "initializeIfPossibleInternal() - Not possible to cancel the operation!");

                // by returning FATAL_ERROR, we will call an critical error reporting at the
                // caller's side.
                ret = StdReturnType::FATAL_ERROR;
            }
            log::AppLog(
                Severity::WARN, app_id, "initializeIfPossibleInternal() - Not able to spawn app");

            // In error case, go back to IDLE
            state = State::IDLE;
        }
    }
    else if (PossibleRetType::NOT_YET_POSSIBLE == setInitRetVal)
    {
        if (dependencyErrorOcurred)
        {
            ret = StdReturnType::GENERAL_ERROR;
        }
        else
        {
            DEBUG_INFO_F("initializeIfPossibleInternal() - Not yet possible to spawn app with id=%d", static_cast<int32_t>(app_id));
        }
    }
    return ret;
}

StdReturnType ApplicationInstance::initiateStartInternal(
    Notifiers& notifiers, AplAccessor& accessor, IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.
    log::AppLog(Severity::INFO, app_id, "State is %s for ", state_to_string(state));
    switch (state)
    {
        // This is the obvious case: we start an application that is IDLE.
        // We simply go to the starting state.
        case State::TERMINATED:
        case State::IDLE:
        {
            if (state == State::TERMINATED)
            {
                currentlyBeingRestarted = true;
                // A terminated application that will be restarted will start from the IDLE state.
                state = State::IDLE;
            }

            // First get all app info from the manifest.
            if (accessAppConfig(accessor) != StdReturnType::OK)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            state = State::STARTING; // SWS_EM_01003

            ret = initializeIfPossibleInternal(notifiers, accessor, operation);
        }
        break;

        case State::STARTING:
        {
            // Here we already have a start operation ongoing ...
            // Nothing to do (No need to restart the timeout, as it was not started).
        }
        break;

        case State::INITIALIZING: // Here we already have a start operation ongoing ...
        {
            // ... only re-start the timeout that was cancelled!
            if (operation.StartTimeout(appInfo.start_timeout, accessor.apl, this) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "initiateStop() - Not able to terminate");

                // by returning FATAL_ERROR, we will call an critical error reporting at the
                // caller's side.
                ret = StdReturnType::FATAL_ERROR;
            }
        }
        break;

        case State::TERMINATING:
        {
            // We will only jump into this case, if the Process reported terminated on its own
            // (without a stop request), because initiateStart() would catch the case where we
            // restart after a stop request. Now we just need to mark this Process for restart.
            restartFlag = true;
        }
        break;

        case State::RUNNING:
            // Nothing to do as the app was already running, only notify a successful start :)
            // One exception: if we are in RUNNING state and that a stop request is pending, then we
            // restart --> no operation complete.
            {
                // We complete without cancelling the timeout, as it was not started.
                if (operation.Complete(notifiers, AppInstStatus::RUNNING) != StdReturnType::OK)
                {
                    log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStartInternal() - Not possible to complete the operation");

                    // by returning FATAL_ERROR, we will call an critical error reporting at the
                    // caller's side.
                    ret = StdReturnType::FATAL_ERROR;
                }
            }
            break;
    }

    return ret;
}

StdReturnType ApplicationInstance::initiateStop(
    IAppInstanceLauncherNotificator* const notificator,
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{
    if (nullptr == notificator)
    {
        log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStop() - notificator is a nullptr");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::FATAL_ERROR;
    }

    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    {
        LOCK_REPORT(
            guard,
            accessor.criticalError,
            StdReturnType::FATAL_ERROR,
            "ApplicationInstance::initiateStop() - Not able to lock!");
        ret = operation.Initialize(accessor.timeoutServer);
        if (ret != StdReturnType::OK)
        {
            accessor.criticalError.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        }
        else
        {
            const IOperation::Type previous_operation = operation.Get();
            log::AppLog(Severity::INFO, app_id, "ApplicationInstance::initiateStop() - previous_operation(%d)", previous_operation);

            // We always cancel the last operation, even if no operation was on-going.
            // In that case no cancellation notifier would be called.
            if (operation.Cancel(notifiers, false) != StdReturnType::OK)
            {
                ret = StdReturnType::FATAL_ERROR;
            }
            else if (
                operation.Initiate(IOperation::Type::STOPPING, notificator) != StdReturnType::OK)
            {
                ret = StdReturnType::FATAL_ERROR;
            }
            else
            {
                ret = initiateStopInternal(
                    notificator, notifiers, accessor, previous_operation, operation);

                // if initiateStartInternal() returns FATAL_ERROR then we need to report a critical
                // error
                if (StdReturnType::FATAL_ERROR == ret)
                {
                    accessor.criticalError.report(
                        rep::ICriticalError::CriticalError::SERVICE_ERROR);
                }
                else
                {
                    restartFlag = false;
                }
            }
        }
    }

    return ret;
}

StdReturnType ApplicationInstance::initiateStopInternal(
    IAppInstanceLauncherNotificator* const notificator,
    Notifiers& notifiers,
    AplAccessor& accessor,
    const IOperation::Type previous_operation,
    IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    isSelfTerminated = false;
    log::AppLog(Severity::INFO, app_id, "ApplicationInstance::initiateStopInternal() - state(%d)", state);

    switch (state)
    {
        case State::IDLE:
        case State::TERMINATED:
            // This is the obvious case.
            // We simply notify, because the app is already stopped :)
            {
                DEBUG_INFO_F(
                    "initiateStop() - Application with id=%d already stopped, nothing to do!",
                    static_cast<int32_t>(app_id));

                // We complete without timeout cancellation, as we didn't start it.
                if (operation.Complete(notifiers, AppInstStatus::TERMINATED) != StdReturnType::OK)
                {
                    log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStop() - Not possible to complete the operation");
                    accessor.criticalError.report(
                        rep::ICriticalError::CriticalError::SERVICE_ERROR);
                    ret = StdReturnType::FATAL_ERROR;
                }
            }
            break;

        case State::INITIALIZING:
        case State::RUNNING:
        case State::TERMINATING:
            // In all of these cases, the application (posix process) is currently alive.
            ret = terminateIfPossible(accessor, operation, previous_operation);
            break;

        case State::STARTING:
        {
            DEBUG_INFO_F(
                "initiateStopInternal() - Application with id=%d already STARTING, go back to "
                "IDLE!",
                static_cast<int32_t>(app_id));

            // We cancel without timeout cancellation, as we didn't start it.
            if (operation.Cancel(notifiers, true) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStopInternal() - Not possible to cancel the operation");
                accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
                ret = StdReturnType::FATAL_ERROR;
            }
            else if (
                operation.Initiate(IOperation::Type::STOPPING, notificator) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStopInternal() - Not possible to initiate the operation!");
                accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
                ret = StdReturnType::FATAL_ERROR;
            }
            else if (operation.Complete(notifiers, AppInstStatus::TERMINATED) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::initiateStopInternal() - Not possible to complete the operation!");
                accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
                ret = StdReturnType::FATAL_ERROR;
            }
            else
            {
                // nothing to do
            }
            state = State::TERMINATED;
        }
        break;
    }

    return ret;
}

StdReturnType ApplicationInstance::ChangeState(
    const State ReportedState,
    const IProcess::AppTermState status,
    const siginfo_t* const errorinfo,
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{

    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    {
        LOCK_REPORT(
            guard,
            accessor.criticalError,
            StdReturnType::FATAL_ERROR,
            "ApplicationInstance::ChangeState() - Not able to lock!");
        switch (ReportedState)
        {
            case State::RUNNING:
            {
                ret = ChangeStateToRunning(notifiers, operation);
                if (StdReturnType::GENERAL_ERROR == ret)
                {
                    accessor.appError.report(
                        rep::IApplicationError::ApplicationError::CHANGE_TO_RUNNING_ERROR,
                        app_id,
                        nullptr);
                }

                DEBUG_INFO_F(
                    "app with id=%d reported running",
                    static_cast<int32_t>(app_id));
            }
            break;

            case State::TERMINATING:
            {
                ret = ChangeStateToTerminating(operation);
                if (StdReturnType::GENERAL_ERROR == ret)
                {
                    accessor.appError.report(
                        rep::IApplicationError::ApplicationError::CHANGE_TO_TERMINATING_ERROR,
                        app_id,
                        nullptr);
                }
            }
            break;

            case State::IDLE:
            {
                ret = ChangeStateToIdle(notifiers, accessor, operation);
                if ((StdReturnType::GENERAL_ERROR == ret)
                    || (IProcess::AppTermState::TERM_SUCCESS != status))
                {
                    accessor.appError.report(
                        rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION,
                        app_id,
                        errorinfo);
                }
            }
            break;

            case State::TERMINATED:
            {
                ret = ChangeStateToTerminated(status, notifiers, accessor, operation);
                if ((StdReturnType::GENERAL_ERROR == ret)
                    || (IProcess::AppTermState::TERM_SUCCESS != status))
                {
                    accessor.appError.report(
                        rep::IApplicationError::ApplicationError::UNEXPECTED_TERMINATION,
                        app_id,
                        errorinfo);
                }
            }
            break;
            default:
            {
                ret = StdReturnType::FATAL_ERROR;
                accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
            }
            break;
        }
    }

    // Do this outside of the guard lock to avoid deadlocks.

    // We only support start dependency resolution when a Process transits
    // to RUNNING or TERMINATED (SWS_EM_CONSTR_1744)
    if ((ReportedState == State::RUNNING) || (ReportedState == State::TERMINATED))
    {
        for (uint32_t i = 0U; i < nOfResolvers; i++)
        {
            Operation* op = nullptr;
            const auto other_app_id = resolvers[i]->GetAppId();
            Notifiers other_notifiers(other_app_id);
            TRY_MSG(accessor.opContainer.GetOrCreate(other_app_id, &op), "ApplicationInstance::ChangeState() - Not able to get or create resolver application!");
            const StdReturnType iret = resolvers[i]->initializeIfPossible(other_notifiers, accessor, *op); // SWS_EM_01001
            if (iret != StdReturnType::OK)
            {
                ret = iret;
            }
            other_notifiers.Call(accessor);
        }
    }

    // Don't try to stop dependencies if we are only restarting the application
    if (!currentlyBeingRestarted)
    {
        // We only support stop dependency resolution when a Process transits to TERMINATED
        if (ReportedState == State::TERMINATED)
        {
            for (uint32_t i = 0U; i < nOfDependencies; i++)
            {
                Operation* op = nullptr;
                auto other_app_id = dependencies[i]->GetAppId();
                TRY_MSG(accessor.opContainer.GetOrCreate(other_app_id, &op), "ApplicationInstance::ChangeState() - Not able to get or create depdendency application!");
                // The previous operation is not relevant in case terminateIfPossible is called from a different application. Therefore, we pass NO_OPERATION.
                const auto iret = dependencies[i]->terminateIfPossible(accessor, *op, IOperation::Type::NO_OPERATION);
                if (iret != StdReturnType::OK)
                {
                    ret = iret;
                }

                // Note: no need to call the notifiers here, because we won't
                //       complete any operation. Cancelling won't happen here too.
            }
        }
    }

    return ret;
}

bool ApplicationInstance::oneShotProcessIsTerminated(const bool isOneShot, const bool isSelfTerminated, const State state)
{
    return (isOneShot) && (isSelfTerminated) && (state == State::TERMINATED);
}

ApplicationInstance::PossibleRetType ApplicationInstance::setStateInitializingIfPossible(AplAccessor& accessor)
{
    ApplicationInstance::PossibleRetType ret = PossibleRetType::POSSIBLE;
    FuncGroupId funcGroupId;
    FuncGroupStateId funcGroupStateId;
    if ((accessor.propertiesAccessor.GetProcessRegisteredFuncGroup(app_id, funcGroupId) != StdReturnType::OK)
        || (accessor.propertiesAccessor.GetProcessState(app_id, funcGroupStateId) != StdReturnType::OK))
    {
        log::AppLog(Severity::WARN, app_id, "Faile to get Function group id and/or state id ");
    }
    if (State::STARTING != state)
    {
        return PossibleRetType::NOT_YET_POSSIBLE;
    }

    for (uint32_t i = 0U; i < nOfDependencies; i++)
    {
        if ((doDependencyCheck) && (accessor.propertiesAccessor.CheckDependencyError(funcGroupId, funcGroupStateId, dependencies[i]->app_id) != StdReturnType::OK)) // SWS_EM_01001
        {
            log::AppLog(Severity::WARN, app_id, "Due to dependency error the process will not be started ");
            dependencyErrorOcurred = true;
            return PossibleRetType::NOT_YET_POSSIBLE;
        }
        if (utils::DependencyType::RUNNING == dependencyTypes[i])
        {
            const auto dep_state = dependencies[i]->GetState();
            if (State::RUNNING != dep_state)
            {
                // checking for running dependency on one shot Process that is already terminated
                if (oneShotProcessIsTerminated(dependencies[i]->appInfo.isOneShot, dependencies[i]->isSelfTerminated, dep_state))
                {
                    // do nothing as dependency is already met
                }
                else
                {
                    ret = PossibleRetType::NOT_YET_POSSIBLE;
                    break;
                }
            }
            else
            {
                // do nothing because dependency is already met
            }
        }
        if (utils::DependencyType::TERMINATED == dependencyTypes[i])
        {
            if (((dependencies[i]->GetState() == State::TERMINATED)) && (dependencies[i]->isSelfTerminated))
            {
                // do nothing because dependency is already met
            }
            else
            {
                ret = PossibleRetType::NOT_YET_POSSIBLE;
                break;
            }
        }
    }
    if (PossibleRetType::POSSIBLE == ret)
    {
        state = State::INITIALIZING;
    }
    return ret;

    return PossibleRetType::NOT_YET_POSSIBLE;
}

ApplicationInstance::PossibleRetType ApplicationInstance::TerminateIs(IOperation& operation)
{
    PossibleRetType ret = PossibleRetType::POSSIBLE;

    // The primary prerequisite for a termination is an ongoing STOP request.
    // As this function is also called from other applications (when they transit to IDLE) in order to resolve pending stop dependencies,
    // we fist have to check, whether a STOP request is actually ongoing.
    if (operation.Get() != IOperation::Type::STOPPING)
    {
        ret = PossibleRetType::NOT_YET_POSSIBLE;
    }
    // If Process is not running yet, the dependent Processes are not started and therefore no STOPPING dependency can exist
    else if ((state == State::RUNNING) || (state == State::TERMINATING))
    {
        for (uint32_t i = 0U; i < nOfResolvers; i++)
        {
            // If a process dependent on the current process (i.e. resolver) is running, we cannot terminate the current process.
            if (!((resolvers[i]->GetState() == State::IDLE) || (resolvers[i]->GetState() == State::STARTING) || (resolvers[i]->GetState() == State::TERMINATED)))
            {
                ret = PossibleRetType::NOT_YET_POSSIBLE;
                break;
            }
        }
    }

    return ret;
}

StdReturnType ApplicationInstance::ChangeStateToRunning(Notifiers& notifiers, IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK;

    if (state == State::INITIALIZING)
    {
        DEBUG_INFO_F(
            "ChangeState() - app with id=%d successful transition INITIALIZING->RUNNING",
            static_cast<int32_t>(app_id));

        state = State::RUNNING;

        if (operation.Get() == IOperation::Type::STARTING)
        {
            if (operation.Complete(notifiers, AppInstStatus::RUNNING) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::ChangeStateToRunning() - Not possible to complete the operation!");

                // fatal error will be called by the caller
                ret = StdReturnType::FATAL_ERROR;
            }
        }
    }
    else
    {
        // Application error will be reported by the caller
        ret = StdReturnType::GENERAL_ERROR;
    }
    currentlyBeingRestarted = false;
    return ret;
}

StdReturnType ApplicationInstance::ChangeStateToTerminating(IOperation& operation)
{
    const IOperation::Type op_type = operation.Get();
    const State previous_state = state;
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    if ( // if we come from the RUNNING or INITIALIZING state and if an operation is ongoing
        (((IOperation::Type::STOPPING == op_type) || (restartFlag))
         && ((previous_state == State::RUNNING) || (previous_state == State::INITIALIZING)))
        ||
        // if we come from the RUNNING and the application is self terminating
        ((previous_state == State::RUNNING) && appInfo.isOneShot))
    {
        DEBUG_INFO_F(
            "ChangeState() - app with id=%d successful transition ->TERMINATING",
            static_cast<int32_t>(app_id));
        state = State::TERMINATING;
        ret = StdReturnType::OK;
    }
    else if ((previous_state == State::RUNNING) || (previous_state == State::INITIALIZING))
    {
        log::AppLog(Severity::WARN, app_id, "ChangeState() - successful transition ->TERMINATING, but no operation ongoing");
        state = State::TERMINATING;
        ret = StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Application error will be reported by the caller
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

StdReturnType ApplicationInstance::ChangeStateToIdle(
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    const IOperation::Type opType = operation.Get();

    ///////////////////////////////////////////
    // 1. Check if this state change is legal
    ///////////////////////////////////////////
    switch (opType)
    {
        case IOperation::Type::STARTING:
        case IOperation::Type::NO_OPERATION:
        {
            // Application error will be reported by the caller
            ret = StdReturnType::GENERAL_ERROR;
            log::AppLog(Severity::WARN, app_id, "ChangeState() - transition to ->IDLE while %d, not ok (current state %d)", static_cast<int32_t>(opType), static_cast<int32_t>(state));
        }
        break;
        case IOperation::Type::STOPPING:
        {
            if (State::TERMINATED == state)
            {
                DEBUG_INFO_F(
                    "ChangeState() - app with id=%d successful transition to ->IDLE",
                    static_cast<int32_t>(app_id));
            }
            else
            {
                // Application error will be reported by the caller
                ret = StdReturnType::GENERAL_ERROR;
                log::AppLog(Severity::WARN, app_id,
                            "ChangeState() - transition to ->IDLE with a stop request not "
                            "successful (current state %d)",
                            static_cast<int32_t>(state));
            }
        }
        break;
    }

    state = State::IDLE;

    //////////////////////////////////////
    // 2. Now we handle the operation
    //////////////////////////////////////

    if (restartFlag)
    {
        // It was requested to restart the app, so we keep the same operation but we don't complete
        // it. Instead, we convert it to a STARTING operation.
        if (StdReturnType::OK != operation.ReInitiate(IOperation::Type::STARTING))
        {
            ret = StdReturnType::FATAL_ERROR;
        }
        else
        {
            // If everything was ok, initiate the start
            restartFlag = false;
            ret = initiateStartInternal(notifiers, accessor, operation);
        }
    }

    return ret;
}

StdReturnType ApplicationInstance::ChangeStateToTerminated(
    const IProcess::AppTermState status,
    Notifiers& notifiers,
    AplAccessor& accessor,
    IOperation& operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    const IOperation::Type opType = operation.Get();

    ///////////////////////////////////////////
    // 1. Check if this state change is legal
    ///////////////////////////////////////////
    switch (opType)
    {
        case IOperation::Type::NO_OPERATION:
        {
            if (!appInfo.isOneShot)
            {
                // Application error will be reported by the caller
                ret = StdReturnType::GENERAL_ERROR;
                log::AppLog(Severity::WARN, app_id,
                            "ChangeState() - transition to ->TERMINATED without a stop request "
                            "not successful (this Process is not one shot, current state %d)",
                            static_cast<int32_t>(state));
            }
            else if (State::TERMINATING == state)
            {
                DEBUG_INFO_F(
                    "ChangeState() - one shot app with id=%d successful transition to ->TERMINATED",
                    static_cast<int32_t>(app_id));

                // The application terminated legally by itself (we have no operation ongoing).
                if (IProcess::AppTermState::TERM_SUCCESS == status)
                {
                    isSelfTerminated = true;
                }
            }
            else
            {
                // Application error will be reported by the caller
                ret = StdReturnType::GENERAL_ERROR;
                log::AppLog(Severity::WARN, app_id,
                            "ChangeState() - transition to ->TERMINATED without a stop request "
                            "not successful (wrong state, current state %d)",
                            static_cast<int32_t>(state));
            }
        }
        break;
        case IOperation::Type::STARTING:
        case IOperation::Type::STOPPING:
        {
            if (State::TERMINATING == state)
            {
                DEBUG_INFO_F(
                    "ChangeState() - app with id=%d successful transition to ->TERMINATED",
                    static_cast<int32_t>(app_id));
            }
            else
            {
                // Application error will be reported by the caller
                ret = StdReturnType::GENERAL_ERROR;
                log::AppLog(Severity::WARN, app_id,
                            "ChangeState() - transition to ->TERMINATED with a stop request not "
                            "successful (current state %d)",
                            static_cast<int32_t>(state));
            }
        }
        break;
    }

    state = State::TERMINATED;

    //////////////////////////////////////
    // 2. Now we handle the operation
    //////////////////////////////////////

    if (restartFlag)
    {
        // It was requested to restart the app, so we don't complete the operation.
        // Instead, we call the ChangeToStateIdle function, where it will be converted to a STARTING operation.
        // improve return value handling.
        static_cast<void>(ChangeStateToIdle(notifiers, accessor, operation));
    }
    else
    {
        AppInstStatus notifStatus = AppInstStatus::TERMINATED;

        if (IOperation::Type::STARTING == opType)
        {
            // If the operation is not stopping, then it is an error!
            // This can e.g. happen, if the app crashes during initialization.
            notifStatus = AppInstStatus::ERROR;
        }

        // For an app without a restart request, the operation will be completed.
        if (StdReturnType::OK != operation.Complete(notifiers, notifStatus))
        {
            log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::ChangeState() - Not possible to complete the operation");
            ret = StdReturnType::FATAL_ERROR;
        }
    }

    return ret;
}

void ApplicationInstance::TimeoutNotification(AplAccessor& accessor, IOperation& operation)
{
    Notifiers notifiers(app_id);
    if (guard.Lock() != StdReturnType::OK)
    {
        log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::TimeoutNotification() - Not able to lock!");
        accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
    }
    else
    {
        operation.TimeoutExpired();

        if (operation.Get() == IOperation::Type::STOPPING)
        {
            log::AppLog(Severity::WARN, app_id, "ApplicationInstance::TimeoutNotification() - Stop timeout just fired!");
            if (StdReturnType::OK != accessor.executor.terminateForced(app_id, appInfo.isReporting)) // SWS_EM_02255
            {
                accessor.criticalError.report(
                    rep::ICriticalError::CriticalError::SERVICE_ERROR);
            }
            accessor.appError.report(
                rep::IApplicationError::ApplicationError::EXIT_TIMEOUT, app_id, nullptr);

            // After terminateForced (SIGKILL) Operation will be completed.
        }
        else if (operation.Get() == IOperation::Type::STARTING)
        {
            log::AppLog(Severity::WARN, app_id, "ApplicationInstance::TimeoutNotification() - Start timeout just fired!");
            if (operation.Complete(notifiers, AppInstStatus::ERROR) != StdReturnType::OK)
            {
                log::AppLog(Severity::ERROR, app_id,
                            "ApplicationInstance::TimeoutNotification() - Not able to cancel the "
                            "operation!");
                accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
            }

            currentlyBeingRestarted = true;
            --appInfo.numberOfRestartAttempts;
            termForceFlag = true;

            if (!appInfo.numberOfRestartAttempts)
            {
                accessor.appError.report(
                    rep::IApplicationError::ApplicationError::ENTER_TIMEOUT, app_id, nullptr);
                currentlyBeingRestarted = false;
                appInfo.numberOfRestartAttempts = 0;
            }
        }
        else
        {
            log::AppLog(Severity::ERROR, app_id,
                        "ApplicationInstance::TimeoutNotification() - Timeout notification without "
                        "operation!");
            accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        }

        if (guard.Unlock() != StdReturnType::OK)
        {
            log::AppLog(Severity::ERROR, app_id, "ApplicationInstance::TimeoutNotification() - Not able to unlock!");
            accessor.criticalError.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        }
    }
    notifiers.Call(accessor);
}

AppInstId ApplicationInstance::GetAppId()
{
    return app_id;
}

StdReturnType ApplicationInstance::terminateIfPossible(AplAccessor& accessor, IOperation& operation, const IOperation::Type previous_operation)
{
    StdReturnType ret = StdReturnType::OK; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                           // level 8 warning( PRQA 4101) will be introduced.

    const PossibleRetType PossibleRetVal = TerminateIs(operation);

    if (PossibleRetType::POSSIBLE == PossibleRetVal)
    {
        if (operation.StartTimeout(appInfo.stop_timeout, accessor.apl, this)
            != StdReturnType::OK)
        {
            // We won't cancel here. Cancellation would happen only if kill() also
            // fails.

            log::AppLog(Severity::WARN, app_id, "terminateIfPossible() - Not able to terminate");

            // We report app error, in order to give him a chance to give an alternative action.
            accessor.appError.report(rep::IApplicationError::ApplicationError::TERMINATE_TIMEOUT_ERROR, app_id, nullptr);

            // This is critical and needs to be reported.
            accessor.criticalError.report(
                rep::ICriticalError::CriticalError::SERVICE_ERROR);

            return StdReturnType::GENERAL_ERROR;
        }
        if ((IOperation::Type::STOPPING != previous_operation) && (!restartFlag))
        {
            StdReturnType terminateRet;
            if (termForceFlag)
            {
                log::AppLog(Severity::DEBUG, app_id, "ApplicationInstance::terminateIfPossible() - call terminateForced");
                terminateRet = accessor.executor.terminateForced(app_id, appInfo.isReporting);
            }
            else
            {
                log::AppLog(Severity::INFO, app_id, "ApplicationInstance::terminateIfPossible() - call terminate");
                terminateRet = accessor.executor.terminate(app_id, appInfo.isReporting);
            }
            termForceFlag = false;

            if( StdReturnType::OK != terminateRet )
            {

                // We assume that executor.terminate() returns an error only if a critical error occurred.
                // We assume that OK would be returned if the process was already terminated.
                // No need to report a critical error, as this was already done in executor.terminate().
                // We report app error, in other to give him a chance to give an alternative action.
                // We won't cancel here. Critical Error reporting and cancellation would happen only if kill() also fails.

                log::AppLog(Severity::WARN, app_id, "terminateIfPossible() - Not able to terminate");

                accessor.appError.report(rep::IApplicationError::ApplicationError::TERMINATE_ERROR, app_id, nullptr);

                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    else if (PossibleRetType::NOT_YET_POSSIBLE == PossibleRetVal)
    {
        DEBUG_INFO_F(
            "terminateIfPossible() - Not yet possible to terminate app with id=%d",
            static_cast<int32_t>(app_id));
    }

    return ret;
}
}
}
