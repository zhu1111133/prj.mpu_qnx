//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/utl/counter_pair/ucm/lib/utl/counter_pair.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#include <array>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/safe_value.h"

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
class CounterPair final : virtual protected ucm::mock::Sequence
{
public:
    using value_type = T;

    explicit CounterPair() = delete;

    explicit CounterPair(value_type, value_type, value_type) noexcept {}

    CounterPair(CounterPair&&) noexcept      = default;
    CounterPair(const CounterPair&) noexcept = default;

    CounterPair& operator=(CounterPair&&) noexcept      = default;
    CounterPair& operator=(const CounterPair&) noexcept = default;

    ~CounterPair() = default;

    T cur_items() const noexcept { return pop<T>(); }
    T max_items() const noexcept { return pop<T>(); }

    T cur_bytes() const noexcept { return pop<T>(); }
    T max_bytes() const noexcept { return pop<T>(); }

    T cur_blocks() const noexcept { return pop<T>(); }
    T max_blocks() const noexcept { return pop<T>(); }

    // clang-format off
    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks(A) noexcept { return pop<bool>(); }

    template<typename A,
            std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_check(A) noexcept  { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_pp(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_mm(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_items_mm_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_bytes_mm_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool cur_blocks_mm_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_pp_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_items_mm_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_bytes_mm_check(A) noexcept { return pop<bool>(); }

    template<typename A,
        std::enable_if_t<std::is_integral<A>::value, bool> = true>
    bool max_blocks_mm_check(A) noexcept { return pop<bool>(); }
    // clang-format on

    unsigned items_percentage() const noexcept { return pop<unsigned>(); }

    unsigned bytes_percentage() const noexcept { return pop<unsigned>(); }

    unsigned blocks_percentage() const noexcept { return pop<unsigned>(); }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__COUNTER_PAIR_H_
