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

#include <chrono>
#include <cstdint>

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
        NanoSecondType temp = UINT64_MAX / TimeConversion::k_nanoSecInSec;
        if (static_cast<NanoSecondType>(systemClock.tv_sec) <= temp)
        {
            temp = static_cast<NanoSecondType>(systemClock.tv_sec) * TimeConversion::k_nanoSecInSec;
            if ((UINT64_MAX - temp) >= static_cast<NanoSecondType>(systemClock.tv_nsec))
            {
                result = temp + static_cast<NanoSecondType>(systemClock.tv_nsec);
            }
        }
    }

    return result;
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
