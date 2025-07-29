//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/fun/cpputils.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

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
#include <functional>

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

#define STRINGIFY1(x) STRINGIFY2(x)
#define STRINGIFY2(x) #x
#define LINE_STRING STRINGIFY1(__LINE__)

namespace bosch {
namespace vrte {
namespace ucm {

const char* progname(const char* argv0);

namespace lib {
namespace fun {

#ifdef __cpp_lib_hardware_interference_size
using std::hardware_constructive_interference_size;
using std::hardware_destructive_interference_size;
#else
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t hardware_constructive_interference_size{64U};
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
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
    using type = std::remove_cv_t<std::remove_reference_t<T>>;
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
uint64_t htonll(T value) noexcept
{
    constexpr uint64_t mask{0xFFFFFFFF};
    uint32_t hi{static_cast<uint32_t>(static_cast<uint64_t>(value) >> 32U)};
    uint32_t lo{static_cast<uint32_t>(static_cast<uint64_t>(value) & mask)};
    // RULECHECKER_comment(2, 2, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 2, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return static_cast<uint64_t>((static_cast<uint64_t>(htonl(lo)) << 32U) |
                                 static_cast<uint64_t>(htonl(hi)));
}

template <typename T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
uint64_t ntohll(T value) noexcept
{
    constexpr uint64_t mask{0xFFFFFFFF};
    uint32_t hi{static_cast<uint32_t>(static_cast<uint64_t>(value) >> 32U)};
    uint32_t lo{static_cast<uint32_t>(static_cast<uint64_t>(value) & mask)};
    // RULECHECKER_comment(2, 2, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 2, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return (static_cast<uint64_t>(ntohl(lo)) << 32U) |
           static_cast<uint64_t>(ntohl(hi));
}
#endif  // if defined(__BIG_ENDIAN__)

// clang-format off
template <class T,
    std::enable_if_t<std::is_same<T, uint8_t>::value, bool> = true>
// clang-format on
inline T ntoh(T val) noexcept
{
    return val;
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint16_t>::value,
                       bool> = true>
inline T ntoh(T val) noexcept
{
    // RULECHECKER_comment(2, 1, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return ntohs(val);
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint32_t>::value,
                       bool> = true>
inline T ntoh(T val) noexcept
{
    // RULECHECKER_comment(2, 1, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return ntohl(val);
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint64_t>::value,
                       bool> = true>
inline T ntoh(T val) noexcept
{
    return ntohll(val);
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint8_t>::value,
                       bool> = true>
inline T hton(T val) noexcept
{
    return val;
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint16_t>::value,
                       bool> = true>
inline T hton(T val) noexcept
{
    // RULECHECKER_comment(2, 1, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return htons(val);
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint32_t>::value,
                       bool> = true>
inline T hton(T val) noexcept
{
    // RULECHECKER_comment(2, 1, check_c_style_cast, "AZB-62827 - the posix function does not lead to a foreseeable safety risk", false);
    // RULECHECKER_comment(1, 1, check_underlying_signedness_conversion, "AZB-59037 - you cannot evaluate the value types within the macro in advance", false);
    return htonl(val);
}

template <class T, std::enable_if_t<
                       std::is_same<std::make_unsigned_t<T>, uint64_t>::value,
                       bool> = true>
inline T hton(T val) noexcept
{
    return fun::htonll(val);
}

// Check for addition overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
inline bool add_overflow_p(B a, C b) noexcept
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
inline bool sub_overflow_p(B a, C b) noexcept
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
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - The identifier name is not reused
inline bool mul_overflow_p(B a, C b) noexcept
{
    A tmp{};
    return __builtin_mul_overflow_p(a, b, tmp);
}

// Check for addition overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - The identifier name is not reused
inline bool add_overflow(A a, B b, C* res) noexcept
{
    if (res == nullptr) {
        return true;
    }

    C tmp{};
    auto result{__builtin_add_overflow(a, b, &tmp)};
    if (!result) {
        *res = tmp;
    }
    return result;
}

// Check for subtraction underflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline bool sub_overflow(A a, B b, C* res) noexcept
{
    if (res == nullptr) {
        return true;
    }

    C tmp{};
    auto result{__builtin_sub_overflow(a, b, &tmp)};
    if (!result) {
        *res = tmp;
    }
    return result;
}

// Check for multiplication overflow
// clang-format off
template <typename A, typename B, typename C,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value &&
                      std::is_integral<C>::value), bool> = true>
// clang-format on
inline bool mul_overflow(A a, B b, C* res) noexcept
{
    if (res == nullptr) {
        return true;
    }

    C tmp{};
    auto result{__builtin_mul_overflow(a, b, &tmp)};
    if (!result) {
        *res = tmp;
    }
    return result;
}

template <class T, std::enable_if_t<(std::is_integral<T>::value &&
                                     std::is_unsigned<T>::value),
                                    bool> = true>
constexpr inline T align_up(T address, T align) noexcept
{
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644:Logic can not be modified, template type is restricted to unsigned type
    return ((address + (align - 1U)) & (~(align - 1U)));
    // check for alignment
    // (align > 0 && (align & (align - 1)) == 0) ? true : false;
}

template <class T, std::enable_if_t<(std::is_integral<T>::value &&
                                     std::is_unsigned<T>::value),
                                    bool> = true>
constexpr inline T align_down(T address, T align) noexcept
{
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644:Logic can not be modified, template type is restricted to unsigned type
    return (address & (~(align - static_cast<decltype(align)>(1))));
    // check for alignment
    // ((align > 0 && (align & (align - 1)) != 0)) ? true : false;
}

template <
    typename T, typename P,
    std::enable_if_t<((sizeof(T) <= 8U) && (sizeof(P) <= 8U) &&
                      std::is_signed<T>::value && std::is_signed<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline bool safe_cast(T& dst, P src) noexcept
{
    constexpr std::int64_t min64{
        static_cast<std::int64_t>(std::numeric_limits<T>::min())};
    constexpr std::int64_t max64{
        static_cast<std::int64_t>(std::numeric_limits<T>::max())};
    std::int64_t src64{static_cast<std::int64_t>(src)};

    if ((src64 < min64) or (src64 > max64)) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <typename T, typename P,
          std::enable_if_t<
              ((sizeof(T) <= 8U) && (sizeof(P) <= 8U) &&
               std::is_unsigned<T>::value && std::is_unsigned<P>::value &&
               std::is_integral<T>::value && std::is_integral<P>::value),
              bool> = true>
constexpr inline bool safe_cast(T& dst, P src) noexcept
{
    constexpr std::uint64_t max64{
        static_cast<std::uint64_t>(std::numeric_limits<T>::max())};
    std::uint64_t src64{static_cast<std::uint64_t>(src)};

    if (src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <
    typename T, typename P,
    std::enable_if_t<((sizeof(T) <= 8U) && (sizeof(P) <= 8U) &&
                      std::is_signed<T>::value && std::is_unsigned<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline bool safe_cast(T& dst, P src) noexcept
{
    constexpr std::uint64_t max64{
        static_cast<std::uint64_t>(std::numeric_limits<T>::max())};
    std::uint64_t src64{static_cast<std::uint64_t>(src)};

    if (src64 > max64) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <
    typename T, typename P,
    std::enable_if_t<((sizeof(T) <= 8U) && (sizeof(P) <= 8U) &&
                      std::is_unsigned<T>::value && std::is_signed<P>::value &&
                      std::is_integral<T>::value && std::is_integral<P>::value),
                     bool> = true>
constexpr inline bool safe_cast(T& dst, P src) noexcept
{
    constexpr std::uint64_t max64{
        static_cast<std::uint64_t>(std::numeric_limits<T>::max())};
    std::uint64_t src64{static_cast<std::uint64_t>(src)};

    if ((src < 0) or (src64 > max64)) {
        return false;
    }

    dst = static_cast<T>(src);
    return true;
}

template <typename _ST, typename _MT, typename _VT>
bool set_member(_ST& instance, _MT _ST::*member, _VT value)
{
    _MT nvalue;
    if (not fun::safe_cast(nvalue, value)) {
        return false;
    }
    instance.*member = nvalue;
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
    constexpr bool as_flag{std::is_signed<A>::value};
    constexpr bool bs_flag{std::is_signed<B>::value};
    constexpr bool au_flag{std::is_unsigned<A>::value};
    constexpr bool bu_flag{std::is_unsigned<B>::value};

    if ((as_flag and bs_flag) or (au_flag and bu_flag)) {
        return static_cast<TM>(a) < static_cast<TM>(b) ? true : false;
    }
    else if (as_flag and bu_flag) {
        if (a < static_cast<decltype(a)>(0)) {
            return true;
        }
        return static_cast<TU>(a) < static_cast<TU>(b) ? true : false;
    }
    else {  // au_flag and bs_flag
        if (b < static_cast<decltype(b)>(0)) {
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
    bool AS = std::is_signed<A>::value,
    bool BS = std::is_signed<B>::value,
    bool AU = std::is_unsigned<A>::value,
    bool BU = std::is_unsigned<B>::value,
    typename TM = typename std::conditional<sizeof(A) >= sizeof(B), A, B>::type,
    std::enable_if_t<(std::is_integral<A>::value &&
                      std::is_integral<B>::value), bool> = true>
// clang-format on
constexpr inline bool eq(A a, B b) noexcept
{
    if (AS and BU and (a < static_cast<decltype(a)>(0))) {
        return false;
    }
    if (AU and BS and (b < static_cast<decltype(b)>(0))) {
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
auto temp_failure_retry(Func& f, Args... args) -> decltype(f(args...))
{
    long int result{};
    do {
        result = static_cast<long int>(f(args...));
    } while ((result == -1) && (errno != 0) && (errno == EINTR));
    return static_cast<decltype(f(args...))>(result);
}

/// @brief Checks if an item is in an initializer list
/// @tparam T Type of the item
/// @param item Item to be searched for
/// @param ilist Initializer list
/// @return If the item is in the initializer list
template <typename T>
bool part_of(const T& item, const std::initializer_list<T>& ilist) noexcept
{
    std::function<bool(const T&)> compare{[&item](const T& elt) -> bool {
        return item == elt;
    }};
    auto it{std::find_if(ilist.begin(), ilist.end(), std::move(compare))};
    return it != ilist.end();
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__CPPUTILS_H_ */
