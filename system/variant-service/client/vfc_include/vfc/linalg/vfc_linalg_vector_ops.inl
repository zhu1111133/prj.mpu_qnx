/// @copyright Copyright (C) 2007-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.


#ifndef VFC_LINALG_VECTOR_OPS_INL_INCLUDED
#define VFC_LINALG_VECTOR_OPS_INL_INCLUDED

#include "vfc/linalg/vfc_linalg_exp1d.hpp"
#include "vfc/linalg/vfc_linalg_ops1d.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType, class Vector1Type, class Vector2Type,
            class Shape1Type, class Shape2Type>
vfc::linalg::TVector<ValueType>
vfc::linalg::cross (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TVectorBase,TVectorBase)");
    VFC_REQUIRE((f_op1_r.getDim() == 3) && (f_op2_r.getDim() == 3));
    TVector<ValueType> crossVec(3);
    crossVec[0] = f_op1_r[1]*f_op2_r[2] - f_op2_r[1]*f_op1_r[2];
    crossVec[1] = f_op2_r[0]*f_op1_r[2] - f_op1_r[0]*f_op2_r[2];
    crossVec[2] = f_op1_r[0]*f_op2_r[1] - f_op2_r[0]*f_op1_r[1];
    return crossVec;
}

template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
vfc::linalg::TVector<ValueType>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c1271d0bd59763458e-3d8f7053a56e5ba2
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TVectorBase,TExp1D)");
    VFC_REQUIRE((f_op1_r.getDim() == 3) && (f_op2_r.getDim() == 3));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op2_0 = f_op2_r[0];
    ValueType op2_1 = f_op2_r[1];
    ValueType op2_2 = f_op2_r[2];
    TVector<ValueType> crossVec(3);
    crossVec[0] = f_op1_r[1]*op2_2 - op2_1*f_op1_r[2];
    crossVec[1] = op2_0*f_op1_r[2] - f_op1_r[0]*op2_2;
    crossVec[2] = f_op1_r[0]*op2_1 - op2_0*f_op1_r[1];
    return crossVec;
}

template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
vfc::linalg::TVector<ValueType>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c13ead576fa24940c0-3d8f7053a56e5ba2
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TExp1D,TVectorBase)");
    VFC_REQUIRE((f_op1_r.getDim() == 3) && (f_op2_r.getDim() == 3));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op1_0 = f_op1_r[0];
    ValueType op1_1 = f_op1_r[1];
    ValueType op1_2 = f_op1_r[2];
    TVector<ValueType> crossVec(3);
    crossVec[0] = op1_1*f_op2_r[2] - f_op2_r[1]*op1_2;
    crossVec[1] = f_op2_r[0]*op1_2 - op1_0*f_op2_r[2];
    crossVec[2] = op1_0*f_op2_r[1] - f_op2_r[0]*op1_1;
    return crossVec;
}

template <class ValueType, class Operator1Type, class Operator2Type,
            class Shape1Type, class Shape2Type>
vfc::linalg::TVector<ValueType>
vfc::linalg::cross ( // PRQA S 2755 # Technical debt L6 id=00c19275984c7cf54105-3d8f7053a56e5ba2
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TExp1D,TExp1D)");
    VFC_REQUIRE((f_op1_r.getDim() == 3) && (f_op2_r.getDim() == 3));
    //Copy the expressions to a local variable so that it does not get calaculated again
    ValueType op1_0 = f_op1_r[0];
    ValueType op1_1 = f_op1_r[1];
    ValueType op1_2 = f_op1_r[2];
    ValueType op2_0 = f_op2_r[0];
    ValueType op2_1 = f_op2_r[1];
    ValueType op2_2 = f_op2_r[2];
    TVector<ValueType> crossVec(3);
    crossVec[0] = op1_1*op2_2 - op2_1*op1_2;
    crossVec[1] = op2_0*op1_2 - op1_0*op2_2;
    crossVec[2] = op1_0*op2_1 - op2_0*op1_1;
    return crossVec;
}


template <class ValueType, class Vector1Type, class Vector2Type,
            class Shape1Type, class Shape2Type>
ValueType
vfc::linalg::area (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TVectorBase,TVectorBase)");
    VFC_REQUIRE((f_op1_r.getDim() == 2 && f_op2_r.getDim() == 2) \
             || (f_op1_r.getDim() == 3 && f_op2_r.getDim() == 3));

    ValueType l_area = static_cast<ValueType>(0);
    if(2 == f_op1_r.getDim())
    {
        l_area = f_op1_r[0]*f_op2_r[1] - f_op1_r[1]*f_op2_r[0];
    }
    else if(3 == f_op1_r.getDim())
    {
        l_area = length(cross(f_op1_r, f_op2_r));
    }
    else // do nothing
    {
    }

    return l_area;
}

template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
ValueType
vfc::linalg::area (
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TVectorBase,TExp1D)");
    VFC_REQUIRE((f_op1_r.getDim() == 2 && f_op2_r.getDim() == 2) \
             || (f_op1_r.getDim() == 3 && f_op2_r.getDim() == 3));

    ValueType l_area = static_cast<ValueType>(0);
    if(2 == f_op1_r.getDim())
    {
        l_area = f_op1_r[0]*f_op2_r[1] - f_op1_r[1]*f_op2_r[0];
    }
    else if(3 == f_op1_r.getDim())
    {
        l_area = length(cross(f_op1_r, f_op2_r));
    }
    else // do nothing
    {
    }

    return l_area;
}

template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
ValueType
vfc::linalg::area (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TExp1D,TVectorBase)");
    VFC_REQUIRE((f_op1_r.getDim() == 2 && f_op2_r.getDim() == 2) \
             || (f_op1_r.getDim() == 3 && f_op2_r.getDim() == 3));

    ValueType l_area = static_cast<ValueType>(0);
    if(2 == f_op1_r.getDim())
    {
        l_area = f_op1_r[0]*f_op2_r[1] - f_op1_r[1]*f_op2_r[0];
    }
    else if(3 == f_op1_r.getDim())
    {
        l_area = length(cross(f_op1_r, f_op2_r));
    }
    else // do nothing
    {
    }

    return l_area;
}

template <class ValueType, class Operator1Type, class Operator2Type,
            class Shape1Type, class Shape2Type>
ValueType
vfc::linalg::area (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for area(TExp1D,TExp1D)");
    VFC_REQUIRE((f_op1_r.getDim() == 2 && f_op2_r.getDim() == 2) \
             || (f_op1_r.getDim() == 3 && f_op2_r.getDim() == 3));

    ValueType l_area = static_cast<ValueType>(0);
    if(2 == f_op1_r.getDim())
    {
        l_area = f_op1_r[0]*f_op2_r[1] - f_op1_r[1]*f_op2_r[0];
    }
    else if(3 == f_op1_r.getDim())
    {
        l_area = length(cross(f_op1_r, f_op2_r));
    }
    else // do nothing
    {
    }

    return l_area;
}

#endif // VFC_LINALG_VECTOR_OPS_INL_INCLUDED
