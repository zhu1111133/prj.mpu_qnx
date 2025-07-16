//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#include "CycleTimer.hpp"
namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{
/* RULECHECKER_comment(0, 3, check_static_object_zero_initialization, "As per rule definition, \
using constexpr enforces constant initialization by the compiler", false) */
constexpr int CycleTimer::kDeadlineAlreadyOver;

CycleTimer::CycleTimer(bosch::vrte::saf::timers::OsClockInterface const* f_osInterface) noexcept(true) :
    osInterface{f_osInterface}, sleepIntervalNs{0}, deadline{}
{
    static_cast<void>(0U);
}

int64_t CycleTimer::init(int64_t f_sleepIntervalNs) noexcept(true)
{
    if (nullptr == osInterface)
    {
        sleepIntervalNs = -2;
        return sleepIntervalNs;
    }

    // check for invalid cycle time
    if (f_sleepIntervalNs <= 0)
    {
        sleepIntervalNs = -3;
        return sleepIntervalNs;
    }

    // get an initial time stamp on initialization to check whether the clock is working
    struct timespec tmp;
    if (-1 == osInterface->clockGetTime(CLOCK_MONOTONIC, &tmp))
    {
        sleepIntervalNs = -1;
    }
    else
    {
        sleepIntervalNs = f_sleepIntervalNs;
    }

    return sleepIntervalNs;
}

/* RULECHECKER_comment(0, 2, check_member_function_missing_const, "deadline member variable is changed", false) */
bool CycleTimer::start() noexcept(true)
{
    const int result = osInterface->clockGetTime(CLOCK_MONOTONIC, &deadline);
    return (result == 0);
}

struct timespec& CycleTimer::calcNextShot() noexcept(true)
{
    deadline.tv_nsec += sleepIntervalNs;

    handleOverflow();

    return deadline;
}

void CycleTimer::handleOverflow() noexcept(true)
{
    while (deadline.tv_nsec >= k_nanoSecondsPerSecond)
    {
        deadline.tv_nsec -= k_nanoSecondsPerSecond;
        ++deadline.tv_sec;
    }
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
