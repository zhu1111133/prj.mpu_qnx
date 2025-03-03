//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Time.hpp
/// @brief     Declaration/Definition of Expectations
/// @author    Arnaud Riess
//====================================================================================
#ifndef TIME_HPP_INCLUDED
#define TIME_HPP_INCLUDED

#include <cstdint>

#include "utils/c/time.hpp" //wrapper to prevent direct inclusion of libc headers

#include "utils/StdReturnType.hpp"

namespace exm
{

namespace utils
{

/// @brief Provides some abstraction to the Posix timespec structure
class Time
{
public:
    /// @brief Constructor
    Time();

    /// @brief Destructor
    ~Time();

    /// @brief  copy constructor not needed
    Time(const Time&) = delete;

    /// @brief Copy assignment operator
    Time& operator=(const Time& other);

    /// @brief Constructor, note that it is only possible to initialize it with 32 bits, so that we
    /// never reach the max value.
    /// @param[in] ms_time Initialization value, in ms
    explicit Time(const uint32_t ms_time);

    /// @brief Initializes this object with the current time, using the Posix CLOCK_MONOTONIC clock.
    /// @return OK for success
    StdReturnType Now();

    /// @brief Sleeps for the elapsed (relative) time as stored
    /// @return OK for success
    StdReturnType RelativeSleep() const;

    /// @brief Accumulate some time to the current stored value
    /// @param[in] other_ms_time Time to be accumulated, in ms
    StdReturnType Accumulate(const uint64_t other_ms_time);

    /// @brief Set the current time
    /// @param[in] new_ms_time Time to be set, in ms
    StdReturnType Set(const uint64_t new_ms_time);

    /// @brief Accumulate some time to the current stored value
    /// @param[in] other time to be accumulated
    StdReturnType Accumulate(Time& other);

    /// @brief Checks if this time is greater or equal than another time
    /// @param[in] other Other time object to compare with
    /// @return bool True if this is greater or equal than the other time
    bool GreaterOrEqualThan(Time& other) const;

    /// @brief Get the Posix timespec structure
    /// @param[out] spec Reference to a 'struct timespec'
    /// @return None
    void getTimespec(struct timespec& spec) const;

    /// @brief Get current time in ms
    /// @return The current time in ms
    uint64_t getMs() const;

    /// @brief Get current time in us
    /// @return The current time in us
    uint64_t getUs() const;

    /// @brief Get the min between two Time objects
    /// @param[in,out] that first time to compare
    /// @param[in] other second time to compare
    static void Min(Time& that, const Time& other);

    // This over 500000 years
    static constexpr uint64_t MSEC_MAX = UINT64_MAX / 1000U; ///< UINT64_MAX defined as __UINT64_C(18446744073709551615)
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr uint64_t USEC_MAX = MSEC_MAX * 1000U; ///< MSEC_MAX defined as __UINT64_C(18446744073709551615)
private:
    /// @brief Accumulate microseconds to the current time value
    /// @details This function accumulates the specified number of microseconds to the current time value.
    /// @param other_us_time The number of microseconds to accumulate
    /// @return StdReturnType::OK if the accumulation is successful
    /// StdReturnType::INVALID_ARGUMENTS if the provided microseconds exceed the maximum representable value
    /// StdReturnType::INVALID_STATE if the accumulation would result in an overflow
    StdReturnType AccumulateUs(const uint64_t other_us_time);

    uint64_t m_microSec; ///< The length of time (from epoch), stored as a number of microseconds
};
} // namespace utils
} // namespace exm
#endif
