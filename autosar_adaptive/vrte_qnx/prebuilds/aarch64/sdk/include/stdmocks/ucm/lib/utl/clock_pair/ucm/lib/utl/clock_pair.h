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

/// @ClockPair    tests/VRTE_UT/stdmocks/ucm/lib/utl/clock_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_
#define UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/clock_monotonic.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T = utl::ClockMonotonic>
class ClockPair : virtual protected ucm::mock::Sequence
{

public:
    // copy semantics
    ClockPair(const ClockPair&) noexcept            = default;
    ClockPair& operator=(const ClockPair&) noexcept = default;

    // move semantic
    ClockPair(ClockPair&&) noexcept            = default;
    ClockPair& operator=(ClockPair&&) noexcept = default;

    ClockPair<T>()  = default;
    ~ClockPair<T>() = default;

    void start() { pop<void>(); }

    void stop() { pop<void>(); }

    auto duration() { return pop<T::duration>(); }

    long duration_s() { return pop<long>(); }

    long duration_us() { return pop<long>(); }

    long duration_ms() { return pop<long>(); }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_CLOCK_PAIR_H_
