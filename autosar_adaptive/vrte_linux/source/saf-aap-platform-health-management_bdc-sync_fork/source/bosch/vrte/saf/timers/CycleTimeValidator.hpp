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

#ifndef CYCLETIMEVALIDATOR_HPP_INCLUDED
#define CYCLETIMEVALIDATOR_HPP_INCLUDED

#include <iostream>

#include "OsClockInterface.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{

/// @brief Perform validations on the cycle time configured.
class CycleTimeValidator
{
public:
    /// @brief Limit the cycle time to a specified maximum value
    /// @param[in] f_requested_interval_ns Requested time interval in nanoseconds
    /// @param[in] f_max_ns Maximum interval the first argument is checked against
    /// @return Requested interval if it's smaller than the maximum value, the maximum value otherwise.
    ///
    /// @tparam DataType Deduced type from the parameters given (does not need to be explicitly given by the user of
    /// this method)
    /// @details Has the same behavior as it is known from std::min
    template <typename DataType>
    static DataType limitToMaxCycleTime(const DataType f_requested_interval_ns, const DataType f_max_ns) noexcept
    {
        return (f_max_ns < f_requested_interval_ns) ? f_max_ns : f_requested_interval_ns;
    }

    /// @brief Get the monotonic clock accuracy in nanoseconds
    /// @param[in] f_clock_sys Interface to access the system clock functionality
    /// @return nanoseconds or -1 if receiving the clock resolution fails
    static int64_t getMonotonicClockAccuracy(bosch::vrte::saf::timers::OsClockInterface const& f_clock_sys) noexcept(
        true);

    /// @brief Adjust a given time interval based on the clock accuracy of
    /// the monotonic clock.
    /// @param f_requested_interval_ns Time interval in nanoseconds
    /// @param f_clock_sys Clock system calls interface
    /// @return the adjusted interval in nanoseconds
    /// - the requested interval if it's actually greater than the system's clock accuracyl
    /// - clock accuracy if the requested time interval is < clock accuracy
    /// - -1 if retrieving the system's clock resolution failed
    static int64_t adjustCycleTimeOnClockAccuracy(
        const int64_t f_requested_interval_ns,
        const bosch::vrte::saf::timers::OsClockInterface& f_clock_sys) noexcept(true);
};

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
