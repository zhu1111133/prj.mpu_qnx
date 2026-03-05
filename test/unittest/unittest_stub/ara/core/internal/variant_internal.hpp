//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2023-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file variant_internal.hpp
/// @brief Implementation details of the Variant type
//==============================================================================================

#ifndef ARA_CORE_INTERNAL_VARIANT_INTERNAL_HPP_
#define ARA_CORE_INTERNAL_VARIANT_INTERNAL_HPP_

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <tuple>
#include <type_traits>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/utility.h"

namespace ara {
namespace core {
namespace internal {

template <typename TypeToCheck, typename... Types>
constexpr bool does_contain_type_impl() {
    constexpr std::size_t no_types = sizeof...(Types);
    constexpr bool matches[no_types]{std::is_same<TypeToCheck, Types>::value...};
    bool contains_type{false};
    for (std::size_t i{0U}; i < no_types; i++) {
        if (matches[i]) {
            contains_type = true;
            break;
        }
    }
    return contains_type;
}

/// @brief Checks if TypeToCheck is present in a template parameter pack
/// @tparam TypeToCheck type to check
/// @tparam ...Types    template parameter pack
template <typename TypeToCheck, typename... Types>
struct does_contain_type {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr bool value = does_contain_type_impl<TypeToCheck, Types...>();
};

template <std::size_t Index, typename Type>
struct type_at_index_impl {
    using type = Type;
};

template <typename Indices, typename... Types>
struct index_type_matcher_impl;

template <std::size_t... Indices, typename... Types>
struct index_type_matcher_impl<std::index_sequence<Indices...>, Types...> : type_at_index_impl<Indices, Types>... {};

template <std::size_t Index, typename Type>
static type_at_index_impl<Index, Type> match_type_impl(type_at_index_impl<Index, Type>);

/// @brief Provides a definition of type at Index in a template parameter pack
/// @tparam Index   position of T_Index in <T_0, T_1,..,T_n>
/// @tparam ...Types    template parameter pack
template <std::size_t Index, typename... Types>
struct get_type_at_index {
    constexpr static bool index_in_range{Index < sizeof...(Types)};
    static_assert(
        index_in_range,
        "[core-types][get_type_at_index][FATAL] Index is out of range. The parameter pack has no type at Index.");
    using type = typename decltype(match_type_impl<Index>(
        index_type_matcher_impl<std::index_sequence_for<Types...>, Types...>{}))::type;
};

template <typename TypeToCheck, typename... Types>
constexpr bool type_occurs_once_impl() {
    constexpr std::size_t no_types = sizeof...(Types);
    constexpr bool matches[no_types]{std::is_same<TypeToCheck, Types>::value...};
    std::size_t match_counter{0U};
    for (std::size_t i{0U}; i < no_types; i++) {
        if (matches[i]) {
            ++match_counter;
        }
    }
    return match_counter == 1U;
}

/// @brief Checks if TypeToCheck occurs once in a template paramater pack
/// @tparam TypeToCheck type to check
/// @tparam ...Types    template paramater pack
template <typename TypeToCheck, typename... Types>
struct type_occurs_once {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value{type_occurs_once_impl<TypeToCheck, Types...>()};
};

// The following helper structures and types are needed by the Variant Converting Constructor implementation

using index_type = std::size_t;
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is subsequently used, see PWI 49860.
static constexpr index_type invalid_index{static_cast<index_type>(-1)};

template <typename T, typename... Types>
constexpr std::size_t get_index_of_type_impl() {
    constexpr size_t no_types = sizeof...(Types);
    constexpr bool same[no_types]{std::is_same<T, Types>::value...};
    std::size_t index = invalid_index;
    for (std::size_t i{0U}; i < no_types; i++) {
        if (same[i]) {
            index = i;
            break;
        }
    }
    return index;
}

/// @brief Template struct, to find the type index of the first T in a type template parameter pack
/// @note Indexing is carried out as follows <T_0,T_1,...,T_n>
/// @note if T is not contained in the type template parameter pack, the index is equal to std::size_t(-1)
/// @tparam T   type
/// @tparam ...Types    type template parameter pack
template <typename T, typename... Types>
struct get_index_of_type {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "index variable is used, see PWI 57732.", false)
    static constexpr index_type index{get_index_of_type_impl<T, Types...>()};
};

template <typename T, typename... Types>
constexpr std::size_t get_index_of_convertible_type_impl() {
    constexpr size_t no_types = sizeof...(Types);
    constexpr bool convertible[no_types]{std::is_convertible<T, Types>::value...};
    std::size_t index = invalid_index;
    for (std::size_t i{0U}; i < no_types; i++) {
        if (convertible[i]) {
            index = i;
            break;
        }
    }
    return index;
}

/// @brief Template struct, to find the type index of the first best matching type in a type template parameter pack
/// @note Indexing is carried out as follows <T_0,T_1,...,T_n>
/// @note if T is not contained in the type template parameter pack, the index is equal to std::size_t(-1)
/// @tparam T   type to convert
/// @tparam ...Types    type template parameter pack
template <typename T, typename... Types>
struct get_index_of_convertible_type {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Index variable is used more than twice, see PWI 57732.", false)
    static constexpr index_type index{get_index_of_convertible_type_impl<T, Types...>()};
};

/// @brief The following structure contains the relevant details regarding the type T passed to the Variant
///        converting constructor and assignment operator. The potential index of T in the Variant retrieved
///        either by directly checking against the contained types, or looking up potential conversion of
///        T into one of the Variant types and retrieving the matched index. Finally, the type inside the Variant
///        best fit for T is deduced from a tuple constructed of void and Types... from the Variant.
/// @tparam T   type to convert
/// @tparam ...Types    type template parameter pack
template <typename T, typename... Types>
struct T_detail {
    using T_val = typename std::remove_cv<typename std::remove_reference<T>::type>::type;
    static constexpr index_type T_direct = get_index_of_type<T_val, Types...>::index;
    static constexpr bool T_present = T_direct != invalid_index;
    static constexpr index_type T_index = T_present ? T_direct : get_index_of_convertible_type<T_val, Types...>::index;
    static constexpr bool T_valid = T_index != invalid_index;
    static constexpr index_type T_pos_tuple = T_valid ? T_index + 1UL : 0UL;
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr index_type T_varIndex = T_valid ? T_index : invalid_index;
    using T_varType = typename std::tuple_element<T_pos_tuple, std::tuple<void, Types...>>::type;
};

template <typename>
struct is_in_place_type {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value = false;
};

/// @brief Checks if TypeToCheck is ara::core::in_place_type_t<TypeToCheck>
/// @tparam TypeToCheck type to check
template <typename TypeToCheck>
struct is_in_place_type<ara::core::in_place_type_t<TypeToCheck>> {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value = true;
};

template <typename>
struct is_in_place_index {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value = false;
};

/// @brief Checks if T is ara::core::in_place_index_t<integer literal>
/// @tparam I   index
template <std::size_t I>
struct is_in_place_index<ara::core::in_place_index_t<I>> {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value = true;
};

/// @brief Checks if TypeToCheck is ara::core::in_place_index_t<T> or ara::core::in_place_index_t<integer literal>
/// @tparam TypeToCheck type to check
template <typename TypeToCheck>
struct is_in_place_tag {
    using T_val = std::remove_cv_t<std::remove_reference_t<TypeToCheck>>;
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    constexpr static bool value = is_in_place_type<T_val>::value || is_in_place_index<T_val>::value;
};

/// @brief Variant type traits derived from the type traits of the types it is supposed to hold
template <typename... Types>
struct VariantTypesTraits {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Not yet in use.", true)
    static constexpr bool is_default_constructible =
        ara::core::conjunction<std::is_default_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_copy_constructible = ara::core::conjunction<std::is_copy_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_move_constructible = ara::core::conjunction<std::is_move_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_copy_assignable =
        is_copy_constructible && ara::core::conjunction<std::is_copy_assignable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp, see PWI 57732.", false)
    static constexpr bool is_move_assignable =
        is_move_constructible && ara::core::conjunction<std::is_move_assignable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_trivially_destructible =
        ara::core::conjunction<std::is_trivially_destructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_trivially_copy_constructible =
        ara::core::conjunction<std::is_trivially_copy_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732.", false)
    static constexpr bool is_trivially_move_constructible =
        ara::core::conjunction<std::is_trivially_move_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Not yet in use.", true)
    static constexpr bool is_trivially_copy_assignable =
        is_trivially_destructible && is_trivially_copy_constructible &&
        ara::core::conjunction<std::is_trivially_copy_assignable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Not yet in use.", true)
    static constexpr bool is_trivially_move_assignable =
        is_trivially_destructible && is_trivially_move_constructible &&
        ara::core::conjunction<std::is_trivially_move_assignable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "Not yet in use.", true)
    static constexpr bool is_nothrow_default_constructible =
        ara::core::conjunction<std::is_nothrow_default_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732", false)
    static constexpr bool is_nothrow_copy_constructible = false;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant_internal.hpp file, see PWI 57732", false)
    static constexpr bool is_nothrow_move_constructible =
        ara::core::conjunction<std::is_nothrow_move_constructible<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr bool is_nothrow_copy_assignable = false;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr bool is_nothrow_move_assignable =
        is_nothrow_move_constructible && ara::core::conjunction<std::is_nothrow_move_assignable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr bool is_swappable = ara::core::conjunction<ara::core::is_swappable<Types>...>::value;

    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "variable is used in the variant.h file, see PWI 57732.", false)
    static constexpr bool is_nothrow_swappable =
        ara::core::conjunction<ara::core::is_nothrow_swappable<Types>...>::value;
};

/// @brief Returns the size of the largest type in the template parameter pack
/// @tparam ...Types    template parameter pack
/// @return size of the largest type in the template parameter pack
template <typename... Types>
constexpr std::size_t max_sizeof() {
    return std::max(std::initializer_list<std::size_t>{sizeof(Types)...});
}

/// @brief Returns the alignment of the type with largest alignment the template parameter pack
/// @tparam ...Types    template parameter pack
/// @return alignment of the type with largest alignment the template parameter pack
template <typename... Types>
constexpr std::size_t max_alignof() {
    return std::max(std::initializer_list<std::size_t>{alignof(Types)...});
}

template <bool IsMoveConstructible>
struct VariantMoveCtorCtrl {};

template <>
struct VariantMoveCtorCtrl<true> {
    constexpr VariantMoveCtorCtrl() = default;
    constexpr VariantMoveCtorCtrl(const VariantMoveCtorCtrl&) = default;
    constexpr VariantMoveCtorCtrl(VariantMoveCtorCtrl&&) = default;
    VariantMoveCtorCtrl& operator=(const VariantMoveCtorCtrl&) = default;
    VariantMoveCtorCtrl& operator=(VariantMoveCtorCtrl&&) = default;
};

template <>
struct VariantMoveCtorCtrl<false> {
    constexpr VariantMoveCtorCtrl() = default;
    constexpr VariantMoveCtorCtrl(const VariantMoveCtorCtrl&) = default;
    constexpr VariantMoveCtorCtrl(VariantMoveCtorCtrl&&) = delete;
    VariantMoveCtorCtrl& operator=(const VariantMoveCtorCtrl&) = default;
    VariantMoveCtorCtrl& operator=(VariantMoveCtorCtrl&&) = default;
};

template <bool IsMoveAssignable>
struct VariantMoveAssignmentCtrl {};

template <>
struct VariantMoveAssignmentCtrl<true> {
    constexpr VariantMoveAssignmentCtrl() = default;
    constexpr VariantMoveAssignmentCtrl(const VariantMoveAssignmentCtrl&) = default;
    constexpr VariantMoveAssignmentCtrl(VariantMoveAssignmentCtrl&&) = default;
    VariantMoveAssignmentCtrl& operator=(const VariantMoveAssignmentCtrl&) = default;
    VariantMoveAssignmentCtrl& operator=(VariantMoveAssignmentCtrl&&) = default;
};

template <>
struct VariantMoveAssignmentCtrl<false> {
    constexpr VariantMoveAssignmentCtrl() = default;
    constexpr VariantMoveAssignmentCtrl(const VariantMoveAssignmentCtrl&) = default;
    constexpr VariantMoveAssignmentCtrl(VariantMoveAssignmentCtrl&&) = default;
    VariantMoveAssignmentCtrl& operator=(const VariantMoveAssignmentCtrl&) = default;
    VariantMoveAssignmentCtrl& operator=(VariantMoveAssignmentCtrl&&) = delete;
};

template <bool IsCopyConstructible>
struct VariantCopyCtorCtrl {};

template <>
struct VariantCopyCtorCtrl<true> {
    constexpr VariantCopyCtorCtrl() = default;
    constexpr VariantCopyCtorCtrl(const VariantCopyCtorCtrl&) = default;
    constexpr VariantCopyCtorCtrl(VariantCopyCtorCtrl&&) = default;
    VariantCopyCtorCtrl& operator=(const VariantCopyCtorCtrl&) = default;
    VariantCopyCtorCtrl& operator=(VariantCopyCtorCtrl&&) = default;
};

template <>
struct VariantCopyCtorCtrl<false> {
    constexpr VariantCopyCtorCtrl() = default;
    constexpr VariantCopyCtorCtrl(const VariantCopyCtorCtrl&) = delete;
    constexpr VariantCopyCtorCtrl(VariantCopyCtorCtrl&&) = default;
    VariantCopyCtorCtrl& operator=(const VariantCopyCtorCtrl&) = default;
    VariantCopyCtorCtrl& operator=(VariantCopyCtorCtrl&&) = default;
};

template <bool IsCopyAssignable>
struct VariantCopyAssignmentCtrl {};

template <>
struct VariantCopyAssignmentCtrl<true> {
    constexpr VariantCopyAssignmentCtrl() = default;
    constexpr VariantCopyAssignmentCtrl(const VariantCopyAssignmentCtrl&) = default;
    constexpr VariantCopyAssignmentCtrl(VariantCopyAssignmentCtrl&&) = default;
    VariantCopyAssignmentCtrl& operator=(const VariantCopyAssignmentCtrl&) = default;
    VariantCopyAssignmentCtrl& operator=(VariantCopyAssignmentCtrl&&) = default;
};

template <>
struct VariantCopyAssignmentCtrl<false> {
    constexpr VariantCopyAssignmentCtrl() = default;
    constexpr VariantCopyAssignmentCtrl(const VariantCopyAssignmentCtrl&) = default;
    constexpr VariantCopyAssignmentCtrl(VariantCopyAssignmentCtrl&&) = default;
    VariantCopyAssignmentCtrl& operator=(const VariantCopyAssignmentCtrl&) = delete;
    VariantCopyAssignmentCtrl& operator=(VariantCopyAssignmentCtrl&&) = default;
};

template <typename... Types>
using VariantMoveCtorCtrlBase = VariantMoveCtorCtrl<VariantTypesTraits<Types...>::is_move_constructible>;

template <typename... Types>
using VariantMoveAssignmentCtrlBase = VariantMoveAssignmentCtrl<VariantTypesTraits<Types...>::is_move_assignable ||
                                                                VariantTypesTraits<Types...>::is_copy_assignable>;

template <typename... Types>
using VariantCopyCtorCtrlBase = VariantCopyCtorCtrl<VariantTypesTraits<Types...>::is_copy_constructible>;

template <typename... Types>
using VariantCopyAssignmentCtrlBase = VariantCopyAssignmentCtrl<VariantTypesTraits<Types...>::is_copy_assignable>;

template <typename... Types>
using VariantT0 = typename get_type_at_index<0, Types...>::type;

using byte_t = uint8_t;

template <std::size_t N, typename T, typename... Targs>
class call_at_index {
   public:
    static bool equal(const std::size_t index, const byte_t* lhs, const byte_t* rhs) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            return (*reinterpret_cast<const T*>(lhs) == *reinterpret_cast<const T*>(rhs));
        } else {
            return call_at_index<N + 1ULL, Targs...>::equal(index, lhs, rhs);
        }
    }

    static bool lesser(const std::size_t index, const byte_t* lhs, const byte_t* rhs) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            return (*reinterpret_cast<const T*>(lhs) < *reinterpret_cast<const T*>(rhs));
        } else {
            return call_at_index<N + 1ULL, Targs...>::lesser(index, lhs, rhs);
        }
    }
    static void destructor(const std::size_t index, byte_t* ptr) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            reinterpret_cast<T*>(ptr)->~T();
        } else {
            call_at_index<N + 1ULL, Targs...>::destructor(index, ptr);
        }
    }

    static void move(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            *reinterpret_cast<T*>(destination) = std::move(*reinterpret_cast<T*>(source));
        } else {
            call_at_index<N + 1ULL, Targs...>::move(index, source, destination);
        }
    }

    static void moveConstructor(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            new (destination) T(std::move(*reinterpret_cast<T*>(source)));
        } else {
            call_at_index<N + 1ULL, Targs...>::moveConstructor(index, source, destination);
        }
    }

    static void copy(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            *reinterpret_cast<T*>(destination) = *reinterpret_cast<T*>(source);
        } else {
            call_at_index<N + 1ULL, Targs...>::copy(index, source, destination);
        }
    }

    static void copyConstructor(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            new (destination) T(*reinterpret_cast<T*>(source));
        } else {
            call_at_index<N + 1ULL, Targs...>::copyConstructor(index, source, destination);
        }
    }

    static void swap(const std::size_t index, byte_t* lhs, byte_t* rhs) {
        using std::swap;
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            swap(*reinterpret_cast<T*>(lhs), *reinterpret_cast<T*>(rhs));
        } else {
            call_at_index<N + 1ULL, Targs...>::swap(index, lhs, rhs);
        }
    }
};

template <std::size_t N, typename T>
class call_at_index<N, T> {
   public:
    static bool equal(const std::size_t index, const byte_t* lhs, const byte_t* rhs) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            return (*reinterpret_cast<const T*>(lhs) == *reinterpret_cast<const T*>(rhs));
        } else {
            Abort("[core-types][Variant<T>][FATAL] Equal - Could not be invoked on the current active type");
        }
    }

    static bool lesser(const std::size_t index, const byte_t* lhs, const byte_t* rhs) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            return (*reinterpret_cast<const T*>(lhs) < *reinterpret_cast<const T*>(rhs));
        } else {
            Abort("[core-types][Variant<T>][FATAL] Lesser - Could not be invoked on the current active type");
        }
    }

    static void destructor(const std::size_t index, byte_t* ptr) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            reinterpret_cast<T*>(ptr)->~T();
        } else {
            Abort("[core-types][Variant<T>][FATAL] Destructor - Could not be invoked on the current active type");
        }
    }

    static void move(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            *reinterpret_cast<T*>(destination) = std::move(*reinterpret_cast<T*>(source));
        } else {
            Abort(
                "[core-types][Variant<T>][FATAL] move() - Assignment would exceed the bounds of the Variant instance size");
        }
    }

    static void moveConstructor(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            new (destination) T(std::move(*reinterpret_cast<T*>(source)));
        } else {
            Abort(
                "[core-types][Variant<T>][FATAL] moveConstructor() - Construction would exceed the bounds of the Variant instance size");
        }
    }

    static void copy(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            *reinterpret_cast<T*>(destination) = *reinterpret_cast<T*>(source);
        } else {
            Abort(
                "[core-types][Variant<T>][FATAL] copy() - Assignment would exceed the bounds of the Variant instance size");
        }
    }

    static void copyConstructor(const std::size_t index, byte_t* source, byte_t* destination) {
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            new (destination) T(*reinterpret_cast<T*>(source));
        } else {
            Abort(
                "[core-types][Variant<T>][FATAL] copyConstructor() - Construction would exceed the bounds of the Variant instance size");
        }
    }

    static void swap(const std::size_t index, byte_t* lhs, byte_t* rhs) {
        using std::swap;
        if (N == index) {
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The active variant type T is stored in a byte array. A reinterpret_cast is required here to allow access to T's interface.", true)
            swap(*reinterpret_cast<T*>(lhs), *reinterpret_cast<T*>(rhs));
        } else {
            Abort("[core-types][Variant<T>][FATAL] Swap - Could not be invoked on the current active type");
        }
    }
};

template <typename... Types>
struct VariantDataStorage {
    /// @brief storage sufficient to hold the largest type in the template parameter pack
    alignas(max_alignof<Types...>()) byte_t storage_[max_sizeof<Types...>()]{0U};
    /// @brief type index of the active variant alternative
    std::size_t type_index_{invalid_index};
};

template <typename... Types>
class VariantDataImpl {
   public:
    static void Destructor(VariantDataStorage<Types...>& ds) noexcept {
        if (ds.type_index_ != invalid_index) {
            call_at_index<0, Types...>::destructor(ds.type_index_, ds.storage_);
        }
        ds.type_index_ = invalid_index;
    }

    static void CopyConstructor(VariantDataStorage<Types...>& this_ds, const VariantDataStorage<Types...>& rhs) {
        if (rhs.type_index_ != invalid_index) {
            call_at_index<0, Types...>::copyConstructor(rhs.type_index_, const_cast<byte_t*>(rhs.storage_),
                                                        this_ds.storage_);
            this_ds.type_index_ = rhs.type_index_;
        }
    }

    static void MoveConstructor(VariantDataStorage<Types...>& this_ds, VariantDataStorage<Types...>&& rhs) {
        if (rhs.type_index_ != invalid_index) {
            call_at_index<0, Types...>::moveConstructor(rhs.type_index_, rhs.storage_, this_ds.storage_);
            this_ds.type_index_ = std::move(rhs.type_index_);
        }
    }

    static void CopyAssignmentOperator(VariantDataStorage<Types...>& this_ds, const VariantDataStorage<Types...>& rhs) {
        if (this_ds.type_index_ != rhs.type_index_) {
            VariantDataImpl<Types...>::Destructor(this_ds);
            if (rhs.type_index_ != invalid_index) {
                call_at_index<0, Types...>::copyConstructor(rhs.type_index_, const_cast<byte_t*>(rhs.storage_),
                                                            this_ds.storage_);
            }
            this_ds.type_index_ = rhs.type_index_;
        } else {
            if (this_ds.type_index_ != invalid_index) {
                call_at_index<0, Types...>::copy(rhs.type_index_, const_cast<byte_t*>(rhs.storage_), this_ds.storage_);
            }
        }
    }

    static void MoveAssignmentOperator(VariantDataStorage<Types...>& this_ds, VariantDataStorage<Types...>&& rhs) {
        if (this_ds.type_index_ != rhs.type_index_) {
            VariantDataImpl<Types...>::Destructor(this_ds);
            if (rhs.type_index_ != invalid_index) {
                call_at_index<0, Types...>::moveConstructor(rhs.type_index_, rhs.storage_, this_ds.storage_);
            }
            this_ds.type_index_ = std::move(rhs.type_index_);
        } else {
            if (this_ds.type_index_ != invalid_index) {
                call_at_index<0, Types...>::move(rhs.type_index_, rhs.storage_, this_ds.storage_);
            }
        }
    }

    template <std::size_t TypeIndex, typename... CTorArguments>
    static typename get_type_at_index<TypeIndex, Types...>::type& emplace(VariantDataStorage<Types...>& ds,
                                                                          CTorArguments&&... args) {
        static_assert(TypeIndex < sizeof...(Types), "TypeIndex is out of bounds");
        using T = typename get_type_at_index<TypeIndex, Types...>::type;
        Destructor(ds);
        new (&ds.storage_) T(std::forward<CTorArguments>(args)...);
        ds.type_index_ = TypeIndex;
        return *static_cast<T*>(static_cast<void*>(ds.storage_));
    }

    template <std::size_t TypeIndex, class U, class... CTorArguments>
    static typename get_type_at_index<TypeIndex, Types...>::type& emplace(VariantDataStorage<Types...>& ds,
                                                                          std::initializer_list<U> il,
                                                                          CTorArguments&&... args) {
        static_assert(TypeIndex < sizeof...(Types), "TypeIndex is out of bounds");
        using T = typename get_type_at_index<TypeIndex, Types...>::type;
        Destructor(ds);
        new (ds.storage_) T(std::forward<std::initializer_list<U>>(il), std::forward<CTorArguments>(args)...);
        ds.type_index_ = TypeIndex;
        return *static_cast<T*>(static_cast<void*>(ds.storage_));
    }

    template <typename T, typename... CTorArguments>
    static T& emplace(VariantDataStorage<Types...>& ds, CTorArguments&&... args) {
        static_assert(does_contain_type<T, Types...>::value, "Variant does not contain given type");
        Destructor(ds);
        new (&ds.storage_) T(std::forward<CTorArguments>(args)...);
        ds.type_index_ = get_index_of_type<T, Types...>::index;
        return *static_cast<T*>(static_cast<void*>(ds.storage_));
    }

    template <typename T, class U, typename... CTorArguments>
    static T& emplace(VariantDataStorage<Types...>& ds, std::initializer_list<U> il, CTorArguments&&... args) {
        static_assert(does_contain_type<T, Types...>::value, "Variant does not contain given type");
        Destructor(ds);
        new (&ds.storage_) T(std::forward<std::initializer_list<U>>(il), std::forward<CTorArguments>(args)...);
        ds.type_index_ = get_index_of_type<T, Types...>::index;
        return *static_cast<T*>(static_cast<void*>(ds.storage_));
    }
};

/// @brief VariantDataBase
/// @note
///       Is trivial if all copy constructors, move constructors,
///       copy assignment operators, move assignment operators and
///       destructors in ...VarTypes are trivial.
///       Trivial means here that for VariantData<VarTypes...>
///       std::is_trivially_copy_constructible
///       std::is_trivially_move_constructible
///       std::is_trivially_copy_assignable
///       std::is_trivially_move_assignable
///       std::is_trivially_destructible
///       evaluates to true for all T_i in VarTypes.
///
///       Is trivially copy constructible if all copy constructors,
///       in ...VarTypes are trivial.
///       std::is_trivially_copy_constructible
///       evaluates to true for all T_i in VarTypes.
///
///       Is trivially move constructible if all move constructors,
///       in ...VarTypes are trivial.
///       std::is_trivially_move_constructible
///       evaluates to true for all T_i in VarTypes.
///
///       Is trivially copy assignable if all copy constructors,
///       copy assignment operators and destructors
///       in ...VarTypes are trivial.
///       std::is_trivially_copy_constructible
///       std::is_trivially_copy_assignable
///       std::is_trivially_destructible
///       evaluates to true for all T_i in VarTypes.
///
///       Is trivially move assignable if all move constructors,
///       move assignment operators and destructors
///       in ...VarTypes are trivial.
///       std::is_trivially_move_constructible
///       std::is_trivially_move_assignable
///       std::is_trivially_destructible
///       evaluates to true for all T_i in VarTypes.
///
///       Is trivially destructible if all destructors
///       in ...VarTypes are trivial.
///       std::is_trivially_destructible
///       evaluates to true for all T_i in VarTypes.
///
///       A non trivial destructor prohibits a trivial copy/move constructor.
///       Below is a table with all Variant relevant combinations.
///
///       C   M   CA  MA  D
///       -   -   -   -   -
///       0   0   0   0   0
///       0   0   0   0   1
///       0   1   0   0   1
///       0   1   0   1   1
///       1   0   0   0   1
///       1   1   0   0   1
///       1   0   1   0   1
///       1   1   1   0   1
///       1   1   0   1   1
///       1   1   1   1   1
///
/// @tparam IsTriviallyCopyConstructible
/// @tparam IsTriviallyMoveConstructible
/// @tparam IsTriviallyCopyAssignable
/// @tparam IsTriviallyMoveAssignable
/// @tparam IsTriviallyDestructible
/// @tparam ...VarTypes
template <bool IsTriviallyCopyConstructible, bool IsTriviallyMoveConstructible, bool IsTriviallyCopyAssignable,
          bool IsTriviallyMoveAssignable, bool IsTriviallyDestructible, typename... VarTypes>
struct VariantDataBase;

/// @brief IsTriviallyCopyConstructible false
///        IsTriviallyMoveConstructible false
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is false
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<false, false, false, false, false, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_copy_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::CopyConstructor(data_, rhs.data_);
    }

    VariantDataBase(VariantDataBase&& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_move_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::MoveConstructor(data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
    }

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() {
        VariantDataImpl<VarTypes...>::Destructor(data_);
    }

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible false
///        IsTriviallyMoveConstructible false
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<false, false, false, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_copy_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::CopyConstructor(data_, rhs.data_);
    }

    VariantDataBase(VariantDataBase&& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_move_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::MoveConstructor(data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
    }

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible false
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<false, true, false, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_copy_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::CopyConstructor(data_, rhs.data_);
    }

    VariantDataBase(VariantDataBase&& /*other*/) = default;

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible false
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is true
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<false, true, false, true, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_copy_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::CopyConstructor(data_, rhs.data_);
    }

    VariantDataBase(VariantDataBase&& /*other*/) = default;

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& /*rhs*/) = default;

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible false
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, false, false, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& /*other*/) = default;

    VariantDataBase(VariantDataBase&& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_move_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::MoveConstructor(data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
    }

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, true, false, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& /*other*/) = default;

    VariantDataBase(VariantDataBase&& /*other*/) = default;

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible false
///        IsTriviallyCopyAssignable is true
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, false, true, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& /*other*/) = default;

    VariantDataBase(VariantDataBase&& rhs) noexcept(VariantTypesTraits<VarTypes...>::is_nothrow_move_constructible)
        : data_{{0U}, invalid_index} {
        VariantDataImpl<VarTypes...>::MoveConstructor(data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
    }

    VariantDataBase& operator=(const VariantDataBase& /*rhs*/) = default;

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is true
///        IsTriviallyMoveAssignable is false
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, true, true, false, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& /*other*/) = default;

    VariantDataBase(VariantDataBase&& /*other*/) = default;

    VariantDataBase& operator=(const VariantDataBase& /*rhs*/) = default;

    VariantDataBase& operator=(VariantDataBase&& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_move_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::MoveAssignmentOperator(
                data_, std::forward<VariantDataStorage<VarTypes...>>(rhs.data_));
        }

        return *this;
    }

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is false
///        IsTriviallyMoveAssignable is true
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, true, false, true, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase& /*other*/) = default;

    VariantDataBase(VariantDataBase&& /*other*/) = default;

    VariantDataBase& operator=(const VariantDataBase& rhs) noexcept(
        VariantTypesTraits<VarTypes...>::is_nothrow_copy_assignable) {
        if (this != &rhs) {
            VariantDataImpl<VarTypes...>::CopyAssignmentOperator(data_, rhs.data_);
        }

        return *this;
    }

    VariantDataBase& operator=(VariantDataBase&& /*rhs*/) = default;

    ~VariantDataBase() = default;

    VariantDataStorage<VarTypes...> data_{};
};

/// @brief IsTriviallyCopyConstructible true
///        IsTriviallyMoveConstructible true
///        IsTriviallyCopyAssignable is true
///        IsTriviallyMoveAssignable is true
///        IsTriviallyDestructible is true
/// @tparam ...VarTypes
template <typename... VarTypes>
struct VariantDataBase<true, true, true, true, true, VarTypes...> {
    explicit VariantDataBase(std::size_t type_index) : data_{{0U}, type_index} {
    }

    VariantDataBase(const VariantDataBase&) = default;
    VariantDataBase(VariantDataBase&&) = default;
    VariantDataBase& operator=(const VariantDataBase&) = default;
    VariantDataBase& operator=(VariantDataBase&&) = default;
    ~VariantDataBase() = default;
    VariantDataStorage<VarTypes...> data_{};
};

template <typename... Types>
using VariantData = VariantDataBase<VariantTypesTraits<Types...>::is_trivially_copy_constructible,
                                    VariantTypesTraits<Types...>::is_trivially_move_constructible,
                                    VariantTypesTraits<Types...>::is_trivially_copy_constructible &&
                                        VariantTypesTraits<Types...>::is_trivially_copy_assignable &&
                                        VariantTypesTraits<Types...>::is_trivially_destructible,
                                    VariantTypesTraits<Types...>::is_trivially_move_constructible &&
                                        VariantTypesTraits<Types...>::is_trivially_move_assignable &&
                                        VariantTypesTraits<Types...>::is_trivially_destructible,
                                    VariantTypesTraits<Types...>::is_trivially_destructible, Types...>;

/// @brief helper struct for make_visitor
/// @tparam ...Fs   type of
template <class... Fs>
struct overload;

template <class F0, class... Frest>
struct overload<F0, Frest...> : F0, overload<Frest...> {
    overload(F0 f0, Frest... rest) : F0(f0), overload<Frest...>(rest...) {
    }

    using F0::operator();
    using overload<Frest...>::operator();
};

template <class F0>
struct overload<F0> : F0 {
    explicit overload(F0 f0) : F0(f0) {
    }

    using F0::operator();
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_VARIANT_INTERNAL_HPP_
