//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      FuncGroup.hpp
///  @brief     Function Group Header
///  @copyright Robert Bosch GmbH  2018
///  @author    Christopher Schwager


#ifndef _FUNCGROUP_HPP_INCLUDED
#define _FUNCGROUP_HPP_INCLUDED

#include "../../../../inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE temporary for build

#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fga/FuncGroupName.hpp"
#include "fgm/IFuncGroupNotificator.hpp"

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"

#include "rep/ICriticalError.hpp"
#include "utils/Mutex.hpp"

#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/AppInstStatus.hpp"

namespace exm
{
namespace fgm
{
///  @class    FuncGroup
///  @brief    Manages a single function group and its state and handles state transitions.

class FuncGroup
{
public:

    /// @brief Default Constructor
    FuncGroup();

     /// @brief Destructor
    ~FuncGroup();

    /// @brief prevent copy construction
    FuncGroup(const FuncGroup &other) = delete;

    /// @brief prevent copy assignment
    FuncGroup& operator=(const FuncGroup& other) = delete;

    // rule of five
    FuncGroup(FuncGroup&& other) = delete;
    FuncGroup& operator=(FuncGroup&& other) = delete;

    /// @brief Initializes the FuncGroup
    /// @traceid{SWS_EM_01110}@tracestatus{implemented}
    /// @param[in]   group                   Id of the FuncGroup
    /// @param[in]   appInstanceController   Pointer to AppInstanceController instance
    /// @param[in]   staticDataAccssr        Pointer to IFuncGroupStaticDataAccessor instance
    /// @param[in]   setErrorReporter        Pointer to ICriticalError error reporting interface.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType Init(const FuncGroupId & group,
            AppInstanceController * const appInstanceController,
            fga::IFuncGroupStaticDataAccessor * const staticDataAccssr,
            rep::ICriticalError * const setErrorReporter);

    /// @brief Sets the state of the FuncGroup

    /// @traceid{SWS_EM_01013}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param[in]   state       Id of the FuncGroupState
    /// @param[in]   callback    Reference to IFuncGroupNotificator instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType SetState(const FuncGroupStateId &state,
            IFuncGroupNotificator& callback);

    /// @brief Get the state of the FuncGroup
    /// @param[out]  state       Pointer to the Id of the Function Group State
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetState(FuncGroupStateId * const state);

    /// @brief Getter of the FuncGroupId
    /// @return  FuncGroupId
    FuncGroupId GetFuncGroupId();

    /// @brief Called to notify the FuncGroup of AppInstStatus changes
    /// @traceid{SWS_EM_02310}@tracestatus{implemented}
    /// @param[in]   appInstId       Id of the Application Instance
    /// @param[in]   appInstStatus   New Application Instance status
    /// @param[in]   termState       Terminate status of the application
    /// @return  void
    void AppInstStatusChanged(const AppInstId &appInstId,
            const AppInstStatus &appInstStatus,
            const apl::IProcess::AppTermState termState);

    /// @brief Getter of the failed application instance id
    /// @return  AppInstId
    AppInstId GetFailedAppInstId();

    /// @brief Getter of the transition error cause
    /// @return  StateClientResult
    ::bosch::vrte::exm::StateClientResult GetTransitionErrorCause();

    /// @brief Getter of the error Cause for Machine State initial transition
    /// @param[out]  cause       Pointer to the error Cause
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  INVALID_STATE   Machine State initial transition not completed

    StdReturnType GetMachineFGStartupErrorCause(::bosch::vrte::exm::StateClientResult &cause) const;

    /// @brief Set the error Cause for Machine State initial transition
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType SetMachineFGStartupResult(const ::bosch::vrte::exm::StateClientResult cause);

private:
    /// @enum    TransitionSubState
    ///  @brief    Representation of the Transition Sub States
    enum class TransitionSubState : uint8_t
    {
        NOT_IN_TRANSITION = 0,
        STOP_APP_IDS = 1,
        WAIT_STOP_APP_IDS = 2,
        START_APP_IDS = 3,
        WAIT_START_APP_IDS = 4
    };

    /// @enum    AppInstanceAction
    ///  @brief    Representation of an Application Instance Action
    enum class AppInstanceAction : uint8_t
    {
        START = 0,
        STOP = 1
    };

    /// @brief   Struct which combines an AppInstanceAction with a AppInstId
    struct AppInstanceActionPair
    {
        AppInstId appInstId; //!< Application instance identifier
        AppInstanceAction action; //!< Application instance action
        bool actionTransmitted; //!< Declaration whether the action was transmitted or not
    };

    struct AppInstanceRestartDetails {
        uint32_t restartsLeft;
        bool willRestart;
    };

    /// @brief   Struct which holds all information to do a notification
    struct Notification
    {
        IFuncGroupNotificator* funcGroupNotificator = nullptr;      //!< Function group notificator
        FuncGroupStateId stateToNotify = FuncGroupStateId::INVALID; //!< State to notify
    };

    /// @brief  Struct combines a cancel and status notification
    struct Notifications
    {
        Notification cancelNotification;                //!< Cancel notification
        Notification alreadyInStateNotification;        //!< AlreadyInState notification
        Notification transitionSameStateNotification;   //!< Transition into same state notification
        Notification statusNotification;                //!< Status notification
    };

    /// @brief Checks if the FuncGroup was already initialized
    /// @return  bool
    /// @retval  true    is initialized
    /// @retval  false   is not initialized
    bool IsInitialised();

    /// @brief Initate a state transition into a new state
    /// @param[in]   state       Id of the FuncGroupState
    /// @param[in]   callback    Reference to IFuncGroupNotificator instance
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType InitiateStateTransitionTo(const FuncGroupStateId &state,
            IFuncGroupNotificator& callback);

    /// @brief Changes the active application instances
    /// @traceid{SWS_EM_01066}@tracestatus{implemented}
    /// @param[in]   state       Id of the FuncGroupState
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType BuildAppInstIdActions(const FuncGroupStateId &state);

    /// @brief Executes a prepared Action in the AppInstIdActionList
    /// @param[in]   actionPairIndex     Index of appInstanceExpectedActionPairList
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ExecuteAction(const uint32_t actionPairIndex);

    /// @brief Checks the state of the transition and starts further actions
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ProcessStateTransition();

    /// @brief Checks if the startup of an app is the same for the current target state
    /// @param[in]    app        Id of the application
    /// @param[in]    state      Target state
    /// @param[out]   found      Status if the config is the same of not
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType IsStartupConfigSameForState(AppInstId app, const FuncGroupStateId &state, bool& found);

    /// @brief Calculates the difference between the oldAppInstIds and newAppinstIds
    /// and builds necessary AppInstIds requests
    /// @traceid{SWS_EM_01060}@tracestatus{implemented}
    /// @param[in]   oldAppInstIds       Pointer to the list of the old AppInstIds
    /// @param[in]   noOfOldAppInstIds   Number of Ids in oldAppInstIds
    /// @param[in]   newAppInstIds       Pointer to the list of the new AppInstIds
    /// @param[in]   noOfNewAppInstIds   Number of Ids in newAppInstIds
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType BuildStopAppInstIdActions(
            const AppInstId oldAppInstIds[], uint32_t noOfOldAppInstIds,
            const AppInstId newAppInstIds[], uint32_t noOfNewAppInstIds);

    /// @brief Calculates the difference between the oldAppInstIds and newAppinstIds
    /// and builds necessary AppInstIds requests
    /// @param[in]   oldAppInstIds       Pointer to the list of the old AppInstIds
    /// @param[in]   noOfOldAppInstIds   Number of Ids in oldAppInstIds
    /// @param[in]   newAppInstIds       Pointer to the list of the new AppInstIds
    /// @param[in]   noOfNewAppInstIds   Number of Ids in newAppInstIds
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType BuildStartAppInstIdActions(
            const AppInstId oldAppInstIds[], uint32_t noOfOldAppInstIds,
            const AppInstId newAppInstIds[], uint32_t noOfNewAppInstIds);

    /// @brief Resets the expected actions list
    /// @return  void
    void ResetAppInstanceExpectedActionPairList();

    /// @brief Changes the active application instances
    /// @param[in]   appInstId       ID of the application instance
    /// @param[in]   action          Expected action
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType AddExpectedActionToList(const AppInstId &appInstId,
            const AppInstanceAction &action);

    /// @brief Fulfill an expected action
    /// @param[in]   appInstId       ID of the application instance
    /// @param[in]   action          Expected action
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType FulfillExpectedActionInList(const AppInstId &appInstId,
            const AppInstanceAction &action);

    /// @brief Parses the expected action list and removes already fulfilled actions
    void RemoveAlreadyFulfilledExpectations();

    /// @brief Moves expectation to front of action list
    /// @param[in] index Index of expectation
    void MoveExpectationToFront(uint32_t index);

    /// @brief Checks if all conditions for the current state transition are fulfilled
    /// and finishes it if possible
    /// @return  void
    void FinishTransitionIfPossible();

    /// @brief Checks during transition if we still wait for the fulfillment of a AppInstanceAction
    /// @param[in]       actionType      AppInstanceAction to check
    /// @return  bool
    /// @retval  true    Still waiting for the fulfillment
    /// @retval  false   Not waiting
    bool IsWaitingForSpecificActionType(AppInstanceAction actionType);

    /// @brief Forwards the notifications to the registered callee
    ///
    /// @traceid{SWS_EM_02241}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param[in]   notifiers          Pointer to Notifications instance
    /// @return  void
    void NotifyExistingStateChanges(Notifications * const notifiers);

    /// @brief Handles appInstId status changes
    ///
    /// @traceid{SWS_EM_02259}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_02311}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_01309}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @traceid{SWS_EM_02260}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_02280}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_02312}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @traceid{SWS_EM_02313}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param[in]   appInstId       Id of the Application Instance
    /// @param[in]   appInstStatus   New Application Instance status
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType HandleAppInstStatusChange(const AppInstId &appInstId,
            const AppInstStatus &appInstStatus,
            const apl::IProcess::AppTermState &termState);

    /// @brief Retrieves cancel and status notifications
    /// @param[out]   notifiers          Pointer to Notifications instance
    /// @return  void
    void RetrieveNotifications(Notifications * const notifiers);

    /// @brief Returns the number of restarts available for an application
    /// for the current state change
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @param[out]  restartsLeft    Number of restarts this application has left
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  INVALID_ARGUMENTS Invalid appInstId
    StdReturnType GetAppInstRestartsLeft(const AppInstId appInstId, uint32_t& restartsLeft);

    /// @brief Tells if there are any restarts available for an application
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @return  bool
    /// @retval  true   There are restarts available
    /// @retval  false  Invalid appInstId or there are no restarts available
    bool RestartIsAvailable(const AppInstId appInstId);

    /// @brief Fills in the container that contains all the restart details
    /// for the applications
    ///
    /// @param[in]   state       Id of the state from which the apps are
    /// @return  StdReturnType
    /// @retval  OK             OK
    /// @retval  GENERAL_ERROR  In case of invalid state or invalid app ids
    StdReturnType FillRestartDetailsForApps(const FuncGroupStateId &state);

    /// @brief Decreases the number of available restarts for a given application
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @return  StdReturnType
    /// @retval  OK                  OK
    /// @retval  INVALID_ARGUMENTS   In case of invalid app id
    /// @retval  GENERAL_ERROR       In case there are 0 restarts left
    StdReturnType DecreaseAvailableRestarts(const AppInstId appInstId);

    /// @brief Checks to see if a restart flag is set
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @return  bool
    /// @retval  true    It is flagged for restart
    /// @retval  false   It isn't flagged for restart
    bool IsFlaggedForRestart(const AppInstId appInstId);

    /// @brief Setting the restart flag for an application
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @return  StdReturnType
    /// @retval  OK                  OK
    /// @retval  INVALID_ARGUMENTS   In case of invalid app id
    /// @retval  GENERAL_ERROR       There were no restarts available
    StdReturnType FlagForRestart(const AppInstId appInstId);

    /// @brief Unsetting the restart flag for an application
    ///
    /// @param[in]   appInstId       Id of the Application Instance
    /// @return  StdReturnType
    /// @retval  OK                  OK
    /// @retval  INVALID_ARGUMENTS   In case of invalid app id
    StdReturnType UnFlagForRestart(const AppInstId appInstId);

    /// @brief Resets all restart flags
    ///
    /// @return  StdReturnType
    /// @retval  OK                  OK
    StdReturnType ResetRestartFlags();

    /// @brief Log the contents of the appInstanceExpectedActionPairList object
    /// @param[in] f_pText Some text to distinguish the log
    /// @return  void
    void LogAppInstList(const char* f_pText);

    /// @brief Reports an error if errorReporter is set.
    /// @param[in] errorCode Error code that is reported.
    /// @return  void
    /// @brief   Id of the FuncGroupState before state transition was started
    FuncGroupStateId oldState;
    /// @brief   Id of the current FuncGroupState
    FuncGroupStateId currentState;
    /// @brief   Id of the target FuncGroupState
    FuncGroupStateId targetState;
    /// @brief   Id of the FuncGroup
    FuncGroupId id;
    /// @brief   List of expected actions to fulfill the current state transition
    AppInstanceActionPair appInstanceExpectedActionPairList[config::noOfSupportedApplicationInstances];
    /// @brief   Index of the next free element in appInstanceExpectedActionPairList
    uint32_t appInstanceExpectedActionPairIndex;
    /// @brief   Number of already fulfilled expected action pairs of the appInstanceExpectedActionPairList
    uint32_t noOfFulfilledExpectedActionPairs;
    /// @brief   Pointer to the AppInstanceController instance
    AppInstanceController * appInstanceController;
    /// @brief   Pointer to the IFuncGroupStaticDataAccessor instance
    fga::IFuncGroupStaticDataAccessor * staticDataAccessor;
    /// @brief   Pointer to the IFuncGroupNotificator instance of the current request
    IFuncGroupNotificator * currentFuncGroupNotificator;
    /// @brief   Pointer to the IFuncGroupNotificator instance of the last request
    IFuncGroupNotificator * lastFuncGroupNotificator;
    /// @brief   Mutex to limit the access to the FuncGroup instance to one thread
    utils::Mutex fgGuard;
    /// @brief   Substate of the current transition
    TransitionSubState transitionSubState;
    /// @brief   Flag to indicate if "Cancel" has to be notified
    bool notifyAboutCancel;
    /// @brief   Flag to indicate that a transition into the state "X" is being attempted while there is already a transition into state "X" ongoing
    bool notifyAboutTransitionToSameState;
    /// @brief   Flag to indicate that a transition into the same state is being attempted
    bool notifyAboutAlreadyInState;
    /// @brief   Flag to indicate if a status change has to be notified
    bool notifyAboutStateChange;
    /// @brief Pointer to error reporter for critical errors.
    rep::ICriticalError* errorReporter;
    /// @brief Process which caused Function group to go into undefined state
    AppInstId failedProcessId;
    /// @brief Cause for the transition error
    ::bosch::vrte::exm::StateClientResult transitionErrorCause;
    /// @brief Flag to indicate if Machine State initial transition finished
    bool machineFGStartupFinished;
    /// @brief Cause for the transition error of Machine State initial transition
    ::bosch::vrte::exm::StateClientResult machineFGStartupErrorCause;

    AppInstanceRestartDetails appInstRestartDetails[utils::MAX_PROCESS_PER_FUNC_GROUP_STATE] = {};
};

} // namespace fgm
} // namespace exm

#endif
