//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKGLOBAL_HPP_INCLUDED
#define MOCKGLOBAL_HPP_INCLUDED

#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "gmock/gmock.h"
namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

ara::core::Vector<int16_t> s_mockGlobalRefStateIds;
ara::core::Vector<timers::NanoSecondType> s_mockGlobalTolerances;
GlobalSupervisionCfg s_globalSupervisionConfig(s_mockGlobalRefStateIds, s_mockGlobalTolerances);

class MockGlobal : public Global
{
public:
    MockGlobal() : Global(s_globalSupervisionConfig)
    {
    }

    virtual ~MockGlobal() = default;

    MOCK_METHOD((void), updateData, (const ifexm::ProcessState& f_observable_r), (noexcept (true)));
    MOCK_METHOD((void), updateData, (const Local& f_observable_r),(noexcept (true)));
    MOCK_METHOD((void), evaluate, (const timers::NanoSecondType f_syncTimestamp));
    MOCK_METHOD((ara::phm::GlobalSupervisionStatus), getStatus, (), (const noexcept));
    MOCK_METHOD((void), registerLocalSupervision, (const Local& f_localSupervision_r));
    MOCK_METHOD((void), registerRecoveryNotification, (bosch::vrte::saf::recovery::Notification & f_notification_r));
};

static MockGlobal* s_mockGlobal_p = new MockGlobal;

Global::Global(const GlobalSupervisionCfg& f_globalCfg_r) :
    ISupervision(""),
    k_expiredTolerances(f_globalCfg_r.expiredTolerances_r),
    k_refFuntionGroupStates(f_globalCfg_r.refFuntionGroupStates_r),
    timeSortingLocalSupStateBuffer(common::TimeSortingBuffer<TimeSortedElem>(f_globalCfg_r.localEventBufferSize)),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

void Global::updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
{
    s_mockGlobal_p->updateData(f_observable_r);
}

void Global::updateData(const Local& f_observable_r) noexcept (true)
{
    s_mockGlobal_p->updateData(f_observable_r);
}

void Global::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockGlobal_p->evaluate(f_syncTimestamp);
}

ara::phm::GlobalSupervisionStatus Global::getStatus(void) const noexcept
{
    return s_mockGlobal_p->getStatus();
}

void Global::registerLocalSupervision(const Local& f_localSupervision_r)
{
    s_mockGlobal_p->registerLocalSupervision(f_localSupervision_r);
}

void Global::registerRecoveryNotification(bosch::vrte::saf::recovery::Notification& f_notification_r)
{
    s_mockGlobal_p->registerRecoveryNotification(f_notification_r);
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
