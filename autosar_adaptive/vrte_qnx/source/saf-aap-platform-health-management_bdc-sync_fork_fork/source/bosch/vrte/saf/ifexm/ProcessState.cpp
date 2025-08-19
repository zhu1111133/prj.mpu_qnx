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

#include "bosch/vrte/saf/ifexm/ProcessState.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

ProcessState::ProcessState(const ProcessCfg& f_processCfg_r) noexcept(false) :
    Observable<ProcessState>(),
    k_processShortName(f_processCfg_r.processShortName),
    k_processId(f_processCfg_r.processId),
    configuredFunctionGroupStates(f_processCfg_r.configuredFunctionGroupStates),
    processExecutionErrors(f_processCfg_r.processExecutionErrors)
{
    static_cast<void>(0);
}

ara::core::StringView ProcessState::getConfigName() const noexcept
{
    return k_processShortName;
}

int16_t ProcessState::getProcessId() const noexcept
{
    return k_processId;
}

ProcessState::EProcState ProcessState::getState() const noexcept
{
    return eProcState;
}

void ProcessState::setState(ProcessState::EProcState f_processStateId) noexcept
{
    eProcState = f_processStateId;
}

int16_t ProcessState::getFunctionGroupState() const noexcept
{
    return functionGroupState;
}

void ProcessState::setFunctionGroupState(int16_t f_funcGroupStateId) noexcept
{
    functionGroupState = f_funcGroupStateId;
}

timers::NanoSecondType ProcessState::getTimestamp() const noexcept
{
    return timestamp;
}

void ProcessState::setTimestamp(timers::NanoSecondType f_timestamp) noexcept
{
    timestamp = f_timestamp;
}

ProcessCfg::ProcessExecutionError ProcessState::getProcessExecutionError() const noexcept
{
    const auto it{
        std::find(configuredFunctionGroupStates.begin(), configuredFunctionGroupStates.end(), functionGroupState)};

    if (it != configuredFunctionGroupStates.end())
    {
        // process was configured to run in the current function group state
        const std::size_t index{static_cast<std::size_t>(std::distance(configuredFunctionGroupStates.begin(), it))};
        const auto processError{processExecutionErrors.at(index)};
        return processError;
    }

    // Process was not configured to run in the current function group state
    return ProcessCfg::kDefaultProcessExecutionError;
}

void ProcessState::pushData(void) noexcept
{
    pushResultToObservers();
}

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
