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

#include "TimeConversion.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

NanoSecondType TimeConversion::convertMilliSecToNanoSec(const double f_timeValueMilliSec) noexcept(true)
{
    NanoSecondType nanoSeconds{0U};
    double timeValue{f_timeValueMilliSec};

    timeValue = timeValue * k_nanoSecInMilliSec;

    if (timeValue > static_cast<double>(UINT64_MAX))
    {
        nanoSeconds = UINT64_MAX;
    }
    else if (timeValue < 0.0)
    {
        nanoSeconds = 0U;
    }
    else
    {
        nanoSeconds = static_cast<uint64_t>(timeValue);
    }
    return nanoSeconds;
}

double TimeConversion::convertNanoSecToMilliSec(const NanoSecondType f_timeValueNanoSec) noexcept(true)
{
    double milliSeconds{static_cast<double>(f_timeValueNanoSec) / k_nanoSecInMilliSec};

    return milliSeconds;
}

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
