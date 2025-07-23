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

#include "bosch/vrte/saf/supervision/Alive.hpp"

#include <cassert>

#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

Alive::Alive(const AliveSupervisionCfg& f_aliveCfg_r) :
    ICheckpointSupervision(f_aliveCfg_r.cfgName_p),
    Observable<Alive>(),
    k_aliveReferenceCycle(f_aliveCfg_r.aliveReferenceCycle),
    k_minAliveIndications(f_aliveCfg_r.minAliveIndications),
    k_maxAliveIndications(f_aliveCfg_r.maxAliveIndications),
    k_isMinCheckDisabled(f_aliveCfg_r.isMinCheckDisabled),
    k_isMaxCheckDisabled(f_aliveCfg_r.isMaxCheckDisabled),
    k_failedSupervisionCyclesTolerance(f_aliveCfg_r.failedCyclesTolerance),
    k_activeFunctionGroupStates(f_aliveCfg_r.refFuntionGroupStates_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingEventCheckpointBuffer(
        common::TimeSortingBuffer<TimeSortedCheckpointElement>(f_aliveCfg_r.checkpointBufferSize))
{
    f_aliveCfg_r.checkpoint_r.attachObserver(*this);
    assert((k_aliveReferenceCycle != 0U) && "k_aliveReferenceCycle=0 causes infinite loop during evaluation.");

    assert((aliveStatus == EStatus::deactivated) &&
           ("Alive Supervision must start in deactivated state, see SWS_PHM_00204"));
}

void Alive::updateData(const bosch::vrte::saf::ifappl::CheckpointObserver& f_observable_r) noexcept (true)
{
    if (isActivateRequest || isLastActivateRequest || wasActivatedInCycle)
    {
        timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
        if (f_observable_r.getDataLossEvent())
        {
            isDataLossEvent = true;
            // If clock error is detected, last syncTimestamp is used as event timestamp.
            eventTimestamp = ((timestamp == 0U) ? lastSyncTimestamp : timestamp);
        }
        else if (!timeSortingEventCheckpointBuffer.push({&f_observable_r, timestamp}, timestamp))
        {
            isDataLossEvent = true;
            eventTimestamp = lastSyncTimestamp;
        }
        else
        {
            // Satisfy MISRA (else case for if else() must be present)
        }
    }
}

void Alive::updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
{
    ifexm::ProcessState::EProcState state{f_observable_r.getState()};

    if (ifexm::ProcessState::EProcState::running == state)
    {
        // Activation
        if (isActiveFunctionGroup(f_observable_r.getFunctionGroupState()) && (!isActivateRequest))
        {
            isActivateRequest = true;

            // Update event that caused activation request
            wasActivatedInCycle = true;

            // Store timestamp of event into sorting buffer
            timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
            activationEvent.pushData(timestamp);
            if (!timeSortingEventCheckpointBuffer.push({&activationEvent, timestamp}, timestamp))
            {
                isDataLossEvent = true;
                eventTimestamp = lastSyncTimestamp;
            }
        }
    }
    else if (ifexm::ProcessState::EProcState::sigterm == state)
    {
        if (isActiveFunctionGroup(f_observable_r.getFunctionGroupState()) && isActivateRequest)
        {
            // Deactivation
            // Update Event that will cause isActivateRequest to be cleared
            // Store timestamp of deactivate event in buffer
            timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
            deactivationEvent.pushData(timestamp);
            if (!timeSortingEventCheckpointBuffer.push({&deactivationEvent, timestamp}, timestamp))
            {
                isDataLossEvent = true;
                eventTimestamp = lastSyncTimestamp;
            }
            // Expired -> Deactivated is possible only when deactivation event is successfully pushed to buffer.
            // If deactivation event is dropped due to data loss, active state is to be retained so that another
            // deactivation event may be successfully stored to get out of state "expired".
            else
            {
                isActivateRequest = false;
            }
        }
    }
    else
    {
        // Satisfy MISRA (else case for if else() must be present)
    }
}

bool Alive::isActiveFunctionGroup(const int16_t f_stateId) const noexcept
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

Alive::EStatus Alive::getStatus(void) const
{
    return aliveStatus;
}

timers::NanoSecondType Alive::getTimestamp(void) const noexcept
{
    return eventTimestamp;
}

void Alive::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    storeSyncEvent(f_syncTimestamp);

    if (isDataLossEvent)
    {
        handleDataLossReaction();
        lastSyncTimestamp = f_syncTimestamp;
        return;
    }

    // Scan individual checkpoint/event from history buffer and update alive state
    TimeSortedCheckpointElement* sortedEventCheckpoints_p{timeSortingEventCheckpointBuffer.getNextElement()};
    TimeSortedCheckpointElement evaluationCheckpoint{&evaluationEvent, 0U};
    TimeSortedCheckpointElement* eventCheckpoint_p{&evaluationCheckpoint};

    while (sortedEventCheckpoints_p != nullptr)
    {
        assert((sortedEventCheckpoints_p->timestamp <= f_syncTimestamp) &&
               "Alive supervision: Checkpoint events are reported beyond syncTimestamp.");

        bool wasEventAdded{insertEvaluationEvent(*sortedEventCheckpoints_p, *eventCheckpoint_p)};

        switch (aliveStatus)
        {
            case Alive::EStatus::deactivated:
            {
                checkTransitionsOutOfDeactivated(*eventCheckpoint_p);
                break;
            }

            case Alive::EStatus::ok:
            {
                checkTransitionsOutOfOk(*eventCheckpoint_p);
                break;
            }

            case Alive::EStatus::failed:
            {
                checkTransitionsOutOfFailed(*eventCheckpoint_p);
                break;
            }

            case Alive::EStatus::expired:
            {
                // Alive::EStatus::expired can only be exited with a switch to deactivated.
                // A common switch to deactivation is handled in the end, therefore nothing additionally has to be
                // done for this state.
                break;
            }

            default:
            {
                eventTimestamp = lastSyncTimestamp;
                switchToExpired(EReason::kDataCorruption);
                break;
            }
        }
        checkTransitionsToDeactivated(*eventCheckpoint_p);

        // If evaluationEvent is inserted, original event is passed to next iteration.
        if (!(wasEventAdded))
        {
            sortedEventCheckpoints_p = timeSortingEventCheckpointBuffer.getNextElement();
        }
    }

    timeSortingEventCheckpointBuffer.clear();
    isLastActivateRequest = isActivateRequest;
    wasActivatedInCycle = false;
    lastSyncTimestamp = f_syncTimestamp;
}

void Alive::storeSyncEvent(const timers::NanoSecondType f_syncTimestamp)
{
    // If there is a reported alive checkpoint exactly at syncTimestamp, push will update sync event after the reported
    // alive checkpoint during sorting.
    syncEvent.pushData(f_syncTimestamp);
    if (!timeSortingEventCheckpointBuffer.push({&syncEvent, f_syncTimestamp}, f_syncTimestamp))
    {
        isDataLossEvent = true;
        eventTimestamp = lastSyncTimestamp;
    }
}

void Alive::handleDataLossReaction(void) noexcept
{
    // In case of data loss event, state transition from deactivated to expired is accepted.
    if (Alive::EStatus::expired != aliveStatus)
    {
        switchToExpired(EReason::kDataLoss);
    }
    isDataLossEvent = false;
    timeSortingEventCheckpointBuffer.clear();
    isLastActivateRequest = isActivateRequest;
    wasActivatedInCycle = false;
}

bool Alive::insertEvaluationEvent(const TimeSortedCheckpointElement f_sortedEventCheckpoints,
                                  TimeSortedCheckpointElement& f_eventCheckpoint_r)
{
    bool eventAdded{false};

    // Insert evaluationEvent for alive assessment if referenceCycleEnd exists before checkpoint event.
    // During evaluation of ok/failed, ensure that referenceCycleEnd is increased.
    // Note: "(timestamp >= referenceCycleEnd)" will push the alive checkpoint which is exactly at
    // referCycleEnd only after insertion event is updated. This will miss to count this last alive checkpoint. To
    // avoid this problem, "(timestamp == referenceCycleEnd) && (&syncEvent == checkpoint_p)" is introduced only for
    // sync event to assess exactly at reference cycle end. (Sync event is placed at the end of the buffer. Alive
    // checkpoints should have been already processed while sync event is reached.)
    if (((aliveStatus == Alive::EStatus::ok) || (aliveStatus == Alive::EStatus::failed)) &&
        ((f_sortedEventCheckpoints.timestamp > referenceCycleEnd) ||
         ((f_sortedEventCheckpoints.timestamp == referenceCycleEnd) &&
          (&syncEvent == f_sortedEventCheckpoints.checkpoint_p))))
    {
        evaluationEvent.pushData(referenceCycleEnd);

        f_eventCheckpoint_r.checkpoint_p = &evaluationEvent;
        f_eventCheckpoint_r.timestamp = referenceCycleEnd;

        eventTimestamp = referenceCycleEnd;
        eventAdded = true;
        referenceCycleEndOld = referenceCycleEnd;
        (void)referenceCycleEndOld;
    }
    // If referenceCycleEnd exists after checkpoint event, consider this checkpoint for
    // activation/deactivation/counting.
    else
    {
        f_eventCheckpoint_r.checkpoint_p = f_sortedEventCheckpoints.checkpoint_p;
        f_eventCheckpoint_r.timestamp = f_sortedEventCheckpoints.timestamp;
        eventAdded = false;
    }

    return eventAdded;
}

void Alive::checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept
{
    if (&activationEvent == f_eventCheckpoint.checkpoint_p)
    {
        eventTimestamp = f_eventCheckpoint.timestamp;
        switchToOk();
    }
}

void Alive::checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept
{
    if ((&deactivationEvent == f_eventCheckpoint.checkpoint_p) && (aliveStatus != Alive::EStatus::deactivated))
    {
        eventTimestamp = f_eventCheckpoint.timestamp;
        switchToDeactivated();
    }
}

void Alive::checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept
{
    // Accept only alive checkpoint (address is not known/stored) or evaluationEvent.
    // Deactivation event is handled at the end of evaluate function.
    if ((&activationEvent != f_eventCheckpoint.checkpoint_p) &&
        (&deactivationEvent != f_eventCheckpoint.checkpoint_p) && (&syncEvent != f_eventCheckpoint.checkpoint_p))
    {
        if (&evaluationEvent == f_eventCheckpoint.checkpoint_p)
        {
            evaluateRefCycleOutOfOk();
        }
        else
        {
            if (referenceCycleStart == 0U)
            {
                // Alive supervision reference cycle shall later be started with process switch to kRunning
                // Since the interface to EXM is not yet established reference cycle will be started with first
                // checkpoint.
                referenceCycleStart = f_eventCheckpoint.timestamp;
                referenceCycleEnd = referenceCycleStart + k_aliveReferenceCycle;
            }
            indicationCount++;
        }
    }
}

void Alive::evaluateRefCycleOutOfOk(void) noexcept
{
    if (isMinError() || isMaxError())
    {
        if (failedSupervisionCycles < k_failedSupervisionCyclesTolerance)
        {
            switchToFailed();
        }
        else
        {
            switchToExpired(EReason::kFailedToleranceExceeded);
        }
    }
    else
    {
        // No error stay in state OK
        setNextCycle();
    }
}

void Alive::checkTransitionsOutOfFailed(const TimeSortedCheckpointElement f_eventCheckpoint) noexcept
{
    // Accept only alive checkpoint (address is not known/stored) or evaluationEvent.
    // Deactivation event is handled at the end of evaluate function.
    if ((&activationEvent != f_eventCheckpoint.checkpoint_p) &&
        (&deactivationEvent != f_eventCheckpoint.checkpoint_p) && (&syncEvent != f_eventCheckpoint.checkpoint_p))
    {
        if (&evaluationEvent == f_eventCheckpoint.checkpoint_p)
        {
            evaluateRefCycleOutOfFailed();
        }
        else
        {
            indicationCount++;
        }
    }
}

void Alive::evaluateRefCycleOutOfFailed(void) noexcept
{
    if (isMinError() || isMaxError())
    {
        ++failedSupervisionCycles;
        if (failedSupervisionCycles <= k_failedSupervisionCyclesTolerance)
        {
            logExpiredFailedStateDetails();
            setNextCycle();
        }
        else
        {
            switchToExpired(EReason::kFailedToleranceExceeded);
        }
    }
    else
    {
        if (failedSupervisionCycles <= 1U)
        {
            switchToOk();
        }
        else
        {
            failedSupervisionCycles--;
        }
        setNextCycle();
    }
}

void Alive::switchToDeactivated(void) noexcept
{
    aliveStatus = Alive::EStatus::deactivated;
    failedSupervisionCycles = 0U;
    indicationCount = 0U;
    referenceCycleStart = 0U;
    referenceCycleEnd = UINT64_MAX;

    logger_r.LogDebug() << "Alive Supervision (" << getConfigName() << ") switched to DEACTIVATED.";

    pushResultToObservers();
}

void Alive::switchToOk(void) noexcept
{
    aliveStatus = Alive::EStatus::ok;
    failedSupervisionCycles = 0U;
    logger_r.LogDebug() << "Alive Supervision (" << getConfigName() << ") switched to OK.";
    pushResultToObservers();
}

void Alive::switchToFailed(void) noexcept
{
    aliveStatus = Alive::EStatus::failed;
    failedSupervisionCycles++;

    logExpiredFailedStateDetails();
    pushResultToObservers();
    setNextCycle();
}

void Alive::switchToExpired(Alive::EReason reason) noexcept
{
    aliveStatus = Alive::EStatus::expired;

    switch (reason)
    {
        case EReason::kDataLoss:
            logger_r.LogWarn() << "Alive Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data loss.";
            break;
        case EReason::kFailedToleranceExceeded:
        {
            logExpiredFailedStateDetails();
            break;
        }
        default:
            logger_r.LogWarn() << "Alive Supervision (" << getConfigName() << ") switched to EXPIRED";
            break;
    }

    failedSupervisionCycles = k_failedSupervisionCyclesTolerance;
    indicationCount = 0U;
    referenceCycleStart = 0U;
    referenceCycleEnd = UINT64_MAX;
    isDataLossEvent = false;

    pushResultToObservers();
}

void Alive::setNextCycle(void) noexcept
{
    referenceCycleStart = referenceCycleEnd;
    referenceCycleEnd = referenceCycleStart + k_aliveReferenceCycle;
    indicationCount = 0U;
}

bool Alive::isMinError(void) const noexcept
{
    return ((k_isMinCheckDisabled == false) && (indicationCount < k_minAliveIndications));
}

bool Alive::isMaxError(void) const noexcept
{
    return ((k_isMaxCheckDisabled == false) && (indicationCount > k_maxAliveIndications));
}

void Alive::logExpiredFailedStateDetails() const noexcept
{
    const char* failedState = "";
    if (aliveStatus == Alive::EStatus::failed)
    {
        // failedSupervisionCycles == 1 if just switched to FAILED and > 1 if were already in FAILED before
        failedState = (failedSupervisionCycles > 1U) ? "next cycle FAILED" : "switched to FAILED";
    }
    if (aliveStatus == Alive::EStatus::expired)
    {
        failedState = "switched to EXPIRED";
    }

    const bool minError = isMinError();
    const char* indication = ((indicationCount != 1U) ? "indications" : "indication");
    const std::uint64_t aliveIndicationMargin = minError ? k_minAliveIndications : k_maxAliveIndications;
    const char* expectedComparison = minError ? ">=" : "<=";
    logger_r.LogWarn() << "Alive Supervision (" << getConfigName() << ")" << failedState << ", due to"
                       << indicationCount << "reported alive" << indication << "(expected" << expectedComparison
                       << aliveIndicationMargin << "). Failed supervision cycles:" << failedSupervisionCycles << "/"
                       << k_failedSupervisionCyclesTolerance;
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
