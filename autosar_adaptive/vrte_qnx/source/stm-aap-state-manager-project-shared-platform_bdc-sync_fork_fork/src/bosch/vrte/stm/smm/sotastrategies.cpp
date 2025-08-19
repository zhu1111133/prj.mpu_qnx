//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/smm/sotastrategies.cpp
/// @brief     SOTA strategy classes implementation
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SMM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eventids.hpp"
#include "bosch/vrte/stm/smm/sotastrategies.hpp"
#include "bosch/vrte/stm/smm/statemachine.hpp"
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#include "bosch/vrte/stm/smm/transitiontable.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

CSotaStrategyBase::CSotaStrategyBase(eh::CIEventHandler&          f_eh,
                                     ecucfg::CIConfigManager&     f_ecucfg,
                                     CStateMachineManagerProject& f_smm)
    : m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_smm(f_smm)
    , m_stateMachines{}
    , m_stateMachineStageDone{}
{
}

bool CSotaStrategyBase::start(const Vector<String>& f_fgs)
{
    if (!m_smm.getStateMachines(m_stateMachines, f_fgs))
    {
        m_stateMachines.clear();
        return false;
    }

    m_stateMachineStageDone.clear();
    m_stateMachineStageDone.resize(m_stateMachines.size());
    for (size_t i{0U}; i < m_stateMachines.size(); ++i)
    {
        m_stateMachineStageDone[i] = false;
    }

    return true;
}

bool CSotaStrategyBase::setStateMachineDone(const String& f_stateMachineName)
{
    bool ret{true};

    for (size_t i{0U}; i < m_stateMachines.size(); ++i)
    {
        if (f_stateMachineName == m_stateMachines[i])
        {
            if (false == m_stateMachineStageDone[i])
            {
                m_stateMachineStageDone[i] = true;
            }
            else
            {
                ret = false;
            }

            break;
        }
    }

    return ret;
}

bool CSotaStrategyBase::areAllStateMachinesDone() const
{
    for (bool done : m_stateMachineStageDone)
    {
        if (!done)
        {
            return false;
        }
    }

    return true;
}

void CSotaStrategyBase::clearAllStateMachinesDone()
{
    for (size_t i{0U}; i < m_stateMachines.size(); ++i)
    {
        m_stateMachineStageDone[i] = false;
    }
}

void CSotaStrategyBase::blockControllerInterface()
{
    m_stage = Stages::BlockControllerInterface;
    m_eh.acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, String(m_smm.getControllerName().c_str()));
}

void CSotaStrategyBase::blockAgentInterfaces()
{
    m_stage = Stages::BlockAgentInterfaces;

    clearAllStateMachinesDone();

    for (size_t i{0U}; i < m_stateMachines.size(); ++i)
    {
        m_eh.acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, m_stateMachines[i]);
    }
}

void CSotaStrategyBase::startAgentInterfaces()
{
    m_stage = Stages::StartAgentInterfaces;

    clearAllStateMachinesDone();

    for (const auto& stateMachineName : m_stateMachines)
    {
        m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                         stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START_AND_BLOCK);
    }
}

void CSotaStrategyBase::requestFinalState()
{
    m_stage = Stages::RequestFinalState;

    clearAllStateMachinesDone();

    for (const auto& stateMachineName : m_stateMachines)
    {
        std::shared_ptr<CStateMachine> stateMachine{};
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
        std::shared_ptr<CTransitionTable> transitionTable{};
        if (m_smm.getStateMachine(stateMachine, transitionTable, stateMachineName))
        {
            stateMachine->setCurrentTrigger("FinalizeTrigger");
            stateMachine->setNextState(stateMachine->getFinalState());
            stateMachine->enqueueActionItems(
                transitionTable->getActionItemList(m_ecucfg, stateMachine->getFinalState()));
            stateMachine->setTimeoutValue(
                transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getFinalState()));
            stateMachine->processRequests();
        }
    }
}

void CSotaStrategyBase::stopAgentInterfaces()
{
    m_stage = Stages::StopAgentInterfaces;

    clearAllStateMachinesDone();

    for (const auto& stateMachineName : m_stateMachines)
    {
        m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, stateMachineName + ';' + ecucfg::STOP);
    }
}

bool CSotaStrategyBase::handleEventUpdateSessionActiveOk(const String& f_stateMachineName)
{
    if (!setStateMachineDone(f_stateMachineName))
    {
        LOG_WARN() << "State machine did not intend to block its interface";
    }

    return areAllStateMachinesDone();
}

bool CSotaStrategyBase::handleEventSetAgentStateSuccess(const String& f_data)
{
    Vector<String> parts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (parts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data: " << f_data;
        return false;
    }

    static_cast<void>(setStateMachineDone(parts[0U]));
    return areAllStateMachinesDone();
}

bool CSotaStrategyBase::handleEventSetAgentStateFailed(const String& f_data)
{
    // Check if one of the state machines in this update step was affected.

    Vector<String> parts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (parts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data: " << f_data;
        return false;
    }

    // Check if one of the state machines in this update step was affected.
    for (const auto& stateMachineName : m_stateMachines)
    {
        if (stateMachineName == parts[0U])
        {
            return true;
        }
    }

    return false;
}

bool CSotaStrategyBase::handleEventSetSmServiceInstanceSuccess(const String& f_data)
{
    Vector<String> parts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (parts.size() != 2U)
    {
        LOG_ERROR() << "Invalid data: " << f_data;
        return false;
    }

    static_cast<void>(setStateMachineDone(parts[0U]));
    return areAllStateMachinesDone();
}

bool CSotaStrategyBase::isStateMachineInAffectedList(const String& f_stateMachineName) const
{
    for (const auto& stateMachineName : m_stateMachines)
    {
        if (stateMachineName == f_stateMachineName)
        {
            return true;
        }
    }
    return false;
}


///// PrepareUpdate

bool CSotaStrategyPrepareUpdate::start(const Vector<String>& f_fgs)
{
    if (!CSotaStrategyBase::start(f_fgs))
    {
        m_eh.acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE);
        return false;
    }

    blockControllerInterface();

    return true;
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
bool CSotaStrategyPrepareUpdate::handleEvent(uint64_t f_event, const String& f_data)
{
    bool updateStepDone{false};

    switch (m_stage)
    {
    case Stages::BlockControllerInterface:
    {
        if ((EV_EH_UPDATE_SESSION_ACTIVE_OK == f_event) && (m_smm.getControllerName() == f_data))
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            blockAgentInterfaces();
        }
    }
    break;

    case Stages::BlockAgentInterfaces:
    {
        if (EV_EH_UPDATE_SESSION_ACTIVE_OK == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventUpdateSessionActiveOk(f_data))
            {
                requestPrepareUpdate();
            }
        }
    }
    break;

    case Stages::RequestPrepareUpdate:
    {
        if (EV_EH_SET_SM_STATE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                requestFinalState();
            }
        }
        else if (EV_EH_SET_SM_STATE_TRANSITION_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    case Stages::RequestFinalState:
    {
        if (EV_EH_SET_SM_STATE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                m_smm.removeStateMachines(m_stateMachines);
                stopAgentInterfaces();
            }
        }
        else if (EV_EH_SET_SM_STATE_TRANSITION_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    case Stages::StopAgentInterfaces:
    {
        if (EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetSmServiceInstanceSuccess(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_UPDATE_SUCCESS);
                updateStepDone = true;
            }
        }
    }
    break;

    default:
        // noop
        break;
    }

    return updateStepDone;
}

void CSotaStrategyPrepareUpdate::requestPrepareUpdate()
{
    m_stage = Stages::RequestPrepareUpdate;

    clearAllStateMachinesDone();

    for (size_t i{0U}; i < m_stateMachines.size(); ++i)
    {
        std::shared_ptr<CStateMachine> stateMachine{};
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
        std::shared_ptr<CTransitionTable> transitionTable{};
        if (m_smm.getStateMachine(stateMachine, transitionTable, m_stateMachines[i]))
        {
            stateMachine->setCurrentTrigger("PrepareUpdateTrigger");
            stateMachine->setNextState(stateMachine->getPrepareUpdateState());
            stateMachine->enqueueActionItems(
                transitionTable->getActionItemList(m_ecucfg, stateMachine->getPrepareUpdateState()));
            stateMachine->setTimeoutValue(
                transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getPrepareUpdateState()));
            stateMachine->processRequests();
        }
    }
}

////// PrepareRollback

bool CSotaStrategyPrepareRollback::start(const Vector<String>& f_fgs)
{
    if (!CSotaStrategyBase::start(f_fgs))
    {
        m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE);
        return false;
    }

    blockControllerInterface();

    return true;
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
bool CSotaStrategyPrepareRollback::handleEvent(uint64_t f_event, const String& f_data)
{
    bool updateStepDone{false};

    switch (m_stage)
    {
    case Stages::BlockControllerInterface:
    {
        if ((EV_EH_UPDATE_SESSION_ACTIVE_OK == f_event) && (m_smm.getControllerName() == f_data))
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            blockAgentInterfaces();
        }
    }
    break;

    case Stages::BlockAgentInterfaces:
    {
        if (EV_EH_UPDATE_SESSION_ACTIVE_OK == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventUpdateSessionActiveOk(f_data))
            {
                requestPrepareRollback();
            }
        }
    }
    break;

    case Stages::RequestPrepareRollback:
    {
        if (EV_EH_SET_SM_STATE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                requestFinalState();
            }
        }
        else if (EV_EH_SET_SM_STATE_TRANSITION_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    case Stages::RequestFinalState:
    {
        if (EV_EH_SET_SM_STATE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                m_smm.removeStateMachines(m_stateMachines);
                stopAgentInterfaces();
            }
        }
        else if (EV_EH_SET_SM_STATE_TRANSITION_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    case Stages::StopAgentInterfaces:
    {
        if (EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetSmServiceInstanceSuccess(f_data))
            {
                m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK_SUCCESS);
                updateStepDone = true;
            }
        }
    }
    break;

    default:
        // noop
        break;
    }

    return updateStepDone;
}

void CSotaStrategyPrepareRollback::requestPrepareRollback()
{
    m_stage = Stages::RequestPrepareRollback;

    clearAllStateMachinesDone();

    for (const auto& stateMachineName : m_stateMachines)
    {
        std::shared_ptr<CStateMachine> stateMachine{};
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
        std::shared_ptr<CTransitionTable> transitionTable{};
        if (m_smm.getStateMachine(stateMachine, transitionTable, stateMachineName))
        {
            stateMachine->setCurrentTrigger("PrepareRollbackTrigger");
            stateMachine->setNextState(stateMachine->getPrepareRollbackState());
            stateMachine->enqueueActionItems(
                transitionTable->getActionItemList(m_ecucfg, stateMachine->getPrepareRollbackState()));
            stateMachine->setTimeoutValue(
                transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getPrepareRollbackState()));
            stateMachine->processRequests();
        }
    }
}

///// VerifyUpdate

bool CSotaStrategyVerifyUpdate::start(const Vector<String>& f_fgs)
{
    if (!m_smm.reloadConfiguration())
    {
        m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
        return false;
    }

    if (!CSotaStrategyBase::start(f_fgs))
    {
        m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
        return false;
    }

    blockControllerInterface();

    return true;
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
bool CSotaStrategyVerifyUpdate::handleEvent(uint64_t f_event, const String& f_data)
{
    bool updateStepDone{false};

    switch (m_stage)
    {
    case Stages::BlockControllerInterface:
    {
        if ((EV_EH_UPDATE_SESSION_ACTIVE_OK == f_event) && (m_smm.getControllerName() == f_data))
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            requestVerifyUpdate();
        }
    }
    break;

    case Stages::RequestVerifyUpdate:
    {
        if (EV_EH_SET_SM_STATE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                startAgentInterfaces();
            }
        }
        else if (EV_EH_SET_SM_STATE_TRANSITION_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    case Stages::StartAgentInterfaces:
    {
        if (EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateSuccess(f_data))
            {
                m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_SUCCESS);
                updateStepDone = true;
            }
        }
        else if (EV_EH_SET_SM_SERVICE_INSTANCE_FAILED == f_event)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            if (handleEventSetAgentStateFailed(f_data))
            {
                m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
                updateStepDone = true;
            }
        }
    }
    break;

    default:
        // noop
        break;
    }

    return updateStepDone;
}

void CSotaStrategyVerifyUpdate::requestVerifyUpdate()
{
    m_stage = Stages::RequestVerifyUpdate;

    clearAllStateMachinesDone();

    for (const auto& stateMachineName : m_stateMachines)
    {
        std::shared_ptr<CStateMachine> stateMachine{};
        // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
        std::shared_ptr<CTransitionTable> transitionTable{};
        if (m_smm.getStateMachine(stateMachine, transitionTable, stateMachineName))
        {
            stateMachine->setCurrentTrigger("VerifyUpdateTrigger");
            stateMachine->setNextState(stateMachine->getVerifyUpdateState());
            stateMachine->enqueueActionItems(
                transitionTable->getActionItemList(m_ecucfg, stateMachine->getVerifyUpdateState()));
            stateMachine->setTimeoutValue(
                transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getVerifyUpdateState()));
            stateMachine->processRequests();
        }
    }
}

//// ResetMachine

bool CSotaStrategyResetMachine::start(const Vector<String>& f_fgs)
{
    LOG_INFO() << "SMM about to start ResetMachine procedure...";

    if (!CSotaStrategyBase::start(f_fgs))
    {
        // AUTOSAR 21-11 considers that a Restart of the Machine must always work, since
        // it is expected that the Agents are stopped, as well as the MachineFG::Restart is called.
        // therefore there is no ErrorCode for the UCM to be sent back in case something goes wrong.
        return false;
    }

    // keep blocking controller to any external request during restarting process
    blockControllerInterface();

    // request SMM to start RestartState in order to proceed with shutdown phase
    requestRestartState();

    return true;
}

bool CSotaStrategyResetMachine::handleEvent(uint64_t /*f_event*/, const String& /*f_data*/)
{
    // Current assumption: during the shutdown phase from the Machine, stopping Agents and transition to MachineFG::Restart
    // should always be possible. Otherwise the Machine would be stuck.
    return true;
}

void CSotaStrategyResetMachine::requestRestartState()
{
    std::shared_ptr<CStateMachine> stateMachine{};
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
    std::shared_ptr<CTransitionTable> transitionTable{};
    if (m_smm.getStateMachine(stateMachine, transitionTable, m_smm.getControllerName()))
    {
        LOG_DEBUG() << "ResetMachineTrigger";
        if (!stateMachine->isRequestsEmpty())
        {
            stateMachine->stopCurrentRequest();
        }
        const String& nextState{stateMachine->getRestartState()};
        stateMachine->setCurrentTrigger("ResetMachineTrigger");
        stateMachine->setNextState(nextState);
        stateMachine->setTimeoutValue(
            transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getRestartState()));
        m_smm.processControllerActionItems(stateMachine, transitionTable, nextState);
        stateMachine->addRequest({ecucfg::SYNC, RequestType::kSyncPoint});
        stateMachine->processRequests();
    }
}

///// StopUpdateSession

bool CSotaStrategyStopUpdateSession::start(const Vector<String>& f_fgs)
{
    if (!CSotaStrategyBase::start(f_fgs))
    {
        m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE);   // TODO this is not correct! Any error in StopUpdateSession is no more relevant to UCM, only exception kRejected in case call is outside an update session
        return false;
    }

    m_eh.acceptEvent(EV_SMM_UPDATE_SESSION_INACTIVE);
    m_eh.acceptEvent(EV_EH_STOP_UPDATE_SUCCESS);

    requestAfterUpdate();

    return true;
}

bool CSotaStrategyStopUpdateSession::handleEvent(uint64_t /*f_event*/, const String& /*f_data*/)
{
    return true;
}

void CSotaStrategyStopUpdateSession::requestAfterUpdate()
{
    std::shared_ptr<CStateMachine> stateMachine{};
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation.
    std::shared_ptr<CTransitionTable> transitionTable{};
    if (m_smm.getStateMachine(stateMachine, transitionTable, m_smm.getControllerName()))
    {
        LOG_DEBUG() << "AfterUpdateTrigger";
        if (!stateMachine->isRequestsEmpty())
        {
            stateMachine->stopCurrentRequest();
        }
        const String& nextState{stateMachine->getAfterUpdateState()};
        stateMachine->setCurrentTrigger("AfterUpdateTrigger");
        stateMachine->setNextState(nextState);
        stateMachine->setTimeoutValue(
            transitionTable->getActionItemListTimeout(m_ecucfg, stateMachine->getAfterUpdateState()));
        m_smm.processControllerActionItems(stateMachine, transitionTable, nextState);
        stateMachine->addRequest({ecucfg::SYNC, RequestType::kSyncPoint});
        stateMachine->processRequests();
    }
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
