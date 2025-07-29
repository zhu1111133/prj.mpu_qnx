//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef MOCKTIMECONVERSION_HPP_INCLUDED
#define MOCKTIMECONVERSION_HPP_INCLUDED

#include "bosch/vrte/saf/timers/TimeConversion.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

class MockTimeConversion : public TimeConversion
{
public:
    MockTimeConversion(void) : TimeConversion()
    {
    }
    MOCK_METHOD(NanoSecondType, convertMilliSecToNanoSec, (const double f_timeValueMilliSec));
    MOCK_METHOD(double, convertNanoSecToMilliSec, (const NanoSecondType f_timeValueNanoSec));
};

static MockTimeConversion* s_mockTimeConversion_p = new MockTimeConversion;

NanoSecondType TimeConversion::convertMilliSecToNanoSec(const double f_timeValueMilliSec) noexcept(true)
{
    return s_mockTimeConversion_p->convertMilliSecToNanoSec(f_timeValueMilliSec);
}

double TimeConversion::convertNanoSecToMilliSec(const NanoSecondType f_timeValueNanoSec) noexcept(true)
{
    return s_mockTimeConversion_p->convertNanoSecToMilliSec(f_timeValueNanoSec);
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
