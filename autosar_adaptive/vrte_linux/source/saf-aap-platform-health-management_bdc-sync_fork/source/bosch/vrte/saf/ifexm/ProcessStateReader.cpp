//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

/* RULECHECKER_comment(0, 3, check_incomplete_data_member_construction, "Member processStateClientPhm is \
initialized using other member functions instead of member initializer list.", true_no_defect) */
ProcessStateReader::ProcessStateReader() :
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

bool ProcessStateReader::init() noexcept(false)
{
    bool flagInitSuccess = true;

    auto initResult = processStateClientPhm.Init();
    if (!initResult.HasValue())
    {
        logger_r.LogError() << "Process State Reader failed with initialization error (Process State Client):"
                            << static_cast<ara::core::String>(initResult.Error().Message());
        flagInitSuccess = false;
    }

    return flagInitSuccess;
}

bool ProcessStateReader::registerProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept(false)
{
    bool flagSuccess{false};

    auto pairInsertResult = processStateMap.insert({f_processId, &f_processState_r});
    flagSuccess = pairInsertResult.second;

    if (!flagSuccess)
    {
        logger_r.LogError() << "Process State Reader did not register" << f_processState_r.getConfigName();
    }

    return flagSuccess;
}

void ProcessStateReader::deregisterProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept
{
    ara::core::Map<int16_t, ProcessState*>::iterator processMapIterator = processStateMap.find(f_processId);
    // delete the pair only if process id already exists
    if (processMapIterator != processStateMap.end())
    {
        (void)processStateMap.erase(processMapIterator);
    }
    static_cast<void>(f_processState_r);
}

bool ProcessStateReader::distributeChanges(const timers::NanoSecondType f_syncTimestamp)
{
    bool flagSuccess{true};

    // If push update is pending from previous cycle, push data for last change process state.
    if (isPushPending)
    {
        lastChangedProcess_p->pushData();
        isPushPending = false;
    }

    if (processStateClientPhm.AnyProcessStateChanged())
    {
        bool flagContinue = true;
        do
        {
            auto resultChangedProcess = processStateClientPhm.GetNextChangedPosixProcess();

            if (processStateClientPhm.QueuedPosixProcessesOverflow())
            {
                logger_r.LogError() << "Process State Reader failed with queue overflow.";
                flagSuccess = false;
                flagContinue = false;
            }
            else
            {
                if (resultChangedProcess.HasValue())
                {
                    auto changedPosixProcess = resultChangedProcess.Value();
                    logger_r.LogDebug() << "Process with Id" << static_cast<int>(changedPosixProcess.id)
                                        << "changed state FG" << static_cast<int>(changedPosixProcess.funcGroupStateId)
                                        << "PS" << static_cast<int>(changedPosixProcess.processStateId);
                    isPushPending = pushUpdateTill(changedPosixProcess, f_syncTimestamp);
                    flagContinue = (!isPushPending);
                }
                else
                {
                    // No more process to be parsed by PHM
                    flagContinue = false;
                }
                flagSuccess = true;
            }
        } while (flagContinue);
    }

    return flagSuccess;
}

bool ProcessStateReader::pushUpdateTill(const xaap::exm::psc::PosixProcess& f_changedPosixProcess_r,
                                        const timers::NanoSecondType f_syncTimestamp)
{
    bool isSyncTimestampReached{false};
    ara::core::Map<int16_t, ProcessState*>::iterator processMapIterator =
        processStateMap.find(f_changedPosixProcess_r.id);
    if (processMapIterator != processStateMap.end())
    {
        processMapIterator->second->setState(translateProcessState(f_changedPosixProcess_r.processStateId));
        processMapIterator->second->setFunctionGroupState(f_changedPosixProcess_r.funcGroupStateId);
        processMapIterator->second->setTimestamp(f_changedPosixProcess_r.timestamp);

        // If process state change occurred before synchronization timestamp, push data for current cycle.
        if (f_changedPosixProcess_r.timestamp <= f_syncTimestamp)
        {
            processMapIterator->second->pushData();
        }
        // If process state change occurred after synchronization timestamp, push data in the beginning of next cycle.
        else
        {
            lastChangedProcess_p = processMapIterator->second;
            isSyncTimestampReached = true;
        }
    }
    return isSyncTimestampReached;
}

ProcessState::EProcState ProcessStateReader::translateProcessState(
    const xaap::exm::apl::ApplicationInstance::State f_processStateExm) noexcept
{
    // Following static assertion ensures consistency of process states in EXM and PHM
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::idle) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::IDLE),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::starting) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::STARTING),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::init) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::INITIALIZING),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::running) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::RUNNING),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::sigterm) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::TERMINATING),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::off) ==
                      static_cast<uint8_t>(xaap::exm::apl::ApplicationInstance::State::TERMINATED),
                  "EXM ApplicationInstance::State Enum and ProcessState::EProcState Enum do not match.");

    return static_cast<ProcessState::EProcState>(f_processStateExm);
}

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
