//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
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
//        Name: dkn2kor
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_exp2d_mn.inl $
///     $Revision: 1.2 $
///     $Author: gaj2kor $
///     $Date: 2009/03/25 14:48:20MEZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
///     $State: in_work $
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

#ifndef VFC_LINALG_EXP2D_MN_INL_INCLUDED
#define VFC_LINALG_EXP2D_MN_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_algorithm2d.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern opened

            //=====================================================================
            // TUnroll2DMul
            //---------------------------------------------------------------------
            /// Base template for unrolling 2D * 2D operation
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed
            /// @tparam DoUnroll           true_t: perform unrolling, false_t: regular loop
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType, vfc::int32_t Arg1Size2Value, typename DoUnroll>
            struct TUnroll2DMul
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                template <class Arg1Type, class Arg2Type>
                static ValueType eval (
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    return (f_arg1(f_row, Arg1Size2Value) *
                            f_arg2(Arg1Size2Value, f_col)) +
                        intern::TUnroll2DMul<ValueType, Arg1Size2Value-1, true_t>::eval(
                            f_arg1, f_arg2, f_row, f_col);
                }
            };

            //=====================================================================
            /// Calculate one entry of 2D * 2D operation (partial specialization for non-unrolling)
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed
            /// @tparam DoUnroll           false_t: regular loop
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType, vfc::int32_t Arg1Size2Value>
            struct TUnroll2DMul<ValueType, Arg1Size2Value, false_t>
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation using a regular for loop
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                //Used when the unrolling is not required
                template <class Arg1Type, class Arg2Type>
                static ValueType eval (
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    ValueType value = f_arg1(f_row, 0) * f_arg2(0, f_col);
                    for (vfc::int32_t i=1; i <= Arg1Size2Value; ++i)
                    {
                        value += f_arg1(f_row, i) * f_arg2(i, f_col); // PRQA S 2880 # Technical debt L2 id=00c15435c0d1857d4ead-2a39dd5fc7116dae
                    }
                    return value;
                }
            };

            //=============================================================================
            // specializations for common dimension values 3, 4, 6, and 8
            //=============================================================================

            //=====================================================================
            /// Calculate one entry of 2D * 2D operation (partial specialization for dim 3)
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed: here 2
            /// @tparam DoUnroll           true_t: perform unrolling (manually)
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType>
            struct TUnroll2DMul<ValueType, 2, true_t>
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation using unrolled loop
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                template <class Arg1Type, class Arg2Type>
                static ValueType eval (
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    ValueType value = f_arg1(f_row, 0)*f_arg2(0, f_col);
                    value += f_arg1(f_row, 1)*f_arg2(1, f_col);
                    value += f_arg1(f_row, 2)*f_arg2(2, f_col);
                    return value;
                }
            };

            //=====================================================================
            /// Calculate one entry of 2D * 2D operation (partial specialization for dim 4)
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed: here 3
            /// @tparam DoUnroll           true_t: perform unrolling (manually)
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType>
            struct TUnroll2DMul<ValueType, 3, true_t>
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation using unrolled loop
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                template <class Arg1Type, class Arg2Type>
                static ValueType eval (
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    ValueType value = f_arg1(f_row, 0)*f_arg2(0, f_col);
                    value += f_arg1(f_row, 1)*f_arg2(1, f_col);
                    value += f_arg1(f_row, 2)*f_arg2(2, f_col);
                    value += f_arg1(f_row, 3)*f_arg2(3, f_col);
                    return value;
                }
            };

            //=====================================================================
            /// Calculate one entry of 2D * 2D operation (partial specialization for dim 6)
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed: here 5
            /// @tparam DoUnroll           true_t: perform unrolling (manually)
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType>
            struct TUnroll2DMul<ValueType, 5, true_t>
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation using unrolled loop
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                template <class Arg1Type, class Arg2Type>
                static ValueType eval ( // PRQA S 2755 # Technical debt L6 id=00c11bfcbf44176e4ced-6291907c45fefecd
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    ValueType value = f_arg1(f_row, 0)*f_arg2(0, f_col);
                    value += f_arg1(f_row, 1)*f_arg2(1, f_col);
                    value += f_arg1(f_row, 2)*f_arg2(2, f_col);
                    value += f_arg1(f_row, 3)*f_arg2(3, f_col);
                    value += f_arg1(f_row, 4)*f_arg2(4, f_col);
                    value += f_arg1(f_row, 5)*f_arg2(5, f_col);
                    return value;
                }
            };

            //=====================================================================
            /// Calculate one entry of 2D * 2D operation (partial specialization for dim 8)
            /// @tparam ValueType          Data Type
            /// @tparam Arg1Size2Value     maximum index to be accessed: here 7
            /// @tparam DoUnroll           true_t: perform unrolling (manually)
            /// @ingroup vfc_group_linalg
            //=====================================================================
            template <class ValueType>
            struct TUnroll2DMul<ValueType, 7, true_t>
            {
                //---------------------------------------------------------------------
                /// Evaluates one entry of 2D * 2D operation using unrolled loop
                /// @param f_arg1_r     Expression of type Arg1Type
                /// @param f_arg2_r     Expression of type Arg2Type
                /// @param f_row        index of row
                /// @param f_col        index of column
                /// @return Returns dot product of row and column vector of the given expressions
                //---------------------------------------------------------------------
                template <class Arg1Type, class Arg2Type>
                static ValueType eval ( // PRQA S 2755 # Technical debt L6 id=00c1b656ede740b746d2-6291907c45fefecd
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    ValueType value = f_arg1(f_row, 0)*f_arg2(0, f_col);
                    value += f_arg1(f_row, 1)*f_arg2(1, f_col);
                    value += f_arg1(f_row, 2)*f_arg2(2, f_col);
                    value += f_arg1(f_row, 3)*f_arg2(3, f_col);
                    value += f_arg1(f_row, 4)*f_arg2(4, f_col);
                    value += f_arg1(f_row, 5)*f_arg2(5, f_col);
                    value += f_arg1(f_row, 6)*f_arg2(6, f_col);
                    value += f_arg1(f_row, 7)*f_arg2(7, f_col);
                    return value;
                }
            };

            //=============================================================================
            // specialization for stopping recursion
            //=============================================================================
            template <class ValueType>
            struct TUnroll2DMul<ValueType, 0, true_t>
            {
                template <class Arg1Type, class Arg2Type>
                static ValueType eval (
                    const Arg1Type& f_arg1,
                    const Arg2Type& f_arg2,
                    vfc::int32_t f_row, vfc::int32_t f_col)
                {
                    return f_arg1(f_row, 0)*f_arg2(0, f_col);
                }
            };


        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

template<class ValueType, class Expression1Type, class Expression2Type,
    class ShapeType>
inline
ValueType
vfc::linalg::intern::TExp2DMulOpImpl<ValueType, Expression1Type,
Expression2Type, ShapeType>::eval(
    const Expression1Type& f_operand1_r,
    const Expression2Type& f_operand2_r,
    size_type f_row, size_type f_col)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DMulOpImpl::eval");
    enum {
        EMulCount = (static_cast<vfc::int32_t>(Expression1Type::shape_type::NbColumns) != 0 ?
                     static_cast<vfc::int32_t>(Expression1Type::shape_type::NbColumns) :
                     static_cast<vfc::int32_t>(Expression2Type::shape_type::NbRows))
    };

    VFC_STATIC_ASSERT(0 != EMulCount);
    using unroll_type = typename vfc::linalg::intern::TMetaprogUnroll<ShapeType::NbRows,
                ShapeType::NbColumns>::type;
    return intern::TUnroll2DMul<value_type,
        EMulCount-1, unroll_type>::eval(f_operand1_r, f_operand2_r, f_row, f_col);
}

#endif //VFC_LINALG_EXP2D_MN_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_exp2d_mn.inl  $
//  Revision 1.2 2009/03/25 14:48:20MEZ gaj2kor
//  -Wrap vfc::linalg::intern members with doxygen statements for conditional documentation generation. (mantis 1758)
//  Revision 1.1 2007/05/09 13:51:20IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
