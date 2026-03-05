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

/// @file vector.h
//==============================================================================

#ifndef ARA_CORE_VECTOR_H_
#define ARA_CORE_VECTOR_H_

#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace ara {
namespace core {

/// @brief A dynamically-resizable container for contiguous elements
///
/// @tparam T  the type of element in the vector
/// @tparam Allocator  the allocator to use for any memory allocations
///
/// @attention AUTOSAR does not provide sufficient requirements to implement
/// ara::core::Vector. The type is made available by simply aliasing std::vector.
/// Hence, it MUST be used with a custom allocator in safety-relevant contexts in
/// order to prevent heap memory allocation, similar to the std::vector type.
///
/// @traceid{SWS_AUTOSAR_CORETYPES_EXT_223362}

template <typename T, typename Allocator = std::allocator<T>>
using Vector = std::vector<T, Allocator>;

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_VECTOR_H_
