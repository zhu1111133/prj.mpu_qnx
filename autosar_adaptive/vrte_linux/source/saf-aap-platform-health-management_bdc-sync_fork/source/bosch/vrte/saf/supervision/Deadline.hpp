//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef DEADLINE_HPP_INCLUDED
#define DEADLINE_HPP_INCLUDED

#include <cstdint>

#include "bosch/vrte/saf/common/TimeSortingBuffer.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/supervision/SupervisionCfg.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{
class ProcessState;
}
namespace supervision
{

/// @brief Deadline Supervision
/// @details Deadline Supervision contains the logic for health monitoring - Deadline supervision
/* RULECHECKER_comment(0, 10, check_source_character_set, "Special character in comment is mandatory\
    due to sphinx-need syntax.", false) */
/// @verbatim embed:rst:leading-slashes
/// The Deadline Supervision state machine implementation is a combination of Adaptive Autosar
/// Deadline Supervision (correct, incorrect) and Local Supervision requirements (de/activation).
/// The resulting state machine is documented here:
///
///     - :ref:`Deadline Supervision - State Machine<supervision-state-machine-overview>`
///
/// @endverbatim
/* RULECHECKER_comment(0, 3, check_multiple_non_interface_bases, "Observable and Observer are tolerated\
    exceptions of this rule.", false) */
class Deadline : public ICheckpointSupervision, public saf::common::Observable<Deadline>
{
public:
    /// @brief No default constructor
    Deadline() = delete;

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided with\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided with\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "Default constructor is not provided with\
       the member initializer", false) */
    Deadline(Deadline&&) = default;
    /// @brief No Move Assignment
    Deadline& operator=(Deadline&&) = delete;
    /// @brief No Copy Constructor
    Deadline(const Deadline&) = delete;
    /// @brief No Copy Assignment
    Deadline& operator=(const Deadline&) = delete;

    /// @brief Constructor
    /// @param [in] f_deadlineCfg_r     Deadline Supervision configuration structure
    /// @warning    Constructor may throw std::exceptions
    explicit Deadline(const DeadlineSupervisionCfg& f_deadlineCfg_r) noexcept(false);

    /// @brief Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided with\
       a function body", true_no_defect) */
    ~Deadline() override = default;

    /// @copydoc ICheckpointSupervision::updateData(const ifappl::CheckpointObserver&)
    void updateData(const saf::ifappl::CheckpointObserver& f_observable_r) noexcept (true) override;

    /// @copydoc ICheckpointSupervision::updateData(const ifexm::ProcessState&)
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept (true) override;

    /// @copydoc ICheckpointSupervision::getStatus()
    EStatus getStatus(void) const override;

    /// @copydoc ICheckpointSupervision::getTimestamp()
    timers::NanoSecondType getTimestamp(void) const noexcept override;

    /// @copydoc ISupervision::evaluate()
    void evaluate(const timers::NanoSecondType f_syncTimestamp) override;

private:
    /// @brief Check if given Function Group State belongs to the active Function Group States
    /// @param f_stateId    Reported Function Group State
    /// @return             True: Reported Function Group State belongs to active Function Group States
    bool isActiveFunctionGroup(const int16_t f_stateId) const noexcept;

    /// @brief Store state referenced Process State
    /// @details Updates isProcessActive vector depending on the process and function group state. Deactivation event is
    /// inserted into buffer if process state and function group state changed to inactive.
    /// @param [in] f_refProcessIndex    Index of isProcessActive to be updated
    /// @param [in] f_processState_r     Process State object which is sending an update
    void storeProcessState(size_t f_refProcessIndex, const ifexm::ProcessState& f_processState_r) noexcept;

    /// @brief Evaluate Source Checkpoint
    /// @details Update sourceTimestamp and check if 2 consecutive source checkpoints received
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void evaluateSource(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Evaluate Target Checkpoint
    /// @details Evaluate if received target is within min/max deadline range
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void evaluateTarget(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Evaluate for Missing Target Checkpoint
    /// @details Evaluate if target is missing
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void evaluateMissingTarget(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Evaluate deadline supervision using timestamps
    /// @details Checks if a given timestamp for deadline is within the min/max range
    /// @param [in]  f_timeLapsed               Time lapsed after source checkpoint
    /// @param [in]  f_targetCheckpointReceived True if a target checkpoint was received, else false
    void evaluateDeadline(const timers::NanoSecondType f_timeLapsed, bool targetCheckpointReceived = true) noexcept;

    /// @brief Reset Deadline
    /// @details resets the source & target timestamps for the next evaluation cycle
    /// @param [in]  void
    void resetTimestamps(void) noexcept;

    /// @brief Check and trigger transition out of state Deactivated
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Check and trigger common transitions to state Deactivated
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Check and trigger transition out of state Ok
    /// @param [in] f_sortedCheckpoint   Sorted checkpoint from buffer
    void checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Store sync event in time sorting buffer
    /// @param [in] f_syncTimestamp   synchronization timestamp
    void storeSyncEvent(const timers::NanoSecondType f_syncTimestamp);

    /// @brief Handle data loss reaction
    void handleDataLossReaction(void) noexcept;

    /// @brief Switch to state Deactivate
    void switchToDeactivated(void) noexcept;

    /// @brief Switch to state Ok
    void switchToOk(void) noexcept;

    /// @brief Switch to state Expired
    void switchToExpired(void) noexcept;

    /// @brief Checkpoint for representing an activation event
    /// @details This checkpoint is representing an activation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver activationEvent{"ActivationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing a deactivation event
    /// @details This checkpoint is representing a deactivation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver deactivationEvent{"DeactivationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing a sync event
    /// @details This checkpoint is representing a sync event (from synctimestamp) in checkpoint buffer. This is not
    /// from configuration.
    ifappl::CheckpointObserver syncEvent{"SyncEvent", UINT32_MAX};

    /// @brief Minimum Deadline in [nano seconds]
    const saf::timers::NanoSecondType k_minDeadline;

    /// @brief Maximum Deadline in [nano seconds]
    const saf::timers::NanoSecondType k_maxDeadline;

    /// @brief Disabled status for checking minimum deadline
    const bool k_isMinCheckDisabled;

    /// @brief Disabled status for checking maximum deadline
    const bool k_isMaxCheckDisabled;

    /// @brief Function Group State IDs for active Supervision
    const ara::core::Vector<int16_t> k_activeFunctionGroupStates{};

    /// @brief Process state objects for Current Supervision
    ara::core::Vector<ifexm::ProcessState*> k_refProcesses{};

    /// @brief Active State of Processes for Current Supervision
    ara::core::Vector<bool> isProcessActive{};

    /// @brief Activation request
    bool isActivateRequest{false};

    /// @brief Activation request
    bool isLastActivateRequest{false};

    /// @brief Was Activated during cycle (Deactivate -> Activate -> Deactivate)
    bool wasActivatedInCycle{false};

    /// @brief Data loss event marker
    bool isDataLossEvent{false};

    /// @brief Status of deadline supervision
    EStatus deadlineStatus{EStatus::deactivated};

    /// @brief Enumeration of advanced deadline states
    enum class EDeadlineAdvState : int8_t
    {
        data_error = -1,
        deactivated = 0,
        ok = 1,
        ring_buffer_overflow = 2,
        history_buffer_overflow = 3,
        consecutive_source_error = 4,
        clock_error = 5,
        max_deadline_error = 6,
        min_deadline_error = 7
    };

    /// @brief Advanced status of deadline supervision
    EDeadlineAdvState deadlineAdvState{EDeadlineAdvState::deactivated};

    /// @brief Captures additional failure information
    struct DeadlineFailureInfo
    {
        /// @brief The time difference between the source and target checkpoints timestamps
        /// @note This may be left 0, if no target checkpoint was received
        bosch::vrte::saf::timers::NanoSecondType sourceTargetDiffTime{0U};
        /// @brief Flag is true in case target checkpoint was received, else false
        bool targetCheckpointReceived{false};
    };

    /// @brief Additional failure info for logging
    DeadlineFailureInfo failureInfo;

    /// @brief Reference to source checkpoint observer object
    saf::ifappl::CheckpointObserver& source_r;

    /// @brief Reference to target checkpoint observer object
    saf::ifappl::CheckpointObserver& target_r;

    /// @brief Timestamp in which source checkpoint was reported in [nano seconds]
    saf::timers::NanoSecondType sourceTimestamp{0U};

    /// @brief Timestamp in which target checkpoint was reported in [nano seconds]
    saf::timers::NanoSecondType targetTimestamp{0U};

    /// @brief Logger
    logging::PhmLogger& logger_r;

    /// @brief Timestamp in which state change is detected in [nano seconds]
    /// @details This timestamp is updated whenever assessment is done or data loss has occurred.
    saf::timers::NanoSecondType eventTimestamp{0U};

    /// @brief Sync timestamp from current evaluation [nano seconds]
    /// @details This is required for eventTimestamp in case of data loss
    saf::timers::NanoSecondType lastSyncTimestamp{0U};

    /// @brief Time sorting checkpoint buffer
    /// @details The buffer enables the deadline supervision that multiple source and target checkpoint can be received
    /// from different supervised entity interfaces in a given time frame e.g. two PHM Daemon cycles
    bosch::vrte::saf::common::TimeSortingBuffer<TimeSortedCheckpointElement> timeSortingCheckpointBuffer;
};

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
