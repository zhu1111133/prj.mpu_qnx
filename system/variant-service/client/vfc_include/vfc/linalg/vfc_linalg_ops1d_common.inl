/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_OPS1D_COMMON_INL_INCLUDED
#define VFC_LINALG_OPS1D_COMMON_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_vectorbase.hpp"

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

            /// Dot Product operator
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp1DDotProductOp
            {
            public:
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                inline TExp1DDotProductOp(
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE(m_operand1.getDim() == m_operand2.getDim());
                }

                ~TExp1DDotProductOp() = default;

                /// no copy-assignment operator desired
                TExp1DDotProductOp& operator=(const TExp1DDotProductOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                /// no copy-c'tor desired
                TExp1DDotProductOp(const TExp1DDotProductOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                /// Returns the dot product of inputs
                inline ValueType eval() const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DDotProductOp");
                    return intern::TExp1DDotProductImpl<ValueType,
                        Expression1Type,
                        Expression2Type,
                        typename TBinaryShapePromotion
                            <typename Expression1Type::shape_type,
                            typename Expression2Type::shape_type>::type>
                        ::eval(m_operand1, m_operand2);
                }

                /// Returns the dimension of the operands
                inline ::vfc::int32_t getDim() // PRQA S 4211 # Technical debt L4 id=00c19ffe91e756244d7c-911e256a7ea2a5ba
                {
                    return m_operand1.getDim();
                }

            private:
                /// First Operand
                const Expression1Type m_operand1;

                /// Second Operand
                const Expression2Type m_operand2;
            };

            /// Sum operator
            template <class ValueType, class ExpressionType>
            class TExp1DSumOp
            {
            public:
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                explicit inline TExp1DSumOp(
                    const ExpressionType& f_operand_r)
                    : m_operand(f_operand_r)
                {

                }

                ~TExp1DSumOp() = default;

                /// no copy-assignment operator desired
                TExp1DSumOp& operator=(const TExp1DSumOp<ValueType, ExpressionType>&) = delete;
                /// no copy-c'tor desired
                TExp1DSumOp(const TExp1DSumOp<ValueType, ExpressionType>&) = delete;

                /// Returns the sum of input 1d expression
                inline ValueType eval() const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DSumOp");
                    return intern::TExp1DSumImpl<ValueType,
                        ExpressionType,
                        typename ExpressionType::shape_type>::eval(m_operand);
                }

                /// Returns the dimension of the operand
                inline ::vfc::int32_t getDim() // PRQA S 4211 # Technical debt L4 id=00c18622d96ba1754cbd-911e256a7ea2a5ba
                {
                    return m_operand.getDim();
                }

            private:
                /// First Operand
                const ExpressionType m_operand;

            };


            /// Max operator
            template <class ValueType, class ExpressionType>
            class TExp1DNormLinfOp
            {
            public:
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                explicit inline TExp1DNormLinfOp(
                    const ExpressionType& f_operand_r)
                    : m_operand(f_operand_r)
                {

                }

                ~TExp1DNormLinfOp() = default;

                /// no copy-assignment operator desired
                TExp1DNormLinfOp& operator=(const TExp1DNormLinfOp<ValueType, ExpressionType>&) = delete;

                /// no copy-c'tor desired
                TExp1DNormLinfOp(const TExp1DNormLinfOp<ValueType, ExpressionType>&) = delete;

                /// Returns the sum of input 1d expression
                inline ValueType eval() const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DNormLinfOp");
                    return intern::TExp1DNormLinfOpImpl<ValueType,
                        ExpressionType,
                        typename ExpressionType::shape_type>::eval(m_operand);
                }

                /// Returns the dimension of the operand
                inline ::vfc::int32_t getDim() // PRQA S 4211 # Technical debt L4 id=00c1e533fb47c0104f6f-911e256a7ea2a5ba
                {
                    return m_operand.getDim();
                }

            private:
                /// First Operand
                const ExpressionType m_operand;

            };

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAddOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c182917d764e444e5f-957e5f1688d1c207
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TVectorBase,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAddOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DAddOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAddOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c1a2fa14228bd9453d-957e5f1688d1c207
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TVectorBase,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAddOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DAddOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAddOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c1e692bbb4454344af-957e5f1688d1c207
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TExp1D,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAddOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DAddOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAddOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator+ ( // PRQA S 4222 # Technical debt L2 id=00c1e8a4b5069c7d4ffc-957e5f1688d1c207
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TExp1D,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAddOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DAddOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(f_op1_r, f_op2_r));
}
template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DSubOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c1edec5f9803d34614-e7375d11416a31cc
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TVectorBase,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DSubOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DSubOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DSubOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c10955e08e59d24cf6-e7375d11416a31cc
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TVectorBase,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DSubOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DSubOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DSubOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c12e06d662fb414ff9-e7375d11416a31cc
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TExp1D,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DSubOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DSubOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DSubOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
vfc::linalg::operator- ( // PRQA S 4222 # Technical debt L2 id=00c183b8ec6378014fe5-e7375d11416a31cc
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TExp1D,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DSubOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DSubOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DNegateOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType> >,
    typename VectorType::shape_type>
vfc::linalg::operator- (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DNegateOp<ValueType,
            TVectorConstRef<ValueType, VectorType, ShapeType> > ,
        typename VectorType::shape_type>(
            intern::TExp1DNegateOp<ValueType,
                TVectorConstRef<ValueType, VectorType, ShapeType> >(f_operand_r));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DNegateOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType> >,
    ShapeType>
vfc::linalg::operator- (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DNegateOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, ShapeType> >,
        ShapeType>(
            intern::TExp1DNegateOp<ValueType,
                intern::TExp1D<ValueType, OperatorType, ShapeType> >(f_operand_r));
}

template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename VectorType::shape_type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c10665e39d0fa5483b-602ef91e9d2c4a7b
    const vfc::linalg::TVectorBase<ValueType, VectorType,ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TVectorBase,ValueType)");
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename VectorType::shape_type>(
        intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename VectorType::shape_type>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1fcc1a14943634652-602ef91e9d2c4a7b
    const ValueType& f_operand1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType,ShapeType>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(ValueType,TVectorBase)");
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    typename VectorType::shape_type>(
        intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand2_r, f_operand1_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c1329962fdca864864-602ef91e9d2c4a7b
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TExp1D,ValueType)");
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>(
        intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>
vfc::linalg::operator* ( // PRQA S 4222 # Technical debt L2 id=00c18c03dbe4ed4d4b80-602ef91e9d2c4a7b
    const ValueType& f_operand1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(ValueType,TExp1D)");
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> > ,
    ShapeType>(
        intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::multiplies<ValueType> >(f_operand2_r, f_operand1_r));

}

template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename VectorType::shape_type>
vfc::linalg::operator/ ( // PRQA S 4222 # Technical debt L2 id=00c151958b8d929a49a6-50ac907ab934562a
    const vfc::linalg::TVectorBase<ValueType, VectorType,ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator/(TVectorBase,ValueType)");
    VFC_REQUIRE( !vfc::isZero(f_operand2_r) );
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename VectorType::shape_type>(
        intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>
vfc::linalg::operator/ ( // PRQA S 4222 # Technical debt L2 id=00c14288eef8a5ca4b45-50ac907ab934562a
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand1_r,
    const ValueType& f_operand2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator/(TExp1D,ValueType)");
    VFC_REQUIRE( !vfc::isZero(f_operand2_r) );
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>(
        intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand1_r, f_operand2_r));

}

template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
ValueType
vfc::linalg::dot (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TVectorBase,TVectorBase)");
    return  intern::TExp1DDotProductOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
            f_op1_r, f_op2_r).eval();
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
ValueType
vfc::linalg::dot (
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TVectorBase,TExp1D)");
    return  intern::TExp1DDotProductOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(f_op1_r, f_op2_r).eval();
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
ValueType
vfc::linalg::dot (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TExp1D,TVectorBase)");
    return  intern::TExp1DDotProductOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
            f_op1_r, f_op2_r).eval();
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
ValueType
vfc::linalg::dot (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TExp1D,TExp1D)");
    return  intern::TExp1DDotProductOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(f_op1_r, f_op2_r).eval();
}

template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAbsOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType> >,
    typename VectorType::shape_type>
vfc::linalg::abs (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for abs(TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAbsOp<ValueType,
            TVectorConstRef<ValueType, VectorType, ShapeType> > ,
        typename VectorType::shape_type>(
            intern::TExp1DAbsOp<ValueType,
                TVectorConstRef<ValueType, VectorType, ShapeType> >(f_operand_r));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DAbsOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType> >,
    ShapeType>
vfc::linalg::abs (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for abs(TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DAbsOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, ShapeType> >,
        ShapeType>(
            intern::TExp1DAbsOp<ValueType,
                intern::TExp1D<ValueType, OperatorType, ShapeType> >(f_operand_r));
}

template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMinOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::min) (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for min(TVectorBase,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMinOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMinOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMinOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::min) (
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for min(TVectorBase,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMinOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMinOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMinOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::min) (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for min(TExp1D,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMinOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMinOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMinOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
(vfc::linalg::min) (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for min(TExp1D,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMinOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMinOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(f_op1_r, f_op2_r));
}


template <class ValueType, class Vector1Type, class Vector2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMaxOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::max) (
    const vfc::linalg::TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for max(TVectorBase,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMaxOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMaxOp<ValueType,
            TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
            TVectorConstRef<ValueType, Vector2Type, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMaxOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::max) (
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for max(TVectorBase,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMaxOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMaxOp<ValueType,
            TVectorConstRef<ValueType, VectorType, Shape1Type>,
            intern::TExp1D<ValueType, OperatorType, Shape2Type> >(f_op1_r, f_op2_r));
}

template <class ValueType, class VectorType, class OperatorType,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMaxOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type >
(vfc::linalg::max) (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
    const vfc::linalg::TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for max(TExp1D,TVectorBase)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMaxOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMaxOp<ValueType,
            intern::TExp1D<ValueType, OperatorType, Shape1Type>,
            TVectorConstRef<ValueType, VectorType, Shape2Type> >(
                f_op1_r, f_op2_r));
}

template <class ValueType, class Operator1Type, class Operator2Type,
    class Shape1Type, class Shape2Type>
inline
const
vfc::linalg::intern::TExp1D<ValueType,
    vfc::linalg::intern::TExp1DMaxOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
        vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
    typename vfc::linalg::TBinaryShapePromotion<Shape1Type, Shape2Type>::type>
(vfc::linalg::max) (
    const vfc::linalg::intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
    const vfc::linalg::intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for max(TExp1D,TExp1D)");
    return intern::TExp1D<ValueType,
        intern::TExp1DMaxOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
        typename TBinaryShapePromotion<Shape1Type, Shape2Type>::type >(
            intern::TExp1DMaxOp<ValueType,
            intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
            intern::TExp1D<ValueType, Operator2Type, Shape2Type> >(f_op1_r, f_op2_r));
}


template <class ValueType, class VectorType, class ShapeType>
inline
ValueType
vfc::linalg::sum (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for sum(TVectorBase)");
    return intern::TExp1DSumOp<ValueType,
                TVectorConstRef<ValueType, VectorType, ShapeType> >(f_op_r).eval();
}

template <class ValueType, class OperatorType, class ShapeType>
inline
ValueType
vfc::linalg::sum (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for sum(TExp1D)");
    return intern::TExp1DSumOp<ValueType,
                intern::TExp1D<ValueType, OperatorType, ShapeType> >(f_op_r).eval();
}

template <class ValueType, class VectorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_L1 (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_op_r)
{
    return sum(abs(f_op_r));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_L1 (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_op_r)
{
    return sum(abs(f_op_r));
}

template <class ValueType, class VectorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_L2 (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_L2(TVectorBase)");
    return static_cast<ValueType>(vfc::sqrt(dot(f_op_r, f_op_r))); // PRQA S 3016 # Technical debt L2 id=00c10ceac7daecf041e8-b651f6ecd9a28e53
}

template <class ValueType, class OperatorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_L2 (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_L2(TExp1D)");
    return static_cast<ValueType>(vfc::sqrt(dot(f_op_r, f_op_r))); // PRQA S 3016 # Technical debt L2 id=00c16d6246fc83ad42e1-b651f6ecd9a28e53
}

template <class ValueType, class VectorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_Linf (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_Linf(TVectorBase)");
    return intern::TExp1DNormLinfOp<ValueType,
                TVectorConstRef<ValueType, VectorType, ShapeType> >(f_op_r).eval();
}

template <class ValueType, class OperatorType, class ShapeType>
inline
ValueType
vfc::linalg::norm_Linf (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_op_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_Linf(TExp1D)");
    return intern::TExp1DNormLinfOp<ValueType,
                intern::TExp1D<ValueType, OperatorType, ShapeType> >(f_op_r).eval();
}

template <class ValueType, class VectorType, class ShapeType>
inline
ValueType
vfc::linalg::length (
    const vfc::linalg::TVectorBase<ValueType, VectorType, ShapeType>& f_op_r)
{
    return norm_L2(f_op_r);
}

template <class ValueType, class OperatorType, class ShapeType>
inline
ValueType
vfc::linalg::length (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_op_r)
{
    return norm_L2(f_op_r);
}


template <class ValueType, class VectorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename VectorType::shape_type>
vfc::linalg::normalized (
    const vfc::linalg::TVectorBase<ValueType, VectorType,ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalized(TVectorBase)");
    const ValueType len = length(f_operand_r);
    VFC_REQUIRE( !vfc::isZero(len) );
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    typename VectorType::shape_type>(
        intern::TExp1DScalarOp<ValueType,
        TVectorConstRef<ValueType, VectorType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand_r, len));
}

template <class ValueType, class OperatorType, class ShapeType>
inline
const
vfc::linalg::intern::TExp1D <ValueType,
    vfc::linalg::intern::TExp1DScalarOp<ValueType,
        vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>
vfc::linalg::normalized (
    const vfc::linalg::intern::TExp1D<ValueType, OperatorType, ShapeType>& f_operand_r)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalized(TExp1D)");
    const ValueType len = length(f_operand_r);
    VFC_REQUIRE( !vfc::isZero(len) );
    return intern::TExp1D <ValueType,
    intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> > ,
    ShapeType>(
        intern::TExp1DScalarOp<ValueType,
        intern::TExp1D<ValueType, OperatorType, ShapeType>,
        stlalias::divides<ValueType> >(f_operand_r, len));
}

#endif // VFC_LINALG_OPS1D_COMMON_INL_INCLUDED
