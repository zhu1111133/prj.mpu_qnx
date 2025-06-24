//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/smm/statemachine.hpp
/// @brief     State Machine header file
/// @copyright DENSO Corporation 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_STATEMACHINE_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_STATEMACHINE_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/timeout.hpp"
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <cstdint>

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
namespace smm
{

// Enum used for the state machine requests mapping.
enum class RequestType : uint8_t
{
    kFunctionGroupStateChange,
    kAgentRequestChange,
    kSyncPoint,
    kSleep
};

/// Enum for state machine transition table types
enum class EStateMachineType : uint8_t
{
    agent = 0,
    controller,
    unknown
};

using RequestAndStatePair = std::pair<String, RequestType>;

/// @brief State machine class
class CStateMachine
{
public:
    /// @brief CStateMachine constructor
    ///
    /// @param f_eh Event handler reference.
    /// @param f_config  State machine configuration
    /// @param f_nmConfig  Pointer to NM Config
    CStateMachine(eh::CIEventHandler&                f_eh,
                  const ecucfg::StateMachineInfo&    f_config,
                  std::shared_ptr<ecucfg::CNMConfig> f_nmConfig);

    /// @brief CStateMachine destructor
    ~CStateMachine() = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CStateMachine);

    /// @brief Set the next state.
    ///
    /// @param f_nextState The next state value.
    void setNextState(const String& f_nextState);

    /// @brief Set the current trigger.
    ///
    /// @param f_currentTrigger The new current trigger value.
    void setCurrentTrigger(const String& f_currentTrigger);

    /// @brief Get the current trigger for the current state transition request.
    ///
    /// @return f_currentTrigger The current trigger value for the current state transition request
    const String& getCurrentTrigger() const;

    /// @brief Set the type.
    ///
    /// @param f_type The new type value.
    void setType(EStateMachineType f_type);

    /// @brief Set the affected FG when ErrorRecovery starts
    ///
    /// @param f_affectedFG the affected FG.
    void setAffectedFG(const String f_affectedFG);

    /// @brief Get the affected FG during ErrorRecovery
    ///
    /// @return The affected FG
    const String& getAffectedFG() const;

    /// @brief Resets to the value 0 the counter, which is tracing identical consecutive error recovery requests during a recovery phase.
    void resetIdenticalErrorRecoveryRequestCounter();

    /// @brief Increases by 1 the counter, which is tracing identical consecutive error recovery requests during a recovery phase.
    void increaseIdenticalErrorRecoveryRequestCounter();

    /// @brief Get number of identical consecutive 
    ///
    /// @return Get current m_identical_consecutive_error_recoveries_counter value
    const uint16_t& getIdenticalErrorRecoveryRequestCounter() const;

    /// @brief Set the state machine running status.
    ///
    /// @param f_running The new running value.
    void setRunning(bool f_running);

    /// @brief Get the state machine name.
    ///
    /// @return The state machine name.
    const String& getName() const;

    /// @brief Set the status of error recovery.
    ///
    /// @param f_recovery the new errorRecoveryOngoing value.
    void setErrorRecoveryOngoing(bool f_recovery);

    /// @brief Set the status of expected failure flag.
    ///
    /// @param f_state the new expectedFunctionGroupFailureInCaseOfRecovery value.
    void setExpectedFGFailureInCaseOfRecovery(bool f_state);

    /// @brief Get the initial state.
    ///
    /// @return The initial state value.
    const String& getInitState() const;

    /// @brief Get the final state.
    ///
    /// @return The final state value.
    const String& getFinalState() const;

    /// @brief Get a list of all Function Groups within the state Machine.
    ///
    /// @return The list of Function Groups.
    const Set<String>& getStateMachineFGList() const;

    /// @brief Get the current state.
    ///
    /// @return The current state value.
    const String& getCurrentState() const;

    /// @brief Set the current state machine state
    ///
    /// @param f_currentState The new current state value.
    void setCurrentState(const String& f_currentState);

    /// @brief Get the type.
    ///
    /// @return The type value.
    EStateMachineType getType() const;

    /// @brief Get the status.
    ///
    /// @return The status value.
    bool isRunning() const;

    /// @brief Get sync status.
    ///
    /// @return The sync status value.
    bool isSyncWaiting() const;

    /// @brief Get sleep status.
    ///
    /// @return The sleep status.
    bool isSleepWaiting() const;

    /// @brief Set sleep status.
    ///
    /// @param f_sleep boolean value.
    void setSleep(bool f_sleep);

    /// @brief Set timeout value in milliseconds
    ///
    /// @param f_timeoutValue the timeout in milliseconds
    void setTimeoutValue(std::chrono::milliseconds f_timeoutValue);

    /// @brief Add a request to the collection.
    ///
    /// @param f_request The request to add.
    void addRequest(const RequestAndStatePair& f_request);

    /// @brief Get the collection of requests.
    ///
    /// @return The collection of requests.
    const Vector<RequestAndStatePair>& getRequests() const;

    /// @brief Get the size of requests vector.
    ///
    /// @return Size of requests vector.
    bool isRequestsEmpty() const;

    /// @brief Return true if state machine is in a shutdown or restart trigger
    ///
    /// @return True if restart/shutdown trigger ongoing, false otherwise
    bool isInShutdownOrRestartTransition() const;

    /// @brief Get the status of the latest timeout result.
    bool isInternalRecoveryStarted() const;

    /// @brief Get the status of the ErrorRecoveryOngoing flag.
    ///
    /// @return True or False depending on the status of the flag
    bool isErrorRecoveryOngoing() const;

    /// @brief Get the status of the expectedFunctionGroupFailureInCaseOfRecovery flag.
    ///
    /// @return True or False depending on the status of the flag
    bool isExpectedFunctionGroupFailureInCaseOfRecovery() const;

    /// @brief Method that is enqueuing all the action items and creates a vector that we will process further on
    ///
    /// @param f_actionItems Action items received
    void enqueueActionItems(const Vector<String>& f_actionItems);

    /// @brief Method that triggers the function group state changes based on the processed action items
    void processRequests();

    /// @brief Method used to handle the responses coming from event handler
    ///
    /// @param f_response response received from EH
    /// @param f_status   boolean flag which represents the success or failed value of the function group state change
    void handleRequestResponse(const String& f_response, bool f_status);

    /// @brief Method used to stop an ongoing request and send the canceled event for the current trigger.
    void stopCurrentRequest();

    /// @brief Set the timeout exceeded boolean flag
    ///
    /// @param f_timeoutExceeded boolean flag
    void setTimeoutExceeded(bool f_timeoutExceeded);

    /// @brief Set the boolean flag if the timeout has failed previously.
    ///
    /// @param f_internalRecoveryStarted boolean flag to set.
    void setInternalRecoveryStarted(bool f_internalRecoveryStarted);

    /// @brief Clear the current request list for the state machine.
    void clearRequests();

    /// @brief Get the state tagged as PrepareUpdate state.
    /// @return             Name of PrepareUpdate state
    const String& getPrepareUpdateState() const;

    /// @brief Get the state tagged as PrepareRollback state.
    /// @return             Name of PrepareRollback state
    const String& getPrepareRollbackState() const;

    /// @brief Get the state tagged as VerifyUpdate state.
    /// @return             Name of VerifyUpdate state
    const String& getVerifyUpdateState() const;

    /// @brief Get the state tagged as RestartState state.
    /// @return             Name of RestartState state
    const String& getRestartState() const;

    /// @brief Get the state tagged as ContinueUpdate state.
    /// @return             Name of ContinueUpdate state
    const String& getContinueUpdate() const;

    /// @brief Get the state tagged as AfterUpdate state.
    /// @return             Name of AfterUpdate state
    const String& getAfterUpdateState() const;

    /// @brief Set the Function Group list for the state machine.
    /// @param f_stateMachineFGList A set with the Function Group list.
    void setStateMachineFGList(Set<String> f_stateMachineFGList);

private:
    /// @brief Remove consecutive SYNCs from the request queue.
    void removeConsecutiveSyncs();

    /// @brief Send success event to SMS.
    void sendSuccessEventToSMS();

    /// @brief Log the send success event to SMS.
    void successProcessingRequestsDbgMsg() const;

    /// @brief Send fail transition to SMS
    void handleFailedTransition(const String& f_response);

    /// @brief Remove the request from the queue.
    void removeRequest(const String& f_response);

    /// @brief Actions to be taken after the startup state for controller.
    void handleInitStateForController();

protected:
    eh::CIEventHandler&                m_eh;
    std::shared_ptr<ecucfg::CNMConfig> m_configStorage;
    String                             m_initState{};
    String                             m_finalState{};
    String                             m_currentState{};
    String                             m_stateMachineName{};
    String                             m_currentTrigger{};
    String                             m_nextState{};
    Set<String>                        m_stateMachineFGList{};
    bool                               m_running{};
    bool                               m_syncWaiting{};
    bool                               m_errorRecoveryOngoing{false};
    bool                               m_expectedFunctionGroupFailureInCaseOfRecovery{false};
    bool                               m_sleepWaiting{};
    bool                               m_controllerInitialized{false};
    bool                               m_timeoutExceeded{false};
    bool                               m_internalRecoveryStarted{false};
    EStateMachineType                  m_type;
    String                             m_prepareUpdateState{};
    String                             m_prepareRollbackState{};
    String                             m_verifyUpdateState{};
    String                             m_restartState{};
    String                             m_continueUpdateState{};
    String                             m_afterUpdateState{};
    String                             m_affectedFG{};
    String                             m_nextStateForANY{};
    Vector<RequestAndStatePair>        m_requests{};
    std::mutex                         m_requestsMutex{};
    String                             m_requestAtSleep{};
    CTimeout                           m_sleep_thread;
    CTimeout                           m_actionItemTimeout;
    std::chrono::milliseconds          m_timeoutValue{};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
    static constexpr size_t            SPLIT_STRING_EXPECTED_VALUE{2U};

    /// @brief counter tracing identical error recovery request coming for this same machine during the same error recovery phase.
    uint16_t                           m_identical_consecutive_error_recoveries_counter{};

};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_STATEMACHINE_HPP_INCLUDED
