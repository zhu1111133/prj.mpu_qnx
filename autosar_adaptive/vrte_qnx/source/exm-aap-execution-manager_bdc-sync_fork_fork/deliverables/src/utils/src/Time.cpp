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
/// @file      Time.cpp
/// @brief     Definition of Time
/// @author    Arnaud Riess
//====================================================================================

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

Time::Time() : m_microSec(0U) {}

Time::Time(const uint32_t ms_time) : m_microSec(static_cast<uint64_t>(ms_time) * 1000ULL)
{
    static_assert(UINT32_MAX <= MSEC_MAX, "MSEC_MAX doesn't fit into 32 bits!");
}

Time::~Time() = default;

Time& Time::operator=(const Time& other)
{
    if (this != &other)
    {
        this->m_microSec = other.m_microSec;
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

    m_microSec = (static_cast<uint64_t>(tp.tv_nsec) / 1000U);
    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that wrap around do not occur.
    m_microSec += (static_cast<uint64_t>(tp.tv_sec) * 1000000U);
    
    return StdReturnType::OK;
}

StdReturnType Time::RelativeSleep() const
{
    struct timespec tp;

    getTimespec(tp);

    if (0 != clock_nanosleep(CLOCK_MONOTONIC,0,&tp,nullptr))
    {
        log::Log(Severity::ERROR, "RelativeSleep() - clock_nanosleep() failed");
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

    m_microSec = new_ms_time * 1000U;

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

    // check if overflow happens
    if (m_microSec > USEC_MAX - other_us_time)
    {
        return StdReturnType::INVALID_STATE; // Overflow happens
    }
    m_microSec += other_us_time;

    return StdReturnType::OK;
}

StdReturnType Time::Accumulate(Time& other)
{
    return AccumulateUs(other.m_microSec);
}

bool Time::GreaterOrEqualThan(Time& other) const
{
    return (m_microSec >= other.m_microSec);
}

void Time::getTimespec(struct timespec& spec) const
{
    spec.tv_sec = static_cast<time_t>(m_microSec) / 1000000; // PRQA S 3000 # Maximum expected output is within limit, so can ignore it.
    spec.tv_nsec =
            (static_cast<time_t>(m_microSec) % 1000000) * 1000; // PRQA S 3000 # Maximum expected output is within limit, so can ignore it.
}

uint64_t Time::getMs() const
{
    return m_microSec / 1000U;
}
uint64_t Time::getUs() const
{
    return m_microSec;
}

void Time::Min(Time& that, const Time& other)
{
    if (that.m_microSec > other.m_microSec)
    {
        that = other;
    }
}
} // namespace utils
} // namespace exm
