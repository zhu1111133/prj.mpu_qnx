//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/bitops.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__BITOPS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__BITOPS_H_

#include <limits>
#include <type_traits>

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

// clang-format off
template <typename A, typename B, typename C,
    typename M1 = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    typename M2 = typename std::make_unsigned_t<M1>,
    std::enable_if_t<((sizeof(C) >= sizeof(M2))    &&
                      std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline bool bitwise_or(A a, B b, C* res) noexcept
{
    if (res == nullptr) {
        return false;
    }

    if ((a < 0) or (b < 0)) {
        return false;
    }
    *res = static_cast<C>(static_cast<M2>(a) | static_cast<M2>(b));
    return true;
}

// clang-format off
template <typename A, typename B, typename C,
    typename M1 = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    typename M2 = typename std::make_unsigned_t<M1>,
    std::enable_if_t<((sizeof(C) >= sizeof(M2))    &&
                      std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline bool bitwise_and(A a, B b, C* res) noexcept
{
    if ((a < 0) or (b < 0)) {
        return false;
    }
    *res = static_cast<C>(static_cast<M2>(a) & static_cast<M2>(b));
    return true;
}

// clang-format off
template <typename A, typename B,
    typename M1 = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    typename M2 = typename std::make_unsigned_t<M1>,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
inline bool bitwise_check(A a, B b) noexcept
{
    M2 ma{static_cast<M2>(a)};
    M2 mb{static_cast<M2>(b)};
    return (ma & mb) == mb ? true : false;
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__BITOPS_H_ */
