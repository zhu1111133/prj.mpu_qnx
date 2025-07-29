//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Timers_OsClock.hpp"

/* RULECHECKER_comment(0, 4, {check_include_time}, "Monotonic clock is needed from this header.\
    other clocks and time format is not used.", true_no_defect) */
#include <cstdint>
#include <ctime>
#include <limits>

#include "TimeConversion.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

NanoSecondType OsClock::getMonotonicSystemClock(void) noexcept(true)
{
    timespec systemClock;
    // Result (0=error, >0=the system clock in ns)
    NanoSecondType result{0U};

    if (clock_gettime(CLOCK_MONOTONIC, &systemClock) == 0)
    {
        // Calculate max number of seconds which can be stored in 64 bit unsigned integer
        static constexpr NanoSecondType timeMaxSecond{std::numeric_limits<NanoSecondType>::max() /
                                                      TimeConversion::k_nanoSecInSec};
        if (static_cast<NanoSecondType>(systemClock.tv_sec) <= timeMaxSecond)
        {
            NanoSecondType timeNanoSecPart1{static_cast<NanoSecondType>(systemClock.tv_sec) *
                                            TimeConversion::k_nanoSecInSec};
            if ((std::numeric_limits<NanoSecondType>::max() - timeNanoSecPart1) >=
                static_cast<NanoSecondType>(systemClock.tv_nsec))
            {
                result = timeNanoSecPart1 + static_cast<NanoSecondType>(systemClock.tv_nsec);
            }
        }
    }

    return result;
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
