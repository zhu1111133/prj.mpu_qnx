//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=================================================================================

#ifndef MOCKDEADLINE_HPP_INCLUDED
#define MOCKDEADLINE_HPP_INCLUDED

#include "MockCheckpointObserver.hpp"
#include "MockProcessStateTracker.hpp"
#include "bosch/vrte/saf/supervision/Deadline.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

ara::core::Vector<int16_t> s_mockDeadlineRefStateIds;
ara::core::Vector<ifexm::ProcessState*> mockDeadlineProcesses;

std::unique_ptr<supervision::DeadlineSupervisionCfg> getDeadlineCfg()
{
    std::unique_ptr<supervision::DeadlineSupervisionCfg> mockDeadlineSupervisionCfg{
        std::make_unique<supervision::DeadlineSupervisionCfg>(ifappl::s_mockCheckpointObserverArray_p[0],
                                                              ifappl::s_mockCheckpointObserverArray_p[1],
                                                              s_mockDeadlineRefStateIds, mockDeadlineProcesses)};
    mockDeadlineSupervisionCfg->cfgName_p = "Deadline";
    return mockDeadlineSupervisionCfg;
}

class MockDeadline : public Deadline
{
public:
    MockDeadline() : Deadline(*getDeadlineCfg())
    {
    }

    virtual ~MockDeadline() = default;

    MOCK_METHOD(void, updateData, (const bosch::vrte::saf::ifappl::CheckpointObserver& f_observer_r), (noexcept(true)));
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestamp), ());
    MOCK_METHOD(Deadline::EStatus, getStatus, (), (const, noexcept(true)));
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState& f_processState_r), (noexcept(true)));
    MOCK_METHOD(timers::NanoSecondType, getTimestamp, (), (const, noexcept(true)));
};

static MockDeadline* s_mockDeadline_p = new MockDeadline;

Deadline::Deadline(const DeadlineSupervisionCfg& f_deadlineCfg_r) :
    ICheckpointSupervision(f_deadlineCfg_r),
    Observable<Deadline>(),
    k_minDeadline(f_deadlineCfg_r.minDeadline),
    k_maxDeadline(f_deadlineCfg_r.maxDeadline),
    k_isMinCheckDisabled(f_deadlineCfg_r.isMinCheckDisabled),
    k_isMaxCheckDisabled(f_deadlineCfg_r.isMaxCheckDisabled),
    source_r(f_deadlineCfg_r.source_r),
    target_r(f_deadlineCfg_r.target_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingUpdateEventBuffer(
        common::TimeSortingBuffer<TimeSortedUpdateEvent>(f_deadlineCfg_r.checkpointBufferSize)),
    processTracker(std::move(f_deadlineCfg_r.refFuntionGroupStates_r), std::move(f_deadlineCfg_r.refProcesses_r))
{
}

Deadline::~Deadline()
{
}

void Deadline::updateData(const ifappl::CheckpointObserver& f_checkpoint_r) noexcept(true)
{
    s_mockDeadline_p->updateData(f_checkpoint_r);
}

void Deadline::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockDeadline_p->evaluate(f_syncTimestamp);
}

Deadline::EStatus Deadline::getStatus(void) const noexcept(true)
{
    return s_mockDeadline_p->getStatus();
}

void Deadline::updateData(const ifexm::ProcessState& f_processState_r) noexcept(true)
{
    s_mockDeadline_p->updateData(f_processState_r);
}

timers::NanoSecondType Deadline::getTimestamp(void) const noexcept(true)
{
    return s_mockDeadline_p->getTimestamp();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
