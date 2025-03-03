//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"

#include <cstring>

#include "bosch/vrte/saf/ifexm/ProcessState.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

SupervisedEntityIfDaemon::SupervisedEntityIfDaemon(CheckpointIpcServer& f_ipcServer_r, const char* f_interfaceName_p) :
    Observer<ifexm::ProcessState>(),
    k_interfaceName(f_interfaceName_p),
    ipcserver_r(f_ipcServer_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

const ara::core::String& SupervisedEntityIfDaemon::getInterfaceName(void) const noexcept(true)
{
    return k_interfaceName;
}

void SupervisedEntityIfDaemon::attachCheckpoint(CheckpointObserver& f_checkpoint_r) noexcept(false)
{
    checkpointObservers.push_back(&f_checkpoint_r);
}

void SupervisedEntityIfDaemon::updateData(const ifexm::ProcessState& f_observable_r) noexcept(true)
{
    ifexm::ProcessState::EProcState state{f_observable_r.getState()};

    if ((ifexm::ProcessState::EProcState::init == state) || (ifexm::ProcessState::EProcState::running == state))
    {
        if (isDeactivateRequest)
        {
            isProcessRestarted = true;
        }
        isActivateRequest = true;
        isDeactivateRequest = false;
    }
    else if (ifexm::ProcessState::EProcState::off == state)
    {
        isDeactivateRequest = true;
    }
    else
    {
        // do nothing
    }
}

void SupervisedEntityIfDaemon::checkForNewData(const timers::NanoSecondType f_syncTimestamp) noexcept(true)
{
    if ((isActivateRequest == true) && (status == EInternalState::kInactive))
    {
        // Process was activated in the last cycle
        status = EInternalState::kActive;
    }

    switch (status)
    {
        case EInternalState::kActive:
        {
            if (ipcserver_r.hasOverflow())
            {
                handleOverflow();
                break;
            }

            const auto readingFromIpcSuccessful = pushNewDataToCheckpointObservers(f_syncTimestamp);
            if (!readingFromIpcSuccessful)
            {
                handleOverflow();
                break;
            }

            if (isDeactivateRequest)
            {
                // Process got deactivated in the last cycle
                status = EInternalState::kInactive;
                isActivateRequest = false;
                isDeactivateRequest = false;
            }
            break;
        }
        case EInternalState::kInactiveOverflow:
        {
            if (isProcessRestarted)
            {
                // Notify observers again about the overflow, when the process got restarted.
                // Shared memory is still broken, even after restart of the process.
                isProcessRestarted = false;
                pushOverflowInfoToCheckpointObservers();
            }
            break;
        }
        case EInternalState::kInactive:
        {
            // Nothing to do here, process is not running
            break;
        }
        default:
            // impossible to reach
            break;
    };
}

void SupervisedEntityIfDaemon::handleOverflow()
{
    logger_r.LogWarn() << "SupervisedEntityInterface: Potential data loss of checkpoint ring buffer occurred."
                       << "Instance:" << k_interfaceName;
    pushOverflowInfoToCheckpointObservers();
    status = EInternalState::kInactiveOverflow;
}

void SupervisedEntityIfDaemon::pushCheckpointToObservers(CheckpointBufferElement& f_elem_r)
{
    for (auto& observer : checkpointObservers)
    {
        if (f_elem_r.checkpointId == observer->getId())
        {
            observer->pushData(f_elem_r.timestamp);
        }
    }
}

bool SupervisedEntityIfDaemon::pushNewDataToCheckpointObservers(const timers::NanoSecondType f_syncTimestamp)
{
    using IpcResult = CheckpointIpcServer::EIpcPeekResult;
    std::uint32_t amountOfReceivedCheckpoints{0U};
    CheckpointBufferElement* elem_p{nullptr};
    IpcResult result{IpcResult::kOk};
    bool success{true};
    while (true)
    {
        result = ipcserver_r.peek(elem_p);
        if ((result == IpcResult::kOk) && (elem_p->timestamp <= f_syncTimestamp))
        {
            // Checkpoint belongs to this cycle, push it to observers
            pushCheckpointToObservers(*elem_p);
            ++amountOfReceivedCheckpoints;
            elem_p = nullptr;
            if (!ipcserver_r.pop())
            {
                // Removing an element from the ipc channel failed
                // If this ever happens, the ipc channel is corrupted
                success = false;
                break;
            }
        }
        else if ((result == IpcResult::kOk) && (elem_p->timestamp > f_syncTimestamp))
        {
            // Next checkpoint already belongs to next cycle, stop reading
            success = true;
            break;
        }
        else if (result == IpcResult::kNoDataToRead)
        {
            // No more data available for reading
            success = true;
            break;
        }
        else
        {
            // There was an error reading from the ipc channel
            // If this ever happens, the ipc channel is corrupted
            success = false;
            break;
        }
    }

    if (amountOfReceivedCheckpoints > 0U)
    {
        logger_r.LogDebug() << "SupervisedEntityInterface: Amount of checkpoints in buffer:"
                            << amountOfReceivedCheckpoints << "Instance" << k_interfaceName;
    }

    return success;
}

void SupervisedEntityIfDaemon::pushOverflowInfoToCheckpointObservers(void) const
{
    for (auto& observer : checkpointObservers)
    {
        observer->setDataLossEvent(true);
        observer->pushData(static_cast<timers::NanoSecondType>(0));
    }
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
