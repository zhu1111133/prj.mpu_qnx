//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#ifndef MOCKALIVE_HPP_INCLUDED
#define MOCKALIVE_HPP_INCLUDED

#include "MockCheckpointObserver.hpp"
#include "MockProcessStateTracker.hpp"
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
ara::core::Vector<ifexm::ProcessState*> mockAliveProcesses;

std::unique_ptr<supervision::AliveSupervisionCfg> getAliveCfg()
{
    std::unique_ptr<supervision::AliveSupervisionCfg> mockAliveSupervisionCfg{
        std::make_unique<supervision::AliveSupervisionCfg>(ifappl::s_mockCheckpointObserverArray_p[0],
                                                           s_mockAliveRefStateIds, mockAliveProcesses)};
    mockAliveSupervisionCfg->cfgName_p = "Alive";
    return mockAliveSupervisionCfg;
}

class MockAlive : public Alive
{
public:
    MockAlive() : Alive(*getAliveCfg())
    {
    }

    virtual ~MockAlive() = default;

    MOCK_METHOD(void, updateData, (const bosch::vrte::saf::ifappl::CheckpointObserver& f_observer_r), (noexcept(true)));
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestamp), ());
    MOCK_METHOD(Alive::EStatus, getStatus, (), (const, noexcept(true)));
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState& f_processState_r), (noexcept(true)));
    MOCK_METHOD(timers::NanoSecondType, getTimestamp, (), (const, noexcept(true)));
};

static MockAlive* s_mockAlive_p = new MockAlive;

Alive::Alive(const AliveSupervisionCfg& f_aliveCfg_r) :
    ICheckpointSupervision(f_aliveCfg_r),
    Observable<Alive>(),
    k_aliveReferenceCycle(f_aliveCfg_r.aliveReferenceCycle),
    k_minAliveIndications(f_aliveCfg_r.minAliveIndications),
    k_maxAliveIndications(f_aliveCfg_r.maxAliveIndications),
    k_isMinCheckDisabled(f_aliveCfg_r.isMinCheckDisabled),
    k_isMaxCheckDisabled(f_aliveCfg_r.isMaxCheckDisabled),
    k_failedSupervisionCyclesTolerance(f_aliveCfg_r.failedCyclesTolerance),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingUpdateEventBuffer(common::TimeSortingBuffer<TimeSortedUpdateEvent>(f_aliveCfg_r.checkpointBufferSize)),
    processTracker(std::move(f_aliveCfg_r.refFuntionGroupStates_r), std::move(f_aliveCfg_r.refProcesses_r))
{
}

void Alive::updateData(const ifappl::CheckpointObserver& f_observer_r) noexcept(true)
{
    s_mockAlive_p->updateData(f_observer_r);
}

void Alive::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockAlive_p->evaluate(f_syncTimestamp);
}

Alive::EStatus Alive::getStatus(void) const noexcept(true)
{
    return s_mockAlive_p->getStatus();
}

void Alive::updateData(const ifexm::ProcessState& f_processState_r) noexcept(true)
{
    s_mockAlive_p->updateData(f_processState_r);
}

timers::NanoSecondType Alive::getTimestamp(void) const noexcept(true)
{
    return s_mockAlive_p->getTimestamp();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
