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
/// @file      src/bosch/vrte/stm/smm/statemachinemanagerproject.cpp
/// @brief     State Machine Manager subcomponent source file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SMM
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"
#include "bosch/vrte/stm/processconfig.hpp"

// eh
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

#include "bosch/vrte/stm/stringutils.hpp"

#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

/*RULECHECKER_comment(2, 1, check_max_parameters,
"constructor uses 3 parameters and 1 string, refactoring the constructor will not bring more readability. Analysed in #48045", true);*/
CStateMachineManagerProject::CStateMachineManagerProject(eh::CIEventHandler&                f_eh,
                                                         ecucfg::CIConfigManager&           f_ecucfg,
                                                         persistency::CIPersistencyHandler& f_persistency,
                                                         const String&                      f_subsystemName)
    : CStateMachineManager(f_eh, f_subsystemName)
    , m_stateMachines{}
    , m_ecucfg(f_ecucfg)
    , m_persistency(f_persistency)
    , m_fg2stateMachine{}
    , m_inSotaStateMachines{}
    , m_sotaStepPrepareUpdate{f_eh, f_ecucfg, *this}
    , m_sotaStepPrepareRollback{f_eh, f_ecucfg, *this}
    , m_sotaStepVerifyUpdate{f_eh, f_ecucfg, *this}
    , m_sotaStepResetMachine{f_eh, f_ecucfg, *this}
    , m_sotaStepStopUpdateSession{f_eh, f_ecucfg, *this}
    , m_controllerName{}
    , m_actionItemSplit{}
{
    LOG_INFO() << "SMM initialize";
    initStateMachines();
    initFgMap();
}

CStateMachineManagerProject::~CStateMachineManagerProject()
{
    static_cast<void>(LOG_DEBUG());

    // to avoid virtual method call exception, stop event processing here rather than in base class
    m_events.stop();
}

void CStateMachineManagerProject::run()
{
    CStateMachineManager::run();

    selectStartupMode();
}

// f_stateMachine & f_transitionTable are passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
bool CStateMachineManagerProject::getStateMachine(std::shared_ptr<CStateMachine>&    f_stateMachine,
                                                  std::shared_ptr<CTransitionTable>& f_transitionTable,
                                                  const String&                      f_name)
{
    Map<String, StateMachineMap>::iterator it{m_stateMachines.find(f_name)};
    if (it == m_stateMachines.end())
    {
        return false;
    }
    std::tie(f_stateMachine, f_transitionTable) = it->second;

    // Make sure none of the pointers is null
    return f_stateMachine && f_transitionTable;
}

void CStateMachineManagerProject::initStateMachines()
{
    // Get configured state machines
    for (auto stateMachine : m_ecucfg.getStateMachineInfoList())
    {
        // Skip state machines we already have in the map (in case of a reload).
        if (m_stateMachines.end() != m_stateMachines.find(stateMachine.m_stateMachineName))
        {
            continue;
        }

        auto lookUpTable{
            stm_make_shared<CTransitionTable>(m_eh, stateMachine.m_stateMachineName, stateMachine.m_lookUpTable)};
        auto stateMachineElement{stm_make_shared<CStateMachine>(m_eh, stateMachine, m_ecucfg.getNmConfig())};

        if (stateMachineElement->getType() == EStateMachineType::controller)
        {
            m_controllerName = stateMachine.m_stateMachineName;
        }

        stateMachineElement->setStateMachineFGList(lookUpTable->getFGListFromActionItems(m_ecucfg));
        (void)m_stateMachines.insert(
            {stateMachine.m_stateMachineName, std::make_pair(std::move(stateMachineElement), std::move(lookUpTable))});
    }
}

void CStateMachineManagerProject::initFgMap()
{
    m_fg2stateMachine.clear();

    // We iterate over all action item lists in order to create
    // a mapping of function group names to state machine names.
    for (const auto& actionItemList : m_ecucfg.getStateMachineActionItemList())
    {
        String stateMachineName{};
        if (!GetStateMachine(stateMachineName, actionItemList))
        {
            continue;
        }

        for (const auto& actionItem : actionItemList.m_modeDeclarationGroupReferences)
        {
            String functionGroupName{};
            if (GetFunctionGroup(functionGroupName, actionItem))
            {
                if (m_fg2stateMachine.find(functionGroupName) != m_fg2stateMachine.end())
                {
                    // According SWS_SM_CONSTR_00015, every actionItemList contains all FGs of a state machine.
                    // That means, that if we already have stored this fg, the whole state machine is
                    // in our map and we can skip the other entries.
                    break;
                }

                m_fg2stateMachine.insert({functionGroupName, stateMachineName});
            }
        }
    }
}

void CStateMachineManagerProject::setSmState(const String& f_stateMachine, const String& f_trigger)
{
    std::shared_ptr<CStateMachine> stateMachine{};
    // #51870: function return shared_ptr
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
    std::shared_ptr<CTransitionTable> transitionTable{};
    if (getStateMachine(stateMachine, transitionTable, f_stateMachine))
    {
        String nextState{};
        if (f_trigger == ecucfg::INIT || f_trigger == ecucfg::CONTINUEUPDATE)
        {
            nextState = (f_trigger == ecucfg::INIT) ? stateMachine->getInitState() : stateMachine->getContinueUpdate();
            // At startup Controller state machine service will be offered, this would be the only place where we could
            // set the running state
            stateMachine->setRunning(true);
            LOG_DEBUG() << "Init mode, setting state machine next state to initial mode.";
        }

        if (transitionTable->verifyTrigger(stateMachine->getCurrentState(), f_trigger, nextState))
        {
            Vector<String> actionItems{transitionTable->getActionItemList(m_ecucfg, nextState)};

            // Reject triggers that will cause Shutdown or Restart when Update is active.
            if (m_updateActive && IsShutdownOrRestartTrigger(stateMachine, actionItems))
            {
                m_eh.acceptEvent(EV_EH_SET_SM_UPDATE_IN_PROGRESS,
                                 String(f_stateMachine) + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_trigger);
                return;
            }
            if (stateMachine->isErrorRecoveryOngoing())
            {
                m_eh.acceptEvent(EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING,
                                 String(f_stateMachine) + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_trigger);
                return;
            }

            if (!stateMachine->isRequestsEmpty())
            {
                stateMachine->stopCurrentRequest();
            }
            LOG_DEBUG() << "setSmState " << f_stateMachine << " - " << nextState;
            stateMachine->setCurrentTrigger(f_trigger);
            stateMachine->setNextState(nextState);
            std::chrono::milliseconds timeoutValue{transitionTable->getActionItemListTimeout(m_ecucfg, nextState)};
            stateMachine->setTimeoutValue(timeoutValue);
            if (stateMachine->getType() == EStateMachineType::controller)
            {
                processControllerActionItems(stateMachine, transitionTable, nextState);
            }
            else
            {
                stateMachine->enqueueActionItems(actionItems);
            }
            stateMachine->addRequest({ecucfg::SYNC, RequestType::kSyncPoint});
            notifyTriggerOutSM(stateMachine->getName(), true);
            stateMachine->processRequests();
        }
        return;
    }

    LOG_DEBUG() << "No state machine was configured for " << f_stateMachine << FUNCTION_GROUP_STATE_ADD_DELIMITER
                << f_trigger;
    m_eh.acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE,
                     String(f_stateMachine) + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_trigger);
}

// f_stateMachine & f_transitionTable are passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
void CStateMachineManagerProject::processControllerActionItems(
    const std::shared_ptr<CStateMachine>&    f_stateMachine,
    const std::shared_ptr<CTransitionTable>& f_transitionTable,
    const String&                            f_nextState)
{
    LOG_DEBUG() << "Processing Controller ActionList for nextState: " << f_nextState;

    for (const auto& reference : f_transitionTable->getActionItemList(m_ecucfg, f_nextState))
    {
        // Check if request vector is empty, theres no point of adding SYNC if there are no other requests
        if ((reference == ecucfg::SYNC) && (!f_stateMachine->isRequestsEmpty()))
        {
            f_stateMachine->addRequest({reference, RequestType::kSyncPoint});
            continue;
        }

        m_actionItemSplit = SplitString(reference, ecucfg::ACTION_ITEM_STATE_DELIMITER);
        if ((m_actionItemSplit.size() < MIN_SPLIT_SIZE) || (m_actionItemSplit.size() > MAX_SPLIT_SIZE))
        {
            // TODO add a Warn or Error log, since this ActionItem is not valid
            continue;
        }

        if (m_actionItemSplit[0U] == ecucfg::MACHINEFG)
        {
            processControllerActionItemsForMachineFG(f_stateMachine);
            continue;
        }
        else if (m_actionItemSplit[0U] == ecucfg::SLEEP)
        {
            processControllerActionItemsForSleep(f_stateMachine);
            continue;
        }
        else
        {
            ;  // do nothing
        }

        std::shared_ptr<CStateMachine> agentStateMachine{};
        // #51870: function return shared_ptr
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
        std::shared_ptr<CTransitionTable> agentTransitionTable{};
        if (getStateMachine(agentStateMachine, agentTransitionTable, String{m_actionItemSplit[0U]}))
        {
            if (m_actionItemSplit[1U] == ecucfg::START)
            {
                processControllerActionItemsForStart(agentStateMachine, f_stateMachine);
            }
            else if (m_actionItemSplit[1U] == ecucfg::STOP)
            {
                processControllerActionItemsForStop(agentStateMachine, f_stateMachine);
            }
            else
            {
                LOG_WARN() << "Unknown agent command: " << quote(m_actionItemSplit[1U]);
            }
        }
        else
        {
            // Controller is able to handle FGs directly, not only agents and MachineFG
            f_stateMachine->addRequest(
                {m_actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_actionItemSplit[1U],
                 RequestType::kFunctionGroupStateChange});
        }

        m_actionItemSplit.clear();
    }
}

void CStateMachineManagerProject::selectStartupMode()
{
    if (isOngoingUpdateSession())
    {
        m_updateActive = true;
        LOG_INFO() << "Update session active at startup phase. Shutdown/Restart will be prevented."; /** \note Log used
                                                                                                        for BT */
        handleSOTAEvents(EV_SMM_CONTINUE_UPDATE, "");
    }
    else
    {
        LOG_INFO() << "No update session detected. Requesting Controller InitMode.";
        m_eh.acceptEvent(EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE);
    }
}

bool CStateMachineManagerProject::isOngoingUpdateSession()
{
    bool ret{false};

    if (m_persistency.isInitializedSuccess())
    {
        String val{};
        if (!m_persistency.readFromFile(PER_KEY_UPDATE_SESSION, val))
        {
            LOG_ERROR()
                << "Persisted update session value could not be retrieved. Ongoing update sessions will be ignored.";
            // m_updateActive default value is already false
        }
        else
        {
            ret = val == PER_VALUE_UPDATE_SESSION_ACTIVE;
            LOG_DEBUG() << "Persisted update_session value retrieved successfully. Value: " << val;
        }
    }
    else
    {
        LOG_ERROR() << "Persistency could not be initialized. Ongoing update sessions will be ignored.";
        // m_updateActive default value is already false
    }

    return ret;
}

// f_stateMachine is passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
void CStateMachineManagerProject::processControllerActionItemsForMachineFG(
    const std::shared_ptr<CStateMachine>& f_stateMachine)
{
    // The MachineFG startup is not triggered by the STM, but done by EXM automatically.
    // SMM needs to send this event to the FGM, in order to trigger it to wait for
    // the initial machine state transition and create an EV_FGM_SET_FG_STATE_SUCCESS
    // event for the SMM to continue.
    //
    // 1. EXM puts MachineFG in STARTUP (this will start the STM).
    // 2. SMM triggers FGM to wait for MachineFG transition result.
    // 3. EXM reports transition result.
    // 4. FGM creates EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Startup" event.
    // 5. SMM continues with next startup action item.
    m_eh.acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);
    f_stateMachine->addRequest({m_actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_actionItemSplit[1U],
                                RequestType::kFunctionGroupStateChange});
}

// f_stateMachine is passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
void CStateMachineManagerProject::processControllerActionItemsForSleep(
    const std::shared_ptr<CStateMachine>& f_stateMachine)
{
    f_stateMachine->addRequest(
        {m_actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_actionItemSplit[1U], RequestType::kSleep});
}

// f_stateMachine & f_agentStateMachine are passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
void CStateMachineManagerProject::processControllerActionItemsForStart(
    const std::shared_ptr<CStateMachine>& f_agentStateMachine, const std::shared_ptr<CStateMachine>& f_stateMachine)
{
    std::shared_ptr<CTransitionTable> agentTransitionTable{
        getTransitionTableFromStateMachineName(f_agentStateMachine->getName())};
    bool agentHasParameter{false};
    if (m_actionItemSplit.size() == MAX_SPLIT_SIZE)
    {
        agentHasParameter = true;
    }

    if (!f_agentStateMachine->isRunning())
    {
        if (agentHasParameter == true)
        {
            f_agentStateMachine->setCurrentState(m_actionItemSplit[2U]);
            f_agentStateMachine->setNextState(m_actionItemSplit[2U]);
            f_agentStateMachine->setTimeoutValue(
                agentTransitionTable->getActionItemListTimeout(m_ecucfg, m_actionItemSplit[2U]));
            f_agentStateMachine->enqueueActionItems(
                agentTransitionTable->getActionItemList(m_ecucfg, m_actionItemSplit[2U]));
            notifyTriggerOutSM(f_agentStateMachine->getName(), true);
        }
        else
        {
            f_agentStateMachine->setCurrentState(f_agentStateMachine->getInitState());
            f_agentStateMachine->setNextState(f_agentStateMachine->getInitState());
            f_agentStateMachine->setTimeoutValue(
                agentTransitionTable->getActionItemListTimeout(m_ecucfg, f_agentStateMachine->getInitState()));
            f_agentStateMachine->enqueueActionItems(
                agentTransitionTable->getActionItemList(m_ecucfg, f_agentStateMachine->getInitState()));
            notifyTriggerOutSM(f_agentStateMachine->getName(), true);
        }
        f_agentStateMachine->setRunning(true);
        f_stateMachine->addRequest({m_actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_actionItemSplit[1U],
                                    RequestType::kAgentRequestChange});
    }
    else
    {
        if (agentHasParameter == true)
        {
            // Agent is already running, if the current state is different than the provided parameter then,
            // enqueue all action items
            if (f_agentStateMachine->getCurrentState() != m_actionItemSplit[2U])
            {
                f_agentStateMachine->setCurrentState(m_actionItemSplit[2U]);
                f_stateMachine->enqueueActionItems(
                    agentTransitionTable->getActionItemList(m_ecucfg, m_actionItemSplit[2U]));
                notifyTriggerOutSM(f_agentStateMachine->getName(), false);
            }
        }
        else
        {
            LOG_DEBUG() << "Agent " << m_actionItemSplit[0U] << " already running, nothing to do!";
        }
    }
}

// f_stateMachine & f_agentStateMachine are passed into function by reference
// coverity[autosar_cpp14_a8_4_11_violation]
void CStateMachineManagerProject::processControllerActionItemsForStop(
    const std::shared_ptr<CStateMachine>& f_agentStateMachine, const std::shared_ptr<CStateMachine>& f_stateMachine)
{
    std::shared_ptr<CTransitionTable> agentTransitionTable{
        getTransitionTableFromStateMachineName(f_agentStateMachine->getName())};
    // Process stop agent request only if state machine is running
    if (f_agentStateMachine->isRunning())
    {
        f_agentStateMachine->setRunning(false);
        auto agentFinalState{f_agentStateMachine->getFinalState()};
        f_agentStateMachine->setCurrentState(agentFinalState);
        f_stateMachine->enqueueActionItems(agentTransitionTable->getActionItemList(m_ecucfg, agentFinalState));
        f_stateMachine->addRequest({m_actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_actionItemSplit[1U],
                                    RequestType::kAgentRequestChange});

        LOG_DEBUG() << "Agent " << m_actionItemSplit[0U] << " to be stopped with FinalState "
                    << f_stateMachine->getFinalState();
    }
    else
    {
        LOG_DEBUG() << "Agent " << m_actionItemSplit[0U] << " is not running, nothing to do!";
    }
}

std::shared_ptr<CStateMachine> CStateMachineManagerProject::getStateMachineContainingRequest(const String& f_request)
{
    for (const auto& pair : m_stateMachines)
    {
        const std::shared_ptr<CStateMachine>& stateMachine{pair.second.first};
        for (const RequestAndStatePair& request : stateMachine->getRequests())
        {
            if (request.first == f_request)
            {
                // Found the requested state machine
                return stateMachine;
            }
        }
    }

    // Requested state machine not found
    return nullptr;
}

std::shared_ptr<CStateMachine> CStateMachineManagerProject::getImpactedStateMachine(const String& f_impactedFgName)
{
    for (const auto& pair : m_stateMachines)
    {
        const std::shared_ptr<CStateMachine>& stateMachine{pair.second.first};
        auto                                  fgList{stateMachine->getStateMachineFGList()};
        auto                                  searchFG{fgList.find(f_impactedFgName)};
        if (searchFG != fgList.end())
        {
            LOG_DEBUG() << "The " << f_impactedFgName << " function group is configured within " << pair.first
                        << " state machine.";
            return stateMachine;
        }
    }
    return nullptr;
}

std::shared_ptr<CTransitionTable>
CStateMachineManagerProject::getTransitionTableFromStateMachineName(String f_stateMachineName)
{
    for (const auto& pair : m_stateMachines)
    {
        const std::shared_ptr<CTransitionTable>& transitionTable{pair.second.second};
        if (pair.first == f_stateMachineName)
        {
            return transitionTable;
        }
    }
    return nullptr;
}

/* RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
void CStateMachineManagerProject::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE:
    {
        setSmState(m_controllerName, ecucfg::INIT);
    }
    break;
    case EV_EH_SET_SM_STATE:
    {
        handleEventSetSMState(f_data);
    }
    break;

    case EV_FGM_SET_FG_STATE_SUCCESS:
    case EV_NM_SET_NMH_STATE_SUCCESS:
    case EV_EH_SLEEP_SUCCESS:
    {
        handleEventSuccess(f_data);
    }
    break;

    case EV_EH_TIMEOUT_ELAPSED_RECOVERY:
    {
        handleRecoveryForActionItemTimeout(f_data);
    }
    break;

    case EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        handleEventStateMachineService(f_data);
    }
    break;

    case EV_FGM_SET_FG_STATE_INVALID:
    case EV_FGM_SET_FG_STATE_FAIL:
    case EV_NM_SET_NMH_STATE_FAILED:
    {
        handleEventFGFail(f_data);
    }
    break;

    case EV_EH_NOTIFY_UPDATE_SESSION_GRANTED:
    case EV_EH_PREPARE_UPDATE:
    case EV_EH_PREPARE_ROLLBACK:
    case EV_EH_VERIFY_UPDATE:
    case EV_EH_RESET_MACHINE:
    case EV_EH_STOP_UPDATE:
    case EV_EH_UPDATE_TIMEOUT:
    {
        handleSOTAEvents(f_event, f_data);
    }
    break;

    case EV_EH_SET_SM_EXEC_ERROR_EVENT:
    {
        handleEventExecError(f_data);
    }
    break;

    case EV_NM_NOTIFY_NMH_STATE:
    {
        handleEventNetworkChange(f_data);
    }
    break;

    case EV_SH_ALIVE_TOKEN:
    {
        if (m_sendAliveTokenResponse)
        {
            m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_subsystemName);
        }
    }
    break;

    default:
        break;  // no op
    }

    if (m_activeSotaStep)
    {
        if (m_activeSotaStep->handleEvent(f_event, f_data))
        {
            // Sota step finished.
            m_activeSotaStep = nullptr;
        }
    }
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "The UpdateRequest has 6 methods, and a different reaction is expected by each of them. Spliting each case into a dedicated method will not bring better readability.", false);*/
/* RULECHECKER_comment(1, 1, check_max_instructions, "The UpdateRequest has 6 methods, and a different reaction is expected by each of them. Spliting each case into a dedicated method will not bring better readability.", true);*/
void CStateMachineManagerProject::handleSOTAEvents(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_NOTIFY_UPDATE_SESSION_GRANTED:
    {
        m_updateActive = true;
        LOG_INFO() << "Update session active. Shutdown/Restart will be prevented."; /** \note Log used for BT */
        m_eh.acceptEvent(EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK);
    }
    break;

    case EV_EH_PREPARE_UPDATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        if (m_sotaStepPrepareUpdate.start(SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER)))
        {
            if (m_activeSotaStep)
            {
                LOG_ERROR() << "A PrepareUpdate is already active!";
            }
            else
            {
                m_activeSotaStep = &m_sotaStepPrepareUpdate;
                m_inSotaStateMachines.push_back("Controller");  // Controller SM shall be also considered in this list
                updateSotaStateMachineList(f_data);
            }
        }
    }
    break;

    case EV_EH_PREPARE_ROLLBACK:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        if (m_sotaStepPrepareRollback.start(SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER)))
        {
            if (m_activeSotaStep)
            {
                LOG_ERROR() << "A PrepareRollback is already active!";
            }
            else
            {
                m_activeSotaStep = &m_sotaStepPrepareRollback;
                m_inSotaStateMachines.push_back("Controller");  // Controller SM shall be also considered in this list
                updateSotaStateMachineList(f_data);
            }
        }
    }
    break;

    case EV_EH_VERIFY_UPDATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        if (m_sotaStepVerifyUpdate.start(SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER)))
        {
            if (m_activeSotaStep)
            {
                LOG_ERROR() << "A VerifyUpdate is already active!";
            }
            else
            {
                m_activeSotaStep = &m_sotaStepVerifyUpdate;
                m_inSotaStateMachines.push_back("Controller");  // Controller SM shall be also considered in this list
                updateSotaStateMachineList(f_data);
            }
        }
    }
    break;

    case EV_EH_STOP_UPDATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_updateActive = false;
        static_cast<void>(m_sotaStepStopUpdateSession.start({}));
        m_inSotaStateMachines.clear();
        // The StopUpdateSession step has no additional steps.
    }
    break;

    case EV_EH_RESET_MACHINE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        if (m_sotaStepResetMachine.start({}))
        {
            if (m_activeSotaStep)
            {
                LOG_ERROR() << "A ResetMachine is already active!";
            }
            else
            {
                m_activeSotaStep = &m_sotaStepResetMachine;
                m_inSotaStateMachines.push_back("Controller");  // Controller SM shall be also considered in this list
            }
        }
    }
    break;

    case EV_SMM_CONTINUE_UPDATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        LOG_INFO() << "SMM about to start ContinueUpdate procedure...";

        setSmState(m_controllerName, ecucfg::CONTINUEUPDATE);
    }
    break;

    case EV_EH_UPDATE_TIMEOUT:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_updateActive = false;
        m_inSotaStateMachines.clear();
    }
    break;

#ifdef __CTC__
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION It is not possible to enter default case due to the initial switch check calling this method.
#pragma CTC                                                                                     SKIP
#endif
    }
#ifdef __CTC__
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
}

void CStateMachineManagerProject::handleEventFGFail(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }

    const std::shared_ptr<CStateMachine>& stateMachine{getStateMachineContainingRequest(f_data)};
    if (stateMachine)
    {
        stateMachine->handleRequestResponse(f_data, false);
    }
    else
    {
        LOG_DEBUG() << "No state machine was found for " << quote(f_data);
    }
}

void CStateMachineManagerProject::handleEventStateMachineService(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }
    std::shared_ptr<CStateMachine>    controllerMachine{};
    std::shared_ptr<CTransitionTable> controllerTransitionTable{};
    // Only controller can initiate start or stop requests for agents
    if (getStateMachine(controllerMachine, controllerTransitionTable, m_controllerName))
    {
        // Call method only if we have requests that are waiting a response
        if (!controllerMachine->isRequestsEmpty())
        {
            controllerMachine->handleRequestResponse(f_data, true);

            // At the moment for stopping agents, the order is wrong. This is a fix until the proper defined autosar
            // order of stopping an agent will be done
            if (dataParts[1U] == ecucfg::STOP)
            {
                notifyTriggerOutSM(dataParts[0U], false);
            }
            if (!controllerMachine->isSyncWaiting() && !controllerMachine->isSleepWaiting())
            {
                controllerMachine->processRequests();
            }
            else
            {
                LOG_DEBUG() << "SYNC waiting or there are no other requests to process.";
            }
            
            std::shared_ptr<CStateMachine>    agentMachine{};
            std::shared_ptr<CTransitionTable> agentTransitionTable{};
            if (getStateMachine(agentMachine, agentTransitionTable, dataParts[0U]))
            {
                if (!agentMachine->isSyncWaiting() && !agentMachine->isSleepWaiting())
                {
                    agentMachine->processRequests();
                }
                else
                {
                    LOG_DEBUG() << "SYNC waiting or there are no other requests to process.";
                }
            }
            else
            {
                LOG_DEBUG() << "No agent state machine was found for " << quote(f_data);
            }
        }
    }
    else
    {
        LOG_DEBUG() << "No controller state machine was found for " << quote(f_data);
    }
}

void CStateMachineManagerProject::handleEventSuccess(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }

    const std::shared_ptr<CStateMachine>& stateMachine{getStateMachineContainingRequest(f_data)};
    if (stateMachine)
    {
        // Call method only if we have requests that are waiting a response
        if (!stateMachine->isRequestsEmpty())
        {
            stateMachine->handleRequestResponse(f_data, true);
            // Reset sleep waiting flag
            if (dataParts[0U] == ecucfg::SLEEP)
            {
                stateMachine->setSleep(false);
            }
            if (!stateMachine->isSyncWaiting() && !stateMachine->isSleepWaiting())
            {
                stateMachine->processRequests();
            }
            else
            {
                if (stateMachine->isRequestsEmpty())
                {
                    notifyTriggerOutSM(stateMachine->getName(), false);
                }
                LOG_DEBUG() << "SYNC waiting or there are no other requests to process.";
            }
        }
    }
    else
    {
        LOG_DEBUG() << "No state machine was found for " << quote(f_data);
    }
}

void CStateMachineManagerProject::handleEventSetSMState(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }

    setSmState(dataParts[0U], dataParts[1U]);
}

bool CStateMachineManagerProject::getStateMachines(Vector<String>& f_stateMachines, const Vector<String>& f_fgs)
{
    f_stateMachines.clear();

    for (const String& fg : f_fgs)
    {
        auto it{m_fg2stateMachine.find(fg)};
        if (it == m_fg2stateMachine.end())
        {
            LOG_WARN() << "No state machine found for function group " << quote(fg);
            return false;
        }

        // ignore duplicates
        bool duplicate{false};
        for (const auto& sm : f_stateMachines)
        {
            if (sm == it->second)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        // Check if state machine exists.
        auto stateMachine_it{m_stateMachines.find(it->second)};
        if (stateMachine_it == m_stateMachines.end())
        {
            LOG_ERROR() << "Requested state machine not found: " << it->second;
            return false;
        }
        if (stateMachine_it->second.first->getType() == EStateMachineType::controller)
        {
            LOG_ERROR() << "Controller cannot be part of an update.";
            return false;
        }

        f_stateMachines.push_back(it->second);
    }

    return true;
}

bool CStateMachineManagerProject::reloadConfiguration()
{
    if (m_ecucfg.reloadEcuCfg())
    {
        initStateMachines();
        initFgMap();
        return true;
    }
    return false;
}

void CStateMachineManagerProject::notifyTriggerOutSM(const String& f_stateMachineName, bool f_inTransition)
{
    std::shared_ptr<CStateMachine>    stateMachine{};
    std::shared_ptr<CTransitionTable> transitionTable{};
    if (getStateMachine(stateMachine, transitionTable, f_stateMachineName))
    {
        if (f_inTransition)
        {
            m_eh.acceptEvent(EV_EH_SM_STATE_NOTIFICATION,
                             stateMachine->getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::INTRANSITION);
        }
        else
        {
            m_eh.acceptEvent(EV_EH_SM_STATE_NOTIFICATION, stateMachine->getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                                              stateMachine->getCurrentState());
        }
    }
}

void CStateMachineManagerProject::removeStateMachines(const Vector<String>& f_stateMachines)
{
    for (const auto& stateMachine : f_stateMachines)
    {
        if (0U == m_stateMachines.erase(stateMachine))
        {
            LOG_WARN() << "Could not remove state machine \"" << stateMachine << "\": does not exist.";
        }
    }
}

const String& CStateMachineManagerProject::getControllerName() const
{
    return m_controllerName;
}

bool CStateMachineManagerProject::isRejectingErrorRecoveryDuringUpdate(const String& f_stateMachineName)
{
    if (m_activeSotaStep == &m_sotaStepPrepareUpdate || m_activeSotaStep == &m_sotaStepPrepareRollback ||
        m_activeSotaStep == &m_sotaStepVerifyUpdate || m_activeSotaStep == &m_sotaStepResetMachine)
    {
        if (m_activeSotaStep->isStateMachineInAffectedList(f_stateMachineName))
        {
            return true;
        }
    }
    return false;
}

void CStateMachineManagerProject::handleEventExecError(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }

    auto affectedFG{dataParts[0U]};
    auto errorCode{dataParts[1U]};
    LOG_WARN() << affectedFG << ":" << errorCode;

    const std::shared_ptr<CStateMachine>& stateMachine{getImpactedStateMachine(affectedFG)};
    if (stateMachine)
    {
        if (isRejectingErrorRecoveryDuringUpdate(stateMachine->getName()))
        {
            LOG_WARN() << "Ignored recovery action for " << stateMachine->getName()
                       << " because it is currently in update";
            return;
        }

        stateMachine->handleRequestResponse(f_data, false);
        stateMachine->setErrorRecoveryOngoing(true);
        const std::shared_ptr<CTransitionTable>& transitionTable{
            getTransitionTableFromStateMachineName(stateMachine->getName())};
        if (transitionTable)
        {
            String nextState{};
            if (transitionTable->getErrorNextState(errorCode, nextState))
            {
                stateMachine->setAffectedFG(affectedFG);
                stateMachine->setCurrentTrigger(errorCode);
                stateMachine->setNextState(nextState);
                stateMachine->enqueueActionItems(transitionTable->getActionItemList(m_ecucfg, nextState));
                stateMachine->processRequests();
            }
        }
        else
        {
            LOG_DEBUG() << "Transition table is null.";
        }
    }
    else
    {
        LOG_ERROR() << "No impacted StateMachine found for given FunctionGroup " << affectedFG;
        stopSendingAliveTokenResponse();
        // Sending response back due to error case.
        m_eh.acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED,
                         affectedFG + FUNCTION_GROUP_STATE_ADD_DELIMITER + errorCode);
    }
}

void CStateMachineManagerProject::handleRecoveryForActionItemTimeout(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field: " << quote(f_data);
        return;
    }

    auto stateMachineName{dataParts[0U]};
    auto nextStateForANY{dataParts[1U]};
    LOG_WARN() << "Starting internal recovery due to timeout elapsed...";

    std::shared_ptr<CStateMachine> stateMachine{};
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
    std::shared_ptr<CTransitionTable> transitionTable{};

    if (getStateMachine(stateMachine, transitionTable, stateMachineName))
    {
        if (m_activeSotaStep != nullptr)
        {
            LOG_WARN() << "Ignored recovery action for " << stateMachine->getName()
                       << " because update is currently active";
            return;
        }
        stateMachine->setTimeoutExceeded(true);
        if (stateMachine->isInternalRecoveryStarted())
        {
            LOG_WARN() << "The internal recovery has failed";
            return;
        }
        stateMachine->setInternalRecoveryStarted(true);
        stateMachine->clearRequests();
        stateMachine->setCurrentTrigger(ecucfg::ANY);
        stateMachine->setNextState(nextStateForANY);
        stateMachine->setTimeoutValue(transitionTable->getActionItemListTimeout(m_ecucfg, nextStateForANY));
        stateMachine->enqueueActionItems(transitionTable->getActionItemList(m_ecucfg, nextStateForANY));
        stateMachine->processRequests();
    }
    else
    {
        LOG_DEBUG() << "State machine is null.";
    }
}

void CStateMachineManagerProject::handleEventNetworkChange(const String& f_data)
{
    auto dataParts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (MIN_SPLIT_SIZE != dataParts.size())
    {
        LOG_ERROR() << "Invalid data field!";
        return;
    }

    auto nmConfig{m_ecucfg.getNmConfig()};
    if (!nmConfig)
    {
        LOG_ERROR() << "getNmConfig returned nullptr!";
        return;
    }
    String networkHandle{nmConfig->getNetworkHandleByInstanceId(dataParts[0U])};
    auto   stateMachines{nmConfig->getStateMachinesByNetworkHandle(networkHandle)};
    // Only continue if the affected state machines or the controller are not involved in any update process stage
    // Otherwise no action will be taken
    for (const String& stateMachineName : stateMachines)
    {

        if (m_inSotaStateMachines.end() ==
            std::find(m_inSotaStateMachines.begin(), m_inSotaStateMachines.end(), stateMachineName))
        {
            String trigger{};
            if (dataParts[1U] == ecucfg::KFULLCOM)
            {
                trigger = networkHandle + ecucfg::ACTION_ITEM_STATE_DELIMITER + ecucfg::FULLCOM;
            }
            else if (dataParts[1U] == ecucfg::KNOCOM)
            {
                trigger = networkHandle + ecucfg::ACTION_ITEM_STATE_DELIMITER + ecucfg::NOCOM;
            }

            if (!trigger.empty())
            {
                setSmState(stateMachineName, trigger);
            }
        }
        LOG_DEBUG() << "State Machine: " << stateMachineName
                    << " is involved in the current SOTA, state change request will not be processed"; /** \note Log
                                                                                                          used for BT */
    }
}

void CStateMachineManagerProject::updateSotaStateMachineList(const String& f_data)
{
    Vector<String> newSotaStateMachines{};
    if (getStateMachines(newSotaStateMachines, SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER)))
    {
        m_inSotaStateMachines.insert(m_inSotaStateMachines.cend(), newSotaStateMachines.begin(),
                                     newSotaStateMachines.end());
    }
}

bool CStateMachineManagerProject::IsShutdownOrRestartTrigger(const std::shared_ptr<CStateMachine> f_stateMachine,
                                                             const Vector<String>&                f_actionItems)
{
    // Only the Controller can trigger a shutdown or restart.
    if (f_stateMachine->getType() != EStateMachineType::controller)
    {
        return false;
    }

    // Check if any of the action items triggers MachineFG/Shutdown or MachineFG/Restart.
    for (const auto& actionItem : f_actionItems)
    {
        if (actionItem == String{"MachineFG/Shutdown"})
        {
            return true;
        }
        if (actionItem == String{"MachineFG/Restart"})
        {
            return true;
        }
    }

    return false;
}

bool CStateMachineManagerProject::GetStateMachine(String&                                   f_stateMachineName,
                                                  const ecucfg::StateMachineActionItemList& f_actionItemList)
{
    // Affected state consists of <state machine name>/<state>. We extract the first part.
    size_t idx{f_actionItemList.m_affectedState.find('/')};
    if (idx == std::string::npos)
    {
        LOG_WARN() << "Affected state in action item list does not contain '/': " << f_actionItemList.m_affectedState;
        return false;
    }
    f_stateMachineName = f_actionItemList.m_affectedState.substr(0U, idx);
    return true;
}

bool CStateMachineManagerProject::GetFunctionGroup(String& f_functionGroupName, const String& f_actionItem)
{
    // Action item consists of <function group name>/<state>. We extract the first part.
    size_t idx{f_actionItem.find('/')};
    if (idx == std::string::npos)
    {
        // No warning, since some action items do not contain '/' (e.g. "SYNC")
        return false;
    }
    f_functionGroupName = f_actionItem.substr(0U, idx);
    return true;
}

void CStateMachineManagerProject::stopSendingAliveTokenResponse()
{
    LOG_ERROR() << "Stop sending event EV_SH_ALIVE_TOKEN_RESPONSE, since SMM entered in an unrecoverable state.";

    m_sendAliveTokenResponse = false;
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
