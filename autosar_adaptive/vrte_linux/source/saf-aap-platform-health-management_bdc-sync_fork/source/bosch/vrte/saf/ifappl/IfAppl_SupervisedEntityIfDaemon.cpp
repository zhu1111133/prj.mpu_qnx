//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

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

SupervisedEntityIfDaemon::SupervisedEntityIfDaemon(SupervisedEntityHeader* const f_dataExchangeStartLocation_p,
                                                   const char* f_interfaceName_p) :
    SupervisedEntityIf(f_dataExchangeStartLocation_p),
    Observer<ifexm::ProcessState>(),
    k_interfaceName(f_interfaceName_p),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
    setDataExchangeVersionInfo({k_supEntityDataExchangeMajorVersion, k_supEntityDataExchangeMinorVersion,
                                k_supEntityDataExchangeBugfixVersion});
    ringBufferHelper.initialize();
    dataExchangeHeader_p->globalSupervisionStatus = 0U;
    setInstanceSpecifierPath(f_interfaceName_p);
}

const ara::core::String& SupervisedEntityIfDaemon::getInterfaceName(void) const
{
    return k_interfaceName;
}

void SupervisedEntityIfDaemon::setCheckpointBufferSize(const uint16_t f_bufferSize)
{
    ringBufferHelper.setSize(f_bufferSize);
    clearTailingReadElement();
}

void SupervisedEntityIfDaemon::attachCheckpoint(CheckpointObserver& f_checkpoint_r)
{
    checkpointObservers.push_back(&f_checkpoint_r);
}

void SupervisedEntityIfDaemon::updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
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

void SupervisedEntityIfDaemon::checkForNewData(const timers::NanoSecondType f_syncTimestamp)
{
    /// @todo We currently cannot prevent that while reading the checkpoints from daemon.
    //      The application goes crazy and start spamming checkpoints.
    //      Consider the following case:
    //          1. isBufferOverflowed() was checked -> no overflow
    //          2. Start pushNewData...
    //             ASYNC: Application starts flooding the checkpoint ring buffer
    //             => Daemon might push invalid checkpoints to the checkpoint observers!
    //
    // We should in general find a solution for this issue to be multithreading safe.
    // The following options should be looked at:
    // 1. Mutex/Barrieres: Seems to have a security concern
    //    http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.sys_arch/topic/kernel_Sharing_sync.html
    // 2. Semaphore: Seems very runtime expensive
    //    http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.sys_arch/topic/kernel_Semaphores.html
    // 3. Only try to detect the ring buffer overflow e.g.
    //    1. isBufferOverflowed() and safe checked index e.g. 4
    //    2. pushNewData...
    //    3. Check overflow again at saved index, 4 in this case
    //       a: Marker is still empty -> Everything ok
    //       b: Marker was over written -> Overflow happened -> potential incorrect data!
    //       The problem with this approach is the compiler optimization, how do we ensure that the order is
    //       preserved and the value was actually read twice. Use of keyword volatile seems not to be recommended.

    if ((isProcessRestarted == true) && (status == EInternalState::kInactiveOverflow))
    {
        isProcessRestarted = false;
        ringBufferHelper.setOverflowIndication();
        pushOverflowInfoToCheckpointObservers();
    }

    if ((isActivateRequest == true) && (status != EInternalState::kInactiveOverflow))
    {
        status = EInternalState::kActive;
    }

    if (status == EInternalState::kActive)
    {
        if (isBufferOverflowed())
        {
            logger_r.LogWarn() << "SupervisedEntityInterface: Potential data loss of checkpoint ring buffer occurred."
                               << "Instance:" << dataExchangeHeader_p->instanceSpecifierPath;
            ringBufferHelper.setOverflowIndication();
            pushOverflowInfoToCheckpointObservers();
            status = EInternalState::kInactiveOverflow;
        }
        else
        {
            // A snapshot of the write index is taken in addition to the synchronisation timestamp,
            // since the timestamp resolution is limited (expected ~1ms).
            // The write index snapshot shall prevent that ring buffer elements are read, which are written in parallel
            // by the application.
            uint16_t snapshotOfWriteIndex{ringBufferHelper.getWriteIndex()};

            pushNewDataToCheckpointObservers(snapshotOfWriteIndex, f_syncTimestamp);
            clearTailingReadElement();
        }
    }

    if ((isDeactivateRequest == true) && (status != EInternalState::kInactiveOverflow))
    {
        status = EInternalState::kInactive;
        isActivateRequest = false;
        isDeactivateRequest = false;
    }
}

timers::NanoSecondType SupervisedEntityIfDaemon::getCheckpointTimestamp(const uint16_t f_bufferIndex) const
{
    timers::NanoSecondType timestamp{0U};
    uint16_t sizeOfCheckpointRingBuffer{ringBufferHelper.getSize()};
    CheckpointBufferElement* checkpointRingBufferElement_p;

    if (f_bufferIndex < sizeOfCheckpointRingBuffer)
    {
        checkpointRingBufferElement_p = getCheckpointBufferElement(f_bufferIndex);
        timestamp = checkpointRingBufferElement_p->timestamp;
    }

    return timestamp;
}

uint32_t SupervisedEntityIfDaemon::getCheckpointId(const uint16_t f_bufferIndex) const
{
    uint32_t identification{0U};
    uint16_t sizeOfCheckpointRingBuffer{ringBufferHelper.getSize()};
    CheckpointBufferElement* checkpointRingBufferElement_p;

    if (f_bufferIndex < sizeOfCheckpointRingBuffer)
    {
        checkpointRingBufferElement_p = getCheckpointBufferElement(f_bufferIndex);
        identification = checkpointRingBufferElement_p->checkpointId;
    }

    return identification;
}

bool SupervisedEntityIfDaemon::isBufferOverflowed(void) const
{
    bool isOverflow{false};
    CheckpointBufferElement* tailingLastReadElement_p;
    uint16_t readIndex{ringBufferHelper.getReadIndex()};
    uint16_t decrementedReadIndex{ringBufferHelper.getIndexDecrement(readIndex)};

    tailingLastReadElement_p = getCheckpointBufferElement(decrementedReadIndex);

    // Since checkpointId 0U is a valid Id we only rely on the timestamp, since the timestamp should never be 0.
    if (tailingLastReadElement_p->timestamp != 0U)
    {
        // It is expected that the tailing last read element was cleared, if there is new data it means
        // the ring buffer was completely filled from the application side or worse it has completely overwritten it.
        isOverflow = true;
    }
    return isOverflow;
}

void SupervisedEntityIfDaemon::setDataExchangeVersionInfo(const VersionInfo f_dataExchangeVersionInfo) const
{
    dataExchangeHeader_p->dataExchangeVersionInfo.majorVersion = f_dataExchangeVersionInfo.majorVersion;
    dataExchangeHeader_p->dataExchangeVersionInfo.minorVersion = f_dataExchangeVersionInfo.minorVersion;
    dataExchangeHeader_p->dataExchangeVersionInfo.bugfixVersion = f_dataExchangeVersionInfo.bugfixVersion;
}

void SupervisedEntityIfDaemon::setInstanceSpecifierPath(const char* const f_instanceSpecifierPath_p) const
{
    (void)strncpy(dataExchangeHeader_p->instanceSpecifierPath, f_instanceSpecifierPath_p,
                  sizeof(dataExchangeHeader_p->instanceSpecifierPath));
    // In case the given instance specifier was longer than 'instanceSpecifierPath' null-terminated string is not longer
    // guaranteed. Null-termination is required.
    // If source is smaller the destination is padded with 0, in case there is no 0 at the end the source was
    // a longer string. (avoid using of strlen() -> Misra Warning)
    dataExchangeHeader_p->instanceSpecifierPath[sizeof(dataExchangeHeader_p->instanceSpecifierPath) - 1U] = '\0';
}

void SupervisedEntityIfDaemon::clearTailingReadElement(void) const
{
    CheckpointBufferElement* checkpointRingBufferElement_p;
    uint16_t readIndex{ringBufferHelper.getReadIndex()};
    uint16_t decrementedReadIndex{ringBufferHelper.getIndexDecrement(readIndex)};

    checkpointRingBufferElement_p = getCheckpointBufferElement(decrementedReadIndex);

    checkpointRingBufferElement_p->timestamp = 0U;
    checkpointRingBufferElement_p->checkpointId = 0U;
}

void SupervisedEntityIfDaemon::pushNewDataToCheckpointObservers(const uint16_t f_writeIndexSnapshot,
                                                                const timers::NanoSecondType f_syncTimestamp)
{
    uint16_t amountOfReceivedCheckpoints{0U};
    uint16_t readIndex{ringBufferHelper.getReadIndex()};

    amountOfReceivedCheckpoints = ringBufferHelper.getIndexDifference(readIndex, f_writeIndexSnapshot);

    if (amountOfReceivedCheckpoints > 0U)
    {
        logger_r.LogDebug() << "SupervisedEntityInterface: Amount of checkpoints in buffer:"
                            << amountOfReceivedCheckpoints << "Instance" << dataExchangeHeader_p->instanceSpecifierPath;
    }

    for (uint16_t receivedCheckpoint{0U}; receivedCheckpoint < amountOfReceivedCheckpoints; receivedCheckpoint++)
    {
        readIndex = ringBufferHelper.getReadIndex();

        if (getCheckpointTimestamp(readIndex) > f_syncTimestamp)
        {
            // Data shall only be read till a daemon wide synchronization timestamp
            // Newer data is not be considered
            break;
        }

        for (auto& observer : checkpointObservers)
        {
            if (getCheckpointId(readIndex) == observer->getId())
            {
                observer->pushData(getCheckpointTimestamp(readIndex));
            }
        }

        ringBufferHelper.incrementReadIndex();
    }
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
