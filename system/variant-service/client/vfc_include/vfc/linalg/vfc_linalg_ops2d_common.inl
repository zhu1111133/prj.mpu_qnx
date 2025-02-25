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
///     $Source: vfc_linalg_ops2d_common.inl $
///     $Revision: 1.3 $
///     $Author: Muehlmann Karsten (CC/EYN2) (MUK2LR) $
///     $Date: 2009/05/28 09:19:03MESZ $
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

#ifndef VFC_LINALG_OPS2D_COMMON_INL_INCLUDED
#define VFC_LINALG_OPS2D_COMMON_INL_INCLUDED

#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_matrixbase.hpp"

//=============================================================================
//Matrix - Matrix Addition
//=============================================================================
template <class ValueType, class Matrix1Type, class Matrix2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DAddOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c193675bd275274639-957e5f1688d1c207
    const vfc::linalg::TMatrixBase<ValueType, Matrix1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, Matrix2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TMatrixBase,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DAddOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DAddOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DAddOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c146b700fee5374ceb-957e5f1688d1c207
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TMatrixBase,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DAddOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DAddOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >(f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DAddOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c12b6e624b093f4ef9-957e5f1688d1c207
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TExp2D,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DAddOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DAddOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DAddOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c12128b99d7be5447b-957e5f1688d1c207
    const vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TExp2D,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DAddOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DAddOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >(f_operand1_r, f_operand2_r));
}
//=============================================================================
//Matrix - Matrix Subtraction
//=============================================================================
template <class ValueType, class Matrix1Type, class Matrix2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c19d8e111c08df49b5-e7375d11416a31cc
    const vfc::linalg::TMatrixBase<ValueType, Matrix1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, Matrix2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrixBase,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DSubOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DSubOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c197825fe795b04ac5-e7375d11416a31cc
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrixBase,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DSubOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DSubOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >(f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c1cf5cca8c6adf4d95-e7375d11416a31cc
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TExp2D,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DSubOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DSubOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DSubOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c1d806bccfb5154d2b-e7375d11416a31cc
    const vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMExp2D,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DSubOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp2DSubOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >(f_operand1_r, f_operand2_r));
}

//=============================================================================
//Matrix Negate
//=============================================================================
template <class ValueType, class MatrixType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DNegateOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, ShapeType> >,
    typename MatrixType::shape_type>
vfc::linalg::operator- (
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DNegateOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, ShapeType> > ,
        typename MatrixType::shape_type>(
            intern::TExp2DNegateOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType, ShapeType> >(f_operand_r));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DNegateOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType> >,
    ShapeType>
vfc::linalg::operator- (
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DNegateOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, ShapeType> >,
        ShapeType>(
            intern::TExp2DNegateOp<ValueType,
                intern::TExp2D<ValueType, OperatorType, ShapeType> >(f_operand_r));
}

//=============================================================================
//Matrix Transpose
//=============================================================================
template <class ValueType, class MatrixType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DTransposeOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, ShapeType> >,
    typename vfc::linalg::TTransposeMatrixShapePromotion<
        typename MatrixType::shape_type>::shape_type>
vfc::linalg::transpose (
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, ShapeType>& f_operand_r)
{
    return intern::TExp2D<ValueType,
        intern::TExp2DTransposeOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, ShapeType> >,
        typename TTransposeMatrixShapePromotion<
            typename MatrixType::shape_type>::shape_type>(
            intern::TExp2DTransposeOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType, ShapeType> >(f_operand_r));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DTransposeOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType> >,
    typename vfc::linalg::TTransposeMatrixShapePromotion<ShapeType>::shape_type>
vfc::linalg::transpose (
    const intern::TExp2D<ValueType, OperatorType, ShapeType>& f_operand_r)
{
    return intern::TExp2D<ValueType,
        intern::TExp2DTransposeOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, ShapeType> >,
        typename TTransposeMatrixShapePromotion<ShapeType>::shape_type>(
            intern::TExp2DTransposeOp<ValueType,
                intern::TExp2D<ValueType, OperatorType, ShapeType> >(f_operand_r));
}

//=============================================================================
//Matrix - Scalar Multiplication
//=============================================================================
template <class ValueType, class MatrixType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DScalarOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename MatrixType::shape_type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c17b82fcce5d9e4ff1-602ef91e9d2c4a7b
    const vfc::linalg::TMatrixBase<ValueType, MatrixType,ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrixBase,ValueType)");
    return intern::TExp2D <ValueType,
    intern::TExp2DScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename MatrixType::shape_type>(
        intern::TExp2DScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class MatrixType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DScalarOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename MatrixType::shape_type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c16c5e39a648cc4e01-602ef91e9d2c4a7b
    const ValueType& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, MatrixType,ShapeType>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(ValueType,TMatrixBase)");
    return intern::TExp2D <ValueType,
    intern::TExp2DScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename MatrixType::shape_type>(
        intern::TExp2DScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand2_r, f_operand1_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DScalarOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1ae184df122754462-602ef91e9d2c4a7b
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp2D,ValueType)");
    return intern::TExp2D <ValueType,
    intern::TExp2DScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>(
        intern::TExp2DScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DScalarOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1d73ce695fff94f6f-602ef91e9d2c4a7b
    const ValueType& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(ValueType,TExp2D)");
    return intern::TExp2D <ValueType,
    intern::TExp2DScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>(
        intern::TExp2DScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand2_r, f_operand1_r));

}
//=============================================================================
//Matrix - Scalar Division
//=============================================================================
template <class ValueType, class MatrixType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DDivScalarOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename MatrixType::shape_type>
vfc::linalg::operator/ ( // PRQA S 4222 # Technical debt L2 id=00c1a59a305f85c94313-50ac907ab934562a
    const vfc::linalg::TMatrixBase<ValueType, MatrixType,ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator/(TMatrixBase,ValueType)");
    VFC_REQUIRE( !vfc::isZero(f_operand2_r) );
    return intern::TExp2D <ValueType,
    intern::TExp2DDivScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename MatrixType::shape_type>(
        intern::TExp2DDivScalarOp<ValueType,
        TMatrixConstRef<ValueType, MatrixType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp2D <ValueType,
    vfc::linalg::intern::TExp2DDivScalarOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>
vfc::linalg::operator/ ( // PRQA S 4222 # Technical debt L2 id=00c1b1a6d35a4d4e4d11-50ac907ab934562a
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator/(TExp2D,ValueType)");
    VFC_REQUIRE( !vfc::isZero(f_operand2_r) );
    return intern::TExp2D <ValueType,
    intern::TExp2DDivScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>(
        intern::TExp2DDivScalarOp<ValueType,
        intern::TExp2D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand1_r, f_operand2_r));

}
//=============================================================================
//Matrix - Matrix Multiplication
//=============================================================================
template <class ValueType, class Matrix1Type, class Matrix2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DMulOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
    typename vfc::linalg::TMulShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c11ea82e00ebd64f8c-602ef91e9d2c4a7b
    const vfc::linalg::TMatrixBase<ValueType, Matrix1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, Matrix2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrixBase,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DMulOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >,
        typename TMulShapePromotion<Shape1Type, Shape2Type>::type>(
            intern::TExp2DMulOp<ValueType,
            TMatrixConstRef<ValueType, Matrix1Type, Shape1Type>,
            TMatrixConstRef<ValueType, Matrix2Type, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DMulOp<ValueType,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TMulShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c127d65356f49b40b9-602ef91e9d2c4a7b
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrixBase,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DMulOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >,
        typename TMulShapePromotion<Shape1Type, Shape2Type>::type>(
            intern::TExp2DMulOp<ValueType,
            TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
            intern::TExp2D<ValueType, OperatorType, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class MatrixType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DMulOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
    typename vfc::linalg::TMulShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1b173d76f63e64cd9-602ef91e9d2c4a7b
    const vfc::linalg::intern::TExp2D<ValueType, OperatorType, Shape1Type>& f_operand1_r,
    const vfc::linalg::TMatrixBase<ValueType, MatrixType, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp2D,TMatrixBase)");
    return intern::TExp2D<ValueType,
        intern::TExp2DMulOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >,
        typename TMulShapePromotion<Shape1Type, Shape2Type>::type>(
            intern::TExp2DMulOp<ValueType,
            intern::TExp2D<ValueType, OperatorType, Shape1Type>,
            TMatrixConstRef<ValueType, MatrixType, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp2D<ValueType,
    vfc::linalg::intern::TExp2DMulOp<ValueType,
        vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TMulShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1121ee0808fc84d72-602ef91e9d2c4a7b
    const vfc::linalg::intern::TExp2D<ValueType, Operator1Type, Shape1Type>& f_operand1_r,
    const vfc::linalg::intern::TExp2D<ValueType, Operator2Type, Shape2Type>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp2D,TExp2D)");
    return intern::TExp2D<ValueType,
        intern::TExp2DMulOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >,
        typename TMulShapePromotion<Shape1Type, Shape2Type>::type>(
            intern::TExp2DMulOp<ValueType,
            intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp2D<ValueType, Operator2Type, Shape2Type> >(
                f_operand1_r, f_operand2_r));
}

#endif //VFC_LINALG_OPS2D_COMMON_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_ops2d_common.inl  $
//  Revision 1.3 2009/05/28 09:19:03MESZ Muehlmann Karsten (CC/EYN2) (MUK2LR)
//  - replace std:: with stlalias:: (mantis2720)
//  Revision 1.2 2007/07/02 13:13:22CEST Jaeger Thomas (CC-DA/ESV2) (jat2hi)
//  - moved definition of the dynamic submatrix() op from the common files to the dynamic specific files (mantis 1726)
//  Revision 1.1 2007/05/09 10:21:25CEST Jaeger Thomas (AE-DA/ESA3) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
