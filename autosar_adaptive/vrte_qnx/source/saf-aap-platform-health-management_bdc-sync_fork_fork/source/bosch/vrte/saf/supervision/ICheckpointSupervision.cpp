//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) 2020 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"

#include <cassert>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

ICheckpointSupervision::ICheckpointSupervision(const CheckpointSupervisionCfg& f_supervisionConfig_r) :
    ISupervision(f_supervisionConfig_r.cfgName_p),
    Observer<ifappl::CheckpointObserver>(),
    Observer<ifexm::ProcessState>(),
    processExecErrs()
{
    for (const auto* process_p : f_supervisionConfig_r.refProcesses_r)
    {
        processExecErrs.insert({process_p, ifexm::ProcessCfg::kDefaultProcessExecutionError});
    }
}

timers::NanoSecondType ICheckpointSupervision::getTimestampOfUpdateEvent(
    const TimeSortedUpdateEvent f_updateEvent) noexcept(true)
{
    timers::NanoSecondType timestamp{0U};
    if (ara::core::holds_alternative<ProcessStateTracker::ProcessStateSnapshot>(f_updateEvent))
    {
        timestamp = f_updateEvent.get<ProcessStateTracker::ProcessStateSnapshot>()->timestamp;
    }
    else if (ara::core::holds_alternative<CheckpointSnapshot>(f_updateEvent))
    {
        timestamp = f_updateEvent.get<CheckpointSnapshot>()->timestamp;
    }
    else
    {
        assert(ara::core::holds_alternative<SyncSnapshot>(f_updateEvent));
        // coverity[cert_exp34_c_violation] SyncSnapshot type is stored also check assert above
        // coverity[dereference] SyncSnapshot type is stored also check assert above
        timestamp = *(f_updateEvent.get<SyncSnapshot>());
    }

    return timestamp;
}

ICheckpointSupervision::EUpdateEventType ICheckpointSupervision::getEventType(
    ProcessStateTracker& f_processTracker_r, const TimeSortedUpdateEvent f_updateEvent) noexcept(true)
{
    ICheckpointSupervision::EUpdateEventType currentUpdateType{ICheckpointSupervision::EUpdateEventType::kNoChange};

    if (ara::core::holds_alternative<ProcessStateTracker::ProcessStateSnapshot>(f_updateEvent))
    {
        const auto processStateSnapshot{*(f_updateEvent.get<ProcessStateTracker::ProcessStateSnapshot>())};
        const auto processEvent{f_processTracker_r.generateProcessChangeEvent(processStateSnapshot)};

        setProcessExecutionErrorForProcess(processStateSnapshot.identifier_p, processStateSnapshot.executionError);

        if (processEvent.changeType == ProcessStateTracker::EProcessChangeType::kActivation)
        {
            currentUpdateType = ICheckpointSupervision::EUpdateEventType::kActivation;
        }
        else if (processEvent.changeType == ProcessStateTracker::EProcessChangeType::kDeactivation)
        {
            currentUpdateType = ICheckpointSupervision::EUpdateEventType::kDeactivation;
        }
        else if (processEvent.changeType == ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash)
        {
            currentUpdateType = ICheckpointSupervision::EUpdateEventType::kRecoveredFromCrash;
        }
        else
        {
            currentUpdateType = ICheckpointSupervision::EUpdateEventType::kNoChange;
        }
    }
    else if (ara::core::holds_alternative<CheckpointSnapshot>(f_updateEvent))
    {
        // Address for checkpoint is not known/stored
        currentUpdateType = ICheckpointSupervision::EUpdateEventType::kCheckpoint;
    }
    else
    {
        assert(ara::core::holds_alternative<SyncSnapshot>(f_updateEvent));
        currentUpdateType = ICheckpointSupervision::EUpdateEventType::kSync;
    }

    return currentUpdateType;
}

ifexm::ProcessCfg::ProcessExecutionError ICheckpointSupervision::getProcessExecutionError(void) const noexcept(true)
{
    return lastProcessExecutionError;
}

ifexm::ProcessCfg::ProcessExecutionError ICheckpointSupervision::getProcessExecutionErrorForProcess(
    const ifexm::ProcessState* f_process_p) noexcept(true)
{
    assert(processExecErrs.find(f_process_p) != processExecErrs.end());
    return processExecErrs[f_process_p];
}

void ICheckpointSupervision::setProcessExecutionErrorForProcess(
    const ifexm::ProcessState* f_process_p, ifexm::ProcessCfg::ProcessExecutionError f_error) noexcept(true)
{
    assert(processExecErrs.find(f_process_p) != processExecErrs.end());
    processExecErrs[f_process_p] = f_error;
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
