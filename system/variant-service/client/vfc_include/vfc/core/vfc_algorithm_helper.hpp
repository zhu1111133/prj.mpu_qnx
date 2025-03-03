//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname:
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name:
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_algorithm_helper.hpp $
///     $Revision: 1.3 $
///     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
///     $Date: 2007/08/02 15:52:33MESZ $
///     $Locker:  $
///     $Name: 0032 RC1 Hello KW07  $
///     $State: In_Development $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_ALGORITHM_HELPER_HPP_INCLUDED
#define VFC_ALGORITHM_HELPER_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_metaprog.hpp"   // used for TInt2Boolean, TIf, TEnableIf
#include "vfc/core/vfc_limits.hpp"     // used for numeric_limits
#include "vfc/core/vfc_type_traits.hpp"

namespace vfc
{    // namespace vfc opened

    //-------------------------------------------------------------------------
    // conditional doxygen documentation
    /// @cond VFC_DOXY_INTERN
    //-------------------------------------------------------------------------

    namespace intern
    {
        // doxygen conditional documentation
        /// @cond VFC_DOXY_INTERN

        /// unroll definitions
        struct CUnroll4
        {
            // We assume that our used cpu architecture has at least 4 vector registers.
            enum {
                Offset = 0x4,
            };
            enum {
                Bitmask = Offset - 1,
            };
        };

        template <class ValueType>
        inline
        constexpr
        bool    isCastableToUint32_t(const ValueType&, true_t)
        {
            return true;
        }

        // Case when sizeof(ValueType) > sizeof(uint32_t)
        template <class ValueType>
        inline
        constexpr
        bool    isCastableToUint32_t(const ValueType& f_value, false_t)
        {
            return (stlalias::numeric_limits<uint32_t>::max() >= f_value);
        }

        template <class ValueType>
        inline
        constexpr
        bool    isCastableToUint32_t    (const ValueType& f_value)
        {
            return notNegative(f_value) && intern::isCastableToUint32_t(  f_value,
                                        typename TInt2Boolean<sizeof(ValueType) <= sizeof(uint32_t)>::type()); // PRQA S 2427 # Tool issue, see CDF-1532
        }

        /// @brief Helper for getting the correct type to cast in IntOps.
        ///
        /// The using statement defines the required type to cast to in IntOps. This is
        /// important to not cast a signed integer value which could be greather than the
        /// max representable positive value of the the other integer type.
        ///
        /// @tparam IntType1      First integer type to check.
        /// @tparam IntType2      Second integer type to check.
        template<typename IntType1, typename IntType2>
        using largerUnsigned_t = typename vfc::TSigned2Unsigned<
                                    typename vfc::TIf<(vfc::TMax<sizeof(IntType1),sizeof(IntType2)>::value <= 4),
                                        vfc::uint32_t, vfc::uint64_t
                                    >::type
                              >::type;

        /// @brief Provides different methods to compare two integer values safely independent of signedness.
        ///
        /// If signedness of LHS and RHS is the same, the default implementation is used, otherwise the matching
        /// class specialization is used.
        ///
        /// @tparam IntTypeLHS      Left hand side integer type.
        /// @tparam IntTypeRHS      Right hand side integer type.
        /// @tparam LHSUnsigned     Defaulted to `true` if LHS is unsigned, otherwise `false`.
        /// @tparam LHSUnsigned     Defaulted to `true` if RHS is unsigned, otherwise `false`.
        template<typename IntTypeLHS, typename IntTypeRHS,
                    bool LHSUnsigned = vfc::TIsUnsignedArithmetic<IntTypeLHS>::value,
                    bool RHSUnsigned = vfc::TIsUnsignedArithmetic<IntTypeRHS>::value
                    >
        struct IntOps
        {
            // default implementation works when signedness is the same
            static inline constexpr bool less(IntTypeLHS a, IntTypeRHS b) { return a < b;}
            static inline constexpr bool equal(IntTypeLHS a, IntTypeRHS b) { return a == b;}
            static inline constexpr bool lessEqual(IntTypeLHS a, IntTypeRHS b) { return a <= b;}
        };

        /// @brief Specialization of class IntOps if LHS is unsigned and RHS signed integer.
        /// @tparam IntTypeLHS      Signed left hand side integer type.
        /// @tparam IntTypeRHS      Unsigned right hand side integer type.
        template<typename IntTypeLHS, typename IntTypeRHS>
        struct IntOps<IntTypeLHS, IntTypeRHS, false, true>
        {
            // LHS signed, RHS unsigned
            //      |(signed min)----0----(signed max)----(unsigned max)|
            //  a   |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^..................|
            //  b   |................^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|
            using largerUnsignedType = largerUnsigned_t<IntTypeLHS, IntTypeRHS>;
            static inline constexpr bool less(IntTypeLHS a, IntTypeRHS b)
            {
                return (a < 0LL ? true : (static_cast<largerUnsignedType>(a) < b));
            }
            static inline constexpr bool equal(IntTypeLHS a, IntTypeRHS b)
            {
                return (a < 0LL ? false : (static_cast<largerUnsignedType>(a) == b));
            }
            static inline constexpr bool lessEqual(IntTypeLHS a, IntTypeRHS b)
            {
                return (a < 0LL ? true : (static_cast<largerUnsignedType>(a) <= b));
            }
        };

        /// @brief Specialization of class IntOps if LHS is unsigned and RHS signed integer.
        /// @tparam IntTypeLHS      Unsigned left hand side integer type.
        /// @tparam IntTypeRHS      Signed right hand side integer type.
        template<typename IntTypeLHS, typename IntTypeRHS>
        struct IntOps<IntTypeLHS, IntTypeRHS, true, false>
        {
            // LHS unsigned, RHS signed
            //      |(signed min)----0----(signed max)----(unsigned max)|
            //  a   |................^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^|
            //  b   |^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^..................|
            using largerUnsignedType = largerUnsigned_t<IntTypeLHS, IntTypeRHS>;
            static inline constexpr bool less(IntTypeLHS a, IntTypeRHS b)
            {
                return (b < 0LL ? false : (a < static_cast<largerUnsignedType>(b)));
            }
            static inline constexpr bool equal(IntTypeLHS a, IntTypeRHS b)
            {
                return (b < 0LL ? false : (a == static_cast<largerUnsignedType>(b)));
            }
            static inline constexpr bool lessEqual(IntTypeLHS a, IntTypeRHS b)
            {
                return (b < 0LL ? false : (a <= static_cast<largerUnsignedType>(b)));
            }
        };

        /// @brief Safe comparison if value of left hand side parameter is less than right hand side parameter.
        /// @tparam IntTypeLHS  Left hand side integer type.
        /// @tparam IntTypeRHS  Right hand side integer type.
        /// @param a            Value of lhs.
        /// @param b            Value of rhs.
        /// @return `true` if lhs is less than rhs, `false` otherwise.
        template<typename IntTypeLHS, typename IntTypeRHS>
        inline constexpr bool safeLess(IntTypeLHS a, IntTypeRHS b)
        {
            return IntOps<IntTypeLHS, IntTypeRHS>::less(a, b);
        }

        /// @brief Safe comparison if value of left hand side parameter is equal to right hand side parameter.
        /// @tparam IntTypeLHS  Left hand side integer type.
        /// @tparam IntTypeRHS  Right hand side integer type.
        /// @param a            Value of lhs.
        /// @param b            Value of rhs.
        /// @return `true` if lhs is equal to rhs, `false` otherwise.
        template<typename IntTypeLHS, typename IntTypeRHS>
        inline constexpr bool safeEqual(IntTypeLHS a, IntTypeRHS b)
        {
            return IntOps<IntTypeLHS, IntTypeRHS>::equal(a, b);
        }

        /// @brief Safe comparison if value of left hand side parameter is less than or equal to right hand side parameter.
        /// @tparam IntTypeLHS  Left hand side integer type.
        /// @tparam IntTypeRHS  Right hand side integer type.
        /// @param a            Value of lhs.
        /// @param b            Value of rhs.
        /// @return `true` if lhs is less than or equal to rhs, `false` otherwise.
        template<typename IntTypeLHS, typename IntTypeRHS>
        inline constexpr bool safeLessEqual(IntTypeLHS a, IntTypeRHS b)
        {
            return IntOps<IntTypeLHS, IntTypeRHS>::lessEqual(a, b);
        }

        /// @endcond
        // of VFC_DOXY_INTERN

    }    // namespace intern closed

    //-------------------------------------------------------------------------
    /// @endcond
    // of VFC_DOXY_INTERN
    //-------------------------------------------------------------------------

}    // namespace vfc closed

#endif //VFC_ALGORITHM_HELPER_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_algorithm_helper.hpp  $
//  Revision 1.3 2007/08/02 15:52:33MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - added conditional doxygen documentation generation of vfc::intern (mantis1758)
//  Revision 1.2 2007/07/23 09:24:45CEST Zitzewitz Henning von (CR/AEM5) (zvh2hi)
//  - doxygen grouping (mantis1744)
//  Revision 1.1 2007/02/23 13:36:11CET Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/core/core.pj
//=============================================================================
