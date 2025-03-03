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
*     $Source: vfc_bitalgo.inl $
*     $Revision: 1.10 $
*     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
*     $Date: 2012/12/18 08:27:31MEZ $
*     $Locker:  $
*     $Name:  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_BITALGO_INL_INCLUDED
#define VFC_BITALGO_INL_INCLUDED

#ifdef VFC_COMPILER_MWERKS
#    include <algorithm>
#endif

#ifdef VFC_COMPILER_AC6
#    include <arm_acle.h> // __clz
#endif

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_metaprog.hpp"    // for TIsEnumType
#include "vfc/core/vfc_type_traits.hpp" // for TIsFundamental
#include "vfc/core/vfc_util.hpp"        // for ignoreReturn

#include <cstring> // for std::memcpy

#if (defined(VFC_COMPILER_CLANG) || defined(VFC_COMPILER_GCC))
#   include <type_traits>
#   include <limits>
#endif

#ifdef VFC_COMPILER_GHS
#   ifdef VFC_PLATFORM_IVS_TRICORE
#       include <intrinsics.h> // __CLZ32
#   endif

#   if defined(VFC_PLATFORM_IVS_ARM) || defined(VFC_PLATFORM_IVS_ARM64)
#       include <arm_ghs.h> // __CLZ32
#   endif

#   ifdef VFC_PLATFORM_RH850
#       include <v800_ghs.h> // __CLZ32
#   endif
#endif

namespace vfc
{


namespace intern
{
    //-------------------------------------------------------------------------
    /// Generic calculation of count leading zeros. Which is used, if no
    /// compiler intrinsic function is provided.
    ///
    /// @note For more details see API countLeadingZeros()
    //-------------------------------------------------------------------------
    inline
    vfc::uint32_t countLeadingZerosGeneric(vfc::uint32_t f_x_u32)
    {
        // ansi c solution
        // algo taken from "Hacker's Delight" chapter 5-3
        f_x_u32 |= (f_x_u32 >> 1);
        f_x_u32 |= (f_x_u32 >> 2);
        f_x_u32 |= (f_x_u32 >> 4);
        f_x_u32 |= (f_x_u32 >> 8);
        f_x_u32 |= (f_x_u32 >> 16);
        return countOnes(~f_x_u32);
    }

    template<typename DestType, typename SourceType>
    static auto convertUnchecked(SourceType f_source) -> DestType
    {
        DestType dest;
        const void *sourcePtr = &f_source; // treat it as untyped memory
        vfc::ignoreReturn(std::memcpy(&dest, sourcePtr, sizeof(f_source)));
        return dest;
    }

    // helper struct for bit casting
    // specialized by custom types like float16 and possibly others
    // Enable template parameter can be used for SFNIAE enabling in specialization cases
    template<typename DestType, typename SourceType, class Enable = void>
    struct BitCastConverter
    {
        static_assert(sizeof(DestType) == sizeof(SourceType), "SourceType and DestType need to have the same size.");
        static_assert(vfc::TIsFundamental<SourceType>::value || vfc::TIsEnumType<SourceType>::value,
            "Can only cast from Fundamental or Enum types.");
        static_assert(vfc::TIsFundamental<DestType>::value,
            "Can only cast to Fundamental types.");
        static auto convert(SourceType f_source) -> DestType // PRQA S 2446 # Tool issue, see CDF-1530
        {
            return convertUnchecked<DestType>(f_source);
        }
    };

    template<typename ValueType, typename BitMaskType>
    inline bool lessWithBitMask(ValueType f_value1, ValueType f_value2, BitMaskType f_bitMask)
    {
        static_assert(vfc::TIsUnsignedArithmetic<ValueType>::value, "Comparison of certain bits only supported for unsigned types.");
        static_assert(vfc::TIsUnsignedArithmetic<BitMaskType>::value, "Comparison of certain bits only supported for unsigned types.");
        static_assert(sizeof(ValueType) == sizeof(BitMaskType), "Bitmask size differs from ValueType");

        f_value1 &= f_bitMask;
        f_value2 &= f_bitMask;
        return f_value1 < f_value2;
    }

    template<>
    inline bool lessWithBitMask(vfc::float32_t f_value1, vfc::float32_t f_value2, vfc::uint32_t f_bitMask)
    {
        auto val1 = vfc::bitcast<vfc::uint32_t>(f_value1);
        auto val2 = vfc::bitcast<vfc::uint32_t>(f_value2);

        return lessWithBitMask(val1, val2, f_bitMask);
    }

#if defined(VFC_ENABLE_FLOAT64_TYPE)
    template<>
    inline bool lessWithBitMask(vfc::float64_t f_value1, vfc::float64_t f_value2, vfc::uint64_t f_bitMask)
    {
        auto val1 = vfc::bitcast<vfc::uint64_t>(f_value1);
        auto val2 = vfc::bitcast<vfc::uint64_t>(f_value2);

        return lessWithBitMask(val1, val2, f_bitMask);
    }
#endif

} // namespace intern

} // namespace vfc

inline
vfc::uint32_t vfc::countLeadingZeros(vfc::uint32_t f_x_u32)
{
#if( RB_BUILD_SCA() )
    return intern::countLeadingZerosGeneric( f_x_u32 );
#elif (defined(VFC_COMPILER_ARMRVCT) && defined(VFC_ARM_DETECTED))
    vfc::uint32_t l_retVal_u32;
    __asm
    {
        clz l_retVal_u32, f_x_u32
    }
    return l_retVal_u32;
#elif defined(VFC_COMPILER_AC6)
    return __clz(f_x_u32);
#elif (defined(VFC_COMPILER_CLANG) || defined(VFC_COMPILER_GCC))
    if (0u == f_x_u32){ // __builtin_clz(0u) is undefined and has to be handled therefore manually
        constexpr vfc::uint32_t l_number_of_zero_bits = 32u;
        static_assert(l_number_of_zero_bits == std::numeric_limits<decltype(vfc::countLeadingZeros(vfc::uint32_t{}))>::digits,
            "The number zero of bits must to be same as the maximal number of return type digits" );
        return l_number_of_zero_bits;
    }
    else{
        return __builtin_clz(f_x_u32);
    }
#elif defined(VFC_COMPILER_GHS)
    return __CLZ32(f_x_u32);
#elif defined(VFC_COMPILER_MWERKS)
#   ifdef VFC_PLATFORM_EPPC

    uint32_t zcnt_u32;
    asm
    {
        //cntlzw (Count Leading Zeros Word) Instruction.
        //Places the number of leading zeros from a source general-purpose register
        //in a general-purpose register.
        cntlzw zcnt_u32, f_x_u32
    }
    return zcnt_u32;
#   else
    // this is inlines on X86, why not on PPC???
    return Metrowerks::count_leading_zero(f_x_u32);
#   endif
#else
     return intern::countLeadingZerosGeneric( f_x_u32 );
#endif
}

inline
vfc::uint32_t vfc::countOnes (uint32_t f_x_u32)
{
    static constexpr vfc::uint32_t alternatingSingleBitPattern = 0x55555555U;  // 01010101010101010101010101010101
    static constexpr vfc::uint32_t alternatingDoubleBitPattern2 = 0x33333333U; // 00110011001100110011001100110011
    static constexpr vfc::uint32_t alternatingQuadBitPattern3 = 0x0F0F0F0FU;   // 00001111000011110000111100001111
    static constexpr vfc::uint32_t sixLsbSet = 0x0000003FU;                    // 00000000000000000000000000111111
    // ansi c solution
    // algo taken from "Hacker's Delight" chapter 5-1
    f_x_u32 -= ((f_x_u32 >> 1) & alternatingSingleBitPattern);
    f_x_u32 = (((f_x_u32 >> 2) & alternatingDoubleBitPattern2) + (f_x_u32 & alternatingDoubleBitPattern2));
    f_x_u32 = (((f_x_u32 >> 4) + f_x_u32) & alternatingQuadBitPattern3);
    f_x_u32 += (f_x_u32 >> 8);
    f_x_u32 += (f_x_u32 >> 16);
    return(f_x_u32 & sixLsbSet);
}

inline
constexpr
vfc::uint32_t vfc::largestPow2(const vfc::uint32_t f_value)
{
    return (0U == f_value ? 0U :
            1U == f_value ? 1U :
            largestPow2(f_value>>1U)<<1U); // PRQA S 1521 # Technical debt L6 id=00c1884d3d2e36e24c11-6e656f759405d1ac
}

inline
constexpr
vfc::uint32_t vfc::smallestPow2(const vfc::uint32_t f_value)
{
    return (0U == f_value        ? 0U :
            1U == (f_value & 1U) ? 1U :
            smallestPow2(f_value>>1U)<<1U); // PRQA S 1521 # Technical debt L6 id=00c1b7287f0c73784176-7d688ff421e050df
}


template<typename DestType, typename SourceType>
inline auto vfc::bitcast(const SourceType& f_source) -> DestType
{
    return intern::BitCastConverter<DestType, SourceType>::convert(f_source);
}


#endif //VFC_BITALGO_INL_INCLUDED
