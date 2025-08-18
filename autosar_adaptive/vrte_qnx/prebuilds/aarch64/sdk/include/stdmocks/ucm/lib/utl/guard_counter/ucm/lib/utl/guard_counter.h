//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/guard_counter/ucm/lib/utl/guard_counter.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_
#define UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::enable_if_t<std::is_integral<T>::value &&
                                           std::is_unsigned<T>::value,
                                       bool> = true>
class GuardCounter final : virtual protected ucm::mock::Sequence
{

public:
    enum class CounterRes : std::uint8_t
    {
        Ok,
        Min,
        Max
    };

    explicit GuardCounter(T) noexcept {};

    GuardCounter(GuardCounter&&)      = delete;
    GuardCounter(GuardCounter const&) = delete;

    GuardCounter& operator=(GuardCounter&&)      = delete;
    GuardCounter& operator=(GuardCounter const&) = delete;

    ~GuardCounter() = default;

    CounterRes cnt_pp() { return pop<CounterRes>(); };

    CounterRes cnt_mm() { return pop<CounterRes>(); };

    T cnt() { return pop<T>(); };
    T max() { return pop<T>(); };

    void max(T) {}
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UTL_GUARD_COUNTER_H_
