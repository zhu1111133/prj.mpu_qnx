//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized
// copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/cpputils/ucm/lib/fun/cpputils.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__CPPUTILS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__CPPUTILS_H_

#include <arpa/inet.h>

#include <array>
#include <limits>
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <type_traits>
#include <cerrno>

#include "ucm/mock/sequence.h"

#define STRINGIFY1(x) STRINGIFY2(x)
#define STRINGIFY2(x) #x
#define LINE_STRING STRINGIFY1(__LINE__)

namespace bosch {
namespace vrte {
namespace ucm {

inline static const char* progname(const char* argv0 __attribute((unused)))
{
    return "";
}

namespace lib {
namespace fun {

#ifdef __cpp_lib_hardware_interference_size
using std::hardware_constructive_interference_size;
using std::hardware_destructive_interference_size;
#else
constexpr std::size_t hardware_constructive_interference_size{64U};
constexpr std::size_t hardware_destructive_interference_size{64U};
#endif

// clang-format off
template <typename T>
inline constexpr T* launder(T* p) noexcept
{
    static_assert(!(std::is_function<T>::value), "can't launder functions");
    static_assert(!(std::is_same<void,
            typename std::remove_cv<T>::type>::value), "can't launder cv-void");
    return __builtin_launder(p);
}
// clang-format on

#if __cplusplus < 202002L
template <class T>
struct remove_cvref
{
    typedef std::remove_cv_t<std::remove_reference_t<T>> type;
};

template <class T>
using remove_cvref_t = typename remove_cvref<T>::type;
#else   // __cplusplus  < 202002L
using remove_cvref   = std::remove_cvref;
using remove_cvref_t = std::remove_cvref_t;
#endif  // __cplusplus  < 202002L

#if defined(__BIG_ENDIAN__)
#define htonll(x) (x)
#define ntohll(x) (x)
#else
template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
uint64_t htonll(T) noexcept
{
    return ucm::mock::Sequence::pop<uint64_t>();
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
uint64_t ntohll(T) noexcept
{
    return ucm::mock::Sequence::pop<uint64_t>();
}
#endif

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint16_t>::value,
                       bool> = true>
static T ntoh(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint16_t>();
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint32_t>::value,
                       bool> = true>
static T ntoh(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint32_t>();
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint64_t>::value,
                       bool> = true>
static T ntoh(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint64_t>();
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint16_t>::value,
                       bool> = true>
static T hton(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint16_t>();
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint32_t>::value,
                       bool> = true>
static T hton(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint32_t>();
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint64_t>::value,
                       bool> = true>
static T hton(const T&) noexcept
{
    return ucm::mock::Sequence::pop<uint64_t>();
}

// Check for addition overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
inline static bool add_overflow_p(B a, C b) noexcept
{
    A tmp{};
    return __builtin_add_overflow_p(a, b, tmp);
}

// Check for subtraction overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
inline static bool sub_overflow_p(B a, C b) noexcept
{
    A tmp{};
    return __builtin_sub_overflow_p(a, b, tmp);
}

// Check for multiplication overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
inline static bool mul_overflow_p(B a, C b) noexcept
{
    A tmp{};
    return __builtin_mul_overflow_p(a, b, tmp);
}

// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline static bool add_overflow(A, B, C* res) noexcept
{
    *res = ucm::mock::Sequence::pop<C>();  // value to be returned
    return ucm::mock::Sequence::pop<bool>();
}

// Check for substraction underflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline static bool sub_overflow(A a, B b, C* c) noexcept
{
    *c = a - b;
    return ucm::mock::Sequence::pop<bool>();
}

// Check for multiplication overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline static bool mul_overflow(A, B, C*) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

template <class T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static T align_up(T, T) noexcept
{
    return ucm::mock::Sequence::pop<T>();
}

template <class T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
constexpr inline static T align_down(T, T) noexcept
{
    return ucm::mock::Sequence::pop<T>();
}

template <
    typename T, typename P,
    std::enable_if_t<(sizeof(T) <= 8 && sizeof(P) <= 8 &&
                      std::is_signed<T>::value && std::is_signed<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline static bool safe_cast(T& dst, P src) noexcept
{
    constexpr auto min64 =
        static_cast<std::int64_t>(std::numeric_limits<T>::min());
    constexpr auto max64 =
        static_cast<std::int64_t>(std::numeric_limits<T>::max());
    std::int64_t src64 = static_cast<std::int64_t>(src);

    if (src64 < min64 or src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <typename T, typename P,
          std::enable_if_t<
              (sizeof(T) <= 8 && sizeof(P) <= 8 && std::is_unsigned<T>::value &&
               std::is_unsigned<P>::value && std::is_integral<T>::value &&
               std::is_integral<P>::value),
              bool> = true>
constexpr inline static bool safe_cast(T& dst, P src) noexcept
{
    constexpr auto max64 =
        static_cast<std::uint64_t>(std::numeric_limits<T>::max());
    std::uint64_t src64 = static_cast<std::uint64_t>(src);

    if (src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <
    typename T, typename P,
    std::enable_if_t<(sizeof(T) <= 8 && sizeof(P) <= 8 &&
                      std::is_signed<T>::value && std::is_unsigned<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline static bool safe_cast(T& dst, P src) noexcept
{
    constexpr auto max64 =
        static_cast<std::uint64_t>(std::numeric_limits<T>::max());
    std::uint64_t src64 = static_cast<std::uint64_t>(src);

    if (src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <
    typename T, typename P,
    std::enable_if_t<(sizeof(T) <= 8 && sizeof(P) <= 8 &&
                      std::is_unsigned<T>::value && std::is_signed<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline static bool safe_cast(T& dst, P src) noexcept
{
    constexpr auto max64 =
        static_cast<std::uint64_t>(std::numeric_limits<T>::max());
    std::uint64_t src64 = static_cast<std::uint64_t>(src);

    if (src < 0 or src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

// clang-format off
template <typename A, typename B,
    typename UA = typename std::make_unsigned<A>::type,
    typename UB = typename std::make_unsigned<B>::type,
    typename TM = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    typename TS = typename std::make_signed<TM>::type,
    typename TU = typename std::make_unsigned<TM>::type,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool lt(A a, B b) noexcept
{
    constexpr bool as_flag = std::is_signed<A>::value;
    constexpr bool bs_flag = std::is_signed<B>::value;
    constexpr bool au_flag = std::is_unsigned<A>::value;
    constexpr bool bu_flag = std::is_unsigned<B>::value;

    if ((as_flag and bs_flag) or (au_flag and bu_flag)) {
        return static_cast<TM>(a) < static_cast<TM>(b) ? true : false;
    }
    else if (as_flag and bu_flag) {
        if (a < 0) {
            return true;
        }
        return static_cast<TU>(a) < static_cast<TU>(b) ? true : false;
    }
    else {  // au_flag and bs_flag
        if (b < 0) {
            return false;
        }
        return static_cast<TU>(a) < static_cast<TU>(b) ? true : false;
    }
}

// clang-format off
template <typename A, typename B,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool gt(A a, B b) noexcept
{
    return lt(b, a);
}

// clang-format off
template <typename A, typename B,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool le(A a, B b) noexcept
{
    return not gt(a, b);
}

// clang-format off
template <typename A, typename B,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool ge(A a, B b) noexcept
{
    return not lt(a, b);
}

// clang-format off
template <typename A, typename B,
    bool as_flag = std::is_signed<A>::value,
    bool bs_flag = std::is_signed<B>::value,
    bool au_flag = std::is_unsigned<A>::value,
    bool bu_flag = std::is_unsigned<B>::value,
    typename TM = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool eq(A a, B b) noexcept
{
    if (as_flag and bu_flag and a < 0) {
        return false;
    }
    if (au_flag and bs_flag and b < 0) {
        return false;
    }
    else {
        return static_cast<TM>(a) == static_cast<TM>(b) ? true : false;
    }
}

// clang-format off
template <typename A, typename B,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool ne(A a, B b) noexcept
{
    return not eq(a, b);
}

template <typename Func, typename... Args>
auto temp_failure_retry(Func f, Args... args) -> decltype(f(args...))
{
    decltype(f(args...)) result{};
    do {
        result = f(args...);
    } while ((result == -1) && (errno != 0) && (errno == EINTR));
    return result;
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__CPPUTILS_H_ */
