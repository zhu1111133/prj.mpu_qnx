/// @copyright Copyright (C) 2007-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.


#ifndef VFC_LINALG_VECTOR3_OPS_INL_INCLUDED
#define VFC_LINALG_VECTOR3_OPS_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

//works only for vectors of size = 3, static_asserts for other values
template<class ValueType, vfc::int32_t RowValue, class Vector1Type, class Vector2Type>
inline
vfc::linalg::TVectorN<ValueType, RowValue>
vfc::linalg::cross (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)

{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TVectorBase,TVectorBase)");
    VFC_STATIC_ASSERT((3 == RowValue));
    TVectorN<ValueType, RowValue> crossVec;
    crossVec[0] = f_op1_r[1]*f_op2_r[2] - f_op2_r[1]*f_op1_r[2];
    crossVec[1] = f_op2_r[0]*f_op1_r[2] - f_op1_r[0]*f_op2_r[2];
    crossVec[2] = f_op1_r[0]*f_op2_r[1] - f_op2_r[0]*f_op1_r[1];
    return crossVec;
}

template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c1727bbf6f7e294eeb-3d8f7053a56e5ba2
    const vfc::linalg::TVectorBase<ValueType, VectorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TVectorBase,TExp1D)");
    VFC_STATIC_ASSERT((3 == RowValue));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op2_0 = f_op2_r[0];
    ValueType op2_1 = f_op2_r[1];
    ValueType op2_2 = f_op2_r[2];
    TVectorN<ValueType, RowValue> crossVec;
    crossVec[0] = f_op1_r[1]*op2_2 - op2_1*f_op1_r[2];
    crossVec[1] = op2_0*f_op1_r[2] - f_op1_r[0]*op2_2;
    crossVec[2] = f_op1_r[0]*op2_1 - op2_0*f_op1_r[1];
    return crossVec;
}

template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
inline
vfc::linalg::TVectorN<ValueType, RowValue>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c1f137e9ecc3724b3c-3d8f7053a56e5ba2
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TExp1D,TVectorBase)");
    VFC_STATIC_ASSERT((3 == RowValue));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op1_0 = f_op1_r[0];
    ValueType op1_1 = f_op1_r[1];
    ValueType op1_2 = f_op1_r[2];
    TVectorN<ValueType, RowValue> crossVec;
    crossVec[0] = op1_1*f_op2_r[2] - f_op2_r[1]*op1_2;
    crossVec[1] = f_op2_r[0]*op1_2 - op1_0*f_op2_r[2];
    crossVec[2] = op1_0*f_op2_r[1] - f_op2_r[0]*op1_1;
    return crossVec;
}

template<class ValueType, vfc::int32_t RowValue, class Operator1Type, class Operator2Type>
vfc::linalg::TVectorN<ValueType, RowValue>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c186c714d1f7c64e78-3d8f7053a56e5ba2
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TExp1D,TExp1D)");
    VFC_STATIC_ASSERT((3 == RowValue));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op1_0 = f_op1_r[0];
    ValueType op1_1 = f_op1_r[1];
    ValueType op1_2 = f_op1_r[2];
    ValueType op2_0 = f_op2_r[0];
    ValueType op2_1 = f_op2_r[1];
    ValueType op2_2 = f_op2_r[2];
    TVectorN<ValueType, RowValue> crossVec;
    crossVec[0] = op1_1*op2_2 - op2_1*op1_2;
    crossVec[1] = op2_0*op1_2 - op1_0*op2_2;
    crossVec[2] = op1_0*op2_1 - op2_0*op1_1;
    return crossVec;
}




template<class ValueType, vfc::int32_t RowValue, class Vector1Type, class Vector2Type>
inline
ValueType
vfc::linalg::area (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)

{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TVectorBase,TVectorBase)");
    return length(cross(f_op1_r, f_op2_r));
}

template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
inline
ValueType
vfc::linalg::area (
    const vfc::linalg::TVectorBase<ValueType, VectorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TVectorBase,TExp1D)");
    return length(cross(f_op1_r, f_op2_r));
}

template<class ValueType, vfc::int32_t RowValue, class VectorType, class OperatorType>
inline
ValueType
vfc::linalg::area (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TExp1D,TVectorBase)");
    return length(cross(f_op1_r, f_op2_r));
}

template<class ValueType, vfc::int32_t RowValue, class Operator1Type, class Operator2Type>
ValueType
vfc::linalg::area (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type,
        vfc::linalg::TStaticRectangle<RowValue, 1> >& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TExp1D,TExp1D)");
    return length(cross(f_op1_r, f_op2_r));
}

#endif // VFC_LINALG_VECTOR3_OPS_INL_INCLUDED
