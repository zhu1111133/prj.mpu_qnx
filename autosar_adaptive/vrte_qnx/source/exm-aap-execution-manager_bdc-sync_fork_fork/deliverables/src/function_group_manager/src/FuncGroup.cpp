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

/// @file      FuncGroup.cpp
/// @brief     Function Group Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "fgm/FuncGroup.hpp"
#include "ProcessStateNotifier.hpp"
#include "apl/IProcess.hpp"
#include "ara/core/string.h"
#include "ara/exec/function_group.h"
#include "ara/exec/state_client.h"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "log/Debug.hpp"
#include "log/Log.hpp"
#include "log/Logger.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace fgm
{

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroup::Init(
        const FuncGroupId& group,
        AppInstanceController* const appInstanceCtrler,
        fga::IFuncGroupStaticDataAccessor* const staticDataAccssr,
        rep::ICriticalError* const setErrorReporter,
        FuncGroupSocket& socket)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    AppInstId appInstIds[config::noOfSupportedApplicationInstances]{}; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                                                                       // STL library
    uint32_t noOfAppInstIds = 0U;
    m_socket_ptr = &socket;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FGM::FuncGroup::Init(group=%d)", static_cast<int32_t>(group)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (nullptr == setErrorReporter)
    {
        // Can't even report an error.
        return StdReturnType::FATAL_ERROR;
    }
    errorReporter = setErrorReporter;
    if (FuncGroupId::INVALID == group)
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::Init() - Invalid FuncGroupId");
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if ((nullptr == appInstanceCtrler) || (nullptr == staticDataAccssr))
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::Init() - Nullptr");
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (
            StdReturnType::OK
            != staticDataAccssr->GetListOfAppInstanceIDs(
                    group,
                    FuncGroupStateId::OFF,
                    appInstIds,
                    &noOfAppInstIds,                            // PRQA S 4126, 4127 #No explicit check required for arguments as
                    config::noOfSupportedApplicationInstances)) // already performing check on return value
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::Init() - Invalid FuncGroupId");
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        staticDataAccessor = staticDataAccssr;
        appInstanceController = appInstanceCtrler;
        currentState = FuncGroupStateId::OFF;
        id = group;
        ResetAppInstanceExpectedActionPairList();
        // improve return value handling.
        static_cast<void>(ResetRestartFlags());
        rv = StdReturnType::OK;
        log::FunGroupLog(Severity::INFO, id, currentState, "Successful state transition initial to");
    }

    return rv;
}

StdReturnType FuncGroup::SetState(const FuncGroupStateId& state, IFuncGroupNotificator& callback)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FGM::FuncGroup::SetState(group=%d, state=%d)", static_cast<int32_t>(id), static_cast<int32_t>(state)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    log::FunGroupLog(Severity::INFO, id, state, "State transition request to");

    if (!IsInitialised())
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::SetState() - Not initialized!");
        rv = StdReturnType::INVALID_STATE;
    }
    else
    {
        Notifications notifiers;
        {
            LOCK_REPORT(fgGuard, *errorReporter, StdReturnType::FATAL_ERROR, "FGM::FuncGroup::SetState() - Mutex lock failed!");
            rv = InitiateStateTransitionTo(state, callback);

            if (rv == StdReturnType::NOT_APPLICABLE) // StdReturnType::NOT_APPLICABLE is used for reporting kInTransitionToSameState
            {
                log::Log(Severity::DEBUG, "FGM::FuncGroup::SetState() - InitiateStateTransitionTo() returned kInTransitionToSameState!");
            }
            else if (StdReturnType::OK != rv)
            {
                // Will report any issue to caller, critical errors are already reported.
                log::Log(Severity::WARN, "FGM::FuncGroup::SetState() - InitiateStateTransitionTo() failed!");
            }
            else
            {
                rv = StdReturnType::OK;
            }
            RetrieveNotifications(notifiers);

            NotifyExistingStateChanges(notifiers);
        }
        (void)notifiers;
    }

    return rv;
}

StdReturnType FuncGroup::GetState(FuncGroupStateId* const state)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FGM::FuncGroup::GetState(group=%d)", static_cast<int32_t>(id)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (nullptr == state)
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::GetState() - Nullptr");
        rv = StdReturnType::INVALID_ARGUMENTS;
    }
    else if (!IsInitialised())
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::GetState() - Not initialized!");
        rv = StdReturnType::INVALID_STATE;
    }
    else
    {
        LOCK_REPORT(fgGuard, *errorReporter, StdReturnType::FATAL_ERROR, "FGM::FuncGroup::GetState() - Mutex lock failed!");
        *state = currentState;
        rv = StdReturnType::OK;
    }

    return rv;
}

FuncGroupId FuncGroup::GetFuncGroupId()
{
    return id;
}

void FuncGroup::AppInstStatusChanged(
        const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState)
{
    Notifications notifiers;

    if (!IsInitialised())
    {
        // Not initialized
        log::Log(Severity::WARN, "FGM::FuncGroup::AppInstStatusChanged called, but FuncGroup not initialized");
        return;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FGM::FuncGroup::AppInstStatusChanged(group=%d, app=%d, status=%d)",
            static_cast<int32_t>(id),
            static_cast<int32_t>(appInstId),
            static_cast<int32_t>(appInstStatus)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    {
        LOCK_REPORT(fgGuard, *errorReporter, , "FGM::FuncGroup::AppInstStatusChanged() - Mutex lock failed!");

        if (StdReturnType::OK != HandleAppInstStatusChange(appInstId, appInstStatus, termState))
        {
            log::Log(Severity::ERROR, "FGM::FuncGroup::AppInstStatusChanged() - HandleAppInstStatusChange failed");
            errorReporter->report(rep::ICriticalError::CriticalError::INVALID_STATE);
        }
        else
        {
            // ok
        }

        RetrieveNotifications(notifiers);

        NotifyExistingStateChanges(notifiers);
    }

    static_cast<void>(notifiers);
}

::bosch::vrte::exm::StateClientResult FuncGroup::GetTransitionErrorCause()
{
    return transitionErrorCause;
}

AppInstId FuncGroup::GetFailedAppInstId()
{
    return failedProcessId;
}

StdReturnType FuncGroup::GetMachineFGStartupErrorCause(::bosch::vrte::exm::StateClientResult& cause) const
{
    StdReturnType rv = StdReturnType::OK;

    if (machineFGStartupFinished)
    {
        cause = machineFGStartupErrorCause;
    }
    else
    {
        // Machine State initial transition not completed
        rv = StdReturnType::INVALID_STATE;
    }
    return rv;
}

void FuncGroup::SetMachineFGStartupResult(const ::bosch::vrte::exm::StateClientResult cause)
{
    if (!machineFGStartupFinished)
    {
        machineFGStartupErrorCause = cause;
        machineFGStartupFinished = true;
    }
}

StdReturnType FuncGroup::SetAppPropertiesAccessor(apl::IAppInstPropertiesAccessor& processAccessor, fga::FuncGroupArPath funcGroupName_)
{
    appInstPropertiesInfo = &processAccessor;
    funcGroupName = funcGroupName_;

    return StdReturnType::OK;
}

// private
StdReturnType FuncGroup::SetStateClientCallbackArguments(const AppInstId appInstId)
{
    if (appInstPropertiesInfo == nullptr)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    else
    {
        utils::ApplicationInfo appInfo;

        StdReturnType result = appInstPropertiesInfo->GetAppInfo(appInstId, appInfo);
        if (result != StdReturnType::OK)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        ara::exec::fgStopped fgS;
        fgS.error = static_cast<uint8_t>(appInfo.executionError);
        static_cast<void>(memcpy(fgS.short_name, funcGroupName.AsStr(), sizeof(fgS.short_name)));
        fgS.short_name[static_cast<int>(sizeof(fgS.short_name)) - 1] = '\0';

        if (QueueExecErrorEvent(fgS) == ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed).Error())
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::SetStateClientCallbackArguments - Failed to send the data via PiPC!");
            return StdReturnType::GENERAL_ERROR;
        }
        else
        {
            log::Log(
                    Severity::INFO,
                    "FGM::FuncGroup::SetStateClientCallbackArguments - The ExecutionErrorEvent data has successfully been sent to EXM!");
        }
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(8, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(6, 1, check_max_maintainable_code_lines, "Not so difficult to read the codes now. We will reduce number of lines of
 * code after refactoring.", true) */
/* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FuncGroup::HandleAppInstStatusChange(
        const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState& termState)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (FuncGroupStateId::INTRANSITION != currentState)
    {
        if (AppInstStatus::ERROR == appInstStatus) // SWS_EM_01309
        {
            currentState = FuncGroupStateId::ERROR;
            failedProcessId = appInstId;

            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::HandleAppInstStatusChange() - FuncGroup is now in error state due to the unexpected termination "
                    "outside of a state transition for app with appId = %d ",
                    static_cast<int32_t>(appInstId)));

            log::Log(Severity::WARN, log_message.AsStr());

            if (SetStateClientCallbackArguments(appInstId) != StdReturnType::OK)
            {
                exm::log::MessageString log_message1;
                static_cast<void>(log_message1.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::HandleAppInstStatusChange() - Unable to set the state client's callback arguments for "
                        "unexpectedly terminated app with appId = %d",
                        static_cast<int32_t>(appInstId)));

                log::Log(Severity::ERROR, log_message1.AsStr());
            }
            else
            {
                // Left empty
            }
        }
        else
        {
            // May happen when FuncGroup references app, but not in current state (app is off),
            // and other FG wishes same app to be started.
            // May also happen when FuncGroup is in ERROR state due to other app not starting/stopping.
            log::Log(Severity::DEBUG, "FGM::FuncGroup::HandleAppInstStatusChange - Not in transition --> Ignore");
        }

        return StdReturnType::OK;
    }

    switch (appInstStatus)
    {
        case AppInstStatus::RUNNING:
        {
            rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::START);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - FulfillExpectedActionInList() failed");
                break;
            }
            else
            {
                rv = appInstanceController->StartCheckingForUnexpectedTermination(appInstId);
                if (StdReturnType::OK != rv)
                {
                    log::Log(
                            Severity::WARN,
                            "FGM::FuncGroup::HandleAppInstStatusChange() -  StartCheckingForUnexpectedTermination() failed");
                    break;
                }
                else
                {
                    // Left empty
                }
            }

            break;
        }
        case AppInstStatus::TERMINATED:
        {
            if (IsFlaggedForRestart(appInstId) && RestartIsAvailable(appInstId))
            {
                bool appInstanceAlreadyInExpectedState;
                rv = appInstanceController->StartAppInst(appInstId, &appInstanceAlreadyInExpectedState);
                if (appInstanceAlreadyInExpectedState)
                {
                    log::Log(
                            Severity::WARN,
                            "FGM::FuncGroup::HandleAppInstStatusChange() - Application meant to restart is already started, something "
                            "internally didn't work.");
                    rv = StdReturnType::GENERAL_ERROR;
                }
            }
            else
            {
                rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::STOP);
            }
            break;
        }
        case AppInstStatus::ERROR:
        {
            // improve return value handling.
            static_cast<void>(DecreaseAvailableRestarts(appInstId));
            if (RestartIsAvailable(appInstId))
            {
                uint32_t restartsLeft = static_cast<uint32_t>(0);
                // improve return value handling.
                static_cast<void>(GetAppInstRestartsLeft(appInstId, restartsLeft));

                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::HandleAppInstStatusChange() - Restarts available ", restartsLeft));

                log::Log(Severity::WARN, log_message.AsStr());

                // improve return value handling.
                static_cast<void>(FlagForRestart(appInstId));
                bool appInstanceAlreadyInExpectedState{};
                rv = appInstanceController->StopAppInst(appInstId, &appInstanceAlreadyInExpectedState);
            }
            else
            {
                uint32_t index;

                if (IsInAppInstanceExpectedActionPairList(appInstId, index))
                {
                    if (appInstanceExpectedActionPairList[index].action == AppInstanceAction::STOP)
                    {
                        log::Log(
                                Severity::WARN,
                                "FGM::FuncGroup::HandleAppInstStatusChange() - error when stopping process, will be killed, ignoring");
                        // error when terminating a process is not an issue, since it will be required
                        // for it to be stopped, we will simply kill it now.
                        rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::STOP);
                        break;
                    }

                    if (appInstanceExpectedActionPairList[index].action == AppInstanceAction::START)
                    {
                        // error while application had to be started
                        exm::log::MessageString log_message;
                        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                                "FGM::FuncGroup::HandleAppInstStatusChange() - Unexpected termination of starting process with appId = %d"
                                "during Function Group State transition",
                                static_cast<int>(appInstId)));

                        log::Log(Severity::WARN, log_message.AsStr());
                        if (apl::IProcess::AppTermState::TERM_FAILURE == termState)
                        {
                            transitionErrorCause = ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED;
                        }
                        else
                        {
                            transitionErrorCause = ::bosch::vrte::exm::StateClientResult::FAILED;
                        }
                    }
                }
                else
                {
                    // error while application had to be started
                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                            "FGM::FuncGroup::HandleAppInstStatusChange() - Unexpected termination of starting process with appId = %d"
                            "during Function Group State transition",
                            static_cast<int>(appInstId)));

                    log::Log(Severity::WARN, log_message.AsStr());
                    if (apl::IProcess::AppTermState::TERM_FAILURE == termState)
                    {
                        transitionErrorCause = ::bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED;
                    }
                    else
                    {
                        transitionErrorCause = ::bosch::vrte::exm::StateClientResult::FAILED;
                    }
                }

                currentState = FuncGroupStateId::ERROR;
                notifyAboutStateChange = true;
                failedProcessId = appInstId;
                log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - FuncGroup is now in error state");
                bool appInstanceAlreadyInExpectedState{};
                static_cast<void>(appInstanceController->StopAppInst(appInstId, &appInstanceAlreadyInExpectedState));
                // Actually not ok, but issue is not within FGM, so it's not fatal.
                rv = StdReturnType::OK;
                break;

// Comment out work-in-progress code for now...
#if 0
            if (currentState == FuncGroupStateId::ERROR)
            {
                LogAppInstList("Before process cull");

                // If in error state, stop all the processes.
                // Note that there are some circumstances when not all of the processes started are in the list
                // and sometimes the appInstId(s) in the list have already been set to INVALID (even though the
                // process remains running). It is possible there is an existing bug in the list system, but
                // for now, it is therefore necessary to attempt to cull all the processes there
                // COULD be running.
                uint32_t highestIdToCull = 0;
                for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
                {
                    uint32_t listAppInstId = static_cast<uint32_t>(appInstanceExpectedActionPairList[i].appInstId);
                    if (static_cast<AppInstId>(listAppInstId) == AppInstId::INVALID)
                    {
                        // It is too late to know which ID it should be, so this is a guess...
                        appInstanceExpectedActionPairList[i].appInstId = static_cast<AppInstId>(i);
                    }
                    else if (highestIdToCull < listAppInstId)
                    {
                        highestIdToCull = listAppInstId;
                    }
                }
                log::Log(Severity::INFO, "highestIdToCull=%d",highestIdToCull);

                for (uint32_t i = 0U; i <= highestIdToCull; i++)
                {
                    bool alreadyStoppedThrowAway;
                    StdReturnType individualRet = appInstanceController->StopAppInst(
                        static_cast<AppInstId>(i), &alreadyStoppedThrowAway);
                    log::Log(Severity::INFO, "Trying to stop process - loop/appInstId(%d), return value(%d)",
                        i, individualRet);
                }
            }
#endif
            }
            break;
        }
        case AppInstStatus::CANCELLED:
        {
            // CANCELLED reports are ignored
            rv = StdReturnType::OK;
            break;
        }
        default:
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - Unknown AppInstStatus");
            rv = StdReturnType::INVALID_STATE;
            break;
        }
    }

    if (StdReturnType::OK != rv)
    {
        // Got a state change notification, but can't identify where it belongs to. Or it has a strange state.
        log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - Could not fulfill expected action");
    }
    else
    {
        rv = ProcessStateTransition();
        if (StdReturnType::OK != rv)
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - ProcessStateTransition failed");
        }
        else
        {
            // ok
        }
    }
    return rv;
}

StdReturnType FuncGroup::ResetRestartFlags()
{
    for (uint32_t i = static_cast<uint32_t>(0); i < utils::MAX_PROCESS_PER_FUNC_GROUP_STATE; ++i)
    {
        appInstRestartDetails[i].willRestart = false;
    }
    return StdReturnType::OK;
}

bool FuncGroup::IsFlaggedForRestart(const AppInstId appInstId)
{
    int index = static_cast<int>(appInstId);
    if ((index >= static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId <= AppInstId::INVALID))
    {
        return false;
    }

    return appInstRestartDetails[index].willRestart;
}

StdReturnType FuncGroup::FlagForRestart(const AppInstId appInstId)
{
    int index = static_cast<int>(appInstId);
    if ((index >= static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId <= AppInstId::INVALID))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (RestartIsAvailable(appInstId))
    {
        appInstRestartDetails[index].willRestart = true;
        return StdReturnType::OK;
    }

    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FuncGroup::DecreaseAvailableRestarts(const AppInstId appInstId)
{
    int index = static_cast<int>(appInstId);
    if ((index >= static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId <= AppInstId::INVALID))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (appInstRestartDetails[index].restartsLeft <= static_cast<uint32_t>(0))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    --appInstRestartDetails[index].restartsLeft;
    return StdReturnType::OK;
}

bool FuncGroup::RestartIsAvailable(const AppInstId appInstId)
{
    uint32_t restartsLeft;
    StdReturnType status = GetAppInstRestartsLeft(appInstId, restartsLeft);
    if (status != StdReturnType::OK)
    {
        return false;
    }
    return restartsLeft > static_cast<uint32_t>(0);
}

StdReturnType FuncGroup::GetAppInstRestartsLeft(const AppInstId appInstId, uint32_t& restartsLeft)
{
    int index = static_cast<int>(appInstId);
    if ((index >= static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId <= AppInstId::INVALID))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    restartsLeft = appInstRestartDetails[index].restartsLeft;
    return StdReturnType::OK;
}

void FuncGroup::RetrieveNotifications(Notifications& notifiers)
{
#if 0 // Will be re-enabled in Defect 72597
    if (false == notifyAboutTransitionToSameState)
    {
        notifiers.transitionSameStateNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers.transitionSameStateNotification.funcGroupNotificator = lastFuncGroupNotificator;
        notifiers.transitionSameStateNotification.stateToNotify = FuncGroupStateId::INTRANSITION;
        notifyAboutTransitionToSameState = false; // reset error flag

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %d",
                static_cast<int>(notifiers.transitionSameStateNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
        log::FunGroupLog(
                Severity::WARN,
                id,
                notifiers.transitionSameStateNotification.stateToNotify,
                "Transition to the requested state is already ongoing!");
    }
#endif

    if (false == notifyAboutCancel)
    {
        notifiers.cancelNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers.cancelNotification.funcGroupNotificator = lastFuncGroupNotificator;
        notifiers.cancelNotification.stateToNotify = FuncGroupStateId::CANCELED;
        notifyAboutCancel = false;

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %ld",
                static_cast<int32_t>(notifiers.cancelNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
        log::FunGroupLog(Severity::WARN, id, oldState, "(FGM) Cancelled state transition request to");
    }

    if (false == notifyAboutStateChange)
    {
        notifiers.statusNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers.statusNotification.funcGroupNotificator = currentFuncGroupNotificator;
        notifiers.statusNotification.stateToNotify = currentState;
        notifyAboutStateChange = false;
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %ld",
                static_cast<int32_t>(notifiers.statusNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
        log::FunGroupLog(Severity::INFO, id, notifiers.statusNotification.stateToNotify, "Successful state transition request to");
    }

    if (false == notifyAboutAlreadyInState)
    {
        notifiers.alreadyInStateNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers.alreadyInStateNotification.funcGroupNotificator = currentFuncGroupNotificator;
        notifiers.alreadyInStateNotification.stateToNotify = currentState;
        notifyAboutAlreadyInState = false;
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %ld",
                static_cast<int32_t>(notifiers.alreadyInStateNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
        log::FunGroupLog(
                Severity::INFO,
                id,
                notifiers.alreadyInStateNotification.stateToNotify,
                "Already in state. Rejecteted state transition request to");
    }
}

void FuncGroup::NotifyExistingStateChanges(Notifications& notifiers)
{
    if (nullptr != notifiers.transitionSameStateNotification.funcGroupNotificator)
    {
        notifiers.transitionSameStateNotification.funcGroupNotificator->FuncGroupStateChanged(
                id,
                notifiers.transitionSameStateNotification
                        .stateToNotify); // update the function group with the new changes (by setting it to error state)

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %ld",
                static_cast<int32_t>(notifiers.transitionSameStateNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }

    if (nullptr != notifiers.cancelNotification.funcGroupNotificator)
    {
        auto cancelCause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
        notifiers.cancelNotification.funcGroupNotificator->FuncGroupStateChanged(
                id, notifiers.cancelNotification.stateToNotify, cancelCause);

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::NotifyExistingStateChanges() cancelNotif - Delivered notification of %ld",
                static_cast<int32_t>(notifiers.cancelNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }

    if (nullptr != notifiers.statusNotification.funcGroupNotificator)
    {
        if (transitionErrorCause != bosch::vrte::exm::StateClientResult::OK)
        {
            notifiers.statusNotification.funcGroupNotificator->FuncGroupStateChanged(
                    id, notifiers.statusNotification.stateToNotify, transitionErrorCause);
        }
        else
        {
            notifiers.statusNotification.funcGroupNotificator->FuncGroupStateChanged(id, notifiers.statusNotification.stateToNotify);
        }

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %ld",
                static_cast<int32_t>(notifiers.statusNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }

    if (nullptr != notifiers.alreadyInStateNotification.funcGroupNotificator)
    {
        notifiers.alreadyInStateNotification.funcGroupNotificator->FuncGroupStateChanged(
                id, notifiers.alreadyInStateNotification.stateToNotify, transitionErrorCause);

        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %ld",
                static_cast<int32_t>(notifiers.alreadyInStateNotification.stateToNotify)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }
}

void FuncGroup::FinishTransitionIfPossible()
{
    if (noOfFulfilledExpectedActionPairs != appInstanceExpectedActionPairIndex)
    {
        // we wait for more fulfilled actions
    }
    else
    {
        // transition is finished
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup StateChangeCompleted(id=%ld, state=%ld)", static_cast<int32_t>(id), static_cast<int32_t>(targetState)));

        log::Log(Severity::DEBUG, log_message.AsStr());
        currentState = targetState;
        notifyAboutStateChange = true;
    }
}

bool FuncGroup::IsInitialised()
{
    bool rv = false;

    if (FuncGroupId::INVALID == id)
    {
        // not initialized
    }
    else if (nullptr == appInstanceController)
    {
        // not initialized
    }
    else if (nullptr == errorReporter)
    {
        // not initialized
    }
    else
    {
        rv = true;
    }

    return rv;
}

StdReturnType FuncGroup::InitiateStateTransitionTo(const FuncGroupStateId& state, IFuncGroupNotificator& callback)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (state == currentState) //[SWS_EM_02278]
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::InitiateStateTransitionTo() - Transition to %ld canceled, because already it is this state.",
                static_cast<int32_t>(state)));

        log::Log(Severity::ERROR, log_message.AsStr());
        transitionErrorCause = bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE;
        notifyAboutAlreadyInState = true;
        currentFuncGroupNotificator = &callback;
        rv = StdReturnType::OK;
    }
    else if ((FuncGroupStateId::INTRANSITION == currentState) && (state == targetState)) //[SWS_EM_02278]
    {
        // when a transition is already ongoing and the state we want to reach is the same as the one we are already transitioning into, we
        // return the kInTransitionToSameState error
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::InitiateStateTransitionTo() - Transition to %ld is already ongoing!", static_cast<int32_t>(targetState)));

        log::Log(Severity::ERROR, log_message.AsStr());
        // stateClient response is send by FuncGroupRequest::ProcessRequest.
        // This response is redundant and will be commented out.
        // Will be re-enabled in Defect 72597
        // notifyAboutTransitionToSameState = true; // enable kInTransitionToSameState flag
        rv = StdReturnType::NOT_APPLICABLE; // the value StdReturnType::NOT_APPLICABLE is used as the return type
                                            // for the InitiateStateTransitionTo method to signal the kInTransitionToSameState error
        return rv;
    }
    else
    {
        if (FuncGroupStateId::INTRANSITION == currentState)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::InitiateStateTransitionTo() - Transition to %ld canceled", static_cast<int32_t>(targetState)));

            log::Log(Severity::DEBUG, log_message.AsStr());
            notifyAboutCancel = true;
            oldState = targetState;
        }
        else if (FuncGroupStateId::ERROR == currentState)
        {
            oldState = currentState;
            ResetAppInstanceExpectedActionPairList();
            // improve return value handling.
            static_cast<void>(ResetRestartFlags());

            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - FuncGroupId %ld is now INTRANSITION after recovery",
                    static_cast<int32_t>(state),
                    static_cast<int32_t>(id)));

            log::Log(Severity::DEBUG, log_message.AsStr());
        }
        else
        {
            oldState = currentState;
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - FuncGroupId %ld is now INTRANSITION",
                    static_cast<int32_t>(state),
                    static_cast<int32_t>(id)));

            log::Log(Severity::DEBUG, log_message.AsStr());
        }

        currentState = FuncGroupStateId::INTRANSITION;
        targetState = state;
        lastFuncGroupNotificator = currentFuncGroupNotificator;
        currentFuncGroupNotificator = &callback;
        transitionSubState = TransitionSubState::STOP_APP_IDS;

        // improve return value handling.
        static_cast<void>(ResetRestartFlags());
        // improve return value handling.
        static_cast<void>(FillRestartDetailsForApps(state));
        transitionErrorCause = bosch::vrte::exm::StateClientResult::OK;

        rv = BuildAppInstIdActions(state);
        if (StdReturnType::OK != rv)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - BuildAppInstIdActions failed", static_cast<int32_t>(state)));

            log::Log(Severity::WARN, log_message.AsStr());
            currentState = FuncGroupStateId::ERROR;
        }
        else
        {
            rv = ProcessStateTransition();

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as transitionSubState is already set to STOP_APP_IDS and ProcessStateTransition cannot be forced to fail.Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != rv)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - ProcessStateTransition failed",
                        static_cast<int32_t>(state)));

                log::Log(Severity::WARN, log_message.AsStr());
                currentState = FuncGroupStateId::ERROR;
            }

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
                rv = StdReturnType::OK;
            }
        }
    }
    return rv;
}

StdReturnType FuncGroup::ProcessStateTransition()
{
    StdReturnType rv = StdReturnType::OK;
    uint32_t i = 0U;
    bool abortLoop = false;

    while ((false == abortLoop) && (StdReturnType::OK == rv))
    {
        switch (transitionSubState)
        {
            case TransitionSubState::STOP_APP_IDS:
            {
                for (i = 0U; (i < appInstanceExpectedActionPairIndex) && (StdReturnType::OK == rv); i++)
                {
                    if ((false == appInstanceExpectedActionPairList[i].actionTransmitted)
                        && (AppInstanceAction::STOP == appInstanceExpectedActionPairList[i].action))
                    {
                        rv = ExecuteAction(i);
                    }
                    else
                    {
                        // already executed
                    }
                }
                transitionSubState = TransitionSubState::WAIT_STOP_APP_IDS;

                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %ld",
                        static_cast<int32_t>(transitionSubState)));

                log::Log(Severity::DEBUG, log_message.AsStr());
                break;
            }
            case TransitionSubState::START_APP_IDS:
            {
                for (i = 0U; (i < appInstanceExpectedActionPairIndex) && (StdReturnType::OK == rv); i++)
                {
                    if ((false == appInstanceExpectedActionPairList[i].actionTransmitted)
                        && (AppInstanceAction::START == appInstanceExpectedActionPairList[i].action))
                    {
                        rv = ExecuteAction(i);
                    }
                    else
                    {
                        // already executed
                    }
                }
                transitionSubState = TransitionSubState::WAIT_START_APP_IDS;

                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %u", transitionSubState));

                log::Log(Severity::DEBUG, log_message.AsStr());
                break;
            }
            case TransitionSubState::WAIT_STOP_APP_IDS:
            {
                if (true == IsWaitingForSpecificActionType(AppInstanceAction::STOP))
                {
                    // waiting
                    abortLoop = true;
                }
                else
                {
                    transitionSubState = TransitionSubState::START_APP_IDS;

                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                            "FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %u", transitionSubState));

                    log::Log(Severity::DEBUG, log_message.AsStr());
                }
                break;
            }
            case TransitionSubState::WAIT_START_APP_IDS:
                if (true == IsWaitingForSpecificActionType(AppInstanceAction::START))
                {
                    // waiting
                }
                else
                {
                    FinishTransitionIfPossible();
                }
                abortLoop = true;
                break;
            default:
                // This includes the state "TransitionSubState::NOT_IN_TRANSITION" and the reason why that is not
                // explicitly included in the list is so that the unit test can follow the "default" path.
                log::Log(Severity::WARN, "FGM::FuncGroup::ProcessStateTransition() - Called while not INTRANSITION");
                rv = StdReturnType::INVALID_STATE;
                break;
        }
    }

    return rv;
}

bool FuncGroup::IsWaitingForSpecificActionType(AppInstanceAction actionType)
{
    bool rv = false;

    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        if ((actionType == appInstanceExpectedActionPairList[i].action)
            && (AppInstId::INVALID != appInstanceExpectedActionPairList[i].appInstId))
        {
            rv = true;
            break;
        }
    }

    return rv;
}

bool FuncGroup::IsInAppInstanceExpectedActionPairList(AppInstId appInstId, uint32_t& index)
{
    bool rv = false;

    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
        {
            rv = true;
            index = i;
            break;
        }
    }

    return rv;
}

StdReturnType FuncGroup::FillRestartDetailsForApps(const FuncGroupStateId& state)
{
    AppInstId newAppInstIds[config::noOfSupportedApplicationInstances];
    uint32_t noOfNewAppInstIds = 0U;
    (void)memset(newAppInstIds, 0, sizeof(newAppInstIds));

    TRY_MSG(staticDataAccessor->GetListOfAppInstanceIDs(
                    id, state, newAppInstIds, &noOfNewAppInstIds, config::noOfSupportedApplicationInstances),
            "FillRestartDetailsForApps() - Failed to get apps from the new state");

    for (uint32_t i = static_cast<uint32_t>(0); i < noOfNewAppInstIds; ++i)
    {
        AppInstId appId = newAppInstIds[i];
        if (appId == AppInstId::INVALID)
        { // this will never happen, since apps are checked before getting into the func group state container
            return StdReturnType::GENERAL_ERROR;
        }
        // improve return value handling.
        static_cast<void>(
                staticDataAccessor->GetNumberOfRestartAttempts(appId, appInstRestartDetails[static_cast<uint32_t>(appId)].restartsLeft));
        // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that wrap around do not occur.
        ++appInstRestartDetails[static_cast<uint32_t>(appId)].restartsLeft;
    }

    return StdReturnType::OK;
}

StdReturnType FuncGroup::BuildAppInstIdActions(const FuncGroupStateId& state)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    StdReturnType rvNew = StdReturnType::GENERAL_ERROR;

    AppInstId oldAppInstIds[config::noOfSupportedApplicationInstances]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                                                                        // STL library
    AppInstId newAppInstIds[config::noOfSupportedApplicationInstances]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                                                                        // STL library
    uint32_t noOfOldAppInstIds = 0U;
    uint32_t noOfNewAppInstIds = 0U;

    (void)memset(oldAppInstIds, 0, sizeof(oldAppInstIds)); // PRQA S 4127 #Only initializing the array elements
    (void)memset(newAppInstIds, 0, sizeof(newAppInstIds)); // PRQA S 4127 #Only initializing the array elements

    bool forcedRestart{false};

    if (FuncGroupStateId::ERROR == oldState)
    {
        log::Log(Severity::DEBUG, "FGM::FuncGroup::BuildAppInstIdActions() - oldstate is FuncGroupStateId::ERROR");
        rv = staticDataAccessor->GetListOfAllAppInstanceIDs(
                id, oldAppInstIds, &noOfOldAppInstIds, config::noOfSupportedApplicationInstances);

        forcedRestart = true;
    }
    else
    {
        rv = staticDataAccessor->GetListOfAppInstanceIDs(
                id, oldState, oldAppInstIds, &noOfOldAppInstIds, config::noOfSupportedApplicationInstances);
    }
    rvNew = staticDataAccessor->GetListOfAppInstanceIDs(
            id, state, newAppInstIds, &noOfNewAppInstIds, config::noOfSupportedApplicationInstances);

    if ((rv != StdReturnType::OK) || (noOfOldAppInstIds > config::noOfSupportedApplicationInstances))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::BuildAppInstIdActions(group=%ld, state=%ld) - noOfOldAppInstIds=%ld of state=%ld invalid",
                static_cast<int32_t>(id),
                static_cast<int32_t>(state),
                noOfOldAppInstIds,
                static_cast<int32_t>(oldState)));

        log::Log(Severity::WARN, log_message.AsStr());
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if ((rvNew != StdReturnType::OK) || (noOfNewAppInstIds > config::noOfSupportedApplicationInstances))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FGM::FuncGroup::BuildAppInstIdActions(group=%ld, state=%ld) - noOfNewAppInstIds=%ld invalid",
                static_cast<int32_t>(id),
                static_cast<int32_t>(state),
                noOfNewAppInstIds));

        log::Log(Severity::WARN, log_message.AsStr());
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else
    {
        RemoveAlreadyFulfilledExpectations();
        rv = BuildStopAppInstIdActions(oldAppInstIds, noOfOldAppInstIds, newAppInstIds, noOfNewAppInstIds, forcedRestart);

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as BuildStopAppInstIdActions arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (StdReturnType::OK != rv)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FGM::FuncGroup::BuildAppInstIdActions(group=%ld , state=%ld) - BuildStopAppInstIdActions() failed",
                    static_cast<int32_t>(id),
                    static_cast<int32_t>(state)));

            log::Log(Severity::WARN, log_message.AsStr());
        }

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        else
        {
            rv = BuildStartAppInstIdActions(oldAppInstIds, noOfOldAppInstIds, newAppInstIds, noOfNewAppInstIds, forcedRestart);

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as BuildStartAppInstIdActions arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != rv)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "FGM::FuncGroup::BuildAppInstIdActions(group=%ld , state=%ld) - BuildStartAppInstIdActions() failed",
                        static_cast<int32_t>(id),
                        static_cast<int32_t>(state)));

                log::Log(Severity::WARN, log_message.AsStr());
            }

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
                rv = StdReturnType::OK;
            }
        }
    }

    return rv;
}

StdReturnType FuncGroup::IsStartupConfigSameForState(AppInstId app, const FuncGroupStateId& state, bool& found)
{
    // NOTE(Sarmis) - if this returns false it means we don't have to restart the app
    //                to use a new configuration
    //              - if this returns true it means we have to restart this app
    //                to use a new configuration
    cfgldr::IConfigLoaderDriver::ShortName currentConfigName;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetAppCurrentStartupConfigurationName(app, currentConfigName));

    cfgldr::IConfigLoaderDriver::ShortName configNameForState;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetStartupConfigurationNameFromState(app, state, configNameForState));

    found = !(currentConfigName.Eq(configNameForState));

    return StdReturnType::OK;
}

/* RULECHECKER_comment(3, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FuncGroup::BuildStopAppInstIdActions(
        const AppInstId oldAppInstIds[],
        uint32_t noOfOldAppInstIds,
        const AppInstId newAppInstIds[],
        uint32_t noOfNewAppInstIds,
        bool forcedRestart)
{
    StdReturnType rv = StdReturnType::OK;
    uint32_t indexOfOldAppInstIds = 0U;
    uint32_t indexOfNewAppInstIds = 0U;

    for (indexOfOldAppInstIds = 0U; indexOfOldAppInstIds < noOfOldAppInstIds; indexOfOldAppInstIds++)
    {
        bool appInstanceStillPresent = false;
        bool differentStartupConfig = false;
        for (indexOfNewAppInstIds = 0U; indexOfNewAppInstIds < noOfNewAppInstIds; indexOfNewAppInstIds++)
        {
            if (oldAppInstIds[indexOfOldAppInstIds] == newAppInstIds[indexOfNewAppInstIds])
            {
// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as IsStartupConfigSameForState returns only OK and cannot be forced to fail>
                #    pragma CTC SKIP
                #endif

                TRY(IsStartupConfigSameForState(newAppInstIds[indexOfNewAppInstIds], targetState, differentStartupConfig));

                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on

                appInstanceStillPresent = true;
                break;
            }
            else
            {
                // intentionally left empty
            }
        }

        if ((appInstanceStillPresent == false) || differentStartupConfig || forcedRestart)
        {
            rv = AddExpectedActionToList(oldAppInstIds[indexOfOldAppInstIds], AppInstanceAction::STOP);

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as AddExpectedActionToList arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::StopAppInstancesByStateDifference() - AddExpectedActionToList() failed");
                break;
            }
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
            }
        }
        else
        {
            // application still present --> do not stop it
        }
    }

    return rv;
}

/* RULECHECKER_comment(3, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FuncGroup::BuildStartAppInstIdActions(
        const AppInstId oldAppInstIds[],
        uint32_t noOfOldAppInstIds,
        const AppInstId newAppInstIds[],
        uint32_t noOfNewAppInstIds,
        bool forcedRestart)
{
    StdReturnType rv = StdReturnType::OK;
    uint32_t indexOfOldAppInstIds = 0U;
    uint32_t indexOfNewAppInstIds = 0U;

    for (indexOfNewAppInstIds = 0U; indexOfNewAppInstIds < noOfNewAppInstIds; indexOfNewAppInstIds++)
    {
        bool appInstanceAlreadyStarted = false;
        bool differentStartupConfig = false;
        for (indexOfOldAppInstIds = 0U; indexOfOldAppInstIds < noOfOldAppInstIds; indexOfOldAppInstIds++)
        {
            if (oldAppInstIds[indexOfOldAppInstIds] == newAppInstIds[indexOfNewAppInstIds])
            {
// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as IsStartupConfigSameForState returns only OK and cannot be forced to fail. Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif

                TRY(IsStartupConfigSameForState(newAppInstIds[indexOfNewAppInstIds], targetState, differentStartupConfig));
                
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on

                appInstanceAlreadyStarted = true;
                break;
            }
            else
            {
                // intentionally left empty
            }
        }

        if ((appInstanceAlreadyStarted == false) || differentStartupConfig || forcedRestart)
        {
            rv = AddExpectedActionToList(newAppInstIds[indexOfNewAppInstIds], AppInstanceAction::START);

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as AddExpectedActionToList arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif

            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::StartAppInstancesByStateDifference() - AddExpectedActionToList() failed");
                break;
            }
            
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            else
            {
                // ok
            }
        }
        else
        {
            // application already present --> do not start it again
        }
    }

    return rv;
}

StdReturnType FuncGroup::ExecuteAction(const uint32_t actionPairIndex)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    bool appInstanceAlreadyInExpectedState = false;

    switch (appInstanceExpectedActionPairList[actionPairIndex].action)
    {
        case AppInstanceAction::START:
            // improve return value handling.
            static_cast<void>(staticDataAccessor->SetAppCurrentStartupConfigurationNameFromStateId(
                    appInstanceExpectedActionPairList[actionPairIndex].appInstId, targetState));
            // improve return value handling.
            static_cast<void>(
                    staticDataAccessor->SetAppCurrentState(appInstanceExpectedActionPairList[actionPairIndex].appInstId, targetState));

            rv = appInstanceController->StartAppInst(
                    appInstanceExpectedActionPairList[actionPairIndex].appInstId, &appInstanceAlreadyInExpectedState);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - StartAppInst() failed");
            }
            else if (true == appInstanceAlreadyInExpectedState)
            {
                rv = FulfillExpectedActionInList(appInstanceExpectedActionPairList[actionPairIndex].appInstId, AppInstanceAction::START);

// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as FulfillExpectedActionInList arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif

                if (StdReturnType::OK != rv)
                {
                    log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - FulfillExpectedActionInList() failed");
                }

                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on
            }
            else
            {
                // ok
                appInstanceExpectedActionPairList[actionPairIndex].actionTransmitted = true;
                rv = StdReturnType::OK;
            }
            break;
        case AppInstanceAction::STOP:
            rv = appInstanceController->StopAppInst(
                    appInstanceExpectedActionPairList[actionPairIndex].appInstId, &appInstanceAlreadyInExpectedState);

            // StopAppInst error is ignored during the recover action (oldState is ERROR).
            if (StdReturnType::OK != rv && (oldState != FuncGroupStateId::ERROR))
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - StopAppInst() failed");
            }
            else if (true == appInstanceAlreadyInExpectedState)
            {
                rv = FulfillExpectedActionInList(appInstanceExpectedActionPairList[actionPairIndex].appInstId, AppInstanceAction::STOP);

// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as FulfillExpectedActionInList arguments already checked and cannot be forced to fail. Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif

                if (StdReturnType::OK != rv)
                {
                    log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - FulfillExpectedActionInList() failed");
                }
                
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on
            }
            else
            {
                // ok
                appInstanceExpectedActionPairList[actionPairIndex].actionTransmitted = true;
                rv = StdReturnType::OK;
            }
            break;
        default:
            log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - Invalid action type.");
            rv = StdReturnType::INVALID_STATE;
            break;
    }

    return rv;
}

void FuncGroup::ResetAppInstanceExpectedActionPairList()
{
    appInstanceExpectedActionPairIndex = 0U;
    noOfFulfilledExpectedActionPairs = 0U;

    for (uint32_t i = 0U; i < config::noOfSupportedApplicationInstances; i++)
    {
        appInstanceExpectedActionPairList[i].appInstId = AppInstId::INVALID;
    }
}

void FuncGroup::RemoveAlreadyFulfilledExpectations()
{
    if (noOfFulfilledExpectedActionPairs != appInstanceExpectedActionPairIndex)
    {
        // we still wait for expectations of the old state
        uint32_t noOfRemainingActionPairs = appInstanceExpectedActionPairIndex - noOfFulfilledExpectedActionPairs;
        for (uint32_t i = 0U; i < noOfRemainingActionPairs; i++)
        {
            MoveExpectationToFront(i);
        }
        appInstanceExpectedActionPairIndex = noOfRemainingActionPairs;
        noOfFulfilledExpectedActionPairs = 0U;
    }
    else
    {
        ResetAppInstanceExpectedActionPairList();
    }
}

void FuncGroup::MoveExpectationToFront(uint32_t index)
{
    for (uint32_t j = index; j < appInstanceExpectedActionPairIndex; j++)
    {
        if (appInstanceExpectedActionPairList[j].appInstId != AppInstId::INVALID)
        {
            if (index != j)
            {
                // this is still a valid entry --> we move it to the front
                appInstanceExpectedActionPairList[index].appInstId = appInstanceExpectedActionPairList[j].appInstId;
                appInstanceExpectedActionPairList[index].action = appInstanceExpectedActionPairList[j].action;
                appInstanceExpectedActionPairList[index].actionTransmitted = appInstanceExpectedActionPairList[j].actionTransmitted;
                appInstanceExpectedActionPairList[j].appInstId = AppInstId::INVALID;
            }
            else
            {
                // there is no need to move
            }
            break;
        }
    }
}

StdReturnType FuncGroup::AddExpectedActionToList(const AppInstId& appInstId, const AppInstanceAction& action)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    bool alreadyInExpectedActionList = false;

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FGM::FuncGroup::AddExpectedActionToList(group=%ld, app=%ld, action=%ld)",
            static_cast<int32_t>(id),
            static_cast<int32_t>(appInstId),
            static_cast<int32_t>(action)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    // Check for replacing for STOP actions, otherwise restarting is not possible
    if (action == AppInstanceAction::STOP)
    {
        for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
        {
            if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
            {
                alreadyInExpectedActionList = true;
                if (action != appInstanceExpectedActionPairList[i].action)
                {
                    appInstanceExpectedActionPairList[i].action = action;
                    appInstanceExpectedActionPairList[i].actionTransmitted = false;
                    log::Log(Severity::DEBUG, "FGM::FuncGroup::AddExpectedActionToList() - this was an overwrite");
                }
                break;
            }
        }
    }
    if (true == alreadyInExpectedActionList)
    {
        rv = StdReturnType::OK;
    }
    else if (appInstanceExpectedActionPairIndex >= config::noOfSupportedApplicationInstances)
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::AddExpectedActionToList() - No more space in expected action list");
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else
    {
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].appInstId = appInstId;
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].action = action;
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].actionTransmitted = false;
        appInstanceExpectedActionPairIndex++;
        rv = StdReturnType::OK;
    }

    return rv;
}

StdReturnType FuncGroup::FulfillExpectedActionInList(const AppInstId& appInstId, const AppInstanceAction& action)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
        {
            if (action != appInstanceExpectedActionPairList[i].action)
            {
                log::Log(Severity::DEBUG, "FGM::FuncGroup::FulfillExpectedActionInList() - Expected another action");
            }
            else
            {
                appInstanceExpectedActionPairList[i].appInstId = AppInstId::INVALID;
                noOfFulfilledExpectedActionPairs++;
                rv = StdReturnType::OK;
            }
            break;
        }
        else
        {
            // nothing to do
        }
    }
    return rv;
}

// coverity[autosar_cpp14_a0_1_3_violation] A diagnostic function for future use.
void FuncGroup::LogAppInstList(const char* f_pText)
{
    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "%s - appInstanceExpectedActionPairList - i=%u, appInstId=%ld, action=%ld, actionTransmitted=%ld",
                f_pText,
                i,
                static_cast<int32_t>(appInstanceExpectedActionPairList[i].appInstId),
                static_cast<int32_t>(appInstanceExpectedActionPairList[i].action),
                static_cast<int32_t>(appInstanceExpectedActionPairList[i].actionTransmitted)));

        log::Log(Severity::DEBUG, log_message.AsStr());
    }
}

ara::core::Result<void> FuncGroup::QueueExecErrorEvent(const ara::exec::fgStopped& error) noexcept
{
    if (m_socket_ptr->sendError(error) != StdReturnType::OK)
    {
        return ara::core::Result<void>::FromError(ara::exec::ExecErrc::kFailed);
    }
    return ara::core::Result<void>::FromValue();
}

} /* namespace fgm */
} /* namespace exm */
