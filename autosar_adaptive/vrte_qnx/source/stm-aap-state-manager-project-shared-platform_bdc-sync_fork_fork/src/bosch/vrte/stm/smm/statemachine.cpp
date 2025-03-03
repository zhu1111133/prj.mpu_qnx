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
/// @file      src/bosch/vrte/stm/smm/statemachine.cpp
/// @brief     State Machine source file
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SMM
#include "bosch/vrte/stm/smm/statemachine.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"

// eh
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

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
    , m_sleep_thread("StateMachineSleep_Ref")
    , m_actionItemTimeout("StateMachineTimeout_Ref")
{
    if (f_config.m_stmStateMachineFunctionality_Type == ecucfg::CONTROLLER)
    {
        m_type = EStateMachineType::controller;
    }
    else
    {
        m_type = EStateMachineType::agent;
    }

    for (auto transition : f_config.m_lookUpTable)
    {
        if (transition.m_stmTriggerEventName == ecucfg::ANY)
        {
            m_nextStateForANY = transition.m_nextState;
            break;
        }
    }
}

void CStateMachine::enqueueActionItems(const Vector<String>& f_actionItems)
{
    for (const auto& reference : f_actionItems)
    {

        if (reference == ecucfg::SYNC && !m_requests.empty())
        {
            addRequest({reference, RequestType::kSyncPoint});
            continue;
        }
        auto actionItemSplit{SplitString(reference, ecucfg::ACTION_ITEM_STATE_DELIMITER)};
        if (SPLIT_STRING_EXPECTED_VALUE == actionItemSplit.size())
        {
            if (actionItemSplit[0U] == ecucfg::SLEEP)
            {
                addRequest({actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + actionItemSplit[1U],
                            RequestType::kSleep});
            }
            else
            {
                addRequest({actionItemSplit[0U] + FUNCTION_GROUP_STATE_ADD_DELIMITER + actionItemSplit[1U],
                            RequestType::kFunctionGroupStateChange});
            }
        }
    }
}

void CStateMachine::processRequests()
{
    if (m_requests.empty())
    {
        return;
    }

    LOG_DEBUG() << "Processing requests for " << m_stateMachineName << " - " << m_currentState << " - "
                << m_currentTrigger << " - " << m_nextState;
    if (!m_actionItemTimeout.isRunning())
    {
        m_timeoutExceeded = false;
        m_actionItemTimeout.start(std::chrono::milliseconds(m_timeoutValue), [this]() {
            LOG_DEBUG() << "Timeout has exceeded. Going into internal recovery!";
            m_eh.acceptEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                             String(m_stateMachineName) + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
            m_eh.acceptEvent(EV_EH_TIMEOUT_ELAPSED_RECOVERY,
                             m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_nextStateForANY);
        });
    }
    std::lock_guard<std::mutex> lock{m_requestsMutex};
    for (auto& request : m_requests)
    {
        if (request.second == RequestType::kSyncPoint)
        {
            m_syncWaiting = true;
            return;
        }

        auto splitData{SplitString(request.first, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
        if (SPLIT_STRING_EXPECTED_VALUE != splitData.size())
        {
            LOG_ERROR() << "Invalid data: " << quote(request.first);
            return;
        }

        if (request.second == RequestType::kSleep)
        {
            m_sleepWaiting = true;
            uint32_t sleepDurationInt{};
            if (ToUint32(splitData[1U], sleepDurationInt))
            {
                std::chrono::milliseconds timeout{
                    std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::seconds(sleepDurationInt))};
                m_sleep_thread.abort();            // make sure timeout thread is not accessing the variable
                m_requestAtSleep = request.first;  // then update the variable
                m_sleep_thread.start(timeout, [this]() { m_eh.acceptEvent(EV_EH_SLEEP_SUCCESS, m_requestAtSleep); });
            }
            return;
        }

        if (splitData[1U] == ecucfg::START || splitData[1U] == ecucfg::STOP)
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, request.first);
        }
        else if (splitData[1U] == ecucfg::FULLCOM || splitData[1U] == ecucfg::NOCOM)
        {
            // Construct the event that will be sent to network state interface plugin in the form of
            // <service_instance_ID;network_state>
            String event{String(std::to_string(m_configStorage->getInstanceIdByNetworkHandle(splitData[0U]))) +
                         FUNCTION_GROUP_STATE_ADD_DELIMITER +
                         String(splitData[1U] == ecucfg::FULLCOM ? ecucfg::KFULLCOM : ecucfg::KNOCOM)};
            // Update request data, this will help process the response from network state interface plugin
            request.first = event;
            m_eh.acceptEvent(EV_NM_SET_NMH_STATE, event);
        }
        else if (request.first != "MachineFG;Startup")
        {
            m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({splitData[0U]}, splitData[1U]));
        }
        else
        {
            ;  // do nothing
        }
    }
}

void CStateMachine::handleRequestResponse(const String& f_response, bool f_status)
{
    LOG_DEBUG() << "Received transition response to " << quote(f_response) << " request in state " << m_currentState;
    if (f_status)
    {
        removeRequest(f_response);

        // we removed all successful requests, now SYNC is on the first position, this means that we waited for all
        // requests to finish and now we can set flag to false and continue processing the next requests.
        if (!m_requests.empty() && m_requests.front().first == ecucfg::SYNC)
        {
            removeConsecutiveSyncs();

            m_syncWaiting = false;
        }
        // if at this point we don't have any other requests to process, this means that we can send success event to
        // SMS
        if (m_requests.empty())
        {
            if ((!m_controllerInitialized) && (m_type == EStateMachineType::controller))
            {
                handleInitStateForController();
            }
            else
            {
                if (!m_timeoutExceeded)
                {
                    // if the internal recovery that failed before gets here, reset the flag, otherwise if it fails, it
                    // will still be on true and not reach this part
                    m_internalRecoveryStarted = false;
                    sendSuccessEventToSMS();
                }
            }
        }
    }
    else
    {
        handleFailedTransition(f_response);
    }
}

void CStateMachine::handleInitStateForController()
{
    m_controllerInitialized = true;
    m_currentState          = m_nextState;
    successProcessingRequestsDbgMsg();
    m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                     String(m_stateMachineName) + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START);
    m_eh.acceptEvent(EV_SMM_SM_STARTUP_FINISHED);
    m_actionItemTimeout.abort();
    m_eh.acceptEvent(EV_EH_SM_STATE_NOTIFICATION,
                     m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentState);
}

void CStateMachine::removeRequest(const String& f_response)
{
    auto it{m_requests.begin()};
    while (it != m_requests.end() && it->first != ecucfg::SYNC)
    {
        if (it->first == f_response)
        {
            std::lock_guard<std::mutex> lock{m_requestsMutex};
            // coverity[autosar_cpp14_a23_0_1_violation:FALSE] #54112: 'it' is explicitly cast to const_iterator.
            it = m_requests.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void CStateMachine::removeConsecutiveSyncs()
{
    auto it{m_requests.begin()};
    while (it != m_requests.end() && it->first == ecucfg::SYNC)
    {
        LOG_DEBUG() << "Remove SYNC in state " << m_currentState;
        std::lock_guard<std::mutex> lock{m_requestsMutex};
        // coverity[autosar_cpp14_a23_0_1_violation:FALSE] #54112: 'it' is explicitly cast to const_iterator.
        it = m_requests.erase(it);
    }
}

void CStateMachine::sendSuccessEventToSMS()
{
    m_currentState = m_nextState;
    successProcessingRequestsDbgMsg();
    m_actionItemTimeout.abort();
    if (m_errorRecoveryOngoing)
    {
        // We are in a recovery state.
        m_eh.acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS,
                         m_affectedFG + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
        m_errorRecoveryOngoing = false;
        LOG_DEBUG() << "Switching ErrorRecoveryOngoing back to false.";
    }
    else
    {

        m_eh.acceptEvent(EV_EH_SET_SM_STATE_SUCCESS,
                         m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
        m_eh.acceptEvent(EV_EH_SM_STATE_NOTIFICATION,
                         m_stateMachineName + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentState);
    }
}

/// @brief Log the send success event to SMS.
void CStateMachine::successProcessingRequestsDbgMsg() const
{
    LOG_DEBUG() << "Success processing requests for " << m_stateMachineName << " - " << m_currentState << " - "
                << m_currentTrigger;
}

void CStateMachine::handleFailedTransition(const String& f_response)
{
    std::lock_guard<std::mutex> lock{m_requestsMutex};
    m_requests.clear();
    m_syncWaiting = false;
    LOG_DEBUG() << "Transition failed for: " << f_response;
    m_actionItemTimeout.abort();

    if (m_errorRecoveryOngoing)
    {
        // We are in a recovery state.
        m_eh.acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED,
                         m_affectedFG + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
        m_errorRecoveryOngoing = false;
        LOG_DEBUG() << "Switching ErrorRecoveryOngoing back to false.";
    }
    else
    {
        m_eh.acceptEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                         String(m_stateMachineName) + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
    }
}

void CStateMachine::setCurrentTrigger(const String& f_currentTrigger)
{
    m_currentTrigger = f_currentTrigger;
}

void CStateMachine::setStateMachineFGList(Set<String> f_stateMachineFGList)
{
    m_stateMachineFGList = f_stateMachineFGList;
}

void CStateMachine::setNextState(const String& f_nextState)
{
    m_nextState = f_nextState;
}

void CStateMachine::setType(EStateMachineType f_type)
{
    m_type = f_type;
}

void CStateMachine::setAffectedFG(const String f_affectedFG)
{
    m_affectedFG = f_affectedFG;
}

void CStateMachine::setErrorRecoveryOngoing(bool f_recovery)
{
    LOG_DEBUG() << "ErrorRecoveryOngoing is set on " << f_recovery << " for state machine " << m_stateMachineName;
    m_errorRecoveryOngoing = f_recovery;
}

void CStateMachine::setRunning(bool f_running)
{
    LOG_DEBUG() << "State Machine: " << m_stateMachineName << " set status to "
                << (f_running == true ? "true" : "false");
    m_running = f_running;
}

void CStateMachine::addRequest(const RequestAndStatePair& f_request)
{
    LOG_DEBUG() << "State Machine: " << m_stateMachineName << " - addRequest (" << f_request.first << ")";
    std::lock_guard<std::mutex> lock{m_requestsMutex};
    m_requests.push_back(f_request);
}

const Vector<RequestAndStatePair>& CStateMachine::getRequests() const
{
    return m_requests;
}

const String& CStateMachine::getName() const
{
    return m_stateMachineName;
}

const Set<String>& CStateMachine::getStateMachineFGList() const
{
    return m_stateMachineFGList;
}

const String& CStateMachine::getInitState() const
{
    return m_initState;
}

const String& CStateMachine::getFinalState() const
{
    return m_finalState;
}

const String& CStateMachine::getCurrentState() const
{
    return m_currentState;
}

void CStateMachine::setCurrentState(const String& f_currentState)
{
    m_currentState = f_currentState;
}

EStateMachineType CStateMachine::getType() const
{
    return m_type;
}

bool CStateMachine::isRunning() const
{
    if (m_running == true)
    {
        LOG_DEBUG() << "State Machine: " << m_stateMachineName << " isRunning returned true";
    }
    else
    {
        LOG_DEBUG() << "State Machine: " << m_stateMachineName << " isRunning returned false";
    }
    return m_running;
}

void CStateMachine::stopCurrentRequest()
{
    std::lock_guard<std::mutex> lock{m_requestsMutex};
    m_requests.clear();
    m_sleep_thread.abort();
    m_actionItemTimeout.abort();
    m_sleepWaiting   = false;
    m_syncWaiting    = false;
    m_requestAtSleep = "";
    LOG_DEBUG() << "The request is getting canceled. Sending the event...";
    m_eh.acceptEvent(EV_EH_SET_SM_STATE_CANCELED,
                     String(m_stateMachineName) + FUNCTION_GROUP_STATE_ADD_DELIMITER + m_currentTrigger);
}

bool CStateMachine::isRequestsEmpty() const
{
    return m_requests.empty();
}

bool CStateMachine::isErrorRecoveryOngoing() const
{
    return m_errorRecoveryOngoing;
}

bool CStateMachine::isSyncWaiting() const
{
    return m_syncWaiting;
}

const String& CStateMachine::getPrepareUpdateState() const
{
    return m_prepareUpdateState;
}

const String& CStateMachine::getPrepareRollbackState() const
{
    return m_prepareRollbackState;
}

const String& CStateMachine::getVerifyUpdateState() const
{
    return m_verifyUpdateState;
}

const String& CStateMachine::getRestartState() const
{
    return m_restartState;
}

const String& CStateMachine::getContinueUpdate() const
{
    return m_continueUpdateState;
}

const String& CStateMachine::getAfterUpdateState() const
{
    return m_afterUpdateState;
}

bool CStateMachine::isSleepWaiting() const
{
    return m_sleepWaiting;
}

void CStateMachine::setSleep(bool f_sleep)
{
    m_sleepWaiting = f_sleep;
}

void CStateMachine::setTimeoutExceeded(bool f_timeoutExceeded)
{
    m_timeoutExceeded = f_timeoutExceeded;
}

void CStateMachine::clearRequests()
{
    std::lock_guard<std::mutex> lock{m_requestsMutex};
    m_requests.clear();
}

void CStateMachine::setTimeoutValue(std::chrono::milliseconds f_timeoutValue)
{
    m_timeoutValue = f_timeoutValue;
}

void CStateMachine::setInternalRecoveryStarted(bool f_internalRecoveryStarted)
{
    m_internalRecoveryStarted = f_internalRecoveryStarted;
}

bool CStateMachine::isInternalRecoveryStarted() const
{
    return m_internalRecoveryStarted;
}

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
