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

#include "bosch/vrte/saf/supervision/Logical.hpp"

#include <cassert>

#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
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

// cppcheck-suppress constParameter
Logical::GraphElement::GraphElement(ifappl::CheckpointObserver& f_checkpoint_r, const bool f_isFinal) noexcept :
    k_isFinalCheckpoint(f_isFinal), trackedCheckpoint_r(f_checkpoint_r)
{
    // Satisfy Misra for minimum number of instructions
    static_cast<void>(0);
}

void Logical::GraphElement::GraphElement::addValidNextGraphElement(GraphElement& f_element_r) noexcept(false)
{
    validNextElements.push_back(&f_element_r);
}

ifappl::CheckpointObserver* Logical::GraphElement::getTrackedCheckpoint(void) const noexcept
{
    return &trackedCheckpoint_r;
}

bool Logical::GraphElement::isFinal(void) const noexcept
{
    return k_isFinalCheckpoint;
}

Logical::GraphElement::EResult Logical::GraphElement::getNextElement(
    GraphElement*& f_returnElement_pr, const ifappl::CheckpointObserver& f_checkpoint_r) const noexcept
{
    EResult result{Logical::GraphElement::EResult::error};

    for (auto& validNextGraphElement : validNextElements)
    {
        if (validNextGraphElement->getTrackedCheckpoint() == &f_checkpoint_r)
        {
            f_returnElement_pr = validNextGraphElement;
            if (f_returnElement_pr->isFinal())
            {
                result = Logical::GraphElement::EResult::validFinal;
            }
            else
            {
                result = Logical::GraphElement::EResult::valid;
            }
        }
    }

    return result;
}

Logical::Graph::Graph(ara::core::Vector<GraphElement*>& f_entries_r,
                      ara::core::Vector<GraphElement>& f_graphElements_r) noexcept :
    elements(std::move(f_graphElements_r)), entries(std::move(f_entries_r))
{
}

bool Logical::Graph::isValidTransition(const ifappl::CheckpointObserver& f_checkpoint_r) noexcept
{
    bool isValid{true};
    if (!isGraphActive)
    {
        if (isValidEntry(f_checkpoint_r))
        {
            isGraphActive = true;
        }
        else
        {
            isValid = false;
        }
    }
    else
    {
        Logical::GraphElement::EResult result{
            currentGraphPosition_p->getNextElement(currentGraphPosition_p, f_checkpoint_r)};
        if (Logical::GraphElement::EResult::validFinal == result)
        {
            isGraphActive = false;
        }
        else if (Logical::GraphElement::EResult::error == result)
        {
            isValid = false;
        }
        else
        {
            // transition was valid
        }
    }

    return isValid;
}

bool Logical::Graph::isActive() const noexcept
{
    return isGraphActive;
}

const Logical::GraphElement* Logical::Graph::getCurrentGraphPosition() const noexcept
{
    return currentGraphPosition_p;
}

bool Logical::Graph::isValidEntry(const ifappl::CheckpointObserver& f_checkpoint_r) noexcept
{
    bool isEntry{false};

    for (auto& entry : entries)
    {
        if (entry->getTrackedCheckpoint() == &f_checkpoint_r)
        {
            isEntry = true;
            currentGraphPosition_p = entry;
            break;
        }
    }
    return isEntry;
}

Logical::Logical(const LogicalSupervisionCfg& f_logicalCfg_r) noexcept(false) :
    ICheckpointSupervision(f_logicalCfg_r.cfgName_p),
    Observable<Logical>(),
    failureInfo(),
    k_activeFunctionGroupStates(f_logicalCfg_r.refFuntionGroupStates_r),
    k_refProcesses(f_logicalCfg_r.refProcesses_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingCheckpointBuffer(
        common::TimeSortingBuffer<TimeSortedCheckpointElement>(f_logicalCfg_r.checkpointBufferSize))
{
    for (size_t index{0U}; index < k_refProcesses.size(); index++)
    {
        isProcessActive.push_back(false);
    }

    assert((logicalStatus == EStatus::deactivated) &&
           ("Logical Supervision must start in deactivated state, see SWS_PHM_00204"));
}

void Logical::addGraph(ara::core::Vector<GraphElement*>& f_graphEntries_r,
                       ara::core::Vector<GraphElement>& f_graphElements_r) noexcept(false)
{
    for (auto& graphElement : f_graphElements_r)
    {
        graphElement.getTrackedCheckpoint()->attachObserver(*this);
    }
    graph_p = std::make_unique<Graph>(f_graphEntries_r, f_graphElements_r);
}

void Logical::updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept (true)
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
        else if (!timeSortingCheckpointBuffer.push({&f_observable_r, timestamp}, timestamp))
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

void Logical::updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
{
    bool allActive{true};
    for (size_t index{0U}; index < k_refProcesses.size(); index++)
    {
        if (k_refProcesses.at(index) == (&f_observable_r))
        {
            storeProcessState(index, f_observable_r);
        }
        allActive = allActive && isProcessActive[index];
    }

    // Activation
    if (allActive)
    {
        if (isActivateRequest == false)
        {
            // Update event that caused activation request
            wasActivatedInCycle = true;

            // Store timestamp of event into sorting buffer
            timers::NanoSecondType timestamp{f_observable_r.getTimestamp()};
            activationEvent.pushData(timestamp);
            if (!timeSortingCheckpointBuffer.push({&activationEvent, timestamp}, timestamp))
            {
                isDataLossEvent = true;
                eventTimestamp = lastSyncTimestamp;
            }
        }
    }

    isActivateRequest = allActive;
}

void Logical::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    if (isDataLossEvent)
    {
        // In case of data loss event, state transition from deactivated to expired is accepted.
        if (Logical::EStatus::expired != logicalStatus)
        {
            switchToExpired(EReason::kDataLoss);
        }
        isDataLossEvent = false;
        timeSortingCheckpointBuffer.clear();
        isLastActivateRequest = isActivateRequest;
        wasActivatedInCycle = false;
        lastSyncTimestamp = f_syncTimestamp;
        return;
    }

    TimeSortedCheckpointElement* sortedCheckpoints_p{timeSortingCheckpointBuffer.getNextElement()};

    while (sortedCheckpoints_p != nullptr)
    {
        assert((sortedCheckpoints_p->timestamp <= f_syncTimestamp) &&
               "Logical supervision: Checkpoint events are reported beyond syncTimestamp.");

        switch (logicalStatus)
        {
            case Logical::EStatus::deactivated:
            {
                checkTransitionsOutOfDeactivated(*sortedCheckpoints_p);
                break;
            }

            case Logical::EStatus::ok:
            {
                checkTransitionsOutOfOk(*sortedCheckpoints_p);
                break;
            }

            case Logical::EStatus::expired:
            {
                // Logical::EStatus::expired can only be exited with a switch to deactivated.
                // A common switch to deactivation is handled in the end, therefore nothing additionally has to be done
                // for this state.
                break;
            }

            default:
            {
                eventTimestamp = lastSyncTimestamp;
                switchToExpired(EReason::kDataCorruption);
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

Logical::EStatus Logical::getStatus(void) const
{
    return logicalStatus;
}

timers::NanoSecondType Logical::getTimestamp(void) const noexcept
{
    return eventTimestamp;
}

void Logical::checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if (&activationEvent == f_sortedCheckpoint.checkpoint_p)
    {
        eventTimestamp = f_sortedCheckpoint.timestamp;
        switchToOk();
    }
    else
    {
        logger_r.LogDebug() << "Logical Supervision (" << getConfigName() << ") is ignoring reported checkpoint"
                            << f_sortedCheckpoint.checkpoint_p->getId() << "as state is deactivated.";
    }
}

void Logical::checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    if ((&deactivationEvent == f_sortedCheckpoint.checkpoint_p) && (logicalStatus != Logical::EStatus::deactivated))
    {
        eventTimestamp = f_sortedCheckpoint.timestamp;
        switchToDeactivated();
    }
}

void Logical::checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept
{
    // Accept only logical checkpoint (address is not known/stored).
    // Deactivation event is handled at the end of evaluate function.
    if ((&activationEvent != f_sortedCheckpoint.checkpoint_p) &&
        (&deactivationEvent != f_sortedCheckpoint.checkpoint_p))
    {
        eventTimestamp = f_sortedCheckpoint.timestamp;
        if (!isValidGraphTransition(*f_sortedCheckpoint.checkpoint_p))
        {
            failureInfo = ExpiredFailureInfo();
            if (graph_p && graph_p->isActive())
            {
                // invalid graph transition received
                failureInfo.currentCheckpointId = graph_p->getCurrentGraphPosition()->getTrackedCheckpoint()->getId();
            }
            else
            {
                // inactive and reported checkpoint was no valid entrypoint
                // no current graph position exists
            }
            failureInfo.reportedCheckpointId = f_sortedCheckpoint.checkpoint_p->getId();
            switchToExpired(EReason::kInvalidTransition);
        }
    }
}

void Logical::switchToDeactivated(void) noexcept
{
    logger_r.LogDebug() << "Logical Supervision (" << getConfigName() << ") switched to DEACTIVATED.";
    logicalStatus = Logical::EStatus::deactivated;
    pushResultToObservers();
}

void Logical::switchToOk(void) noexcept
{
    logger_r.LogDebug() << "Logical Supervision (" << getConfigName() << ") switched to OK.";
    logicalStatus = Logical::EStatus::ok;
    pushResultToObservers();
}

void Logical::switchToExpired(EReason reason) noexcept
{
    switch (reason)
    {
        case EReason::kDataLoss:
            logger_r.LogWarn() << "Logical Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data loss";
            break;
        case EReason::kInvalidTransition:
        {
            if (graph_p && graph_p->isActive())
            {
                logger_r.LogWarn()
                    << "Logical Supervision (" << getConfigName()
                    << ") switched to EXPIRED due to invalid graph transition. There is no transition from checkpoint"
                    << failureInfo.currentCheckpointId << "to" << failureInfo.reportedCheckpointId;
            }
            else
            {
                logger_r.LogWarn() << "Logical Supervision (" << getConfigName()
                                   << ") switched to EXPIRED due to invalid graph entry. Reported checkpoint"
                                   << failureInfo.reportedCheckpointId << "is no initial checkpoint";
            }
            break;
        }
        default:
            logger_r.LogWarn() << "Logical Supervision (" << getConfigName()
                               << ") switched to EXPIRED, due to data corruption";
            break;
    }

    logicalStatus = Logical::EStatus::expired;
    pushResultToObservers();
}

bool Logical::isValidGraphTransition(const ifappl::CheckpointObserver& f_checkpoint_r) const noexcept
{
    bool isValid{false};
    if (graph_p.get() != nullptr)
    {
        isValid = graph_p->isValidTransition(f_checkpoint_r);
    }
    return isValid;
}

void Logical::storeProcessState(size_t f_refProcessIndex, const ifexm::ProcessState& f_processState_r) noexcept
{
    ifexm::ProcessState::EProcState state{f_processState_r.getState()};

    if ((ifexm::ProcessState::EProcState::init == state) || (ifexm::ProcessState::EProcState::running == state))
    {
        isProcessActive[f_refProcessIndex] = isActiveFunctionGroup(f_processState_r.getFunctionGroupState());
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
                eventTimestamp = lastSyncTimestamp;
            }
        }
        // Expired -> Deactivated is possible only when deactivation event is successfully pushed to buffer.
        // If deactivation event is dropped due to data loss, active state is to be retained so that another
        // deactivation event may be successfully stored to get out of state "expired".
        if (!isDataLossEvent)
        {
            isProcessActive[f_refProcessIndex] = false;
        }
    }
    else
    {
        // No Process state needs to be stored
    }
}

bool Logical::isActiveFunctionGroup(const int16_t f_stateId) const noexcept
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

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
