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

#ifndef MOCKLOCAL_HPP_INCLUDED
#define MOCKLOCAL_HPP_INCLUDED

#include "bosch/vrte/saf/supervision/Local.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

LocalSupervisionCfg s_localSupervisionConfig;

class MockLocal : public Local
{
public:
    MockLocal() : Local(s_localSupervisionConfig)
    {
    }

    virtual ~MockLocal() = default;

    MOCK_METHOD((void), registerCheckpointSupervision, (ICheckpointSupervision & f_supervision_r));
    MOCK_METHOD((void), updateData, (const ICheckpointSupervision& f_observable_r), (noexcept(true)));
    MOCK_METHOD((void), evaluate, (const timers::NanoSecondType f_syncTimestamp));
    MOCK_METHOD((ara::phm::LocalSupervisionStatus), getStatus, (), (const noexcept));
    MOCK_METHOD((ICheckpointSupervision::EType), getSupervisionType, (), (const));
    MOCK_METHOD(timers::NanoSecondType, getTimestamp, (), (const, noexcept));
    MOCK_METHOD(ifexm::ProcessCfg::ProcessExecutionError, getProcessExecutionError, (), (const noexcept));
};

static MockLocal* s_mockLocal_p = new MockLocal;

Local::Local(const LocalSupervisionCfg f_localCfg_r) :
    ISupervision(""),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingCheckpointSupEvent(
        common::TimeSortingBuffer<CheckpointSupervisionEvent>(f_localCfg_r.checkpointEventBufferSize))
{
    (void)f_localCfg_r;
}

void Local::registerCheckpointSupervision(ICheckpointSupervision& f_supervision_r) noexcept(false)
{
    s_mockLocal_p->registerCheckpointSupervision(f_supervision_r);
}

void Local::updateData(const Alive& f_observable_r) noexcept(true)
{
    s_mockLocal_p->updateData(f_observable_r);
}

void Local::updateData(const Deadline& f_observable_r) noexcept(true)
{
    s_mockLocal_p->updateData(f_observable_r);
}

void Local::updateData(const Logical& f_observable_r) noexcept(true)
{
    s_mockLocal_p->updateData(f_observable_r);
}

void Local::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockLocal_p->evaluate(f_syncTimestamp);
}

ara::phm::LocalSupervisionStatus Local::getStatus(void) const noexcept
{
    return s_mockLocal_p->getStatus();
}

ICheckpointSupervision::EType Local::getSupervisionType(void) const noexcept
{
    return s_mockLocal_p->getSupervisionType();
}

timers::NanoSecondType Local::getTimestamp(void) const noexcept
{
    return s_mockLocal_p->getTimestamp();
}

ifexm::ProcessCfg::ProcessExecutionError Local::getProcessExecutionError(void) const noexcept
{
    return s_mockLocal_p->getProcessExecutionError();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
