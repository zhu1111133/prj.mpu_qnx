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

#include "bosch/vrte/saf/supervision/Deadline.hpp"

#include <cassert>
#include <cmath>

#include "bosch/vrte/saf/timers/TimeConversion.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

Deadline::Deadline(const DeadlineSupervisionCfg& f_deadlineCfg_r) :
    ICheckpointSupervision(f_deadlineCfg_r.cfgName_p),
    Observable<Deadline>(),
    k_minDeadline(f_deadlineCfg_r.minDeadline),
    k_maxDeadline(f_deadlineCfg_r.maxDeadline),
    k_isMinCheckDisabled(f_deadlineCfg_r.isMinCheckDisabled),
    k_isMaxCheckDisabled(f_deadlineCfg_r.isMaxCheckDisabled),
    k_activeFunctionGroupStates(f_deadlineCfg_r.refFuntionGroupStates_r),
    k_refProcesses(f_deadlineCfg_r.refProcesses_r),
    failureInfo(),
    source_r(f_deadlineCfg_r.source_r),
    target_r(f_deadlineCfg_r.target_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingCheckpointBuffer(
        common::TimeSortingBuffer<TimeSortedCheckpointElement>(f_deadlineCfg_r.checkpointBufferSize))
{
    source_r.attachObserver(*this);
    target_r.attachObserver(*this);

    for (size_t index{0U}; index < k_refProcesses.size(); index++)
    {
        isProcessActive.push_back(false);
    }

    assert((deadlineStatus == EStatus::deactivated) &&
           ("Deadline Supervision must start in deactivated state, see SWS_PHM_00204"));
}

void Deadline::updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept(true)
{
    if (isActivateRequest || isLastActivateRequest || wasActivatedInCycle)
    {
        timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
        if (f_observable_r.getDataLossEvent())
        {
            isDataLossEvent = true;
            if (timestamp == 0U)
            {
                deadlineAdvState = EDeadlineAdvState::clock_error;
                // If clock error is detected, last syncTimestamp is used as event timestamp.
                eventTimestamp = lastSyncTimestamp;
            }
            else
            {
                deadlineAdvState = EDeadlineAdvState::ring_buffer_overflow;
                eventTimestamp = timestamp;
            }
        }
        else if (!timeSortingCheckpointBuffer.push({&f_observable_r, timestamp}, timestamp))
        {
            isDataLossEvent = true;
            deadlineAdvState = EDeadlineAdvState::history_buffer_overflow;
            eventTimestamp = lastSyncTimestamp;
        }
        else
        {
            // Satisfy MISRA (else case for if else() must be present)
        }
    }
}

void Deadline::updateData(const ifexm::ProcessState& f_observable_r) noexcept(true)
{
    bool allActive{true};
    for (size_t index{0U}; index < k_refProcesses.size(); index++)
    {
        // update active state for current process
        if (k_refProcesses.at(index) == (&f_observable_r))
        {
            storeProcessState(index, f_observable_r);
        }
        // accumulate active state for all processes
        allActive = allActive && isProcessActive.at(index);
    }

    // Activation
    if (allActive && (!isActivateRequest))
    {
        // Update event that caused activation request
        wasActivatedInCycle = true;

        // Store timestamp of event into sorting buffer
        timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
        activationEvent.pushData(timestamp);
        if (!timeSortingCheckpointBuffer.push({&activationEvent, timestamp}, timestamp))
        {
            isDataLossEvent = true;
            deadlineAdvState = EDeadlineAdvState::history_buffer_overflow;
            eventTimestamp = lastSyncTimestamp;
        }
    }

    isActivateRequest = allActive;
}

void Deadline::storeProcessState(size_t f_refProcessIndex, const ifexm::ProcessState& f_processState_r) noexcept
{
    ifexm::ProcessState::EProcState state{f_processState_r.getState()};

    if ((ifexm::ProcessState::EProcState::init == state) || (ifexm::ProcessState::EProcState::running == state))
    {
        isProcessActive.at(f_refProcessIndex) = isActiveFunctionGroup(f_processState_r.getFunctionGroupState());
    }
    else if ((ifexm::ProcessState::EProcState::sigterm == state) &&
             isActiveFunctionGroup(f_processState_r.getFunctionGroupState()))
    {
        if (isActivateRequest)
        {
            // Deactivation
            // Update Event that will cause isActivateRequest to be cleared
            // Store timestamp of deactivate event in buffer
            timers::NanoSecondType timestamp{f_processState_r.getTimestamp()};
            deactivationEvent.pushData(timestamp);
            if (!timeSortingCheckpointBuffer.push({&deactivationEvent, timestamp}, timestamp))
            {
                isDataLossEvent = true;
                deadlineAdvState = EDeadlineAdvState::history_buffer_overflow;
                eventTimestamp = lastSyncTimestamp;
            }
        }
        // Expired -> Deactivated is possible only when deactivation event is successfully pushed to buffer.
        // If deactivation event is dropped due to data loss, active state is to be retained so that another
        // deactivation event may be successfully stored to get out of state "expired".
        if (!isDataLossEvent)
        {
            isProcessActive.at(f_refProcessIndex) = false;
        }
    }
    else
    {
        // Satisfy MISRA (else case for if else() must be present)
    }
}

bool Deadline::isActiveFunctionGroup(const int16_t f_stateId) const noexcept
{
    bool isActiveFG{false};
    for (auto activeState : k_activeFunctionGroupStates)
    {
        if (activeState == f_stateId)
        {
            isActiveFG = true;
            break;
        }
    }
    return isActiveFG;
}

Deadline::EStatus Deadline::getStatus(void) const
{
    return deadlineStatus;
}

timers::NanoSecondType Deadline::getTimestamp(void) const noexcept
{
    return eventTimestamp;
}

void Deadline::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    storeSyncEvent(f_syncTimestamp);

    if (isDataLossEvent)
    {
        handleDataLossReaction();
        lastSyncTimestamp = f_syncTimestamp;
        return;
    }

    TimeSortedCheckpointElement* sortedCheckpoints_p{timeSortingCheckpointBuffer.getNextElement()};

    while (sortedCheckpoints_p != nullptr)
    {
        assert((sortedCheckpoints_p->timestamp <= f_syncTimestamp) &&
               "Deadline supervision: Checkpoint events are reported beyond syncTimestamp.");

        switch (deadlineStatus)
        {
            case Deadline::EStatus::deactivated:
            {
                checkTransitionsOutOfDeactivated(*sortedCheckpoints_p);
                break;
            }

            case Deadline::EStatus::ok:
            {
                checkTransitionsOutOfOk(*sortedCheckpoints_p);
                break;
            }

            case Deadline::EStatus::expired:
            {
                // Deadline::EStatus::expired can only be exited with a switch to deactivated.
                // A common switch to deactivation is handled in the end, therefore nothing additionally has to be
                // done for this state.
                break;
            }

            default:
            {
                eventTimestamp = lastSyncTimestamp;
                deadlineAdvState = EDeadlineAdvState::data_error;
                switchToExpired();
                break;
            }
        }
        checkTransitionsToDeactivated(*sortedCheckpoints_p);

        sortedCheckpoints_p = timeSortingCheckpointBuffer.getNextElement();
    }

    timeSortingCheckpointBuffer.clear();
    isLastActivateRequest = isActivateRequest;
    wasActivatedInCycle = false;
    lastSyncTimestamp = f_syncTimestamp;
}

void Deadline::storeSyncEvent(const timers::NanoSecondType f_syncTimestamp)
{
    // Store timestamp of sync event
    syncEvent.pushData(f_syncTimestamp);
    if (!timeSortingCheckpointBuffer.push({&syncEvent, f_syncTimestamp}, f_syncTimestamp))
    {
        isDataLossEvent = true;
        deadlineAdvState = EDeadlineAdvState::history_buffer_overflow;
        eventTimestamp = lastSyncTimestamp;
    }
}

void Deadline::handleDataLossReaction(void) noexcept
{
    // In case of data loss event, state transition from deactivated to expired is accepted.
    if (Deadline::EStatus::expired != deadlineStatus)
    {
        switchToExpired();
    }
    isDataLossEvent = false;
    timeSortingCheckpointBuffer.clear();
    isLastActivateRequest = isActivateRequest;
    wasActivatedInCycle = false;
}

void Deadline::checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if (&activationEvent == f_sortedCheckpoint.checkpoint_p)
    {
        eventTimestamp = f_sortedCheckpoint.timestamp;
        switchToOk();
    }
}

void Deadline::checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if ((&deactivationEvent == f_sortedCheckpoint.checkpoint_p) && (deadlineStatus != Deadline::EStatus::deactivated))
    {
        eventTimestamp = f_sortedCheckpoint.timestamp;
        switchToDeactivated();
    }
}

void Deadline::checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    // Accept only deadline source/target checkpoint (address is not known/stored) or syncEvent.
    // Deactivation event is handled at the end of evaluate function.
    if ((&activationEvent != f_sortedCheckpoint.checkpoint_p) &&
        (&deactivationEvent != f_sortedCheckpoint.checkpoint_p))
    {
        if (f_sortedCheckpoint.checkpoint_p == &source_r)
        {
            evaluateSource(f_sortedCheckpoint);
        }
        else if (f_sortedCheckpoint.checkpoint_p == &target_r)
        {
            evaluateTarget(f_sortedCheckpoint);
        }
        else if (f_sortedCheckpoint.checkpoint_p == &syncEvent)
        {
            evaluateMissingTarget(f_sortedCheckpoint);
        }
        else
        {
            // Satisfy MISRA (else case for if else() must be present)
        }

        if (deadlineAdvState != EDeadlineAdvState::ok)
        {
            switchToExpired();
        }
    }
}

void Deadline::evaluateSource(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if (sourceTimestamp != 0U)
    {
        deadlineAdvState = EDeadlineAdvState::consecutive_source_error;
        eventTimestamp = f_sortedCheckpoint.timestamp;
        resetTimestamps();
    }
    else
    {
        sourceTimestamp = f_sortedCheckpoint.timestamp;
    }
}

void Deadline::evaluateTarget(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    timers::NanoSecondType timeDifference{0U};

    targetTimestamp = f_sortedCheckpoint.timestamp;
    timeDifference = static_cast<timers::NanoSecondType>(targetTimestamp - sourceTimestamp);

    eventTimestamp = f_sortedCheckpoint.timestamp;
    if (sourceTimestamp == 0U)
    {
        // Target was reported without source.
        // This case shall be ignored. Reset targetTimestamp.
        targetTimestamp = 0U;
    }
    else
    {
        evaluateDeadline(timeDifference);
    }
}

void Deadline::evaluateMissingTarget(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if (sourceTimestamp != 0U)
    {
        timers::NanoSecondType timeDifference{
            static_cast<timers::NanoSecondType>(f_sortedCheckpoint.timestamp - sourceTimestamp)};
        // Check if maxDeadline was exceeded
        evaluateDeadline(timeDifference, false /*no target checkpoint received*/);
    }
}

void Deadline::evaluateDeadline(const saf::timers::NanoSecondType f_timeLapsed, bool targetCheckpointReceived) noexcept
{
    if ((k_isMaxCheckDisabled == false) && (f_timeLapsed > k_maxDeadline))
    {
        deadlineAdvState = EDeadlineAdvState::max_deadline_error;
        eventTimestamp = static_cast<timers::NanoSecondType>(sourceTimestamp + k_maxDeadline + 1U);
        resetTimestamps();
    }
    // Note: if Target was never reported, minDeadline is not evaluated
    else if (targetCheckpointReceived)
    {
        if ((k_isMinCheckDisabled == false) && (f_timeLapsed < k_minDeadline))
        {
            deadlineAdvState = EDeadlineAdvState::min_deadline_error;
        }
        else
        {
            deadlineAdvState = EDeadlineAdvState::ok;
        }
        resetTimestamps();
    }
    else
    {
        // Satisfy MISRA (else case for if else() must be present)
        // Target not yet reported and MaxDeadline not yet exceeded.
    }

    if ((deadlineAdvState == EDeadlineAdvState::min_deadline_error) ||
        (deadlineAdvState == EDeadlineAdvState::max_deadline_error))
    {
        failureInfo = DeadlineFailureInfo();
        failureInfo.sourceTargetDiffTime = f_timeLapsed;
        failureInfo.targetCheckpointReceived = targetCheckpointReceived;
    }
}

void Deadline::resetTimestamps(void) noexcept
{
    // Reset deadline supervision for next evaluation
    sourceTimestamp = 0U;
    targetTimestamp = 0U;
}

void Deadline::switchToDeactivated(void) noexcept
{
    deadlineStatus = Deadline::EStatus::deactivated;
    deadlineAdvState = EDeadlineAdvState::deactivated;

    logger_r.LogDebug() << "Deadline Supervision (" << getConfigName() << ") switched to DEACTIVATED.";

    resetTimestamps();
    pushResultToObservers();
}

void Deadline::switchToOk(void) noexcept
{
    deadlineStatus = Deadline::EStatus::ok;
    deadlineAdvState = EDeadlineAdvState::ok;

    logger_r.LogDebug() << "Deadline Supervision (" << getConfigName() << ") switched to OK.";

    pushResultToObservers();
}

void Deadline::switchToExpired() noexcept
{
    switch (deadlineAdvState)
    {
        case EDeadlineAdvState::consecutive_source_error:
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to two source checkpoints were reported consecutively.";
            break;

        case EDeadlineAdvState::max_deadline_error:
        {
            const auto maxDeadlineInMs =
                static_cast<uint32_t>(timers::TimeConversion::convertNanoSecToMilliSec(k_maxDeadline));
            const auto diffInMs =
                static_cast<uint32_t>(
                    std::ceil(timers::TimeConversion::convertNanoSecToMilliSec(failureInfo.sourceTargetDiffTime))) -
                maxDeadlineInMs;
            if (failureInfo.targetCheckpointReceived)
            {
                logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                                   << ") switched to EXPIRED, due to target checkpoint reported" << diffInMs
                                   << "ms after the maximum deadline";
            }
            else
            {
                logger_r.LogWarn()
                    << "Deadline Supervision (" << getConfigName()
                    << ") switched to EXPIRED, due to target checkpoint not reported before the maximum deadline";
            }
            break;
        }

        case EDeadlineAdvState::min_deadline_error:
        {
            const auto minDeadlineInMs =
                static_cast<uint32_t>(timers::TimeConversion::convertNanoSecToMilliSec(k_minDeadline));
            const auto diffInMs =
                minDeadlineInMs - static_cast<uint32_t>(std::floor(timers::TimeConversion::convertNanoSecToMilliSec(
                                      failureInfo.sourceTargetDiffTime)));
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to target checkpoint reported" << diffInMs
                               << "ms before the minimum deadline";
            break;
        }

        case EDeadlineAdvState::ring_buffer_overflow:
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data loss (Ring Buffer Overflow).";
            break;

        case EDeadlineAdvState::history_buffer_overflow:
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data loss (History Buffer Overflow).";
            break;

        case EDeadlineAdvState::clock_error:
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data loss (Clock error).";
            break;

        default:
            logger_r.LogWarn() << "Deadline Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data corruption.";
            break;
    }

    deadlineStatus = Deadline::EStatus::expired;
    isDataLossEvent = false;
    failureInfo = DeadlineFailureInfo();
    resetTimestamps();
    pushResultToObservers();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
