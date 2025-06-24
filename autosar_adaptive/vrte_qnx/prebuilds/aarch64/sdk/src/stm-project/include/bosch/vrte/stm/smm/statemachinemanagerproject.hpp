//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/smm/statemachinemanagerproject.hpp
/// @brief     State Machine Manager subcomponent header file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGERPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/smm/sotastrategies.hpp"
#include "bosch/vrte/stm/smm/statemachine.hpp"
#include "bosch/vrte/stm/smm/statemachinemanager.hpp"
#include "bosch/vrte/stm/smm/transitiontable.hpp"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// Forward declaration of eh interface, header is in cpp
class CIEventHandler;
}  // namespace eh

namespace persistency
{
class CIPersistencyHandler;
}  // namespace persistency
namespace smm
{

using StateMachineMap = std::pair<std::shared_ptr<CStateMachine>, std::shared_ptr<CTransitionTable>>;

/// @brief CStateMachineManagerProject class used for the State Machine Manager logic of handling requests for a state
/// machine state.
class CStateMachineManagerProject : public CStateMachineManager
{
public:
    /// @brief          CStateMachineManagerProject constructor.
    ///
    /// @param f_eh            Event handler reference.
    /// @param f_ecucfg        Reference to ConfigManager.
    /// @param f_persistency   Reference to Persistency Handler
    /// @param f_subsystemName Unique name of the STM subsystem.
    CStateMachineManagerProject(eh::CIEventHandler&                f_eh,
                                ecucfg::CIConfigManager&           f_ecucfg,
                                persistency::CIPersistencyHandler& f_persistency,
                                const String&                      f_subsystemName);

    /// @brief          Called to destroy the CStateMachineManagerProject object.
    ~CStateMachineManagerProject() override;

    /// @brief Override run in order to initialize Controller state machine after EH
    void run() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CStateMachineManagerProject);

    /// @brief Get pointers to state machine and transition table of given state machine name.
    /// @param[out] f_stateMachine      StateMachine object
    /// @param[out] f_transitionTable   TransitionTable object
    /// @param[in] f_name               Name of state machine
    /// @return                         false if the state machine does not exist
    //                                  (f_stateMachine and f_transitionTable are undefined in that case)
    bool getStateMachine(std::shared_ptr<CStateMachine>&    f_stateMachine,
                         std::shared_ptr<CTransitionTable>& f_transitionTable,
                         const String&                      f_name);

    /// @brief Get name of state machines that manage the given function groups.
    /// @param[out] f_stateMachines     List of state machines managing these function groups.
    /// @param[in] f_fgs                List of function group names
    /// @return                         true, if all function groups could be mapped to a state machine
    bool getStateMachines(Vector<String>& f_stateMachines, const Vector<String>& f_fgs);

    /// @brief Reload SMM configuration from configmanager.
    /// @return                         true on success
    bool reloadConfiguration();

    /// @brief Remove the given list of state machines from the SMM.
    /// @param f_stateMachines          List of state machine names
    void removeStateMachines(const Vector<String>& f_stateMachines);

    /// @brief Get the name of the controller state machine.
    /// @return                         Name of the controller state machine.
    const String& getControllerName() const;

    /// @brief Controller state machine requires custom processing of the action items list
    ///
    /// @param f_stateMachine    Controller state machine
    /// @param f_transitionTable Controller transition table.
    /// @param f_nextState       Next state to transition to
    void processControllerActionItems(const std::shared_ptr<CStateMachine>&    f_stateMachine,
                                      const std::shared_ptr<CTransitionTable>& f_transitionTable,
                                      const String&                            f_nextState);

protected:
    /// @brief Handle project-specific events.
    ///
    /// @param f_event Received event.
    /// @param f_data  Optional string data.
    void handleEvent(uint64_t f_event, const String& f_data = String()) override;

    /// @brief Method that searches for the state machine containing a specific request.
    ///
    /// @param f_request The name of the request
    /// @return  pointer to the state machine else nullptr
    std::shared_ptr<CStateMachine> getStateMachineContainingRequest(const String& f_request);

    /// @brief Method that gets called in the handleEvent and at startup to set the state machine state
    ///
    /// @param f_stateMachine Received state machine name.
    /// @param f_trigger      Received trigger for state transition.
    void setSmState(const String& f_stateMachine, const String& f_trigger);

    /// @brief Function to be call when  we receive EV_FGM_SET_FG_STATE_INVALID/FAIL
    ///
    /// @param f_data
    void handleEventFGFail(const String& f_data);

    /// @brief Function to be call when  we receive EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS
    ///
    /// @param f_data
    void handleEventStateMachineService(const String& f_data);

    /// @brief Function to be call when  we receive success events
    ///
    /// @param f_data
    void handleEventSuccess(const String& f_data);

    /// @brief Function to be call when  we receive EV_EH_SET_SM_STATE
    ///
    /// @param f_data
    void handleEventSetSMState(const String& f_data);

    /// @brief Function to be called when we receive EV_EH_SET_SM_EXEC_ERROR_EVENT
    ///
    /// @param f_data
    void handleEventExecError(const String& f_data);

    /// @brief Function to be called when we recieve EV_EH_TIMEOUT_ELAPSED_RECOVERY for internal recovery due to timeout
    /// exceeded
    ///
    /// @param f_data
    void handleRecoveryForActionItemTimeout(const String& f_data);

    /// @brief Function to be called when we receive EV_NM_NOTIFY_NMH_STATE
    ///
    /// @param f_data
    void handleEventNetworkChange(const String& f_data);

    /// @brief Initializes the state machine manager
    void init();

    /// @brief Create state machine and transition table objects.
    void initStateMachines();

    /// @brief Create mapping for function group names to state machine names.
    void initFgMap();

    /// @brief Check if the action item list for given state machine will trigger a shutdown or restart.
    /// @param f_stateMachine   State machine
    /// @param f_actionItems    List of action items
    /// @return                 true, if this will trigger a shutdown or restart
    static bool IsShutdownOrRestartTrigger(const std::shared_ptr<CStateMachine> f_stateMachine,
                                           const Vector<String>&                f_actionItems);

    /// @brief Get state machine name by reading m_affectedState in action item list.
    /// @param[out] f_stateMachineName      Name of the state machine
    /// @param[in] f_actionItemList         List of action items
    /// @return                             false, if the state machine name could not be extracted from the affected
    /// state.
    static bool GetStateMachine(String& f_stateMachineName, const ecucfg::StateMachineActionItemList& f_actionItemList);

    /// @brief Get function group name from an action item-
    /// @param[out] f_functionGroupName     Name of the function group
    /// @param[in] f_actionItem             Action item
    /// @return                             false, if the action item did not contain a function group name
    static bool GetFunctionGroup(String& f_functionGroupName, const String& f_actionItem);

    /// @brief Method that searches for the state machine impacted by an error
    ///
    /// @param f_impactedFgName boolean flag telling us that the state machine is successfully identified
    /// @return Pointer to the state machine or nullptr.
    std::shared_ptr<CStateMachine> getImpactedStateMachine(const String& f_impactedFgName);

    /// @brief Method that returns the transition table object corresponding to the state machine.
    ///
    /// @param f_stateMachineName State Machine name that's given as input.
    /// @return Pointer to the TransitionTable object or nullptr.
    std::shared_ptr<CTransitionTable> getTransitionTableFromStateMachineName(String f_stateMachineName);

    /// @brief Update list of SM involved in all SOTA stages based on fiven Fgs, search for a SM for a given Fg
    /// if founded, add it to vector of afected SMs
    /// @param f_data       Function groups affected in this SOTA stage
    void updateSotaStateMachineList(const String& f_data);

private:
    /// @brief  Verifies via if an update session is active already since startup phase,
    ///         and if so requests the Controller to switch to ContinueUpdate state instead
    ///         of continue normal startup.
    ///         An ongoing update session at startup can happen if the UCM requested a
    ///         ResetMachine() or if hard reset was triggered, e.g. low voltage.
    void selectStartupMode();

    /// @brief  Verifies via the persisted update_session value if an update session is ongoing
    ///         already since startup phase.
    ///         This can happen if the UCM requested a ResetMachine() or if hard reset was
    ///         triggered, e.g. low voltage.
    /// @return returns false, if no update session persisted OR if
    ///         reading from persistency failed.
    bool isOngoingUpdateSession();

    /// @brief Verifies if during the same recovery phase of the same StateMachine got more than the expected maximum number
    ///         of identical consecutive recovery requests.
    /// @param  f_identicalConsecutiveErrorRecoveriesCounter current counter value from a StateMachine
    /// @return true if the counter value is higher as the defined threshold
    bool isThresholdIdenticalErrorRecoveryRequestOverpassed(const uint16_t& f_identicalConsecutiveErrorRecoveriesCounter);

    /// @brief Process the action items for controller if MachineFG.
    ///
    /// @param f_stateMachine       State machine.
    void processControllerActionItemsForMachineFG(const std::shared_ptr<CStateMachine>& f_stateMachine);

    /// @brief Process the action items for controller if Sleep
    ///
    /// @param f_stateMachine       State machine.
    void processControllerActionItemsForSleep(const std::shared_ptr<CStateMachine>& f_stateMachine);

    /// @brief Process the action items for controller if Start.
    ///
    /// @param f_agentStateMachine  Agent state machine.
    /// @param f_stateMachine       State machine.
    void processControllerActionItemsForStart(const std::shared_ptr<CStateMachine>& f_agentStateMachine,
                                              const std::shared_ptr<CStateMachine>& f_stateMachine);

    /// @brief Process the action items for controller if Stop.
    ///
    /// @param f_agentStateMachine  Agent state machine.
    /// @param f_stateMachine       State machine.
    void processControllerActionItemsForStop(const std::shared_ptr<CStateMachine>& f_agentStateMachine,
                                             const std::shared_ptr<CStateMachine>& f_stateMachine);

    /// @brief Checks if state machine should reject incoming error recovery actions due to update session.
    /// @param f_stateMachineName   State machine to be checked.
    /// @return true, if state machine should reject incoming error recovery actions.
    bool isRejectingErrorRecoveryDuringUpdate(const String& f_stateMachineName);

    /// @brief Send notify event to triggerOut state machine plugin about the current state machine state
    /// @param f_stateMachineName state machine name
    /// @param f_inTransition true if we are in transition and false otherwise
    void notifyTriggerOutSM(const String& f_stateMachineName, bool f_inTransition);

    /// @brief Stop sending alive token if an unrecoverable error occurred. E.g. PHM sending an invalid recovery action.
    void stopSendingAliveTokenResponse();

    /// @brief Handle SOTA related events
    /// @param f_event Received event.
    /// @param f_data  Optional string data.
    void handleSOTAEvents(uint64_t f_event, const String& f_data);

    /// @brief Handle EcuReset related events
    /// @param f_event Received event.
    /// @param f_data  Optional string data.
    void handleEventEcuReset(uint64_t f_event, const String& f_data);

protected:
    /// @brief Mapping the name of state machine to CStateMachine and CTransitionTable
    Map<String, StateMachineMap> m_stateMachines;

    // Reference to configuration.
    ecucfg::CIConfigManager& m_ecucfg;

    //! Reference to instance of persistancy handler
    persistency::CIPersistencyHandler& m_persistency;

    // Map of function group names to state machine names.
    Map<String, String> m_fg2stateMachine;

    // Whether SOTA is currently active and all restart/shutdown trigger have to be rejected.
    bool m_updateActive = false;

    // Whether a diagnostic session is active or not due to ecu reset call.
    bool m_diagnosticSessionActive = false;

    // Boolean for alive supervision. If it's false then SMM is in an unrecoverable state.
    bool m_sendAliveTokenResponse{true};

    // Boolean for tracing the status of the Controller. False by default; Controller has not started yet
    bool m_initStarted{false};

    // Vector with all the state machines involved in an update session
    Vector<String> m_inSotaStateMachines;

    CSotaStrategyBase*             m_activeSotaStep{nullptr};
    CSotaStrategyPrepareUpdate     m_sotaStepPrepareUpdate;
    CSotaStrategyPrepareRollback   m_sotaStepPrepareRollback;
    CSotaStrategyVerifyUpdate      m_sotaStepVerifyUpdate;
    CSotaStrategyResetMachine      m_sotaStepResetMachine;
    CSotaStrategyStopUpdateSession m_sotaStepStopUpdateSession;

    String                  m_controllerName;
    static constexpr size_t MIN_SPLIT_SIZE{2U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
    static constexpr size_t MAX_SPLIT_SIZE{3U};

    Vector<String> m_actionItemSplit;

    /// @brief Since PHM and EXM can report the same ExecutionErrorEvent almost simultaneously, 
    ///         some tolerance in regards identical recovery requests is needed.
    ///         Current threshold value considers a maximum of 2 times reporting the same error
    ///         by PHM and EXM during the same recovery phase.
    static constexpr uint8_t THRESHOLD_IDENTICAL_CONSECUTIVE_RECOVERY_REQUESTS{static_cast<uint8_t>(4)};
};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_STATEMACHINEMANAGERPROJECT_HPP_INCLUDED
