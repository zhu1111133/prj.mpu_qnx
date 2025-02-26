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
#ifndef ALIVE_HPP_INCLUDED
#define ALIVE_HPP_INCLUDED

#include <cstdint>

#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/common/TimeSortingBuffer.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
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
/// Forward Declaration
class Local;

/// @brief Alive Supervision
/// @details Alive Supervision contains the logic for health monitoring - Alive supervision
/* RULECHECKER_comment(0, 11, check_source_character_set, "Special character in comment is mandatory\
    due to sphinx-need syntax.", false) */
/// @verbatim embed:rst:leading-slashes
/// The Alive Supervision state machine implementation is a combination of Adaptive Autosar
/// Alive Supervision (correct, incorrect, debouncing) and Local Supervision requirements (de/activation).
/// The resulting state machine is documented here:
///
///     - :ref:`Alive Supervision - State Machine<supervision-state-machine-overview>`
///     - :ref:`Alive Supervision - Timing Diagram<supervision-time-diagram>`
///
/// @endverbatim
/* RULECHECKER_comment(0, 3, check_multiple_non_interface_bases, "Observable and Observer are tolerated\
    exceptions of this rule.", false) */
class Alive : public ICheckpointSupervision, public saf::common::Observable<Alive>
{
public:
    /// @brief No Default Constructor
    Alive() = delete;

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "Default constructor is not provided\
       the member initializer", false) */
    Alive(Alive&&) = default;
    /// @brief No Move Assignment
    Alive& operator=(Alive&&) = delete;
    /// @brief No Copy Constructor
    Alive(const Alive&) = delete;
    /// @brief No Copy Assignment
    Alive& operator=(const Alive&) = delete;

    /// @brief Constructor
    /// @param [in] f_aliveCfg_r    Alive Supervision configuration structure
    /// @warning    Constructor may throw std::exceptions
    explicit Alive(const AliveSupervisionCfg& f_aliveCfg_r) noexcept(false);

    /// @brief Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~Alive() override = default;

    /// @copydoc ICheckpointSupervision::updateData(const ifappl::CheckpointObserver&)
    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept (true) override ;

    /// @copydoc ICheckpointSupervision::updateData(const ifexm::ProcessState&)
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept (true) override;

    /// @copydoc ISupervision::evaluate()
    void evaluate(const timers::NanoSecondType f_syncTimestamp) override;

    /// @copydoc ICheckpointSupervision::getStatus()
    EStatus getStatus(void) const override;

    /// @copydoc ICheckpointSupervision::getTimestamp()
    timers::NanoSecondType getTimestamp(void) const noexcept override;

private:
    /// @brief Check and trigger transition out of state Deactivated
    /// @param [in] f_eventCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept;

    /// @brief Check and trigger common transitions to state Deactivated
    /// @param [in] f_eventCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept;

    /// @brief Check and trigger transition out of state Ok
    /// @param [in] f_eventCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept;

    /// @brief Check and trigger transition out of state Failed
    /// @param [in] f_eventCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsOutOfFailed(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept;

    /// @brief Insert evaluation event for alive supervision
    /// @details If reference cycle end is reached, evaluation event is inserted. Otherwise original event from history
    /// buffer is taken.
    /// @param [in] f_sortedEventCheckpoints  Sorted checkpoint events from Buffer
    /// @param [inout] f_eventCheckpoint_r    Checkpoint event after update of evaluation event
    bool insertEvaluationEvent(const TimeSortedCheckpointElement f_sortedEventCheckpoints,
                               TimeSortedCheckpointElement& f_eventCheckpoint_r);

    /// @brief Evaluate alive supervision after reference cycle in Ok state
    void evaluateRefCycleOutOfOk(void) noexcept;

    /// @brief Evaluate alive supervision after reference cycle in Failed state
    void evaluateRefCycleOutOfFailed(void) noexcept;

    /// @brief Store sync event in time sorting buffer
    /// @param [in] f_syncTimestamp   synchronization timestamp
    void storeSyncEvent(const timers::NanoSecondType f_syncTimestamp);

    /// @brief Handle data loss reaction
    void handleDataLossReaction(void) noexcept;

    /// @brief Switch to state Deactivate
    void switchToDeactivated(void) noexcept;

    /// @brief Switch to state Ok
    void switchToOk(void) noexcept;

    /// @brief Switch to state Failed
    void switchToFailed(void) noexcept;

    /// @brief Check if given Function Group State belongs to the active Function Group States
    /// @param f_stateId    Reported Function Group State
    /// @return             True: Reported Function Group State belongs to active Function Group States
    bool isActiveFunctionGroup(const int16_t f_stateId) const noexcept;

    /// @brief Reasons for Alive state transitions
    enum class EReason : std::uint8_t
    {
        kDataLoss,                 ///< Checkpoint data was lost, e.g. due to full buffer
        kFailedToleranceExceeded,  ///< More failed cycles than the configured tolerance
        kDataCorruption            ///< Checkpoint data was corrupted
    };

    /// @brief Switch to state Expired
    /// @param [in] reason    Reason for switch to Expired
    void switchToExpired(EReason reason) noexcept;

    /// @brief Set Next Alive Supervision Cycle
    void setNextCycle(void) noexcept;

    /// @brief Minimum Indication Error
    /// @return     True if Minimum indication was violated otherwise false
    bool isMinError(void) const noexcept;

    /// @brief Maximum Indication Error
    /// @return     True if Maximum indication was violated otherwise false
    bool isMaxError(void) const noexcept;

    /// @brief Logs the details about the current cycle in FAILED or EXPIRED
    void logExpiredFailedStateDetails() const noexcept;

    /// @brief Checkpoint for representing an activation event
    /// @details This checkpoint is representing an activation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver activationEvent{"ActivationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing a deactivation event
    /// @details This checkpoint is representing a deactivation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver deactivationEvent{"DeactivationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing an evaluation event
    /// @details This checkpoint is representing an evaluation event (after referenceCycleEnd).
    /// This is not from configuration.
    ifappl::CheckpointObserver evaluationEvent{"EvaluationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing a sync event
    /// @details This checkpoint is representing a sync event (from synctimestamp) in checkpoint buffer. This is not
    /// from configuration.
    ifappl::CheckpointObserver syncEvent{"SyncEvent", UINT32_MAX};

    /// @brief Alive reference cycle in [nano seconds]
    const bosch::vrte::saf::timers::NanoSecondType k_aliveReferenceCycle;

    /// @brief Minimum allowed alive indications
    const uint32_t k_minAliveIndications;

    /// @brief Maximum allowed alive indications
    const uint64_t k_maxAliveIndications;

    /// @brief Disabled status for checking minimum alive indications
    const bool k_isMinCheckDisabled;

    /// @brief Disabled status for checking maximum alive indications
    const bool k_isMaxCheckDisabled;

    /// @brief Failed supervision cycle tolerance (debouncing of alive failure)
    const uint32_t k_failedSupervisionCyclesTolerance;

    /// @brief Function Group State IDs for active Supervision
    ara::core::Vector<int16_t> k_activeFunctionGroupStates{};

    /// @brief Logger
    logging::PhmLogger& logger_r;

    /// @brief Activation request
    bool isActivateRequest{false};

    /// @brief Activation request of last cycle
    bool isLastActivateRequest{false};

    /// @brief Was Activated during cycle (Deactivate -> Activate -> Deactivate)
    bool wasActivatedInCycle{false};

    /// @brief Data loss event marker
    bool isDataLossEvent{false};

    /// @brief status of Alive supervision
    EStatus aliveStatus{EStatus::deactivated};

    /// @brief alive reference cycle start time in [nano seconds]
    timers::NanoSecondType referenceCycleStart{0U};

    /// @brief alive reference cycle end time in [nano seconds]
    timers::NanoSecondType referenceCycleEnd{UINT64_MAX};

    /// @brief alive reference cycle end time from last evaluation event in [nano seconds]
    timers::NanoSecondType referenceCycleEndOld{UINT64_MAX};

    /// @brief Number of indications that belong to the current alive reference cycle
    uint32_t indicationCount{0U};

    /// @brief Number of failed alive supervision cycles
    uint32_t failedSupervisionCycles{0U};

    /// @brief Timestamp in which state change is detected in [nano seconds]
    /// @details This timestamp is updated whenever assessment is done or data loss has occurred.
    saf::timers::NanoSecondType eventTimestamp{0U};

    /// @brief Sync timestamp from current evaluation [nano seconds]
    /// @details This is required for eventTimestamp in case of data loss
    saf::timers::NanoSecondType lastSyncTimestamp{0U};

    /// @brief Time sorting checkpoint buffer for alive supervision
    bosch::vrte::saf::common::TimeSortingBuffer<TimeSortedCheckpointElement> timeSortingEventCheckpointBuffer;
};

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
