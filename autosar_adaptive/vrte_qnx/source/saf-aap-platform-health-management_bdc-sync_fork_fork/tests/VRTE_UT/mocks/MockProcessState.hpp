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
#ifndef MOCKPROCESSSTATE_HPP_INCLUDED
#define MOCKPROCESSSTATE_HPP_INCLUDED

#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

ifexm::ProcessCfg s_mockProcessCfg1;

class MockProcessState : public ProcessState
{
public:
    MockProcessState(const ProcessCfg& f_processCfg_r) noexcept(false) : ProcessState(f_processCfg_r)
    {
    }

    virtual ~MockProcessState() = default;

    MOCK_METHOD((ara::core::StringView), getConfigName, (), (const noexcept));
    MOCK_METHOD((int16_t), getProcessId, (), (const noexcept));
    MOCK_METHOD((ProcessState::EProcState), getState, (), (const noexcept));
    MOCK_METHOD(void, setState, (ProcessState::EProcState f_processStateId), (noexcept));
    MOCK_METHOD((int16_t), getFunctionGroupState, (), (const noexcept));
    MOCK_METHOD(void, setFunctionGroupState, (int16_t f_funcGroupStateId), (noexcept));
    MOCK_METHOD((timers::NanoSecondType), getTimestamp, (), (const, noexcept));
    MOCK_METHOD(void, setTimestamp, (timers::NanoSecondType f_timestamp), (noexcept));
    MOCK_METHOD(void, pushData, (), (noexcept));
    MOCK_METHOD(ProcessCfg::ProcessExecutionError, getProcessExecutionError, (), (const, noexcept));
};

MockProcessState* s_mockProcessState_p = new MockProcessState(s_mockProcessCfg1);

constexpr ProcessCfg::ProcessExecutionError ProcessCfg::kDefaultProcessExecutionError;

ProcessState::ProcessState(const ProcessCfg& f_processCfg_r) noexcept(false) :
    Observable<ProcessState>(),
    k_processShortName(f_processCfg_r.processShortName),
    k_processId(f_processCfg_r.processId)
{
    (void)f_processCfg_r.processShortName;
}

ara::core::StringView ProcessState::getConfigName() const noexcept
{
    return s_mockProcessState_p->getConfigName();
}

int16_t ProcessState::getProcessId(void) const noexcept
{
    return s_mockProcessState_p->getProcessId();
}

ProcessState::EProcState ProcessState::getState() const noexcept
{
    return s_mockProcessState_p->getState();
}

void ProcessState::setState(ProcessState::EProcState f_processStateId) noexcept
{
    s_mockProcessState_p->setState(f_processStateId);
}

int16_t ProcessState::getFunctionGroupState() const noexcept
{
    return s_mockProcessState_p->getFunctionGroupState();
}

void ProcessState::setFunctionGroupState(int16_t f_funcGroupStateId) noexcept
{
    s_mockProcessState_p->setFunctionGroupState(f_funcGroupStateId);
}

timers::NanoSecondType ProcessState::getTimestamp() const noexcept
{
    return s_mockProcessState_p->getTimestamp();
}

void ProcessState::setTimestamp(timers::NanoSecondType f_timestamp) noexcept
{
    s_mockProcessState_p->setTimestamp(f_timestamp);
}

void ProcessState::pushData() noexcept
{
    s_mockProcessState_p->pushData();
}

ProcessCfg::ProcessExecutionError ProcessState::getProcessExecutionError() const noexcept
{
    return s_mockProcessState_p->getProcessExecutionError();
}

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
