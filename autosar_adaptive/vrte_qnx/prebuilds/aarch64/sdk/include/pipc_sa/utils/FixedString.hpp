//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_FIXEDSTRING_HPP
#define PIPC_SA_UTILS_FIXEDSTRING_HPP

#include "pipc_sa/utils/ErrorHandler.hpp"
#include "pipc_sa/utils/StringView.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#if defined(PIPC_SA_USE_ARA_DEPS)
#    include "ara/log/logger.h"
#endif

namespace pipc_sa
{
namespace utils
{
/**
 * @brief String with fixed size capacity.
 *
 */
template<size_t N>
class FixedString
{
public:
    static_assert(N <= 1024U, "FixedString max capacity should not be bigger than 1024!");

    /**
     * @brief Construct a new Fixed String object.
     */
    FixedString() noexcept = default;

    /**
     * @brief Destroy the Fixed String object.
     */
    ~FixedString() noexcept = default;

    /**
     * @brief Construct a new Fixed String object from a char pointer which is null terminated.
     */
    FixedString(const char* str) noexcept
    {
        // coverity[autosar_cpp14_a15_5_2_violation] See DD_PIPC_SA_UTILS_FIXED_INSUFFICIENT_CAPACITY.
        operator=(str);
    }

    /**
     * @brief Construct a new Fixed String object from a char.
     */
    explicit FixedString(char ch) noexcept
    {
        operator=(ch);
    }

    /**
     * @brief Construct a new Fixed String object from another Fixed String object.
     */
    template<size_t X>
    FixedString(const FixedString<X>& str) noexcept
    {
        operator=(str);
    }

    /**
     * @brief Construct a new Fixed String object from a StringView object.
     */
    FixedString(StringView str) noexcept
    {
        // coverity[autosar_cpp14_a15_5_2_violation] See DD_PIPC_SA_UTILS_FIXED_INSUFFICIENT_CAPACITY.
        operator=(str);
    }

    /**
     * @brief Operator= that supports char pointer which is null terminated.
     */
    void operator=(const char* str) & noexcept
    {
        size_ = strlen(str);
        if (size_ > N)
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "String does not fit in fixed string");
            return;
        }
        memcpy(&str_[0U], str, size_);
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Operator= that supports chars.
     */
    void operator=(char ch) & noexcept
    {
        if (1U > N)
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "Char does not fit in fixed string");
            return;
        }
        str_[0U]    = ch;
        size_       = 1U;
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Operator= that supports FixedStrings.
     */
    template<size_t X>
    void operator=(const FixedString<X>& str) & noexcept
    {
        if (str.size() > N)
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "Fixed String does not fit in fixed string");
            return;
        }
        size_ = str.size();
        memcpy(&str_[0], str.data(), size_);
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Operator= that supports StringViews.
     */
    // coverity[autosar_cpp14_a15_5_2_violation] See DD_PIPC_SA_UTILS_FIXED_INSUFFICIENT_CAPACITY.
    void operator=(StringView str) & noexcept
    {
        operator=(str.data());
    }

    /**
     * @brief Conversion operator to StringView
     *
     * @return StringView constructed from this FixedString
     */
    explicit operator StringView() const noexcept
    {
        return StringView{data()};
    }

    /**
     * @brief Operator+= that supports char pointer which is null terminated.
     */
    void operator+=(const char* str) & noexcept
    {
        size_t size = strlen(str);
        if ((size > N) || (size_ > N - size))
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "String does not fit in fixed string");
            return;
        }
        memcpy(&str_[size_], str, size);
        size_ += size;
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Operator+= that supports chars.
     */
    void operator+=(char ch) & noexcept
    {
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] size_ cannot be larger than 1024, so overflow cannot occur.
        if (size_ + 1U > N)
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "Char does not fit in fixed string");
            return;
        }
        str_[size_] = ch;
        size_++;
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Operator+= that supports FixedStrings.
     */
    template<size_t X>
    void operator+=(const FixedString<X>& str) & noexcept
    {
        const size_t size = str.size();
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] size_ + size cannot be larger than 2 * 1024, so overflow cannot occur.
        if (size_ + size > N)
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "Fixed String does not fit in fixed string");
            return;
        }
        memcpy(&str_[size_], str.data(), size);
        size_ += size;
        // coverity[autosar_cpp14_a5_2_5_violation:FALSE] size_ cannot be outside str_ since it has been checked before.
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Concatenation of integral numbers.
     *
     *  It will append the number in hex with a fill in front of 0 if the number is smaller than the type.
     *
     *  Example:
     *  uint64_t val1 = 0xABCD;
     *  str.appendHex(val1) --> it will append 000000000000abcd at the end.
     *  uint32_t val2 = 0xAABBCCDD
     *  str.appendHex(val2) --> it will append aabbccdd at the end.
     *  uint16_t val3 = 1234;
     *  str.appendHex(val3) --> it will append 04d2 at the end.
     *
     */
    template<typename T, typename std::enable_if<std::is_integral<T>::value, bool>::type = true>
    void appendHex(T number) noexcept
    {
        constexpr uint8_t shifts = static_cast<uint8_t>(sizeof(T) * 2U);
        constexpr char digits[]  = "0123456789abcdef";
        static_assert(sizeof(digits) - 1U == 16U, "Available digits are insufficient");

        if ((shifts > N) || (size_ > N - shifts))
        {
            ErrorHandler::CriticalError(ErrorType::kGeneral, "Number conversion does not fit in fixed string");
            return;
        }
        for (uint8_t i = 0U; i < shifts; i++)
        {
            char digit  = digits[static_cast<uint8_t>(static_cast<T>(number >> ((shifts - 1U - i) * 4U)) & 0xFU)];
            str_[size_] = digit;
            size_++;
        }
        str_[size_] = static_cast<char>(0);
    }

    /**
     * @brief Set the hexadecimal representation at a compile-time position and adjust the size of the string if needed.
     *
     *  It will set the number in hex with a fill in front of 0 if the number is smaller than the type.
     *  If the size has already the right value or is larger, then it is not changed
     *
     *  @remark Setting a number not at the beginning, may leave uninitialized data before.
     *
     *  Example:
     *  uint64_t val1 = 0xABCD;
     *  str = "ABCDEFGHIJKLMNOPQRST";
     *  str.setHexAt<2>(val1)
     *    --> sets 000000000000abcd at position 2
     *    --> size is not adjusted
     *    --> first 2 characters are not changed.
     *    str == "AB000000000000abcdST"
     *
     *  uint32_t val2 = 0xAABBCCDD
     *  str = "";
     *  str.setHexAt<0>(val2) --> sets aabbccdd at position 0 and adjust the size to 8.
     *
     *  uint16_t val3 = 1234;
     *  str = "";
     *  str.setHexAt<4>(val3)
     *     --> sets 04d2 at position 4 and adjust the size to 8.
     *     --> first 4 characters filled with ' '.
     *     --> str == "    04d2"
     *
     * @param number A number of type T to be converted to hexadecimal representation
     * @param fill   (optional, defaults to ' ') A character to be used for filling the string if Position is
     *               greater than the initial size.
     */
    template<size_t Position, typename T, typename std::enable_if<std::is_integral<T>::value, bool>::type = true>
    void setHexAt(T number, char fill = ' ') noexcept
    {
        static_assert(Position <= N, "Position must be inside FixedString");

        constexpr uint8_t shifts = static_cast<uint8_t>(sizeof(T) * 2U);
        static_assert(shifts <= (N - Position), "Not enough space in FixedString");

        constexpr char digits[] = "0123456789abcdef";
        static_assert(sizeof(digits) - 1U == 16U, "Available digits are insufficient");

        if (Position > size_)
        {
            // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
            // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
            for (size_t fillPosition = size_; fillPosition < Position; ++fillPosition)
            {
                str_[fillPosition] = fill;
            }
        }
        size_t position = Position;
        for (uint8_t i = 0U; i < shifts; i++)
        {
            char digit     = digits[static_cast<uint8_t>(static_cast<T>(number >> ((shifts - 1U - i) * 4U)) & 0xFU)];
            str_[position] = digit;
            position++;
        }
        if (position > size_)
        {
            str_[position] = static_cast<char>(0);
            size_          = position;
        }
    }

    /**
     * @brief Operator+= that supports StringViews.
     */
    void operator+=(StringView str) & noexcept
    {
        operator+=(str.data());
    }

    /**
     * @brief Returns the used size of the Fixed String.
     */
    size_t size() const noexcept
    {
        return size_;
    }

    /**
     * @brief Returns the underlying data.
     */
    const char* data() const noexcept
    {
        return str_.data();
    }

private:
    /** @brief Zero terminated string. */
    std::array<char, N + 1U> str_{0};
    /** @brief Size of the current string. */
    size_t size_{0U};
};

#if defined(PIPC_SA_USE_ARA_DEPS)
/**
 * @brief Operator << to be able to use ara log with FixedString.
 */
template<size_t N>
inline ara::log::LogStream& operator<<(ara::log::LogStream& stream, const FixedString<N>& str)
{
    stream << str.data();
    return stream;
}
#else
/**
 * @brief Operator << to be able to use std::cout with FixedString.
 */
template<size_t N>
inline std::ostream& operator<<(std::ostream& stream, const FixedString<N>& str)
{
    stream << str.data();
    return stream;
}
#endif

/**
 * @brief Operator == to be able to compare FixedStrings.
 */
template<size_t N, size_t X>
inline bool operator==(const FixedString<N>& str1, const FixedString<X>& str2)
{
    if (str1.size() != str2.size())
    {
        return false;
    }
    return strcmp(str1.data(), str2.data()) == 0;
}

/**
 * @brief Operator == to be able to compare FixedStrings and char pointers.
 */
template<size_t N>
inline bool operator==(const FixedString<N>& str1, const char* str2)
{
    return strcmp(str1.data(), str2) == 0;
}

/**
 * @brief Operator == to be able to compare FixedStrings and StringViews.
 */
template<size_t N>
inline bool operator==(const FixedString<N>& str1, StringView str2)
{
    return strcmp(str1.data(), str2.data()) == 0;
}

/**
 * @brief Operator == to be able to compare FixedStrings and StringViews.
 */
template<size_t N>
inline bool operator==(StringView str2, const FixedString<N>& str1)
{
    return strcmp(str1.data(), str2.data()) == 0;
}

/**
 * @brief Operator != to be able to compare FixedStrings.
 */
template<size_t N, size_t X>
inline bool operator!=(const FixedString<N>& str1, const FixedString<X>& str2)
{
    return !(str1 == str2);
}

/**
 * @brief Operator != to be able to compare FixedStrings and char pointers.
 */
template<size_t N>
inline bool operator!=(const FixedString<N>& str1, const char* str2)
{
    return !(str1 == str2);
}

/**
 * @brief Operator != to be able to compare FixedStrings and StringViews.
 */
template<size_t N>
inline bool operator!=(const FixedString<N>& str1, StringView str2)
{
    return !(str1 == str2);
}

/**
 * @brief Operator != to be able to compare FixedStrings and StringViews.
 */
template<size_t N>
inline bool operator!=(StringView str2, const FixedString<N>& str1)
{
    return !(str1 == str2);
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_FIXEDSTRING_HPP
