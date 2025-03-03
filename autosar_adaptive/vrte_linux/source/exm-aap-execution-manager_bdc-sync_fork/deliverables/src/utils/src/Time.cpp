//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Time.cpp
/// @brief     Definition of Time
/// @author    Arnaud Riess
//=============================================================================

#include "utils/Time.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"

namespace exm
{
namespace utils
{

// for whatever reason, this is needed, see also:
// https://stackoverflow.com/questions/40690260/undefined-reference-error-for-static-constexpr-member?noredirect=1&lq=1
/* RULECHECKER_comment(1, 2, check_static_object_zero_initialization, "Constants are initialized in the class.", false) */
const uint64_t Time::USEC_MAX;
const uint64_t Time::MSEC_MAX;

Time::Time()
    : usec(0U) {}

Time::Time(const uint32_t ms_time)
    : usec(static_cast<uint64_t>(ms_time) * 1000ULL)
{
    static_assert(UINT32_MAX <= MSEC_MAX, "MSEC_MAX doesn't fit into 32 bits!");
}

Time::~Time() {}

Time& Time::operator=(const Time& other)
{
    if(this != &other)
    {
        this->usec = other.usec;
    }
    return *this;
}

StdReturnType Time::Now()
{
    struct timespec tp;

    if (clock_gettime(CLOCK_MONOTONIC, &tp) != 0)
    {
        log::Log(Severity::ERROR, "Now() - clock_gettime() failed");
        return StdReturnType::FATAL_ERROR;
    }

    usec = (static_cast<uint64_t>(tp.tv_nsec) / 1000U);
    usec += (static_cast<uint64_t>(tp.tv_sec) * 1000000U);

    return StdReturnType::OK;
}

StdReturnType Time::RelativeSleep() const
{
    struct timespec tp;

    getTimespec(tp);

    if (0 != nanosleep(&tp, nullptr))
    {
        log::Log(Severity::ERROR, "RelativeSleep() - nanosleep() failed");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType Time::Set(const uint64_t new_ms_time)
{
    if (new_ms_time > MSEC_MAX)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    usec = new_ms_time * 1000U;

    return StdReturnType::OK;
}

StdReturnType Time::Accumulate(const uint64_t other_ms_time)
{
    if (other_ms_time > MSEC_MAX)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    uint64_t new_us_time = other_ms_time * 1000U;

    return AccumulateUs(new_us_time);
}

StdReturnType Time::AccumulateUs(const uint64_t other_us_time)
{
    if (other_us_time > USEC_MAX)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    const uint64_t new_us_time = usec + other_us_time; //PRQA S 2912 # Overflow may happen here but can be catch using provided checks.

    // check that no overflow happens during the accumulation

    if (new_us_time < usec)
    {
        return StdReturnType::INVALID_STATE;
    }

    if (new_us_time < other_us_time)
    {
        return StdReturnType::INVALID_STATE; //Not Covered: After performing check with usec we can't reach the current condition
    }

    if (new_us_time > USEC_MAX)
    {
        return StdReturnType::INVALID_STATE; //Not Covered: new_us_time can't be greater then USEC_MAX, which is UINT64_MAX
    }

    usec = new_us_time;

    return StdReturnType::OK;
}

StdReturnType Time::Accumulate(Time& other) { return AccumulateUs(other.usec); }

bool Time::GreaterOrEqualThan(Time& other) const { return (usec >= other.usec); }

void Time::getTimespec(struct timespec& spec) const
{
    spec.tv_sec = usec / 1000000U;            //PRQA S 3000 # Maximum expected output is within limit, so can ignore it.
    spec.tv_nsec = (usec % 1000000U) * 1000U; //PRQA S 3000 # Maximum expeected output is within limit, so can ignore it.
}

uint64_t Time::getMs() const { return usec / 1000U; }
uint64_t Time::getUs() const { return usec; }

void Time::Min(Time& that, const Time& other)
{
    if (that.usec > other.usec)
    {
        that = other;
    }
}
}
}
