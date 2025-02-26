//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKCYCLETIMERVALIDATOR_HPP_INCLUDED
#define MOCKCYCLETIMERVALIDATOR_HPP_INCLUDED

#include "bosch/vrte/saf/timers/CycleTimeValidator.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

class MockCycleTimeValidator : public CycleTimeValidator
{
public:
    MockCycleTimeValidator() : CycleTimeValidator()
    {
    }

    virtual ~MockCycleTimeValidator() = default;

    MOCK_METHOD1(getMonotonicClockAccuracy,
                       int64_t(bosch::vrte::saf::timers::OsClockInterface const& f_clock_sys));
    MOCK_METHOD2(adjustCycleTimeOnClockAccuracy,
                       int64_t(const int64_t f_requested_interval_ns,
                               const bosch::vrte::saf::timers::OsClockInterface& f_clock_sys));
};

static MockCycleTimeValidator* s_mockCycleTimeValidator_p = new MockCycleTimeValidator;

int64_t CycleTimeValidator::getMonotonicClockAccuracy(
    bosch::vrte::saf::timers::OsClockInterface const& f_clock_sys) noexcept
{
    return s_mockCycleTimeValidator_p->getMonotonicClockAccuracy(f_clock_sys);
}

int64_t CycleTimeValidator::adjustCycleTimeOnClockAccuracy(
    const int64_t f_requested_interval_ns, const bosch::vrte::saf::timers::OsClockInterface& f_clock_sys) noexcept
{
    return s_mockCycleTimeValidator_p->adjustCycleTimeOnClockAccuracy(f_requested_interval_ns, f_clock_sys);
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
