//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroup.cpp
/// @brief     Function Group Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#include "utils/c/string.hpp"     //wrapper to prevent direct inclusion of libc headers
#include "utils/FuncGroupId.hpp"
#include "fgm/FuncGroup.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"

#include "log/Debug.hpp"
#include "log/Logger.hpp"
#include "log/Log.hpp"

#include "utils/AppInstStatus.hpp"
#include "utils/MutexGuard.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "apl/IProcess.hpp"

namespace exm
{
namespace fgm
{

FuncGroup::FuncGroup() :
        oldState(FuncGroupStateId::INVALID), currentState(
                FuncGroupStateId::INVALID), targetState(
                FuncGroupStateId::INVALID), id(FuncGroupId::INVALID), appInstanceExpectedActionPairList(), appInstanceExpectedActionPairIndex(
                0U), noOfFulfilledExpectedActionPairs(0U), appInstanceController(
                nullptr), staticDataAccessor(nullptr), currentFuncGroupNotificator(
                nullptr), lastFuncGroupNotificator(nullptr), fgGuard(), transitionSubState(
                TransitionSubState::NOT_IN_TRANSITION), notifyAboutCancel(false), notifyAboutTransitionToSameState(false), notifyAboutStateChange(
                false), errorReporter(nullptr), failedProcessId(AppInstId::INVALID), transitionErrorCause(bosch::vrte::exm::StateClientResult::OK),
                machineFGStartupFinished(false),machineFGStartupErrorCause(bosch::vrte::exm::StateClientResult::OK)
{
    // intentionally left empty
}

FuncGroup::~FuncGroup()
{
    // intentionally left empty
}

StdReturnType FuncGroup::Init(const FuncGroupId & group,
        AppInstanceController * const appInstanceCtrler,
        fga::IFuncGroupStaticDataAccessor * const staticDataAccssr,
        rep::ICriticalError * const setErrorReporter)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    AppInstId appInstIds[config::noOfSupportedApplicationInstances]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++ STL library
    uint32_t noOfAppInstIds = 0U;

    log::Log(Severity::DEBUG,"FGM::FuncGroup::Init(group=%d)", static_cast<int32_t>(group));

    if (nullptr == setErrorReporter)
    {
        //Can't even report an error.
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
    else if (StdReturnType::OK
            != staticDataAccssr->GetListOfAppInstanceIDs(group,
                    FuncGroupStateId::OFF, appInstIds, &noOfAppInstIds, //PRQA S 4126, 4127 #No explicit check required for arguments as
                    config::noOfSupportedApplicationInstances))        //already performing check on return value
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

StdReturnType FuncGroup::SetState(const FuncGroupStateId &state,
        IFuncGroupNotificator& callback)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    Notifications notifiers;

    log::Log(Severity::DEBUG,"FGM::FuncGroup::SetState(group=%d, state=%d)",
            static_cast<int32_t>(id), static_cast<int32_t>(state));

    log::FunGroupLog(Severity::INFO, id, state, "%s", "State transition request to");

    if (!IsInitialised())
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::SetState() - Not initialized!");
        rv = StdReturnType::INVALID_STATE;
    }
    else
    {
        {
            LOCK_REPORT(fgGuard,*errorReporter,StdReturnType::FATAL_ERROR,"FGM::FuncGroup::SetState() - Mutex lock failed!");
            rv = InitiateStateTransitionTo(state, callback);

            if (rv == StdReturnType::NOT_APPLICABLE)// StdReturnType::NOT_APPLICABLE is used for reporting kInTransitionToSameState
            {
                log::Log(Severity::DEBUG, "FGM::FuncGroup::SetState() - InitiateStateTransitionTo() returned kInTransitionToSameState!");
            }
            else if (StdReturnType::OK != rv)
            {
                //Will report any issue to caller, critical errors are already reported.
                log::Log(Severity::WARN, "FGM::FuncGroup::SetState() - InitiateStateTransitionTo() failed!");
            }
            else
            {
                rv = StdReturnType::OK;
            }
            RetrieveNotifications(&notifiers);
        }
        NotifyExistingStateChanges(&notifiers);
        (void)notifiers;
   }

    return rv;
}

StdReturnType FuncGroup::GetState(FuncGroupStateId * const state)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    log::Log(Severity::DEBUG,"FGM::FuncGroup::GetState(group=%d)",
            static_cast<int32_t>(id));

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
        LOCK_REPORT(fgGuard,*errorReporter,StdReturnType::FATAL_ERROR,"FGM::FuncGroup::GetState() - Mutex lock failed!");
        *state = currentState;
        rv = StdReturnType::OK;
    }

    return rv;
}

FuncGroupId FuncGroup::GetFuncGroupId()
{
    return id;
}

void FuncGroup::AppInstStatusChanged(const AppInstId &appInstId,
        const AppInstStatus &appInstStatus,
        const apl::IProcess::AppTermState termState)
{
    Notifications notifiers;

    if(!IsInitialised())
    {
        // Not initialized
        log::Log(Severity::WARN,"FGM::FuncGroup::AppInstStatusChanged called, but FuncGroup not initialized");
        return;
    }

    log::Log(Severity::DEBUG,"FGM::FuncGroup::AppInstStatusChanged(group=%d, app=%d, status=%d)",
            static_cast<int32_t>(id), static_cast<int32_t>(appInstId), static_cast<int32_t>(appInstStatus));

    {
        LOCK_REPORT(fgGuard,*errorReporter,,"FGM::FuncGroup::AppInstStatusChanged() - Mutex lock failed!");

        if (StdReturnType::OK!= HandleAppInstStatusChange(appInstId, appInstStatus, termState))
        {
            log::Log(Severity::ERROR, "FGM::FuncGroup::AppInstStatusChanged() - HandleAppInstStatusChange failed");
            errorReporter->report(rep::ICriticalError::CriticalError::INVALID_STATE);
        }
        else
        {
            // ok
        }

        RetrieveNotifications(&notifiers);
    }

    NotifyExistingStateChanges(&notifiers);

    static_cast<void>(notifiers);
}

::bosch::vrte::exm::StateClientResult FuncGroup::GetTransitionErrorCause(){
    return transitionErrorCause;
}

AppInstId FuncGroup::GetFailedAppInstId()
{
    return failedProcessId;
}

StdReturnType FuncGroup::GetMachineFGStartupErrorCause(::bosch::vrte::exm::StateClientResult &cause) const
{
    StdReturnType rv = StdReturnType::OK;

    if (machineFGStartupFinished)
    {
        cause = machineFGStartupErrorCause;
    }
    else
    {
        //Machine State initial transition not completed
        rv = StdReturnType::INVALID_STATE;
    }
    return rv;
}

StdReturnType FuncGroup::SetMachineFGStartupResult(const ::bosch::vrte::exm::StateClientResult cause)
{
    StdReturnType rv = StdReturnType::OK;

    if (!machineFGStartupFinished)
    {
        machineFGStartupErrorCause = cause;
        machineFGStartupFinished = true;
    }
    return rv;
}

// private

StdReturnType FuncGroup::HandleAppInstStatusChange(const AppInstId &appInstId,
        const AppInstStatus &appInstStatus,
        const apl::IProcess::AppTermState &termState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (FuncGroupStateId::INTRANSITION != currentState)
    {
        //May happen when FuncGroup references app, but not in current state (app is off),
        //and other FG wishes same app to be started.
        //May also happen when FuncGroup is in ERROR state due to other app not starting/stopping.
        log::Log(Severity::DEBUG,"FGM::FuncGroup::HandleAppInstStatusChange - Not in transition --> Ignore");
        return StdReturnType::OK;
    }

    switch (appInstStatus)
    {
    case AppInstStatus::RUNNING:
    {
        rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::START);
        break;
    }
    case AppInstStatus::TERMINATED:
    {
        if(IsFlaggedForRestart(appInstId) && RestartIsAvailable(appInstId)){
            bool appInstanceAlreadyInExpectedState;
            rv = appInstanceController->StartAppInst(appInstId, &appInstanceAlreadyInExpectedState);
            if(appInstanceAlreadyInExpectedState){
                log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - Application meant to restart is already started, something internally didn't work.");
                rv = StdReturnType::GENERAL_ERROR;
            }
        } else {
            rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::STOP);
        }
        break;
    }
    case AppInstStatus::ERROR:
    {
        // improve return value handling.
        static_cast<void>(DecreaseAvailableRestarts(appInstId));
        if(RestartIsAvailable(appInstId)){
            uint32_t restartsLeft = 0;
            // improve return value handling.
            static_cast<void>(GetAppInstRestartsLeft(appInstId, restartsLeft));
            log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - Restarts available %d", restartsLeft);

            // improve return value handling.
            static_cast<void>(FlagForRestart(appInstId));
            bool appInstanceAlreadyInExpectedState;
            rv = appInstanceController->StopAppInst(appInstId, &appInstanceAlreadyInExpectedState);
        } else {
            for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
            {
                if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
                {
                    if(appInstanceExpectedActionPairList[i].action == AppInstanceAction::STOP){
                        log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - error when stopping process, will be killed, ignoring");
                        // error when terminating a process is not an issue, since it will be required
                        // for it to be stopped, we will simply kill it now.
                        rv = FulfillExpectedActionInList(appInstId, AppInstanceAction::STOP);
                        break;
                    }

                    if(appInstanceExpectedActionPairList[i].action == AppInstanceAction::START){
                        // error while application had to be started
                        log::Log(Severity::WARN, "FGM::FuncGroup::HandleAppInstStatusChange() - Unexpected termination of starting process with appId = %d termState = %d during Function Group State transition", static_cast<int>(appInstId), static_cast<int>(termState));
                        if(apl::IProcess::AppTermState::TERM_FAILURE == termState)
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

                    bool appInstanceAlreadyInExpectedState;
                    static_cast<void>(appInstanceController->StopAppInst(appInstId, &appInstanceAlreadyInExpectedState));
                    //Actually not ok, but issue is not within FGM, so it's not fatal.
                    rv = StdReturnType::OK;
                    break;
                }
            }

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

StdReturnType FuncGroup::ResetRestartFlags(){
    for(uint32_t i = 0; i < utils::MAX_PROCESS_PER_FUNC_GROUP_STATE; ++i){
        appInstRestartDetails[i].willRestart = false;
    }
    return StdReturnType::OK;
}

bool FuncGroup::IsFlaggedForRestart(const AppInstId appInstId){
    int index = static_cast<int>(appInstId);
    if((index > static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId == AppInstId::INVALID)){
        return false;
    }

    return appInstRestartDetails[index].willRestart;
}

StdReturnType FuncGroup::UnFlagForRestart(const AppInstId appInstId){
    int index = static_cast<int>(appInstId);
    if((index > static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId == AppInstId::INVALID)){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    appInstRestartDetails[index].willRestart = false;
    return StdReturnType::OK;
}

StdReturnType FuncGroup::FlagForRestart(const AppInstId appInstId){
    int index = static_cast<int>(appInstId);
    if((index > static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId == AppInstId::INVALID)){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if(RestartIsAvailable(appInstId)){
        appInstRestartDetails[index].willRestart = true;
        return StdReturnType::OK;
    }

    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FuncGroup::DecreaseAvailableRestarts(const AppInstId appInstId){
    int index = static_cast<int>(appInstId);
    if((index > static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId == AppInstId::INVALID)){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if(appInstRestartDetails[index].restartsLeft <= 0){
        return StdReturnType::GENERAL_ERROR;
    }

    --appInstRestartDetails[index].restartsLeft;
    return StdReturnType::OK;
}

bool FuncGroup::RestartIsAvailable(const AppInstId appInstId){
    uint32_t restartsLeft;
    StdReturnType status = GetAppInstRestartsLeft(appInstId, restartsLeft);
    if(status != StdReturnType::OK){
        return false;
    }
    return restartsLeft > 0;
}

StdReturnType FuncGroup::GetAppInstRestartsLeft(const AppInstId appInstId, uint32_t& restartsLeft){
    int index = static_cast<int>(appInstId);
    if((index > static_cast<int>(utils::MAX_PROCESS_PER_FUNC_GROUP_STATE)) || (appInstId == AppInstId::INVALID)){
        return StdReturnType::INVALID_ARGUMENTS;
    }
    restartsLeft = appInstRestartDetails[index].restartsLeft;
    return StdReturnType::OK;
}

void FuncGroup::RetrieveNotifications(Notifications * const notifiers)
{
    if (false == notifyAboutTransitionToSameState)
    {
        notifiers->transitionSameStateNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers->transitionSameStateNotification.funcGroupNotificator =
                lastFuncGroupNotificator;
        notifiers->transitionSameStateNotification.stateToNotify =
                FuncGroupStateId::INTRANSITION;
        notifyAboutTransitionToSameState = false;   // reset error flag
        log::Log(Severity::DEBUG,"FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %d",
                static_cast<int32_t>(notifiers->transitionSameStateNotification.stateToNotify));
        log::FunGroupLog(Severity::WARN, id, notifiers->transitionSameStateNotification.stateToNotify, "Transition to the requested state is already ongoing!");
    }

    if (false == notifyAboutCancel)
    {
        notifiers->cancelNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers->cancelNotification.funcGroupNotificator =
                lastFuncGroupNotificator;
        notifiers->cancelNotification.stateToNotify =
                FuncGroupStateId::CANCELED;
        notifyAboutCancel = false;
        log::Log(Severity::DEBUG,"FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %d",
                static_cast<int32_t>(notifiers->cancelNotification.stateToNotify));
        log::FunGroupLog(Severity::WARN, id, oldState, "(FGM) Cancelled state transition request to");
    }

    if (false == notifyAboutStateChange)
    {
        notifiers->statusNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers->statusNotification.funcGroupNotificator =
                currentFuncGroupNotificator;
        notifiers->statusNotification.stateToNotify = currentState;
        notifyAboutStateChange = false;
       log::Log(Severity::DEBUG,"FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %d",
                static_cast<int32_t>(notifiers->statusNotification.stateToNotify));
        log::FunGroupLog(Severity::INFO, id, notifiers->statusNotification.stateToNotify, "Successful state transition request to");
    }

    if (false == notifyAboutAlreadyInState)
    {
        notifiers->alreadyInStateNotification.funcGroupNotificator = nullptr;
    }
    else
    {
        notifiers->alreadyInStateNotification.funcGroupNotificator =
                currentFuncGroupNotificator;
        notifiers->alreadyInStateNotification.stateToNotify = currentState;
        notifyAboutAlreadyInState = false;
        log::Log(Severity::DEBUG,"FGM::FuncGroup::RetrieveNotifications() - Prepared delivery of %d",
                static_cast<int32_t>(notifiers->alreadyInStateNotification.stateToNotify));
        log::FunGroupLog(Severity::INFO, id, notifiers->alreadyInStateNotification.stateToNotify, "Already in state. Rejecteted state transition request to");
    }
}

void FuncGroup::NotifyExistingStateChanges(Notifications * const notifiers)
{
    if (nullptr != notifiers->transitionSameStateNotification.funcGroupNotificator)
    {
        notifiers->transitionSameStateNotification.funcGroupNotificator->FuncGroupStateChanged(
                id, notifiers->transitionSameStateNotification.stateToNotify);  // update the function group with the new changes (by setting it to error state)
        log::Log(Severity::DEBUG,"FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %d",
                static_cast<int32_t>(notifiers->transitionSameStateNotification.stateToNotify));
    }

    if (nullptr != notifiers->cancelNotification.funcGroupNotificator)
    {
        auto cancelCause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
        notifiers->cancelNotification.funcGroupNotificator->FuncGroupStateChanged(
                id, notifiers->cancelNotification.stateToNotify, cancelCause);
        log::Log(Severity::DEBUG,"FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %d",
                static_cast<int32_t>(notifiers->cancelNotification.stateToNotify));
    }

    if (nullptr != notifiers->statusNotification.funcGroupNotificator)
    {
        if(transitionErrorCause != bosch::vrte::exm::StateClientResult::OK){
            notifiers->statusNotification.funcGroupNotificator->FuncGroupStateChanged(
                    id, notifiers->statusNotification.stateToNotify, transitionErrorCause);
        } else {
            notifiers->statusNotification.funcGroupNotificator->FuncGroupStateChanged(
                    id, notifiers->statusNotification.stateToNotify);
        }
        log::Log(Severity::DEBUG,"FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %d",
                static_cast<int32_t>(notifiers->statusNotification.stateToNotify));
    }

    if (nullptr != notifiers->alreadyInStateNotification.funcGroupNotificator)
    {
        notifiers->alreadyInStateNotification.funcGroupNotificator->FuncGroupStateChanged(
                    id, notifiers->alreadyInStateNotification.stateToNotify, transitionErrorCause);

        log::Log(Severity::DEBUG,"FGM::FuncGroup::NotifyExistingStateChanges() - Delivered notification of %d",
                static_cast<int32_t>(notifiers->alreadyInStateNotification.stateToNotify));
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
        log::Log(Severity::DEBUG,"FGM::FuncGroup StateChangeCompleted(id=%d, state=%d)",
                static_cast<int32_t>(id), static_cast<int32_t>(targetState));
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

StdReturnType FuncGroup::InitiateStateTransitionTo(
        const FuncGroupStateId &state, IFuncGroupNotificator& callback)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (state == currentState)//[SWS_EM_02278]
    {
        log::Log(Severity::ERROR,"FGM::InitiateStateTransitionTo() - Transition to %d canceled, because already it is this state.",
                static_cast<int32_t>(state));
        transitionErrorCause = bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE;
        notifyAboutAlreadyInState = true;
        rv = StdReturnType::OK;
    }
    else if ((FuncGroupStateId::INTRANSITION == currentState) && (state == targetState))//[SWS_EM_02278]
    {
        // when a transition is already ongoing and the state we want to reach is the same as the one we are already transitioning into, we
        // return the kInTransitionToSameState error
        log::Log(Severity::ERROR,"FGM::FuncGroup::InitiateStateTransitionTo() - Transition to %d is already ongoing!",
                static_cast<int32_t>(targetState));
        notifyAboutTransitionToSameState = true;    // enable kInTransitionToSameState flag
        rv = StdReturnType::NOT_APPLICABLE;         // the value StdReturnType::NOT_APPLICABLE is used as the return type
                                                    // for the InitiateStateTransitionTo method to signal the kInTransitionToSameState error
        return rv;
    }
    else
    {
        if (FuncGroupStateId::INTRANSITION == currentState)
        {
            log::Log(Severity::DEBUG,"FGM::FuncGroup::InitiateStateTransitionTo() - Transition to %d canceled",
                    static_cast<int32_t>(targetState));
            notifyAboutCancel = true;
            oldState = targetState;
        }
        else if (FuncGroupStateId::ERROR == currentState)
        {
            oldState = FuncGroupStateId::OFF;
            ResetAppInstanceExpectedActionPairList();
            // improve return value handling.
            static_cast<void>(ResetRestartFlags());
            log::Log(Severity::DEBUG,"FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - FuncGroupId %d is now INTRANSITION after recovery",
                    static_cast<int32_t>(state), static_cast<int32_t>(id));
        }
        else
        {
            oldState = currentState;
            log::Log(Severity::DEBUG,"FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - FuncGroupId %d is now INTRANSITION",
                    static_cast<int32_t>(state), static_cast<int32_t>(id));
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
            log::Log(Severity::WARN, "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - BuildAppInstIdActions failed",
                    static_cast<int32_t>(state));
            currentState = FuncGroupStateId::ERROR;
        }
        else
        {
            rv = ProcessStateTransition();
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::InitiateStateTransitionTo(state=%d) - ProcessStateTransition failed",
                        static_cast<int32_t>(state));
                currentState = FuncGroupStateId::ERROR;
            }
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
            for (i = 0U;
                    (i < appInstanceExpectedActionPairIndex)
                            && (StdReturnType::OK == rv); i++)
            {
                if ((false
                        == appInstanceExpectedActionPairList[i].actionTransmitted)
                        && (AppInstanceAction::STOP
                                == appInstanceExpectedActionPairList[i].action))
                {
                    rv = ExecuteAction(i);
                }
                else
                {
                    // already executed
                }
            }
            transitionSubState = TransitionSubState::WAIT_STOP_APP_IDS;
            log::Log(Severity::DEBUG,"FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %d",
                    static_cast<int32_t>(transitionSubState));
            break;
        case TransitionSubState::START_APP_IDS:
            for (i = 0U;
                    (i < appInstanceExpectedActionPairIndex)
                            && (StdReturnType::OK == rv); i++)
            {
                if ((false
                        == appInstanceExpectedActionPairList[i].actionTransmitted)
                        && (AppInstanceAction::START
                                == appInstanceExpectedActionPairList[i].action))
                {
                    rv = ExecuteAction(i);
                }
                else
                {
                    // already executed
                }
            }
            transitionSubState = TransitionSubState::WAIT_START_APP_IDS;
            log::Log(Severity::DEBUG,"FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %d",
                    static_cast<int32_t>(transitionSubState));
            break;
        case TransitionSubState::WAIT_STOP_APP_IDS:
            if (true == IsWaitingForSpecificActionType(AppInstanceAction::STOP))
            {
                // waiting
                abortLoop = true;
            }
            else
            {
                transitionSubState = TransitionSubState::START_APP_IDS;
                log::Log(Severity::DEBUG,"FGM::FuncGroup::ProcessStateTransition() - transitionSubState changed to %d",
                        static_cast<int32_t>(transitionSubState));
            }
            break;
        case TransitionSubState::WAIT_START_APP_IDS:
            if (true
                    == IsWaitingForSpecificActionType(AppInstanceAction::START))
            {
                // waiting
            }
            else
            {
                FinishTransitionIfPossible();
            }
            abortLoop = true;
            break;
        case TransitionSubState::NOT_IN_TRANSITION:
        default:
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
                && (AppInstId::INVALID
                        != appInstanceExpectedActionPairList[i].appInstId))
        {
            rv = true;
            break;
        }
    }

    return rv;
}

StdReturnType FuncGroup::FillRestartDetailsForApps(const FuncGroupStateId &state){
    AppInstId newAppInstIds[config::noOfSupportedApplicationInstances];
    uint32_t noOfNewAppInstIds = 0U;
    (void)memset(newAppInstIds, 0, sizeof(newAppInstIds));

    TRY_MSG(staticDataAccessor->GetListOfAppInstanceIDs(id, state,
            newAppInstIds, &noOfNewAppInstIds,
            config::noOfSupportedApplicationInstances), "FillRestartDetailsForApps() - Failed to get apps from the new state");

    for(uint32_t i = 0; i < noOfNewAppInstIds; ++i){
        AppInstId appId = newAppInstIds[i];
        if(appId == AppInstId::INVALID){ // this will never happen, since apps are checked before getting into the func group state container
            return StdReturnType::GENERAL_ERROR;
        }
        // improve return value handling.
        static_cast<void>(staticDataAccessor->GetNumberOfRestartAttempts(appId, appInstRestartDetails[static_cast<uint32_t>(appId)].restartsLeft));
        ++appInstRestartDetails[static_cast<uint32_t>(appId)].restartsLeft;
    }

    return StdReturnType::OK;
}

StdReturnType FuncGroup::BuildAppInstIdActions(const FuncGroupStateId &state)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    StdReturnType rvNew = StdReturnType::GENERAL_ERROR;

    AppInstId oldAppInstIds[config::noOfSupportedApplicationInstances]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++ STL library
    AppInstId newAppInstIds[config::noOfSupportedApplicationInstances]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++ STL library
    uint32_t noOfOldAppInstIds = 0U;
    uint32_t noOfNewAppInstIds = 0U;

    (void)memset(oldAppInstIds, 0, sizeof(oldAppInstIds)); //PRQA S 4127 #Only initializing the array elements
    (void)memset(newAppInstIds, 0, sizeof(newAppInstIds)); //PRQA S 4127 #Only initializing the array elements

    rv = staticDataAccessor->GetListOfAppInstanceIDs(id, oldState,
            oldAppInstIds, &noOfOldAppInstIds,
            config::noOfSupportedApplicationInstances);

    rvNew = staticDataAccessor->GetListOfAppInstanceIDs(id, state,
            newAppInstIds, &noOfNewAppInstIds,
            config::noOfSupportedApplicationInstances);

    if ((rv != StdReturnType::OK)
            || (noOfOldAppInstIds > config::noOfSupportedApplicationInstances))
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::BuildAppInstIdActions(group=%d, state=%d) - noOfOldAppInstIds=%d of state=%d invalid",
                static_cast<int32_t>(id), static_cast<int32_t>(state), noOfOldAppInstIds, static_cast<int32_t>(oldState));
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else if ((rvNew != StdReturnType::OK)
            || (noOfNewAppInstIds > config::noOfSupportedApplicationInstances))
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::BuildAppInstIdActions(group=%d, state=%d) - noOfNewAppInstIds=%d invalid",
                static_cast<int32_t>(id), static_cast<int32_t>(state), noOfNewAppInstIds);
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    }
    else
    {
        RemoveAlreadyFulfilledExpectations();
        rv = BuildStopAppInstIdActions(oldAppInstIds, noOfOldAppInstIds,
                newAppInstIds, noOfNewAppInstIds);
        if (StdReturnType::OK != rv)
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::BuildAppInstIdActions(group=%d, state=%d) - BuildStopAppInstIdActions() failed",
                    static_cast<int32_t>(id), static_cast<int32_t>(state));
        }
        else
        {
            rv = BuildStartAppInstIdActions(oldAppInstIds, noOfOldAppInstIds,
                    newAppInstIds, noOfNewAppInstIds);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::ChangeActiveApplicationInstances(group=%d, state=%d) - BuildStartAppInstIdActions() failed",
                        static_cast<int32_t>(id), static_cast<int32_t>(state));
            }
            else
            {
                rv = StdReturnType::OK;
            }
        }
    }

    return rv;
}

StdReturnType FuncGroup::IsStartupConfigSameForState(AppInstId app, const FuncGroupStateId &state, bool& found){
    // NOTE(Sarmis) - if this returns false it means we don't have to restart the app
    //                to use a new configuration
    //              - if this returns true it means we have to restart this app
    //                to use a new configuration
    cfgldr::IConfigLoaderDriver::ShortName currentConfigName;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetAppCurrentStartupConfigurationName(app, currentConfigName));

    cfgldr::IConfigLoaderDriver::ShortName stateName;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetFuncGroupState(id, state, stateName));

    cfgldr::IConfigLoaderDriver::ShortName configNameForState;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetStartupConfigurationNameFromState(app, stateName, configNameForState));

    found = !(currentConfigName.Eq(configNameForState));

    return StdReturnType::OK;
}

StdReturnType FuncGroup::BuildStopAppInstIdActions(
        const AppInstId oldAppInstIds[], uint32_t noOfOldAppInstIds,
        const AppInstId newAppInstIds[], uint32_t noOfNewAppInstIds)
{
    StdReturnType rv = StdReturnType::OK;
    uint32_t indexOfOldAppInstIds = 0U;
    uint32_t indexOfNewAppInstIds = 0U;
    bool appInstanceStillPresent = false;
    bool differentStartupConfig = false;

    for (indexOfOldAppInstIds = 0U; indexOfOldAppInstIds < noOfOldAppInstIds;
            indexOfOldAppInstIds++)
    {
        appInstanceStillPresent = false;
        differentStartupConfig = false;
        for (indexOfNewAppInstIds = 0U; indexOfNewAppInstIds < noOfNewAppInstIds;
                indexOfNewAppInstIds++)
        {
            if (oldAppInstIds[indexOfOldAppInstIds]
                    == newAppInstIds[indexOfNewAppInstIds])
            {
                TRY(IsStartupConfigSameForState(newAppInstIds[indexOfNewAppInstIds], targetState, differentStartupConfig));
                appInstanceStillPresent = true;
                break;
            }
            else
            {
                // intentionally left empty
            }
        }

        if ((appInstanceStillPresent == false) || differentStartupConfig)
        {
            rv = AddExpectedActionToList(oldAppInstIds[indexOfOldAppInstIds],
                    AppInstanceAction::STOP);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::StopAppInstancesByStateDifference() - AddExpectedActionToList() failed");
                break;
            }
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

StdReturnType FuncGroup::BuildStartAppInstIdActions(
        const AppInstId oldAppInstIds[], uint32_t noOfOldAppInstIds,
        const AppInstId newAppInstIds[], uint32_t noOfNewAppInstIds)
{
    StdReturnType rv = StdReturnType::OK;
    uint32_t indexOfOldAppInstIds = 0U;
    uint32_t indexOfNewAppInstIds = 0U;
    bool appInstanceAlreadyStarted = false;
    bool differentStartupConfig = false;

    for (indexOfNewAppInstIds = 0U; indexOfNewAppInstIds < noOfNewAppInstIds;
            indexOfNewAppInstIds++)
    {
        appInstanceAlreadyStarted = false;
        differentStartupConfig = false;
        for (indexOfOldAppInstIds = 0U; indexOfOldAppInstIds < noOfOldAppInstIds;
                indexOfOldAppInstIds++)
        {
            if (oldAppInstIds[indexOfOldAppInstIds]
                    == newAppInstIds[indexOfNewAppInstIds])
            {
                TRY(IsStartupConfigSameForState(newAppInstIds[indexOfNewAppInstIds], targetState, differentStartupConfig));
                appInstanceAlreadyStarted = true;
                break;
            }
            else
            {
                // intentionally left empty
            }
        }

        if ((appInstanceAlreadyStarted == false) || differentStartupConfig)
        {
            rv = AddExpectedActionToList(newAppInstIds[indexOfNewAppInstIds],
                    AppInstanceAction::START);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::StartAppInstancesByStateDifference() - AddExpectedActionToList() failed");
                break;
            }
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

    cfgldr::IConfigLoaderDriver::ShortName stateName;
    // improve return value handling.
    static_cast<void>(staticDataAccessor->GetFuncGroupState(id, targetState, stateName));

    switch (appInstanceExpectedActionPairList[actionPairIndex].action)
    {
    case AppInstanceAction::START:
        // improve return value handling.
    static_cast<void>(staticDataAccessor->SetAppCurrentStartupConfigurationNameFromStateName(appInstanceExpectedActionPairList[actionPairIndex].appInstId, stateName));
        // improve return value handling.
    static_cast<void>(staticDataAccessor->SetAppCurrentState(appInstanceExpectedActionPairList[actionPairIndex].appInstId, targetState));

        rv = appInstanceController->StartAppInst(
                appInstanceExpectedActionPairList[actionPairIndex].appInstId,
                &appInstanceAlreadyInExpectedState);
        if (StdReturnType::OK != rv)
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - StartAppInst() failed");
        }
        else if (true == appInstanceAlreadyInExpectedState)
        {
            rv =
                    FulfillExpectedActionInList(
                            appInstanceExpectedActionPairList[actionPairIndex].appInstId,
                            AppInstanceAction::START);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - FulfillExpectedActionInList() failed");
            }
        }
        else
        {
            // ok
            appInstanceExpectedActionPairList[actionPairIndex].actionTransmitted =
                    true;
            rv = StdReturnType::OK;
        }
        break;
    case AppInstanceAction::STOP:
        rv = appInstanceController->StopAppInst(
                appInstanceExpectedActionPairList[actionPairIndex].appInstId,
                &appInstanceAlreadyInExpectedState);
        if (StdReturnType::OK != rv)
        {
            log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - StopAppInst() failed");
        }
        else if (true == appInstanceAlreadyInExpectedState)
        {
            rv =
                    FulfillExpectedActionInList(
                            appInstanceExpectedActionPairList[actionPairIndex].appInstId,
                            AppInstanceAction::STOP);
            if (StdReturnType::OK != rv)
            {
                log::Log(Severity::WARN, "FGM::FuncGroup::ExecuteAction() - FulfillExpectedActionInList() failed");
            }
        }
        else
        {
            // ok
            appInstanceExpectedActionPairList[actionPairIndex].actionTransmitted =
                    true;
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
        uint32_t noOfRemainingActionPairs = appInstanceExpectedActionPairIndex
                - noOfFulfilledExpectedActionPairs;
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

StdReturnType FuncGroup::AddExpectedActionToList(const AppInstId &appInstId,
        const AppInstanceAction &action)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    bool alreadyInExpectedActionList = false;

    log::Log(Severity::DEBUG,"FGM::FuncGroup::AddExpectedActionToList(group=%d, app=%d, action=%d)",
            static_cast<int32_t>(id), static_cast<int32_t>(appInstId), static_cast<int32_t>(action));

    // Check for replacing for STOP actions, otherwise restarting is not possible
    if(action == AppInstanceAction::STOP){
        for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
        {
            if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
            {
                alreadyInExpectedActionList = true;
                if (action != appInstanceExpectedActionPairList[i].action)
                {
                    appInstanceExpectedActionPairList[i].action = action;
                    appInstanceExpectedActionPairList[i].actionTransmitted = false;
                    log::Log(Severity::DEBUG,"FGM::FuncGroup::AddExpectedActionToList() - this was an overwrite");
                }
                break;
            }
        }
    }
    if (true == alreadyInExpectedActionList)
    {
        rv = StdReturnType::OK;
    } else if (appInstanceExpectedActionPairIndex
            >= config::noOfSupportedApplicationInstances)
    {
        log::Log(Severity::WARN, "FGM::FuncGroup::AddExpectedActionToList() - No more space in expected action list");
        rv = StdReturnType::INSUFFICIENT_RESOURCES;
    } else {
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].appInstId =
                appInstId;
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].action =
                action;
        appInstanceExpectedActionPairList[appInstanceExpectedActionPairIndex].actionTransmitted =
                false;
        appInstanceExpectedActionPairIndex++;
        rv = StdReturnType::OK;
    }

    return rv;
}

StdReturnType FuncGroup::FulfillExpectedActionInList(const AppInstId &appInstId,
        const AppInstanceAction &action)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        if (appInstId == appInstanceExpectedActionPairList[i].appInstId)
        {
            if (action != appInstanceExpectedActionPairList[i].action)
            {
                log::Log(Severity::DEBUG,"FGM::FuncGroup::FulfillExpectedActionInList() - Expected another action");
            }
            else
            {
                appInstanceExpectedActionPairList[i].appInstId =
                        AppInstId::INVALID;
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

void FuncGroup::LogAppInstList(const char* f_pText)
{
    for (uint32_t i = 0U; i < appInstanceExpectedActionPairIndex; i++)
    {
        log::Log(Severity::INFO, "%s - appInstanceExpectedActionPairList - i=%d, appInstId=%d, action=%d, actionTransmitted=%d",
            f_pText, i,
            appInstanceExpectedActionPairList[i].appInstId,
            appInstanceExpectedActionPairList[i].action,
            appInstanceExpectedActionPairList[i].actionTransmitted);
    }
}

} /* namespace fgm */
} /* namespace exm */
