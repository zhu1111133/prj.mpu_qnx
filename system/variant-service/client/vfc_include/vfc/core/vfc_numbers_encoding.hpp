/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or
/// design.
///
/// @file
/// @brief Methods for encoding and decoding numbers as bits of integers

#ifndef VFC_NUMBERS_ENCODING_HPP_INCLUDED
#define VFC_NUMBERS_ENCODING_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp" // used for integer types

namespace vfc
{

//=========================================================================
//  DOXYGEN ADDTOGROUP vfc_group_core_algorithm BEGIN
//-------------------------------------------------------------------------
/// @addtogroup vfc_group_core_algorithm
/// @{
//-------------------------------------------------------------------------
/// @defgroup vfc_group_core_algorithm_numbers_encoding Numbers Encoding
/// Functions related to encoding and decoding numbers
//---------------------------------------------------------------------

/// @brief Decodes a number that is represented by a sequence of bits of a given
/// integral number.
///
/// @dspec{4024} The SW component "vfc" shall decode a value from a bit sequence
/// of a given number and return it. The bit sequence is defined by a given
/// lowest bit and highest bit constant.
// clang-format off
/// @dsphinx{NumbersEncoding - decode(), FUNC_SW_VFC_NUMBERS_ENCODING_DECODE, closed, REQ_SW_VFC_NUMBERS_ENCODING}
// clang-format on
///
/// @tparam lowestBit index (starting from zero) of the lowest bit used for
/// encoding
/// @tparam highestBit index (starting from zero) of the highest bit used for
/// encoding
/// @tparam NumberType type of the number to decode
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
///
/// @param f_encodedNumber number containing the bit encoding
///
/// @return decoded number
template <vfc::uint32_t lowestBit, vfc::uint32_t highestBit, typename NumberType, typename EncodedNumberType>
auto decode(const EncodedNumberType f_encodedNumber) -> NumberType;

/// @brief Encodes a number as a sequence of bits of an integral number.
///
/// @pre The bit sequence used for encoding must be long enough to take the
/// given number, but it may not be longer than the bit count of the given
/// number type. If encoding in a longer bit sequence is requested, the input
/// number should be cast to a larger type first.
///
/// @dspec{4025} The SW component "vfc" shall encode a value in a bit sequence
/// of a given number. The bit sequence is defined by a given lowest bit and
/// highest bit constant.
// clang-format off
/// @dsphinx{NumbersEncoding - encode(), FUNC_SW_VFC_NUMBERS_ENCODING_ENCODE, closed, REQ_SW_VFC_NUMBERS_ENCODING, REQ_SW_VFC_SECURITY_TESTS}
// clang-format on
///
/// @tparam lowestBit index (starting from zero) of the lowest bit of the
/// encoded number
/// @tparam highestBit index (starting from zero) of the highest bit of the
/// encoded number
/// @tparam EncodedNumberType type of the integral number containing the encoded
/// bits
/// @tparam NumberType type of the number to encode
///
/// @param f_number number to encode
///
/// @return number containing the bit encoding (bits below lowestBit and above
/// highestBit are zero)
template <vfc::uint32_t lowestBit, vfc::uint32_t highestBit, typename EncodedNumberType, typename NumberType>
auto encode(const NumberType f_number) -> EncodedNumberType;

//=========================================================================
//  DOXYGEN ADDTOGROUP vfc_group_core_algorithm END
//-------------------------------------------------------------------------
/// @}
//-------------------------------------------------------------------------

} // namespace vfc

#include "vfc/core/vfc_numbers_encoding.inl"

#endif // VFC_NUMBERS_ENCODING_HPP_INCLUDED
