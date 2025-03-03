//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef MOCKPROCESS_STATE_TRACKER_HPP_INCLUDED
#define MOCKPROCESS_STATE_TRACKER_HPP_INCLUDED

#include "bosch/vrte/saf/supervision/ProcessStateTracker.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

class MockProcessStateTracker : public ProcessStateTracker
{
public:
    MockProcessStateTracker() : ProcessStateTracker({}, {})
    {
    }

    virtual ~MockProcessStateTracker() = default;

    MOCK_METHOD(void, setMarkProcessActiveAt, (const ifexm::ProcessState::EProcState f_state), (noexcept(true)));
    MOCK_METHOD(bool, isProcessStateRelevant, (const ifexm::ProcessState::EProcState f_state), (const, noexcept(true)));
    MOCK_METHOD(void, setAllProcessesActive, (), (noexcept(true)));
    MOCK_METHOD(ProcessChangeEvent, generateProcessChangeEvent, (const ProcessStateSnapshot& f_processSnapshot_r),
                (noexcept(true)));
    MOCK_METHOD(bool, allProcessesActive, (), (const, noexcept(true)));
};

static MockProcessStateTracker* s_mockProcessStateTracker_p = new MockProcessStateTracker;

ProcessStateTracker::ProcessStateTracker(
    ara::core::Vector<int16_t> f_activeFunctionGroupStates_r,
    ara::core::Vector<ifexm::ProcessState*> f_refProcesses_r = {}) noexcept(false) :
    k_activeFunctionGroupStates(std::move(f_activeFunctionGroupStates_r)),
    k_refProcesses(std::move(f_refProcesses_r)),
    processStates(k_refProcesses.size(), EProcessStateType::kDeactivated),
    processStatesBefore(k_refProcesses.size(), EProcessStateType::kDeactivated)
{
}

void ProcessStateTracker::setMarkProcessActiveAt(const ifexm::ProcessState::EProcState f_state) noexcept(true)
{
    s_mockProcessStateTracker_p->setMarkProcessActiveAt(f_state);
}

bool ProcessStateTracker::isProcessStateRelevant(const ifexm::ProcessState::EProcState f_state) const noexcept(true)
{
    return s_mockProcessStateTracker_p->isProcessStateRelevant(f_state);
}

void ProcessStateTracker::setAllProcessesActive() noexcept(true)
{
    s_mockProcessStateTracker_p->setAllProcessesActive();
}

ProcessStateTracker::ProcessChangeEvent ProcessStateTracker::generateProcessChangeEvent(
    const ProcessStateSnapshot& f_processSnapshot_r) noexcept(true)
{
    return s_mockProcessStateTracker_p->generateProcessChangeEvent(f_processSnapshot_r);
}

bool ProcessStateTracker::allProcessesActive() const noexcept(true)
{
    return s_mockProcessStateTracker_p->allProcessesActive();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
