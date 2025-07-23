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
#ifndef TIMECONVERSION_HPP_INCLUDED
#define TIMECONVERSION_HPP_INCLUDED

/* RULECHECKER_comment(0, 4, {check_include_time}, "Monotonic clock is needed from this header.\
    other clocks and time format is not used.", true_no_defect) */
#include <cstdint>
#include <ctime>

#include "Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

/// Convert one unit of time value to another
class TimeConversion
{
public:
    /// Default Constructor
    TimeConversion() = default;

    /// Copy and Move operations on the class objects are not intended, hence not supported
    TimeConversion(const TimeConversion&) = delete;
    TimeConversion& operator=(const TimeConversion&) = delete;
    TimeConversion(TimeConversion&&) = delete;
    TimeConversion& operator=(TimeConversion&&) = delete;

    /// Default Destructor
    virtual ~TimeConversion() = default;

    /// Convert time value in timespec (second and nanosecond) to nanoseconds
    /// @param [in] f_timespec    Time value in timespec (second and nanosecond)
    /// @return NanoSecondType    Time value converted to nanoseconds
    ///                           (returns 0 in case of an invalid timespec)
    static NanoSecondType convertToNanoSec(const timespec f_timespec) noexcept(true);

    /// Convert time value in milliseconds to nanoseconds
    /// @param [in]    f_timeValueMilliSec    Time value in milliseconds unit
    /// @return NanoSecondType  Time value converted to nanoseconds
    ///                         (returns 0 in case of an error)
    static NanoSecondType convertMilliSecToNanoSec(const double f_timeValueMilliSec) noexcept(true);

    /// Convert time value in nanoseconds to milliseconds
    /// @param [in]    f_timeValueNanoSec    Time value in nanoseconds unit
    /// @return double  Time value converted to milliseconds
    static double convertNanoSecToMilliSec(const NanoSecondType f_timeValueNanoSec) noexcept(true);

    /// Factor for conversion from seconds to nanoseconds
    static constexpr uint32_t k_nanoSecInSec{static_cast<uint32_t>(1000U) * 1000U * 1000U};
    /// Factor for conversion from milliseconds to nanoseconds
    static constexpr double k_nanoSecInMilliSec{1000.0 * 1000.0};
};

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
