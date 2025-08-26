//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2020-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef MOCKTIMECONVERSION_HPP_INCLUDED
#define MOCKTIMECONVERSION_HPP_INCLUDED

#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "gmock/gmock.h"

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

// Real implementation is provided here to simplify and improve readability of test code
NanoSecondType TimeConversion::convertToNanoSec(const timespec f_timespec) noexcept(true)
{
    // Result (0: invalid, >=0: valid)
    NanoSecondType result{0U};
    // Calculate maximum number of seconds which can be stored in 64 bit unsigned integer
    static constexpr NanoSecondType timeMaxSecond{std::numeric_limits<NanoSecondType>::max() /
                                                  TimeConversion::k_nanoSecInSec};
    if ((f_timespec.tv_sec >= 0) && (f_timespec.tv_nsec >= 0) &&
        (static_cast<NanoSecondType>(f_timespec.tv_sec) <= timeMaxSecond))
    {
        NanoSecondType timeNanoSecPart1{static_cast<NanoSecondType>(f_timespec.tv_sec) *
                                        TimeConversion::k_nanoSecInSec};
        if ((std::numeric_limits<NanoSecondType>::max() - timeNanoSecPart1) >=
            static_cast<NanoSecondType>(f_timespec.tv_nsec))
        {
            result = timeNanoSecPart1 + static_cast<NanoSecondType>(f_timespec.tv_nsec);
        }
    }
    return result;
}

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
