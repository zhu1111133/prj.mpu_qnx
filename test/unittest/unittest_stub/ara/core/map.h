//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file map.h
//==============================================================================

#ifndef ARA_CORE_MAP_H_
#define ARA_CORE_MAP_H_

#include <functional>
#include <map>
#include <memory>
#include <type_traits>
#include <utility>

namespace ara {
namespace core {

/// @brief ara::core::Map is a sorted associative container that contains
/// key-value pairs with unique keys.
///
/// @tparam Key  the type of keys in the map
/// @tparam T  the type of values in the map
/// @tparam Compare  the comparator for key equality tests
/// @tparam Allocator  the allocator to use for any memory allocations
///
/// @attention AUTOSAR does not provide sufficient requirements to implement
/// ara::core::Map. The type is made available by simply aliasing std::map.
/// Hence, it MUST be used with a custom allocator in safety-relevant contexts
/// in order to prevent heap memory allocation, similar to the std::map type.
///
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_223352}

template <typename Key, typename T, typename Compare = std::less<Key>,
          typename Allocator = std::allocator<std::pair<const Key, T>>>
using Map = std::map<Key, T, Compare, Allocator>;

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_MAP_H_
