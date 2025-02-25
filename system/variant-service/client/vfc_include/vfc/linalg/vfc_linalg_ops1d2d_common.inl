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
///     $Source: vfc_linalg_ops1d2d_common.inl $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (jat2hi) $
///     $Date: 2007/05/09 10:21:23MESZ $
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

#ifndef VFC_LINALG_OPS1D2D_COMMON_INL_INCLUDED
#define VFC_LINALG_OPS1D2D_COMMON_INL_INCLUDED

#include "vfc/linalg/vfc_linalg_vectorbase.hpp"
#include "vfc/linalg/vfc_linalg_matrixbase.hpp"
#include "vfc/linalg/vfc_linalg_util.hpp"        // CFloat32Pair
#include "vfc/core/vfc_type_traits.hpp"          // TAlignmentOf, TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/core/vfc_types.hpp"                // float32_t

template <class ValueType, class MatrixType, class VectorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp2D1DMulOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
    vfc::linalg::operator* (const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape1Type>& f_op1_r, // PRQA S 4222 # Technical debt L2 id=00c1fd4f77da2aef43cf-3a67ccc8a61ebb68
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrixBase,TVectorBase)");
    return
        vfc::linalg::intern::TExp1D<ValueType,
            vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
            typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >(
                vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                    f_op1_r, f_op2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp2D1DMulOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator* (const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape1Type>& f_op1_r, // PRQA S 4222 # Technical debt L2 id=00c1559cf9b4394744e4-3a67ccc8a61ebb68
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrixBase,TExp1D)");
    return vfc::linalg::intern::TExp1D<ValueType,
            vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
            typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >(
                vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                    vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                    vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >(
                        f_op1_r, f_op2_r));

}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp2D1DMulOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator* (const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>& f_op1_r, // PRQA S 4222 # Technical debt L2 id=00c13ee331bc4f874d6c-d63e604bb869619f
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp2D,TVectorBase)");
    return vfc::linalg::intern::TExp1D<ValueType,
            vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
                vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
            typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >(
                vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
                vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                    f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp2D1DMulOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator* (const vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>& f_op1_r, // PRQA S 4222 # Technical debt L2 id=00c1175c2a60342d4a9c-5c85dd1404ada939
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp2D,TExp1D)");
    return vfc::linalg::intern::TExp1D<ValueType,
            vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
                vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
            typename vfc::linalg::TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >(
                vfc::linalg::intern::TExp2D1DMulOp<ValueType,
                vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
                vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(
                    f_op1_r, f_op2_r));
}

template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DDyadProductOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
    typename vfc::linalg::TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::dyad (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TVectorBase,TVectorBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DDyadProductOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
        typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DDyadProductOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}



template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DDyadProductOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::dyad (
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TVectorBase,TExp1D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DDyadProductOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
        typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DDyadProductOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DDyadProductOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::dyad (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TExp1D,TVectorBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DDyadProductOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >,
        typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DDyadProductOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DDyadProductOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::dyad (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TExp1D,TExp1D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DDyadProductOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
        typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DDyadProductOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}


template<class ValueType, vfc::int32_t DimValue>
vfc::linalg::TVectorN<ValueType, DimValue>
vfc::linalg::multAx(
    const vfc::linalg::TMatrixMN<ValueType, DimValue, DimValue>& f_matA,
    const vfc::linalg::TVectorN<ValueType, DimValue>& f_vec_x)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for multAx(TMatrixMN,TVectorN)");
    return TVectorN<ValueType, DimValue>(f_matA * f_vec_x);
}


template<>
inline
vfc::linalg::TVectorN<vfc::float32_t, 2>
vfc::linalg::multAx(
    const vfc::linalg::TMatrixMN<vfc::float32_t, 2, 2>& f_matA,
    const vfc::linalg::TVectorN< vfc::float32_t, 2>& f_vec_x)
{
    TVectorN<vfc::float32_t, 2> result;

    using matrix212_t = intern::CFloat32Pair[2][1];
    using vector12_t = intern::CFloat32Pair[1];

    // sanity checks
    VFC_STATIC_ASSERT(sizeof(TMatrixMN<vfc::float32_t, 2, 2>)==sizeof(matrix212_t));
    VFC_STATIC_ASSERT(static_cast<vfc::uint32_t>(vfc::TAlignmentOf<TMatrixMN<vfc::float32_t, 2, 2> >::value) == \
                      static_cast<vfc::uint32_t>(vfc::TAlignmentOf<matrix212_t>::value));

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const matrix212_t& lhs = *static_cast<const matrix212_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_vec_x[0]);
    const vector12_t& rhs  = *static_cast<const vector12_t*>(void_rhs);

    const intern::CFloat32Pair m0 = lhs[0][0];
    const intern::CFloat32Pair m1 = lhs[1][0];

    const intern::CFloat32Pair v01 = rhs[0];

    vfc::float32_t tmp0 = m0.f0 * v01.f0;
    vfc::float32_t tmp1 = m1.f0 * v01.f0;

    tmp0 += m0.f1 * v01.f1;
    tmp1 += m1.f1 * v01.f1;

    result[0] = tmp0;
    result[1] = tmp1;

    return result;
}

template<>
inline
vfc::linalg::TVectorN<vfc::float32_t, 3>
vfc::linalg::multAx(
    const vfc::linalg::TMatrixMN<vfc::float32_t, 3, 3>& f_matA,
    const vfc::linalg::TVectorN< vfc::float32_t, 3>& f_vec_x)
{
    TVectorN<vfc::float32_t, 3> result;

    using vector52_t = intern::CFloat32Pair[5]; // handle matrix as vector
    using vector22_t = intern::CFloat32Pair[1];

    // sanity checks
    VFC_STATIC_ASSERT(static_cast<vfc::uint32_t>(vfc::TAlignmentOf<TMatrixMN<vfc::float32_t, 3, 3> >::value) ==
                      static_cast<vfc::uint32_t>(vfc::TAlignmentOf<vector52_t>::value));

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const vector52_t& lhs  = *static_cast<const vector52_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_vec_x[0]);
    const vector22_t& rhs  = *static_cast<const vector22_t*>(void_rhs);

    // matrix numbering
    //      | 0 1 2 |
    // A =  | 3 4 5 |
    //      | 6 7 8 |

    const intern::CFloat32Pair v01 = rhs[0];
    const vfc::float32_t       v2  =  f_vec_x[2];

    const intern::CFloat32Pair r01 = lhs[0];
    const intern::CFloat32Pair r23 = lhs[1];

    vfc::float32_t tmp0 = r01.f0 * v01.f0;
    tmp0 += r01.f1 * v01.f1;
    tmp0 += r23.f0 * v2;

    const intern::CFloat32Pair r45 = lhs[2];
    vfc::float32_t tmp1 = r23.f1 * v01.f0;
    tmp1 += r45.f0 * v01.f1;
    tmp1 += r45.f1 * v2;

    const intern::CFloat32Pair r67 = lhs[3];
    const vfc::float32_t r8 = f_matA(2,2);
    vfc::float32_t tmp2 = r67.f0 * v01.f0;
    tmp2 += r67.f1 * v01.f1;
    tmp2 += r8 * v2;

    result[0] = tmp0;
    result[1] = tmp1;
    result[2] = tmp2;

    return result;
}


template<>
inline
vfc::linalg::TVectorN<vfc::float32_t, 4>
vfc::linalg::multAx(
    const vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>& f_matA,
    const vfc::linalg::TVectorN< vfc::float32_t, 4>& f_vec_x)
{
    TVectorN<vfc::float32_t, 4> result;

    using matrix422_t = intern::CFloat32Pair[4][2];
    using vector22_t = intern::CFloat32Pair[2];

    // sanity checks
    VFC_STATIC_ASSERT(sizeof(TMatrixMN<vfc::float32_t, 4, 4>)==sizeof(matrix422_t));
    VFC_STATIC_ASSERT(static_cast<vfc::uint32_t>(vfc::TAlignmentOf<TMatrixMN<vfc::float32_t, 4, 4> >::value) ==
                      static_cast<vfc::uint32_t>(vfc::TAlignmentOf<matrix422_t>::value));

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const matrix422_t& lhs = *static_cast<const matrix422_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_vec_x[0]);
    const vector22_t& rhs  = *static_cast<const vector22_t*>(void_rhs);

    const intern::CFloat32Pair v01 = rhs[0];
    const intern::CFloat32Pair v23 = rhs[1];

    intern::CFloat32Pair r0 = lhs[0][0];
    intern::CFloat32Pair r1 = lhs[1][0];

    vfc::float32_t s0 = r0.f0 * v01.f0;
    vfc::float32_t s1 = r1.f0 * v01.f0;

    s0 += r0.f1 * v01.f1;
    s1 += r1.f1 * v01.f1;

    r0 = lhs[0][1];
    r1 = lhs[1][1];

    s0 += r0.f0 * v23.f0;
    s1 += r1.f0 * v23.f0;

    s0 += r0.f1 * v23.f1;
    s1 += r1.f1 * v23.f1;

    intern::CFloat32Pair r2 = lhs[2][0];
    intern::CFloat32Pair r3 = lhs[3][0];
    result[0] = s0;
    result[1] = s1;

    vfc::float32_t s2 = r2.f0 * v01.f0;
    vfc::float32_t s3 = r3.f0 * v01.f0;

    s2 += r2.f1 * v01.f1;
    s3 += r3.f1 * v01.f1;

    r2 = lhs[2][1];
    r3 = lhs[3][1];

    s2 += r2.f0 * v23.f0;
    s3 += r3.f0 * v23.f0;

    s2 += r2.f1 * v23.f1;
    s3 += r3.f1 * v23.f1;

    result[2] = s2;
    result[3] = s3;

    return result;
}


template<>
inline
vfc::linalg::TVectorN<vfc::float32_t, 6>
vfc::linalg::multAx(
    const vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>& f_matA,
    const vfc::linalg::TVectorN< vfc::float32_t, 6>& f_vec_x)
{
    TVectorN<vfc::float32_t, 6> result;

    using matrix632_t = intern::CFloat32Pair[6][3];
    using vector32_t = intern::CFloat32Pair[3];

    // sanity checks
    VFC_STATIC_ASSERT(sizeof(TMatrixMN<vfc::float32_t, 6, 6>)==sizeof(matrix632_t));
    VFC_STATIC_ASSERT(static_cast<vfc::uint32_t>(vfc::TAlignmentOf<TMatrixMN<vfc::float32_t, 6, 6> >::value) ==
                      static_cast<vfc::uint32_t>(vfc::TAlignmentOf<matrix632_t>::value));

    const void* const void_lhs   =  static_cast<const void*>(&f_matA(0,0));
    const matrix632_t& lhs = *static_cast<const matrix632_t*>(void_lhs);

    const void* const void_rhs   =  static_cast<const void*>(&f_vec_x[0]);
    const vector32_t& rhs  = *static_cast<const vector32_t*>(void_rhs);

    const intern::CFloat32Pair v01 = rhs[0];
    const intern::CFloat32Pair v23 = rhs[1];
    const intern::CFloat32Pair v45 = rhs[2];

    intern::CFloat32Pair r0 = lhs[0][0];
    intern::CFloat32Pair r1 = lhs[1][0];
    intern::CFloat32Pair r2 = lhs[2][0];

    vfc::float32_t s0 = r0.f0 * v01.f0;
    vfc::float32_t s1 = r1.f0 * v01.f0;
    vfc::float32_t s2 = r2.f0 * v01.f0;

    s0 += r0.f1 * v01.f1;
    s1 += r1.f1 * v01.f1;
    s2 += r2.f1 * v01.f1;

    r0 = lhs[0][1];
    r1 = lhs[1][1];
    r2 = lhs[2][1];

    s0 += r0.f0 * v23.f0;
    s1 += r1.f0 * v23.f0;
    s2 += r2.f0 * v23.f0;

    s0 += r0.f1 * v23.f1;
    s1 += r1.f1 * v23.f1;
    s2 += r2.f1 * v23.f1;

    r0 = lhs[0][2];
    r1 = lhs[1][2];
    r2 = lhs[2][2];

    s0 += r0.f0 * v45.f0;
    s1 += r1.f0 * v45.f0;
    s2 += r2.f0 * v45.f0;

    s0 += r0.f1 * v45.f1;
    s1 += r1.f1 * v45.f1;
    s2 += r2.f1 * v45.f1;

    intern::CFloat32Pair r3 = lhs[3][0];
    intern::CFloat32Pair r4 = lhs[4][0];
    intern::CFloat32Pair r5 = lhs[5][0];
    result[0] = s0;
    result[1] = s1;
    result[2] = s2;

    vfc::float32_t s3 = r3.f0 * v01.f0;
    vfc::float32_t s4 = r4.f0 * v01.f0;
    vfc::float32_t s5 = r5.f0 * v01.f0;

    s3 += r3.f1 * v01.f1;
    s4 += r4.f1 * v01.f1;
    s5 += r5.f1 * v01.f1;

    r3 = lhs[3][1];
    r4 = lhs[4][1];
    r5 = lhs[5][1];

    s3 += r3.f0 * v23.f0;
    s4 += r4.f0 * v23.f0;
    s5 += r5.f0 * v23.f0;

    s3 += r3.f1 * v23.f1;
    s4 += r4.f1 * v23.f1;
    s5 += r5.f1 * v23.f1;

    r3 = lhs[3][2];
    r4 = lhs[4][2];
    r5 = lhs[5][2];

    s3 += r3.f0 * v45.f0;
    s4 += r4.f0 * v45.f0;
    s5 += r5.f0 * v45.f0;

    s3 += r3.f1 * v45.f1;
    s4 += r4.f1 * v45.f1;
    s5 += r5.f1 * v45.f1;

    result[3] = s3;
    result[4] = s4;
    result[5] = s5;

    return result;
}

#endif //VFC_LINALG_OPS1D2D_COMMON_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_ops1d2d_common.inl  $
//  Revision 1.1 2007/05/09 10:21:23MESZ Jaeger Thomas (CC-DA/ENV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
