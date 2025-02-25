//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file set.h
//==========================================================================

#ifndef ARA_CORE_SET_H_
#define ARA_CORE_SET_H_

#include <functional>
#include <memory>
#include <set>
#include <type_traits>

namespace ara {
namespace core {

/// @brief ara::core::Set is a associative container that contains a
/// sorted set of unique objects of type Key
///
/// @tparam Key  the type of keys in the set
/// @tparam Compare  the comparator for key equality tests
/// @tparam Allocator  the allocator to use for any memory allocations
///
/// @attention ara::core::Set is not part of the
///  Adaptive Platform Core AUTOSAR AP R21-11 specification
///
/// @traceid{SWS_CORE_01301}

template <class Key, class Compare = std::less<Key>, class Allocator = std::allocator<Key>>
using Set = std::set<Key, Compare, Allocator>;

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_SET_H_
