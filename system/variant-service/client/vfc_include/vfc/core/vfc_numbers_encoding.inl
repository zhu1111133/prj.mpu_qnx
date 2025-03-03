/// @copyright (C) 2023 Robert Bosch GmbH.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or
/// design.
///
/// @file
/// @brief Auxiliary methods for encoding and decoding numbers as bits of integers

#ifndef VFC_NUMBERS_ENCODING_INL_INCLUDED
#define VFC_NUMBERS_ENCODING_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"                // used for VFC_ASSERT2
#include "vfc/core/vfc_bit_array_view_intern.hpp" // used for TAllBits
#include "vfc/core/vfc_math.hpp"                  // used for vfc::abs and vfc::typedZero
#include "vfc/core/vfc_metaprog.hpp"              // used for TPower64 and vfc::enable_if_t
#include "vfc/core/vfc_type_traits.hpp"           // used for TIsIntegral and TIsUnsignedArithmetic
#include "vfc/core/vfc_types.hpp"                 // used for integer types and vfc::bool_constant_t
#include "vfc/core/vfc_util.hpp"                  // used for vfc::nop

#include <climits> // used for CHAR_BIT

namespace vfc
{

namespace internal
{

/// @brief Compile-time check whether a given bit count equals the bit count of a given number type.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam NumberType type of the number to check its bits
// clang-format off
template <vfc::uint32_t bitCount, typename NumberType>
using TAreAllBitsUsed = vfc::bool_constant_t<bitCount == static_cast<vfc::uint32_t>(CHAR_BIT * sizeof(NumberType))>; // PRQA S 2427 # Tool issue, see CDF-1532
// clang-format on

/// @brief Decodes a number that is represented by a sequence of bits of a given
/// integral number and handles the sign.
///
/// The implementation needs to be different depending on whether NumberType is
/// a signed or unsigned type (for example NumberType{-1} is not legal for an
/// unsigned type). Since constexpr-if is only available from C++17 on, two
/// versions of the method are implemented and the compiler selects the right
/// one during overload resolution.
///
/// This version is for unsigned NumberType. It is also used if all bits of a signed NumberType are encoded, since in
/// that case there is no need for any sign treatment.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam NumberType type of the number to decode
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
///
/// @param f_encodedNumber number containing the bit encoding (bits need to
/// right-aligned, only bits from index zero to index bitCount are considered,
/// the other bits are expected to be zero)
/// @param f_bitMask mask where exactly the (right-aligned) bits used for
/// encoding are one
///
/// @return decoded number with correct sign
template <vfc::uint32_t bitCount, typename NumberType, typename EncodedNumberType>
auto decodeWithSignHandled(const EncodedNumberType f_encodedNumber, const EncodedNumberType f_bitMask)
    -> vfc::enable_if_t<
        vfc::TIsUnsignedArithmetic<NumberType>::value || TAreAllBitsUsed<bitCount, NumberType>::value,
        NumberType>
{
    VFC_ASSERT2(
        0 == (f_encodedNumber & (~f_bitMask)), "Input numbers must be right-aligned and contain only the encoded bits");

    vfc::nop(f_bitMask);

    // Since the number is unsigned or all bits are used for decoding, there is nothing to handle
    return static_cast<NumberType>(f_encodedNumber);
}

/// @brief Decodes a number that is represented by a sequence of bits of a given
/// integral number and handles the sign.
///
/// This method assumes that the integer number representation type is "two's
/// complement" (is asserted by vfc_platform_attributes.hpp).
///
/// The implementation needs to be different depending on whether NumberType is
/// a signed or unsigned type (for example NumberType{-1} is not legal for an
/// unsigned type). Since constexpr-if is only available from C++17 on, two
/// versions of the method are implemented and the compiler selects the right
/// one during overload resolution.
///
/// This version is for signed NumberType, if not all of its bits are encoded. In that case there is the need for a
/// special sign treatment.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam NumberType type of the number to decode
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
///
/// @param f_encodedNumber number containing the bit encoding (bits need to
/// right-aligned, only bits from index zero to index bitCount are considered,
/// the other bits are expected to be zero)
/// @param f_bitMask mask where exactly the (right-aligned) bits used for
/// encoding are one
///
/// @return decoded number with correct sign
template <vfc::uint32_t bitCount, typename NumberType, typename EncodedNumberType>
auto decodeWithSignHandled(const EncodedNumberType f_encodedNumber, const EncodedNumberType f_bitMask)
    -> vfc::enable_if_t<
        vfc::TIsSignedArithmetic<NumberType>::value && (false == TAreAllBitsUsed<bitCount, NumberType>::value),
        NumberType>
{
    VFC_ASSERT2(
        0 == (f_encodedNumber & (~f_bitMask)), "Input numbers must be right-aligned and contain only the encoded bits");

    // Assume that leftmost bit is sign bit (true for two's complement)
    const auto isNegative =
        (vfc::typedOne<EncodedNumberType>() == (f_encodedNumber >> (bitCount - vfc::typedOne<EncodedNumberType>())));

    if (isNegative)
    {
        // Assume that the integer number representation type is "two's complement". A signed number will be decoded
        // from the bit pattern of f_encodedNumber, but the sign bit may not coincide with the leftmost bit of the
        // receiving type NumberType. This prohibits simple casting to NumberType. Therefore the two's complement of the
        // number is computed. The sum of a number n and its two's complement n' is 2 ** bitCount, so n' is the absolute
        // value of n (in the ring of integers modulo 2 ** bitCount).
        //
        // n + n' = 2 ** bitCount
        // n' = 2 ** bitCount - n
        // n' = (2 ** bitCount - 1) - n + 1
        // Subtracting a number from (2 ** bitCount - 1) is equivalent to the bitwise NOT operation
        // n' = ~n + 1 = (n ^ f_bitMask) + 1
        const auto twosComplementMinusOne = f_encodedNumber ^ f_bitMask;
        const auto twosComplement         = twosComplementMinusOne + vfc::typedOne<EncodedNumberType>();
        // Multiplying the two's complement n' (absolute value of n) by -1 yields the result
        const auto negativeNumber = -static_cast<NumberType>(twosComplement);

        // Assert that no signed integer overlow has happened. Such an overflow could happen when negating the most
        // negative number. This is excluded by restricting this method to numbers where not all bits are used for
        // encoding.
        VFC_ASSERT2(negativeNumber < 0, "If negative number is not negative, a signed integer overflow has occurred");

        return static_cast<NumberType>(negativeNumber);
    }
    else
    {
        return static_cast<NumberType>(f_encodedNumber);
    }
}

/// @brief Subtracts one from a given number.
///
/// This auxiliary method is used to split complex expressions into simple ones
/// without introducing local variables (limitation of C++11).
///
/// @tparam Type integer type of minuend and result
/// @param minuend number from which one is subtracted
///
/// @return minuend minus one
template <typename Type>
constexpr auto subtractOne(const Type minuend) -> Type
{
    return minuend - vfc::typedOne<Type>();
}

/// @brief Get the minimum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for unsigned numbers.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return minimum value
template <vfc::uint32_t bitCount, typename Type, vfc::enable_if_t<vfc::TIsUnsignedArithmetic<Type>::value, bool> = true>
constexpr auto getMinValue() -> vfc::uint64_t
{
    // The minimum possible value for unsigned types is always zero
    return vfc::typedZero<vfc::uint64_t>();
}

/// @brief Get the minimum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for signed numbers and a bit count less than 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return minimum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsSignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U > bitCount), bool>                      = true>
constexpr auto getMinValue() -> vfc::int64_t
{
    // -(2 ** (bitCount - 1))
    return -static_cast<vfc::int64_t>(subtractOne(vfc::TPower<2, static_cast<vfc::uint64_t>(bitCount)>::value_ui64));
}

/// @brief Get the minimum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for signed numbers and a bit count of 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return minimum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsSignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U == bitCount), bool>                     = true>
constexpr auto getMinValue() -> vfc::int64_t
{
    // If the number of bits used for encoding is 64 for an integer, then the
    // maximum possible value can be taken from the numeric limits
    return vfc::numeric_limits<vfc::int64_t>::min();
}

/// @brief Get the maximum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for unsigned numbers and a bit count less than 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return maximum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsUnsignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U > bitCount), bool>                        = true>
constexpr auto getMaxValue() -> vfc::uint64_t
{
    // The maximum possible value is (2 ** bitCount) - 1. If the number of bits
    // used for encoding is lower than 64, then the power of two can be computed
    // using bit shifting (which would result in an shift count overflow for a bit
    // count of 64).
    return (vfc::typedOne<vfc::uint64_t>() << bitCount) - vfc::typedOne<vfc::uint64_t>();
}

/// @brief Get the maximum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for unsigned numbers and a bit count of 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return maximum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsUnsignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U == bitCount), bool>                       = true>
constexpr auto getMaxValue() -> vfc::uint64_t
{
    // If the number of bits used for encoding is 64 for an unsigned integer, then
    // the maximum possible value can be taken from the numeric limits
    return vfc::numeric_limits<vfc::uint64_t>::max();
}

/// @brief Get the maximum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for signed numbers and a bit count less than 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return maximum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsSignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U > bitCount), bool>                      = true>
constexpr auto getMaxValue() -> vfc::int64_t
{
    // The bit count includes the sign bit, so we have to subtract it
    // (2 ** (bitCount - 1)) - 1
    return static_cast<vfc::int64_t>(
        subtractOne(vfc::TPower<2, subtractOne(static_cast<vfc::uint64_t>(bitCount))>::value_ui64));
}

/// @brief Get the maximum value that can be encoded with a given number of
/// encoding bits.
///
/// This method is for signed numbers and a bit count of 64.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam Type type of number to encode (necessary for distinguishing signed
/// from unsigned numbers)
///
/// @return maximum value
template <
    vfc::uint32_t bitCount,
    typename Type,
    vfc::enable_if_t<vfc::TIsSignedArithmetic<Type>::value, bool> = true,
    vfc::enable_if_t<(64U == bitCount), bool>                     = true>
constexpr auto getMaxValue() -> vfc::int64_t
{
    // If the number of bits used for encoding is 64 for an integer, then the
    // maximum possible value can be taken from the numeric limits
    return vfc::numeric_limits<vfc::int64_t>::max();
}

/// @brief Encodes a number as a sequence of bits of an integral number and handles the sign.
///
/// This version is for unsigned NumberType. It is also used if all bits of a signed NumberType are encoded, since in
/// that case there is no need for any sign treatment.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
/// @tparam NumberType type of the number to encode
///
/// @param f_number number to encode
/// @param f_bitMask mask where exactly the (right-aligned) bits used for
/// encoding are one
///
/// @return number containing the (right-aligned) bit encoding, all other bits
/// are zero
template <vfc::uint32_t bitCount, typename EncodedNumberType, typename NumberType>
auto encodeWithSignHandled(const NumberType f_number, const EncodedNumberType) -> vfc::enable_if_t<
    vfc::TIsUnsignedArithmetic<NumberType>::value || TAreAllBitsUsed<bitCount, NumberType>::value,
    EncodedNumberType>
{
    VFC_REQUIRE2(
        ((0U == getMinValue<bitCount, NumberType>()) || (f_number >= getMinValue<bitCount, NumberType>())) && (f_number <= getMaxValue<bitCount, NumberType>()),
        "Input numbers must fit into the given encoding bit range");

    // Since the number is unsigned or all bits are used for encoding, there is nothing to handle
    return static_cast<EncodedNumberType>(f_number);
}

/// @brief Encodes a number as a sequence of bits of an integral number and handles the sign.
///
/// This method assumes that the integer number representation type is "two's complement" (is asserted by
/// vfc_platform_attributes.hpp).
///
/// This version is for signed NumberType, if not all of its bits are encoded. In that case there is the need for a
/// special sign treatment.
///
/// @tparam bitCount number of bits used for encoding
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
/// @tparam NumberType type of the number to encode
///
/// @param f_number number to encode
/// @param f_bitMask mask where exactly the (right-aligned) bits used for
/// encoding are one
///
/// @return number containing the (right-aligned) bit encoding, all other bits
/// are zero
template <vfc::uint32_t bitCount, typename EncodedNumberType, typename NumberType>
auto encodeWithSignHandled(const NumberType f_number, const EncodedNumberType f_bitMask) -> vfc::enable_if_t<
    vfc::TIsSignedArithmetic<NumberType>::value && (false == TAreAllBitsUsed<bitCount, NumberType>::value),
    EncodedNumberType>
{
    VFC_REQUIRE2(
        (f_number >= getMinValue<bitCount, NumberType>()) && (f_number <= getMaxValue<bitCount, NumberType>()),
        "Input numbers must fit into the given encoding bit range");

    auto encodedNumber = static_cast<EncodedNumberType>(f_number);

    // Negative numbers may have more bits set than the receiving bit range has. Therefore we do a bitwise AND with the
    // bit mask to truncate excessive bits (assumption: integer number representation type is "two's complement").
    encodedNumber &= f_bitMask;

    return encodedNumber;
}

} // namespace internal

template <vfc::uint32_t lowestBit, vfc::uint32_t highestBit, typename NumberType, typename EncodedNumberType>
auto decode(const EncodedNumberType f_encodedNumber) -> NumberType
{
    static_assert(vfc::TIsIntegral<EncodedNumberType>::value, "Numbers can only be encoded in the bits of an integer");
    static_assert(vfc::TIsIntegral<NumberType>::value, "Only integers can be encoded");
    static_assert(
        vfc::TIsUnsignedArithmetic<EncodedNumberType>::value, "Numbers can only be encoded in unsigned integers");
    static_assert(lowestBit <= highestBit, "The lowest bit cannot have an index higher than the highest bit");
    static_assert(
        highestBit < sizeof(EncodedNumberType) * CHAR_BIT, "The highest bit must fit into the encoded number type");

    constexpr auto bitCount = highestBit - lowestBit + vfc::typedOne<vfc::uint32_t>();
    static_assert(
        bitCount <= sizeof(NumberType) * CHAR_BIT, "More bits than the resulting number has cannot be decoded");

    // Create a bit mask with the rightmost bitCount bits set to one
    constexpr auto bitMask = intern::genMask<EncodedNumberType>(bitCount);

    const auto shifted = static_cast<EncodedNumberType>(f_encodedNumber >> lowestBit);
    const auto masked  = static_cast<EncodedNumberType>(shifted & bitMask);

    return internal::decodeWithSignHandled<bitCount, NumberType, EncodedNumberType>(masked, bitMask);
}

template <vfc::uint32_t lowestBit, vfc::uint32_t highestBit, typename EncodedNumberType, typename NumberType>
auto encode(const NumberType f_number) -> EncodedNumberType
{
    static_assert(vfc::TIsIntegral<EncodedNumberType>::value, "Numbers can only be encoded in the bits of an integer");
    static_assert(vfc::TIsIntegral<NumberType>::value, "Only integers can be encoded");
    static_assert(
        vfc::TIsUnsignedArithmetic<EncodedNumberType>::value, "Numbers can only be encoded in unsigned integers");
    static_assert(lowestBit <= highestBit, "The lowest bit cannot have an index higher than the highest bit");
    static_assert(
        highestBit < sizeof(EncodedNumberType) * CHAR_BIT, "The highest bit must fit into the encoded number type");

    constexpr auto bitCount = highestBit - lowestBit + vfc::typedOne<vfc::uint32_t>();
    static_assert(bitCount <= sizeof(NumberType) * CHAR_BIT, "More bits than the given number has cannot be encoded");

    // Create a bit mask with the rightmost bitCount bits set to one
    constexpr auto bitMask = intern::genMask<EncodedNumberType>(bitCount);

    const auto encodedNumber =
        internal::encodeWithSignHandled<bitCount, EncodedNumberType, NumberType>(f_number, bitMask);

    return static_cast<EncodedNumberType>(encodedNumber << lowestBit);
}

} // namespace vfc

#endif // VFC_NUMBERS_ENCODING_INL_INCLUDED
