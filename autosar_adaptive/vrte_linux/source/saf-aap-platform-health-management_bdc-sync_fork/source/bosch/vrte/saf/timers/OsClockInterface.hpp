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

#ifndef OSCLOCKINTERFACE_HPP_INCLUDED
#define OSCLOCKINTERFACE_HPP_INCLUDED

#include <chrono>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace timers
{
/* RULECHECKER_comment(0, 60, check_member_function_missing_static, "Intentionally not static and\
   retained as member function", true_no_defect) */
/// @brief Interface for POSIX clock system calls (free functions such as clock_nanosleep())
///
/// @details The interface allows to mock the direct system calls to 'clock_xx()' for unit
/// and multiple unit tests.
class OsClockInterface
{
public:
    OsClockInterface() = default;

    virtual ~OsClockInterface() noexcept = default;

    /// @brief No Copy Constructor
    OsClockInterface(const OsClockInterface&) = delete;
    /// @brief No Copy Assignment
    OsClockInterface& operator=(const OsClockInterface&) = delete;
    /// @brief No Move Constructor
    OsClockInterface(OsClockInterface&&) = delete;
    /// @brief No Move Assignment
    OsClockInterface& operator=(OsClockInterface&&) = delete;

    /* RULECHECKER_comment(0, 10, check_max_parameters, "clock_nanosleep internally\
       is a standard library function requires 4 parameters", true_no_defect) */
    /// @brief Sleep for the amount of time
    /// @details By default the POSIX clock_nanosleep() call shall be used
    virtual int clockNanosleep(clockid_t f_clockId, int f_flags, const struct timespec* f_req,
                               struct timespec* f_rem) const
    {
        return ::clock_nanosleep(f_clockId, f_flags, f_req, f_rem);
    }

    /// @brief Get the current timestamp for the given clock
    /// @details By default the POSIX clock_gettime() call shall be used
    virtual int clockGetTime(clockid_t f_clockId, struct timespec* f_tp) const
    {
        return ::clock_gettime(f_clockId, f_tp);
    }

    /// @brief Get the clock resolution
    /// @details By default the POSIX clock_getres() call shall be used
    virtual int clockGetRes(clockid_t f_clockId, struct timespec* f_res) const
    {
        return ::clock_getres(f_clockId, f_res);
    }
};

}  // namespace timers
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
