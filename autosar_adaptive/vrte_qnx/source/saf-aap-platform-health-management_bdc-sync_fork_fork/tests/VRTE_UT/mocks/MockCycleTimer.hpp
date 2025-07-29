//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    MOCK_METHOD(NanoSecondType, start, (), (noexcept));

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

NanoSecondType CycleTimer::start() noexcept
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

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
