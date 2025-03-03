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
#ifndef MOCKOSCLOCK_HPP_INCLUDED
#define MOCKOSCLOCK_HPP_INCLUDED

#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

/// Note: GMOCK can't be used since functions are implemented as static functions

static NanoSecondType mockReturnValueGetMonotonicSystemClock;
static NanoSecondType mockIncrementOffsetGetMonotonicSystemClock;
static uint8_t mockRepeatCtr = 0;

NanoSecondType OsClock::getMonotonicSystemClock(void) noexcept(true)
{

    return (mockReturnValueGetMonotonicSystemClock + (mockRepeatCtr++) * mockIncrementOffsetGetMonotonicSystemClock);
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
