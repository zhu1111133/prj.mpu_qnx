//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"

#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"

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
    static_assert(std::is_pod<exm::psc::PosixProcess>::value, "exm::psc::PosixProcess is not a POD struct");
    static_assert(std::is_pod<exm::psc::ProcessStateClientErrc>::value,
                  "exm::psc::ProcessStateClientErrc is not a POD type");
}

bool ProcessStateReader::init() noexcept(false)
{
    bool flagInitSuccess{true};

    ara::core::Result<void> initResult{processStateClientPhm.Init()};
    if (!initResult.HasValue())
    {
        logger_r.LogError() << "Process State Reader failed with initialization error (Process State Client):"
                            << initResult.Error().Message();
        flagInitSuccess = false;
    }

    return flagInitSuccess;
}

bool ProcessStateReader::registerProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept(false)
{
    bool flagSuccess{false};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto pairInsertResult = processStateMap.insert({f_processId, &f_processState_r});
    flagSuccess = pairInsertResult.second;

    if (!flagSuccess)
    {
        logger_r.LogError() << "Process State Reader did not register" << f_processState_r.getConfigName();
    }

    return flagSuccess;
}

void ProcessStateReader::registerExmProcessState(ProcessState& f_processState_r) noexcept(false)
{
    exmProcessStateVector.push_back(&f_processState_r);
}

void ProcessStateReader::deregisterProcessState(const int16_t f_processId) noexcept
{
    ara::core::Map<int16_t, ProcessState*>::iterator processMapIterator{processStateMap.find(f_processId)};
    // delete the pair only if process id already exists
    if (processMapIterator != processStateMap.end())
    {
        (void)processStateMap.erase(processMapIterator);
    }
}

bool ProcessStateReader::distributeChanges(const timers::NanoSecondType f_syncTimestamp) noexcept
{
    // Ensure that PosixProcess and ErrorCode::CodeType to be POD, required to give no throw guarantee
    static_assert(std::is_pod<exm::psc::PosixProcess>::value, "exm::psc::PosixProcess is not a POD struct");

    // If push update is pending from previous cycle, push data for last change process state.
    if (isPushPending)
    {
        lastChangedProcess_p->pushData();
        isPushPending = false;
    }

    bool flagSuccess{true};
    bool flagContinue{true};
    do
    {
        ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> resultChangedProcess{
            processStateClientPhm.GetNextChangedPosixProcess()};

        if (resultChangedProcess)
        {
            const auto changedPosixProcess{resultChangedProcess.Value()};
            if (changedPosixProcess)
            {
                logger_r.LogDebug() << "Process with Id" << static_cast<int>(changedPosixProcess->id)
                                    << "changed state FG" << static_cast<int>(changedPosixProcess->funcGroupStateId)
                                    << "PS" << static_cast<int>(changedPosixProcess->processStateId);
                isPushPending = pushUpdateTill(*changedPosixProcess, f_syncTimestamp);
                flagContinue = (!isPushPending);
            }
            else
            {
                // No more process to be parsed by PHM
                flagContinue = false;
            }
        }
        else
        {
            logger_r.LogError() << "Process State Reader failed with error:" << resultChangedProcess.Error().Message();
            flagContinue = false;
            flagSuccess = false;
        }
    } while (flagContinue);

    return flagSuccess;
}

void ProcessStateReader::distributeExmActivation(const timers::NanoSecondType f_timestamp) noexcept
{
    for (auto& exmProcess : exmProcessStateVector)
    {
        exmProcess->setState(ProcessState::EProcState::running);
        exmProcess->setTimestamp(f_timestamp);
        exmProcess->pushData();
    }
}

bool ProcessStateReader::pushUpdateTill(const exm::psc::PosixProcess& f_changedPosixProcess_r,
                                        const timers::NanoSecondType f_syncTimestamp) noexcept
{
    bool isSyncTimestampReached{false};
    ara::core::Map<int16_t, ProcessState*>::iterator processMapIterator{
        processStateMap.find(f_changedPosixProcess_r.id)};
    if (processMapIterator != processStateMap.end())
    {
        processMapIterator->second->setState(translateProcessState(f_changedPosixProcess_r.processStateId));
        processMapIterator->second->setFunctionGroupState(f_changedPosixProcess_r.funcGroupStateId);
        timers::NanoSecondType changedProcessTimestamp{
            timers::TimeConversion::convertToNanoSec(f_changedPosixProcess_r.systemClockTimestamp)};
        processMapIterator->second->setTimestamp(changedProcessTimestamp);

        // If process state change occurred before synchronization timestamp, push data for current cycle.
        if (changedProcessTimestamp <= f_syncTimestamp)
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

constexpr ProcessState::EProcState ProcessStateReader::translateProcessState(
    const exm::apl::State f_processStateExm) noexcept
{
    // Following static assertion ensures consistency of process states in EXM and PHM
    static_assert(static_cast<uint8_t>(ProcessState::EProcState::idle) == static_cast<uint8_t>(exm::apl::State::IDLE),
                  "EXM State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(
        static_cast<uint8_t>(ProcessState::EProcState::starting) == static_cast<uint8_t>(exm::apl::State::STARTING),
        "EXM State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(
        static_cast<uint8_t>(ProcessState::EProcState::init) == static_cast<uint8_t>(exm::apl::State::INITIALIZING),
        "EXM State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(
        static_cast<uint8_t>(ProcessState::EProcState::running) == static_cast<uint8_t>(exm::apl::State::RUNNING),
        "EXM State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(
        static_cast<uint8_t>(ProcessState::EProcState::sigterm) == static_cast<uint8_t>(exm::apl::State::TERMINATING),
        "EXM State Enum and ProcessState::EProcState Enum do not match.");
    static_assert(
        static_cast<uint8_t>(ProcessState::EProcState::off) == static_cast<uint8_t>(exm::apl::State::TERMINATED),
        "EXM State Enum and ProcessState::EProcState Enum do not match.");

    return static_cast<ProcessState::EProcState>(f_processStateExm);
}

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
