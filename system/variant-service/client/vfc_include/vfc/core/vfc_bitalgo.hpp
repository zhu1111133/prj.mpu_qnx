/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: ..\..\..\..\vfc\dummy\win32\vc_71\vfc_dummy
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_bitalgo.hpp $
*     $Revision: 1.4 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:28:46MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_BITALGO_HPP_INCLUDED
#define VFC_BITALGO_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"

namespace vfc
{    // namespace vfc opened

namespace intern
{
    //-------------------------------------------------------------------------
    /// Perform a less comparison on a certain subset of the bits of two given values using a given bitmask.
    /// @tparam ValueType type of values to be compared
    /// @tparam BitMaskType type of the used bitmask
    /// @param  f_value1 value of the first type
    /// @param  f_value2 value of the second type
    /// @param  f_bitMask value of the source type
    /// @pre    ValueType and BitMaskType must be unsigned and of the same size
    /// @note   there are specializations for float32/64
    /// @return true if the subset of bits of the first value is less than the subset of the second value, false otherwise
    //-------------------------------------------------------------------------
    template<typename ValueType, typename BitMaskType>
    inline bool lessWithBitMask(ValueType f_value1, ValueType f_value2, BitMaskType f_bitMask);

    // specialization for float32_t
    template<>
    inline bool lessWithBitMask(vfc::float32_t f_value1, vfc::float32_t f_value2, vfc::uint32_t f_bitMask);

#if defined(VFC_ENABLE_FLOAT64_TYPE)
    // specializatio for float64_t
    template<>
    inline bool lessWithBitMask(vfc::float64_t f_value1, vfc::float64_t f_value2, vfc::uint64_t f_bitMask);
#endif
} // namespace intern


    //=========================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_algorithms_bitalgos BEGIN
    //-------------------------------------------------------------------------
    /// @defgroup vfc_group_core_algorithms_bitalgos Bit-level Algos
    /// @ingroup vfc_group_core_algorithms
    /// @brief bit-level algorithms.
    /// @{
    //-------------------------------------------------------------------------

    //-------------------------------------------------------------------------
    /// @dspec{477}     The SW component "vfc" shall count and return the number of leading zero-bits in the binary
    ///                 representation of a given integer value.
    /// @dsphinx{Bitalgo - countLeadingZeros(), FUNC_SW_VFC_BITALGO_COUNT_LEADING_ZEROS, closed, REQ_SW_VFC_BITALGO}
    /// @param f_x_u32 the value for which to count the leading 0-bit
    /// @return the number of leading 0-bits in given 32bit value
    //-------------------------------------------------------------------------
    inline
    uint32_t countLeadingZeros(uint32_t f_x_u32);

    //-------------------------------------------------------------------------
    /// @dspec{478}     The SW component "vfc" shall count and return the number of one-bits in the binary
    ///                 representation of a given integer value.
    /// @dsphinx{Bitalgo - countOnes(), FUNC_SW_VFC_BITALGO_COUNT_ONES, closed, REQ_SW_VFC_BITALGO}
    /// @param f_x_u32 the value to count all 1-bits
    /// @return the number of 1-bits in given 32bit value (population count)
    //-------------------------------------------------------------------------
    inline
    uint32_t countOnes (uint32_t f_x_u32);

    //-------------------------------------------------------------------------
    /// return the largest power of two that appears in the binary representation
    /// of the given value or zero when no such power exists.
    /// For example 14 = 1110_2 the largest power is 2^3 = 8
    /// @dspec{1734}     The SW component "vfc" shall find and return the largest occuring power of two in the
    ///                  binary representation of the given integer.
    /// @dsphinx{Bitalgo - largestPow2(), FUNC_SW_VFC_BITALGO_LARGEST_POW2, closed, REQ_SW_VFC_BITALGO}
    /// @note implementation is recursive, terminates after at most 32 steps
    /// @param f_value the value to calculate the largest power of two
    /// @return the calculated largest power of two
    //-------------------------------------------------------------------------
    inline
    constexpr
    uint32_t largestPow2(const uint32_t f_value);

    //-------------------------------------------------------------------------
    /// return the smallest power of two that appears in the binary representation
    /// of the given value or zero when no such power exists.
    /// For example 14 = 1110_2 the smallest power is 2^1 = 2
    /// @dspec{1735}     The SW component "vfc" shall find and return the smallest occuring power of two in
    ///                  the binary representation of the given integer.
    /// @dsphinx{Bitalgo - smallestPow2(), FUNC_SW_VFC_BITALGO_SMALLEST_POW2, closed, REQ_SW_VFC_BITALGO}
    /// @note implementation is recursive, terminates after at most 32 steps
    /// @param f_value the value to calculate the smallest power of two
    /// @return the calculated smallest power of two
    //-------------------------------------------------------------------------
    inline
    constexpr
    uint32_t smallestPow2(const uint32_t f_value);

    //-------------------------------------------------------------------------
    /// Converts a given value to a different type without altering the bit representation by using memcpy.
    /// @dspec{4033}     The SW component "vfc" shall convert a given value of a certain type
    ///                  to another type without changing the bit representation.
    /// @dsphinx{Bitalgo - bitcast(), FUNC_SW_VFC_BITCAST, closed, REQ_SW_VFC_BITALGO}
    /// @tparam SourceType type of source value
    /// @tparam DestType type of destination value
    /// @param  source value of the source type
    /// @return value converted to DestType
    /// @pre size of source and destination must be the same
    /// @pre source and destination types needs to be fundamental types or enums
    //-------------------------------------------------------------------------
    template<typename DestType, typename SourceType>
    inline auto bitcast(const SourceType& f_source) -> DestType;

    //=========================================================================
    //  DOXYGEN DEFGROUP vfc_group_core_algorithms_bitalgos END
    //-------------------------------------------------------------------------
    /// @}
    //-------------------------------------------------------------------------

}    // namespace vfc closed

#include "vfc/core/vfc_bitalgo.inl"

#endif //VFC_BITALGO_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_bitalgo.hpp  $
Revision 1.4 2007/07/23 09:28:46MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.3 2006/11/16 14:41:17CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.2 2005/11/02 14:57:59CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added ansi c fallback for countLeadingZeros()
-added ansi c countOnes()
********************************************************************/
