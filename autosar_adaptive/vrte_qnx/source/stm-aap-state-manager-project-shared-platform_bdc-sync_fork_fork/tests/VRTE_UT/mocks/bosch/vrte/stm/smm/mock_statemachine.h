// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/smm/mock_statemachine.h
/// @brief     Mock implementation of StateMachine
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef MOCK_STATEMACHINE_H_INCLUDED
#define MOCK_STATEMACHINE_H_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/smm/statemachine.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

/// @brief: Mock implementation of StateMachineServiceSkelImpl
class Mock_StateMachine
{
public:
    MOCK_METHOD1(enqueueActionItems, void(const Vector<String>&));
    MOCK_METHOD0(processRequests, void());
    MOCK_METHOD2(handleRequestResponse, void(const String&, bool));
    MOCK_METHOD1(setCurrentTrigger, void(const String&));
    MOCK_METHOD1(setNextState, void(const String&));
    MOCK_METHOD1(setAffectedFG, void(const String));
    MOCK_METHOD1(setCurrentState, void(const String&));
    MOCK_METHOD1(setType, void(EStateMachineType));
    MOCK_METHOD1(setRunning, void(bool));
    MOCK_METHOD1(setSleep, void(bool));
    MOCK_METHOD1(setInternalRecoveryStarted, void(bool));
    MOCK_METHOD1(setTimeoutExceeded, void(bool));
    MOCK_METHOD1(setErrorRecoveryOngoing, void(bool));
    MOCK_METHOD1(addRequest, void(const RequestAndStatePair&));
    MOCK_METHOD0(getRequests, const Vector<RequestAndStatePair>&());
    MOCK_METHOD0(getInitState, const String&());
    MOCK_METHOD0(getFinalState, const String&());
    MOCK_METHOD0(getCurrentState, const String&());
    MOCK_METHOD0(getType, EStateMachineType());
    MOCK_METHOD0(isRunning, bool());
    MOCK_METHOD0(isInternalRecoveryStarted, bool());
    MOCK_METHOD0(isErrorRecoveryOngoing, bool());
    MOCK_METHOD0(isRequestsEmpty, bool());
    MOCK_METHOD0(isSyncWaiting, bool());
    MOCK_METHOD0(isSleepWaiting, bool());
    MOCK_METHOD0(clearRequests, void());
    MOCK_METHOD0(stopCurrentRequest, void());
    MOCK_CONST_METHOD0(getPrepareUpdateState, const String&());
    MOCK_CONST_METHOD0(getPrepareRollbackState, const String&());
    MOCK_CONST_METHOD0(getVerifyUpdateState, const String&());
    MOCK_CONST_METHOD0(getRestartState, const String&());
    MOCK_CONST_METHOD0(getContinueUpdate, const String&());
    MOCK_CONST_METHOD0(getAfterUpdateState, const String&());
    MOCK_METHOD1(setStateMachineFGList, void(Set<String>));
    MOCK_METHOD0(getStateMachineFGList, const Set<String>&());
    MOCK_CONST_METHOD0(getName, const String&());
    MOCK_METHOD1(setTimeoutValue, void(std::chrono::milliseconds));
};

Mock_StateMachine* g_mockStateMachine = nullptr;

CStateMachine::CStateMachine(eh::CIEventHandler&                f_eh,
                             const ecucfg::StateMachineInfo&    f_config,
                             std::shared_ptr<ecucfg::CNMConfig> f_nmConfig)
    : m_eh(f_eh)
    , m_configStorage(f_nmConfig)
    , m_initState(f_config.m_stmStateMachineInitialMode)
    , m_finalState(f_config.m_stmStateMachineFinalMode)
    , m_currentState(f_config.m_stmStateMachineInitialMode)
    , m_stateMachineName(f_config.m_stateMachineName)
    , m_type(EStateMachineType::unknown)
    , m_prepareUpdateState(f_config.m_stmStateMachinePrepareUpdate)
    , m_prepareRollbackState(f_config.m_stmStateMachinePrepareRollback)
    , m_verifyUpdateState(f_config.m_stmStateMachineVerifyUpdate)
    , m_restartState(f_config.m_stmStateMachineRestartState)
    , m_continueUpdateState(f_config.m_stmStateMachineContinueUpdate)
    , m_afterUpdateState(f_config.m_stmStateMachineAfterUpdate)
    , m_sleep_thread("StateMachineSleep_Ref", "StateMachineSleep")
    , m_actionItemTimeout("StateMachineTimeout_Ref", "StateMachineTimeout")
{
}

void CStateMachine::enqueueActionItems(const Vector<String>& f_actionItems)
{
    g_mockStateMachine->enqueueActionItems(f_actionItems);
}

void CStateMachine::processRequests()
{
    g_mockStateMachine->processRequests();
}

void CStateMachine::handleRequestResponse(const String& f_response, bool f_status)
{
    g_mockStateMachine->handleRequestResponse(f_response, f_status);
}

void CStateMachine::setCurrentTrigger(const String& f_currentTrigger)
{
    g_mockStateMachine->setCurrentTrigger(f_currentTrigger);
}

void CStateMachine::setNextState(const String& f_nextState)
{
    g_mockStateMachine->setNextState(f_nextState);
}

void CStateMachine::setErrorRecoveryOngoing(bool f_errorRecoveryOngoing)
{
    g_mockStateMachine->setErrorRecoveryOngoing(f_errorRecoveryOngoing);
}

void CStateMachine::setType(EStateMachineType f_type)
{
    g_mockStateMachine->setType(f_type);
}

void CStateMachine::setRunning(bool f_running)
{
    g_mockStateMachine->setRunning(f_running);
}

void CStateMachine::setSleep(bool f_sleep)
{
    g_mockStateMachine->setSleep(f_sleep);
}

void CStateMachine::setTimeoutExceeded(bool f_timeoutExceeded)
{
    g_mockStateMachine->setTimeoutExceeded(f_timeoutExceeded);
}

void CStateMachine::setAffectedFG(const String f_affectedFG)
{
    g_mockStateMachine->setAffectedFG(f_affectedFG);
}

void CStateMachine::setCurrentState(const String& f_currentState)
{
    g_mockStateMachine->setCurrentState(f_currentState);
}

void CStateMachine::addRequest(const RequestAndStatePair& f_request)
{
    g_mockStateMachine->addRequest(f_request);
}

const Vector<RequestAndStatePair>& CStateMachine::getRequests() const
{
    return g_mockStateMachine->getRequests();
}

const String& CStateMachine::getInitState() const
{
    return g_mockStateMachine->getInitState();
}

const String& CStateMachine::getFinalState() const
{
    return g_mockStateMachine->getFinalState();
}

const String& CStateMachine::getCurrentState() const
{
    return g_mockStateMachine->getCurrentState();
}

EStateMachineType CStateMachine::getType() const
{
    return g_mockStateMachine->getType();
}

bool CStateMachine::isRunning() const
{
    return g_mockStateMachine->isRunning();
}

bool CStateMachine::isErrorRecoveryOngoing() const
{
    return g_mockStateMachine->isErrorRecoveryOngoing();
}

bool CStateMachine::isRequestsEmpty() const
{
    return g_mockStateMachine->isRequestsEmpty();
}

bool CStateMachine::isSyncWaiting() const
{
    return g_mockStateMachine->isSyncWaiting();
}

bool CStateMachine::isInternalRecoveryStarted() const
{
    return g_mockStateMachine->isInternalRecoveryStarted();
}

bool CStateMachine::isSleepWaiting() const
{
    return g_mockStateMachine->isSleepWaiting();
}

void CStateMachine::stopCurrentRequest()
{
    g_mockStateMachine->stopCurrentRequest();
}

const String& CStateMachine::getPrepareUpdateState() const
{
    return g_mockStateMachine->getPrepareUpdateState();
}

const String& CStateMachine::getPrepareRollbackState() const
{
    return g_mockStateMachine->getPrepareRollbackState();
}

const String& CStateMachine::getVerifyUpdateState() const
{
    return g_mockStateMachine->getVerifyUpdateState();
}

const String& CStateMachine::getRestartState() const
{
    return g_mockStateMachine->getRestartState();
}

const String& CStateMachine::getContinueUpdate() const
{
    return g_mockStateMachine->getContinueUpdate();
}

const String& CStateMachine::getAfterUpdateState() const
{
    return g_mockStateMachine->getAfterUpdateState();
}

void CStateMachine::setStateMachineFGList(Set<String> f_list)
{
    g_mockStateMachine->setStateMachineFGList(f_list);
}

const Set<String>& CStateMachine::getStateMachineFGList() const
{
    return g_mockStateMachine->getStateMachineFGList();
}

const String& CStateMachine::getName() const
{
    return g_mockStateMachine->getName();
}

void CStateMachine::clearRequests()
{
    g_mockStateMachine->clearRequests();
}

void CStateMachine::setTimeoutValue(std::chrono::milliseconds f_timeoutValue)
{
    g_mockStateMachine->setTimeoutValue(f_timeoutValue);
}

void CStateMachine::setInternalRecoveryStarted(bool f_internalRecoveryStarted)
{
    g_mockStateMachine->setInternalRecoveryStarted(f_internalRecoveryStarted);
}

CREATE_MOCK_INSTANCE(Mock_StateMachine, g_mockStateMachine);

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif
