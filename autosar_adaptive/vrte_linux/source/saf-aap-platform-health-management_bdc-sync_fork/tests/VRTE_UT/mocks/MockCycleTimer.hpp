//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKCYCLETIMER_HPP_INCLUDED
#define MOCKCYCLETIMER_HPP_INCLUDED

#include "bosch/vrte/saf/timers/CycleTimer.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

OsClockInterface* s_stubOsClockInterface_p = new OsClockInterface();

class MockAtomic
{
public:
    // std::atomic has the same load() method to access the value
    MOCK_CONST_METHOD0(load, bool());
};

class MockCycleTimer
{
public:
    MockCycleTimer() = default;
    virtual ~MockCycleTimer() = default;

    MOCK_METHOD(int64_t, init, (int64_t f_sleepIntervalNs), ());
    MOCK_METHOD(int, sleep, (std::uint64_t&), (const noexcept));
    MOCK_METHOD(struct timespec&, calcNextShot, (), ());
    MOCK_METHOD(bool, start, (), (noexcept));

    // Different sleep overloads exist to support both Mock and real atomic type.
    int sleep(const MockAtomic&, std::uint64_t& f_nsOverDeadline_r) const noexcept
    {
        return sleep(f_nsOverDeadline_r);
    }

    int sleep(std::atomic<bool> volatile const&, std::uint64_t& f_nsOverDeadline_r) const noexcept
    {
        return sleep(f_nsOverDeadline_r);
    }
};

static MockCycleTimer* s_mockCycleTimer_p = new MockCycleTimer;

CycleTimer::CycleTimer(bosch::vrte::saf::timers::OsClockInterface const* f_osInterface) noexcept :
    osInterface{f_osInterface}, sleepIntervalNs{0}, deadline{}
{
}

int64_t CycleTimer::init(int64_t f_sleepIntervalNs) noexcept
{
    return s_mockCycleTimer_p->init(f_sleepIntervalNs);
}

bool CycleTimer::start() noexcept
{
    return s_mockCycleTimer_p->start();
}

template <>
int CycleTimer::sleep(std::atomic<bool> volatile const& exitRequested, std::uint64_t& f_nsOverDeadline_r) const noexcept
{
    return s_mockCycleTimer_p->sleep(exitRequested, f_nsOverDeadline_r);
}

// Template specialization to support Atomic Mock class
template <>
int CycleTimer::sleep(const MockAtomic& exitRequested, std::uint64_t& f_nsOverDeadline_r) const noexcept
{
    return s_mockCycleTimer_p->sleep(exitRequested, f_nsOverDeadline_r);
}

struct timespec& CycleTimer::calcNextShot() noexcept
{
    return s_mockCycleTimer_p->calcNextShot();
}

void CycleTimer::handleOverflow() noexcept
{
    /*No mock needed*/
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
