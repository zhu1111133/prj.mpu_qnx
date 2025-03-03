//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#include "CycleTimeValidator.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

int64_t CycleTimeValidator::getMonotonicClockAccuracy(
    bosch::vrte::saf::timers::OsClockInterface const& f_clock_sys) noexcept(true)
{
    struct timespec clockResolution
    {
    };
    int64_t accuracyNs{-1};
    const int getResResult{f_clock_sys.clockGetRes(CLOCK_MONOTONIC, &clockResolution)};

    if (0 == getResResult)
    {
        accuracyNs = clockResolution.tv_nsec;
    }

    return accuracyNs;
}

int64_t CycleTimeValidator::adjustCycleTimeOnClockAccuracy(
    const int64_t f_requested_interval_ns, const bosch::vrte::saf::timers::OsClockInterface& f_clock_sys) noexcept(true)
{
    int64_t intervalNs{-1};  // start with an invalid value

    const int64_t accuracyNs{bosch::vrte::saf::timers::CycleTimeValidator::getMonotonicClockAccuracy(f_clock_sys)};

    if (0 < accuracyNs)
    {
        if (f_requested_interval_ns >= accuracyNs)
        {
            intervalNs = f_requested_interval_ns;
        }
        else
        {
            intervalNs = accuracyNs;
        }
    }

    return intervalNs;
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
