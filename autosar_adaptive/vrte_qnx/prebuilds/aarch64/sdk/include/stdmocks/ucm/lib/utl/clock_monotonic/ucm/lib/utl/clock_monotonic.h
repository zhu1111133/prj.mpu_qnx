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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/clock_monotonic/ucm/lib/utl/clock_monotonic.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Eugenio Sorbellini (soe1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_

#include <thread>
#include <atomic>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class ClockMonotonic final : virtual protected ucm::mock::Sequence
{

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

    static struct timespec now() noexcept { return pop<struct timespec>(); };

    static struct timespec duration_to_timespec(const duration&) noexcept
    {
        return pop<timespec>();
    }

    static duration timespec_to_duration(const struct timespec&) noexcept
    {
        return pop<duration>();
    }

    static struct timespec timepoint_to_timespec(const time_point&) noexcept
    {
        return pop<timespec>();
    }

    static time_point timespec_to_timepoint(const struct timespec&) noexcept
    {
        return pop<time_point>();
    }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_UTL__CLOCK_MONOTONIC_H_
