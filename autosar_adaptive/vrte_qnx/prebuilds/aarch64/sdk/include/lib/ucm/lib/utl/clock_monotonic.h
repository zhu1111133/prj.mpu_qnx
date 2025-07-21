// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/clock_monotonic.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Eugenio Sorbellini (soe1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_

#include <thread>
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class ClockMonotonic final
{

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__clock_monotonic, time_conversions);
    FRIEND_TEST(Test__ucm_lib_utl__clock_monotonic, timestamp);
    FRIEND_TEST(Test__ucm_lib_utl__clock_monotonic, spinlock);
#endif

public:
    using time_point = std::chrono::high_resolution_clock::time_point;
    using period     = std::chrono::high_resolution_clock::period;
    using duration   = std::chrono::high_resolution_clock::duration;

    explicit ClockMonotonic() = delete;

    ClockMonotonic(ClockMonotonic&&)      = delete;
    ClockMonotonic(ClockMonotonic const&) = delete;

    ClockMonotonic& operator=(ClockMonotonic&&)      = delete;
    ClockMonotonic& operator=(ClockMonotonic const&) = delete;

    ~ClockMonotonic() = delete;

    static struct timespec now() noexcept;

    static struct timespec duration_to_timespec(const duration& dur) noexcept
    {
        using namespace std::chrono;
        auto secs{duration_cast<seconds>(dur)};
        auto ns{duration_cast<nanoseconds>(dur - secs)};
        return timespec{secs.count(), ns.count()};
    }

    static duration timespec_to_duration(const struct timespec& ts) noexcept
    {
        using namespace std::chrono;
        return duration{seconds{ts.tv_sec} + nanoseconds{ts.tv_nsec}};
    }

    static struct timespec timepoint_to_timespec(const time_point& tp) noexcept
    {
        using namespace std::chrono;
        auto secs{time_point_cast<seconds>(tp)};
        auto ns{duration_cast<nanoseconds>(tp - secs)};
        return timespec{secs.time_since_epoch().count(), ns.count()};
    }

    static time_point timespec_to_timepoint(const struct timespec& ts) noexcept
    {
        using namespace std::chrono;
        return time_point{timespec_to_duration(ts)};
    }

private:
    static std::atomic_flag lock_;
    static struct timespec last_time_;
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_
