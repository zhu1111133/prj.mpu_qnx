//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2024] ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "core/utility.h"

#include <algorithm>
#include <cstdio>
#include <type_traits>

#include "ara/core/vector.h"

namespace ara {
namespace log {
namespace internal {

template <typename T, typename std::enable_if<std::is_integral<T>::value>::type* = nullptr>
StringType to_string_impl(const T& value, const char* format) {
    // The decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // Here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // Just to be safe, one char is allocated for the null-terminator and one for a minus sign
    // coverity[cert_err33_c_violation] This function will only be called with appropriate arguments.
    char buffer[sizeof(T) * 3U + 2U];
    // coverity[non_const_printf_format_string] This function will only be called with appropriate arguments.
    (void)std::sprintf(buffer, format, value);

    return StringType{buffer};
}

template <typename T, typename std::enable_if<std::is_floating_point<T>::value>::type* = nullptr>
StringType to_string_impl(const T& value, const char* format) {
    // It is not obvious how many digits the decimal representation of
    // a floating point number has. We use snprintf to determine the number of
    // characters required to represent the number in decimal format.
    // coverity[non_const_printf_format_string] This function will only be called with appropriate arguments.
    int required_bytes{std::snprintf(nullptr, 0U, format, value)};

    ara::core::Vector<char, PoolAllocator<char, MP_TAG>> buffer(static_cast<size_t>(required_bytes) + 1U);
    // coverity[cert_err33_c_violation] This function will only be called with appropriate arguments.
    // coverity[non_const_printf_format_string] This function will only be called with appropriate arguments.
    std::snprintf(buffer.data(), buffer.size(), format, value);

    return StringType{buffer.data()};
}

StringType to_string(int value) {
    return to_string_impl(value, "%d");
}

StringType to_string(long value) {
    return to_string_impl(value, "%ld");
}

StringType to_string(long long value) {
    return to_string_impl(value, "%lld");
}

StringType to_string(unsigned value) {
    return to_string_impl(value, "%u");
}

StringType to_string(unsigned long value) {
    return to_string_impl(value, "%lu");
}

StringType to_string(unsigned long long value) {
    return to_string_impl(value, "%llu");
}

StringType to_string(float value) {
    return to_string_impl(value, "%f");
}

StringType to_string(double value) {
    return to_string_impl(value, "%f");
}

StringType to_string(long double value) {
    return to_string_impl(value, "%Lf");
}

}  // namespace internal
}  // namespace log
}  // namespace ara
