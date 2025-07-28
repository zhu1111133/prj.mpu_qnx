//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fun/safe_stdlib/ucm/lib/fun/safe_stdlib.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_

#include <errno.h>

#include <limits>
#include <cstdlib>
#include <type_traits>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/cpputils.h"


namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

// clang-format off
template<typename T,
    std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static bool
safe_strtoul(const char*, char**, int, T* res) noexcept
{
    *res = ucm::mock::Sequence::pop<T>();
    //errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<bool>();
}
// clang-format on

// clang-format off
template<typename T,
    std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static bool
safe_strtoull(const char*, char**, int, T* res) noexcept
{
    *res = ucm::mock::Sequence::pop<T>();
    //errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<bool>();
}
// clang-format on

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__SAFE_STDLIB_H_ */
