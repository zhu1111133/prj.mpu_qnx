//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file array_holder.h
/// @brief utilities for the ara::core::Array implementation
//==============================================================================

#ifndef ARA_CORE_INTERNAL_ARRAY_HOLDER_H
#define ARA_CORE_INTERNAL_ARRAY_HOLDER_H

#include <cstdint>
#include <utility>

namespace ara {
namespace core {
namespace internal {

/// @brief array access utility
/// @tparam T   type of the array elements
/// @tparam N   number of elements in the array
template <typename T, std::size_t N>
class ArrayHolder final {
   public:
    /// @brief alias for the array type
    using Type = T[N];

    /// @brief access helper
    /// @param data array
    /// @param i    index
    /// @return const pointer to array element at index i
    static constexpr T const* ptr(Type const& data, std::size_t i) noexcept {
        return &data[i];
    }

    /// @brief access helper
    /// @param data array
    /// @param i    index
    /// @return pointer to array element at index i
    static constexpr T* ptr(Type& data, std::size_t i) noexcept {
        return &data[i];
    }
};

/// @brief array access utility specialized for N=0
/// @tparam T   type of the array elements
template <typename T>
class ArrayHolder<T, 0> final {
   public:
    /// @brief place holder
    struct Type final {};

    /// @brief access helper
    /// @return nullptr
    static constexpr T const* ptr(Type const&, std::size_t) noexcept {
        return nullptr;
    }

    /// @brief access helper
    /// @return nullptr
    static constexpr T* ptr(Type&, std::size_t) noexcept {
        return nullptr;
    }
};

/// @brief This helper namespace basically re-implements C++17's std::is_nothrow_swappable.
/// The key to this is that Argument Dependent Lookup (ADL) has to be used for the swap() call within noexcept.
namespace adl {

/// @brief allow ADL
using std::swap;

/// @brief type trait
/// @tparam T type
template <typename T>
struct is_nothrow_swappable : std::integral_constant<bool, noexcept(swap(std::declval<T&>(), std::declval<T&>()))> {};

}  // namespace adl

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_ARRAY_HOLDER_H
