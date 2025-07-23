// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @ClockPair    ucm/lib/utl/clock_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_
#define UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_

#include "ucm/lib/utl/clock_monotonic.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T = utl::ClockMonotonic>
class ClockPair
{
#if defined(UCMS_GTEST_SOURCES)
    friend struct Test_ucm_lib_utl_ClockPair;
#endif

public:
    // copy semantics
    ClockPair(const ClockPair&) noexcept            = default;
    ClockPair& operator=(const ClockPair&) noexcept = default;

    // move semantic
    ClockPair(ClockPair&&) noexcept            = default;
    ClockPair& operator=(ClockPair&&) noexcept = default;

    ClockPair()  = default;
    ~ClockPair() = default;

    void start() { t1_ = T::now(); }

    void stop() { t2_ = T::now(); }

    auto t1() const noexcept { return t1_; }

    auto t2() const noexcept { return t2_; }

    auto duration()
    {
        return T::timespec_to_timepoint(t2_) - T::timespec_to_timepoint(t1_);
    }

    long duration_s()
    {
        using namespace std::chrono;
        return duration_cast<seconds>(duration()).count();
    }

    long duration_us()
    {
        using namespace std::chrono;
        return duration_cast<microseconds>(duration()).count();
    }

    long duration_ms()
    {
        using namespace std::chrono;
        return duration_cast<milliseconds>(duration()).count();
    }

private:
    struct timespec t1_
    {
        0, 0
    };
    struct timespec t2_
    {
        0, 0
    };
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_
