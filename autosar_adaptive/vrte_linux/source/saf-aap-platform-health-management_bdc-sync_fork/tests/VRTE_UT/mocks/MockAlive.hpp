//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKALIVE_HPP_INCLUDED
#define MOCKALIVE_HPP_INCLUDED

#include "MockCheckpointObserver.hpp"
#include "bosch/vrte/saf/supervision/Alive.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

ara::core::Vector<int16_t> s_mockAliveRefStateIds;
supervision::AliveSupervisionCfg s_mockAliveSupervisionCfg(ifappl::s_mockCheckpointObserverArray_p[0],
                                                           s_mockAliveRefStateIds);

class MockAlive : public Alive
{
public:
    MockAlive() : Alive(s_mockAliveSupervisionCfg)
    {
    }

    virtual ~MockAlive() = default;

    MOCK_METHOD(void, updateData, (const bosch::vrte::saf::ifappl::CheckpointObserver& f_observer_r), (noexcept (true)));
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestamp), ());
    MOCK_METHOD(Alive::EStatus, getStatus, (), (const));
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState& f_processState_r), (noexcept (true) ));
    MOCK_METHOD(timers::NanoSecondType, getTimestamp, (), (const, noexcept));

};

static MockAlive* s_mockAlive_p = new MockAlive;

Alive::Alive(const AliveSupervisionCfg& f_aliveCfg_r) :
    ICheckpointSupervision(""),
    Observable<Alive>(),
    k_aliveReferenceCycle(f_aliveCfg_r.aliveReferenceCycle),
    k_minAliveIndications(f_aliveCfg_r.minAliveIndications),
    k_maxAliveIndications(f_aliveCfg_r.maxAliveIndications),
    k_isMinCheckDisabled(f_aliveCfg_r.isMinCheckDisabled),
    k_isMaxCheckDisabled(f_aliveCfg_r.isMaxCheckDisabled),
    k_failedSupervisionCyclesTolerance(f_aliveCfg_r.failedCyclesTolerance),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingEventCheckpointBuffer(
        common::TimeSortingBuffer<TimeSortedCheckpointElement>(f_aliveCfg_r.checkpointBufferSize))
{
}

void Alive::updateData(const ifappl::CheckpointObserver& f_observer_r) noexcept (true)
{
    s_mockAlive_p->updateData(f_observer_r);
}

void Alive::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockAlive_p->evaluate(f_syncTimestamp);
}

Alive::EStatus Alive::getStatus(void) const
{
    return s_mockAlive_p->getStatus();
}

void Alive::updateData(const ifexm::ProcessState& f_processState_r) noexcept (true)
{
    s_mockAlive_p->updateData(f_processState_r);
}

timers::NanoSecondType Alive::getTimestamp(void) const noexcept
{
    return s_mockAlive_p->getTimestamp();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
