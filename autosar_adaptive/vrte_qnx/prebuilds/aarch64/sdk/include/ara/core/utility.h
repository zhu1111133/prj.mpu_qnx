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

/// @file utility.h
//==============================================================================================

#ifndef ARA_CORE_UTILITY_H_
#define ARA_CORE_UTILITY_H_

#include <climits>
#include <cstddef>
#include <initializer_list>
#include <iterator>

namespace ara {
namespace core {

namespace internal {

/// @brief A non-integral binary type
///
/// This is a class-based implementation. It fulfills all the requirements
/// but also allows other non-conforming uses, in particular initialization
/// with brackets e.g. "Byte b(42)". This is not possible with a std::byte
/// based implementation and thus should not be used.
///
/// It is implementation-defined whether this type can be used for type aliasing
/// without triggering undefined-behavior.
/// If in doubt, instruct the compiler to exhibit non-strict aliasing behavior
/// with something like gcc's -fno-strict-aliasing
///
/// @traceid{SWS_CORE_10100}
/// @traceid{SWS_CORE_10101}
/// @traceid{SWS_CORE_10105}
class Byte final {
    /// @traceid{SWS_CORE_10102}
    unsigned char mValue;

   public:
    /// @brief Default constructor
    ///
    /// @attention This constructor deliberately does not initialize anything, so
    /// that default-initialization leaves the instance with indeterminate value.
    /// It also deliberately is "defaulted on first declaration", so that this
    /// class does NOT have a "user-provided" default constructor, which is
    /// necessary for achieving the desired equivalence to std::byte.
    ///
    /// @traceid{SWS_CORE_10104}
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "This constructor deliberately does not initialize its data member due to the constraint from requirement SWS_CORE_10104.", true)
    Byte() noexcept = default;

    /// @brief Converting constructor from 'unsigned char'
    ///
    /// @traceid{SWS_CORE_10103}
    /// @traceid{SWS_CORE_10106}
    constexpr explicit Byte(unsigned char value) noexcept : mValue(value) {
    }

    /// @brief Conversion operator to 'unsigned char'
    ///
    /// @traceid{SWS_CORE_10107}
    /// @traceid{SWS_CORE_10108}
    constexpr explicit operator unsigned char() const noexcept {
        return mValue;
    }
};

/// @traceid{SWS_CORE_10109}
constexpr bool operator==(Byte b1, Byte b2) noexcept {
    return (static_cast<unsigned char>(b1) == static_cast<unsigned char>(b2));
}

/// @traceid{SWS_CORE_10110}
constexpr bool operator!=(Byte b1, Byte b2) noexcept {
    return (static_cast<unsigned char>(b1) != static_cast<unsigned char>(b2));
}

}  // namespace internal

/// @traceid{SWS_CORE_04200}
using Byte = internal::Byte;

// -------------------------------------------------------------------------

/// @brief Return a pointer to the block of memory that contains the elements of a container.
/// @tparam Container  a type with a data() method
/// @param c  an instance of Container
/// @returns a pointer to the first element of the container
/// @throws exception  May throw implementation-defined exceptions
///
/// @traceid{SWS_CORE_04110}
template <typename Container>
constexpr auto data(Container& c) -> decltype(c.data()) {
    return c.data();
}

/// @brief Return a const_pointer to the block of memory that contains the elements of a container.
/// @tparam Container  a type with a data() method
/// @param c  an instance of Container
/// @returns a pointer to the first element of the container
/// @throws exception  May throw implementation-defined exceptions
///
/// @traceid{SWS_CORE_04111}
template <typename Container>
constexpr auto data(Container const& c) -> decltype(c.data()) {
    return c.data();
}

/// @brief Return a pointer to the block of memory that contains the elements of a raw array.
/// @tparam T  the type of array elements
/// @tparam N  the number of elements in the array
/// @param array  reference to a raw array
/// @returns a pointer to the first element of the array
///
/// @traceid{SWS_CORE_04112}
// RULECHECKER_comment(1, 1, check_c_style_array, "This API is implemented according to the AUTOSAR Adaptive standard.", true)
template <typename T, std::size_t N>
constexpr T* data(T (&array)[N]) noexcept {
    return array;
}

/// @brief Return a pointer to the block of memory that contains the elements of a std::initializer_list.
/// @tparam E  the type of elements in the std::initializer_list
/// @param il  the std::initializer_list
/// @returns a pointer to the first element of the std::initializer_list
///
/// @traceid{SWS_CORE_04113}
template <typename E>
constexpr E const* data(std::initializer_list<E> il) noexcept {
    return il.begin();
}

/// @brief Return the size of a container.
/// @tparam Container  a type with a data() method
/// @param c  an instance of Container
/// @returns the size of the container
/// @throws exception  May throw implementation-defined exceptions
///
/// @traceid{SWS_CORE_04120}
template <typename Container>
constexpr auto size(Container const& c) -> decltype(c.size()) {
    return c.size();
}

/// @brief Return the size of a raw array.
/// @tparam T  the type of array elements
/// @tparam N  the number of elements in the array
/// @param array  reference to a raw array
/// @returns the size of the array, i.e. N
///
/// @traceid{SWS_CORE_04121}
// RULECHECKER_comment(1, 1, check_c_style_array, "This API is implemented according to the AUTOSAR Adaptive standard.", true)
template <typename T, std::size_t N>
constexpr std::size_t size(T const (&array)[N]) noexcept {
    (void)array;
    return N;
}

/// @brief Return whether the given container is empty.
/// @tparam Container  a type with an empty() method
/// @param c  an instance of Container
/// @returns true if the container is empty, false otherwise
/// @throws exception  May throw implementation-defined exceptions
///
/// @traceid{SWS_CORE_04130}
template <typename Container>
constexpr auto empty(Container const& c) -> decltype(c.empty()) {
    return c.empty();
}

/// @brief Return whether the given raw array is empty.
///
/// As raw arrays cannot have zero elements in C++, this function
/// always returns false.
///
/// @tparam T  the type of array elements
/// @tparam N  the number of elements in the array
/// @param array  the raw array
/// @returns false
///
/// @traceid{SWS_CORE_04131}
// RULECHECKER_comment(1, 1, check_c_style_array, "This API is implemented according to the AUTOSAR Adaptive standard.", true)
template <typename T, std::size_t N>
constexpr bool empty(T const (&array)[N]) noexcept {
    (void)array;
    return false;
}

/// @brief Return whether the given std::initializer_list is empty.
/// @tparam E  the type of elements in the std::initializer_list
/// @param il  the std::initializer_list
/// @returns true if the std::initializer_list is empty, false otherwise
///
/// @traceid{SWS_CORE_04132}
template <typename E>
constexpr bool empty(std::initializer_list<E> il) noexcept {
    return il.size() == 0;
}

// -------------------------------------------------------------------------

/// @brief struct used as a tag to communicate in-place construction
/// @traceid{SWS_CORE_04011}
struct in_place_t {
    /// @brief default constructor
    /// @traceid{SWS_CORE_04012}
    // RULECHECKER_comment(1, 1, check_member_function_in_struct, "This struct is implemented according to the AUTOSAR Adaptive standard, in a similar manner to its equivalent std cpp type.", true)
    explicit in_place_t() = default;  // NOLINT (runtime/explicit)
};

/// @brief the singleton instance of in_place_t
/// @traceid{SWS_CORE_04013}
// coverity[autosar_cpp14_a0_1_1_violation] constexpr, to be used in constructor's parameter list to match the intended tag
constexpr in_place_t in_place{};

/// @brief denotes a type-distinguishing operation to be performed in-place
/// @tparam T  Type to be used for distinction
/// @traceid{SWS_CORE_04021}
template <typename T>
struct in_place_type_t {
    using type = T;
    /// @brief default constructor
    /// @traceid{SWS_CORE_04022}
    // RULECHECKER_comment(1, 1, check_member_function_in_struct, "This struct is implemented according to the AUTOSAR Adaptive standard, in a similar manner to its equivalent std cpp type.", true)
    explicit in_place_type_t() = default;  // NOLINT (runtime/explicit)
};

/// @brief the singleton instances (one for each T) of in_place_type_t
/// @traceid{SWS_CORE_04023}
template <typename T>
constexpr in_place_type_t<T> in_place_type{};

/// @brief denotes an index-distinguishing operation to be performed in-place
/// @tparam I  Index to be used for distinction
/// @traceid{SWS_CORE_04031}
template <std::size_t I>
struct in_place_index_t {
    // RULECHECKER_comment(1, 1, check_single_use_pod_variable, "This struct is implemented according to the AUTOSAR Adaptive standard, in a similar manner to its equivalent std cpp type.", true)
    static constexpr size_t value = I;
    /// @brief default constructor
    /// @traceid{SWS_CORE_04032}
    // RULECHECKER_comment(1, 1, check_member_function_in_struct, "This struct is implemented according to the AUTOSAR Adaptive standard, in a similar manner to its equivalent std cpp type.", true)
    explicit in_place_index_t() = default;  // NOLINT (runtime/explicit)
};

/// @brief the singleton instances (one for each I) of in_place_index_t
/// @traceid{SWS_CORE_04033}
template <std::size_t I>
constexpr in_place_index_t<I> in_place_index{};

// -------------------------------------------------------------------------

/// @brief down ported and conforming C++11 implementation of the
/// std::conjunction helper templates.
/// @attention conjunction is not part of the
///  Adaptive Platform Core AUTOSAR AP R21-11 specification
template <typename...>
class conjunction : public std::true_type {};

template <typename B1>
class conjunction<B1> : public B1 {};

template <typename B1, typename B2>
class conjunction<B1, B2> : public std::conditional<B1::value, B2, B1>::type {};

template <typename B1, typename... Bs>
class conjunction<B1, Bs...> : public std::conditional<B1::value, conjunction<Bs...>, B1>::type {};

/// @brief down ported and conforming C++11 implementation of the
/// std::disjunction helper templates.
/// @attention disjunction is not part of the
/// Adaptive Platform Core AUTOSAR AP R21-11 specification
template <typename...>
class disjunction : public std::false_type {};

template <typename B1>
class disjunction<B1> : public B1 {};

template <typename B1, typename B2>
class disjunction<B1, B2> : public std::conditional<B1::value, B1, B2>::type {};

template <typename B1, typename... Bs>
class disjunction<B1, Bs...> : public std::conditional<B1::value, B1, disjunction<Bs...>>::type {};

namespace {

using std::swap;

/// @brief Helper struct for the implementation of the is_swappable type trait.
/// The test_swappable function will compile to return true type if a swap is possible for type T,
/// else false type
template <typename T>
struct swap_helper {
    template <typename TT = T>
    static constexpr auto test_swappable(std::int32_t) -> decltype(swap(std::declval<TT&>(), std::declval<TT&>()),
                                                                   std::true_type{});

    template <typename...>
    static constexpr auto test_swappable(...) -> std::false_type;

    static constexpr bool value() {
        return decltype(test_swappable(0))::value;
    }
};

/// @brief Helper struct for the implementation of the is_nothrow_swappable type trait.
/// The value function will compile to true type if swapping two values of type T is noexcept
/// and false otherwise.
/// @note Should only be used for types for which are known to be swappable
template <typename T>
struct noexcept_helper {
    template <typename U = T, std::enable_if_t<swap_helper<U>::value()>* = nullptr>
    static constexpr bool value() {
        return noexcept(swap(std::declval<T&>(), std::declval<T&>()));
    }

    template <typename U = T, std::enable_if_t<!swap_helper<U>::value()>* = nullptr>
    static constexpr bool value() {
        return false;
    }
};
}  // namespace

/// @brief Type trait to check whether a type is swappable
template <typename T>
using is_swappable = std::integral_constant<bool, swap_helper<T>::value()>;

/// @brief Type trait to check whether a type is nothrow swappable
template <typename T>
using is_nothrow_swappable = std::integral_constant<bool, noexcept_helper<T>::value()>;

// Re-implementation of std::remove_cvref from C++20.
template <typename T>
struct remove_cvref {
    using type = std::remove_cv_t<std::remove_reference_t<T>>;
};

// Re-implementation of std::remove_cvref_t from C++20.
template <typename T>
using remove_cvref_t = typename remove_cvref<T>::type;

// Re-implementation of std::void_t from C++20.
// NOTE: It is assumed that the compiler implements the fix for https://cplusplus.github.io/CWG/issues/1558.html
template <typename...>
using void_t = void;

/// @brief checks if a type has a specialization of std::hash
/// @tparam T   type to check
template <typename T, typename = void>
struct has_hash_support : std::false_type {};

template <typename T>
struct has_hash_support<T, void_t<decltype(std::declval<std::hash<T>>()(std::declval<T>()))>> : std::true_type {};

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_UTILITY_H_
