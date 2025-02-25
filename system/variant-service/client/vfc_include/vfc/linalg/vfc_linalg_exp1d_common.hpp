/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_EXP1D_COMMON_HPP_INCLUDED
#define VFC_LINALG_EXP1D_COMMON_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"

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

            //=============================================================================
            // TExp1D
            //-----------------------------------------------------------------------------
            /// Template container for 1d expression, wraps 1D operators
            /// @param ValueType        Data Type
            /// @param OperatorType     Data Type for dynamic 1D Expression
            /// @param ShapeType        Data Type for dynamic 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class OperatorType, class ShapeType>
            class TExp1D
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = ShapeType;
                /// Size Type
                using size_type = vfc::int32_t;

                /// Number of elements in the Vector
                enum {
                    NbRows = ShapeType::NbRows,
                };

                //---------------------------------------------------------------------
                /// Constructor to construct an expression from an operator
                /// @param f_operator_r       Data of type OperatorType
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                explicit TExp1D(const OperatorType& f_operator_r) : m_operator(f_operator_r) {}

                //---------------------------------------------------------------------
                /// Evaluates [] operator for an element of a vector
                /// @param f_row       Row number
                /// @return  Returns the value of vector at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type operator[](size_type f_row) const
                {
                    return m_operator.eval(f_row);
                }

                //---------------------------------------------------------------------
                /// Function which returns the dimension of the 1D expression
                /// @param void
                /// @return  Returns the dimension of the 1D expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const
                {
                    return m_operator.getDim();
                }

            private:
                /// Operation to be evaluated
                const OperatorType m_operator;
                //Dummy function for suppression of QAC++ msg 2141
                //Msg 2141 : The subscript 'operator []' is not available in a non-const version.
                value_type operator[](size_type f_row);

            };

            //=============================================================================
            // TExp1DAddOp
            //-----------------------------------------------------------------------------
            /// Add operator for 1D expressions
            /// @param ValueType         Data Type
            /// @param Expression1Type   Data Type for 1D Expression
            /// @param Expression2Type   Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp1DAddOp
            {
            public:
                /// Value Type
                using value_type = ValueType;

                /// Shape Type after shape promotion
                using shape_type = typename vfc::linalg::TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DAddOp(const TExp1DAddOp&) = default;

                ~TExp1DAddOp() = default;

                /// no copy-assignment operator desired
                TExp1DAddOp& operator=(
                const TExp1DAddOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves reference to the operands
                /// Asserts if the Dimension of the inputs is invalid.
                /// @param f_operand1_r       Expression Data of type Expression1Type
                /// @param f_operand2_r       Expression Data of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DAddOp(const Expression1Type& f_operand1_r, const Expression2Type& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE(m_operand1.getDim() == m_operand2.getDim());
                }

                //---------------------------------------------------------------------
                /// Performs addition operation for a single element.
                /// @param f_row       Row number
                /// @return  Returns the addition of m_operand1 & m_operand2 at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DAddOp::eval");
                    return m_operand1[f_row] + m_operand2[f_row];
                }

                //---------------------------------------------------------------------
                /// Returns the Dimension of the Operands
                /// @param void
                /// @return  Returns the Dimension of the Operands
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const
                {
                    return m_operand1.getDim();
                }

            private:
                /// Operand 1
                const Expression1Type m_operand1;
                /// Operand 2
                const Expression2Type m_operand2;
            };

            //=============================================================================
            // TExp1DSubOp
            //-----------------------------------------------------------------------------
            /// Sub operator for 1D expressions
            /// @param ValueType         Data Type
            /// @param Expression1Type   Data Type for 1D Expression
            /// @param Expression2Type   Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp1DSubOp
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type after type promotion
                using shape_type = typename vfc::linalg::TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DSubOp(const TExp1DSubOp&) = default;

                ~TExp1DSubOp() = default;

                /// no copy assignment operator desired
                TExp1DSubOp& operator=(
                    const TExp1DSubOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves reference to the operands
                /// Asserts if the Dimension of the inputs is invalid.
                /// @param f_operand1_r       Expression Data of type Expression1Type
                /// @param f_operand2_r       Expression Data of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DSubOp(const Expression1Type& f_operand1_r, const Expression2Type& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE(m_operand1.getDim() == m_operand2.getDim());
                }

                //---------------------------------------------------------------------
                /// Performs subtraction operation for a single element
                /// @param f_row       Row number
                /// @return  Returns the subtraction of m_operand1 & m_operand2 at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DSubOp::eval");
                    return m_operand1[f_row] - m_operand2[f_row];
                }

                //---------------------------------------------------------------------
                /// Returns the dimension of the operands
                /// @param void
                /// @return  Returns the dimension of the operands
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const
                {
                    return m_operand1.getDim();
                }

            private:
                /// Operand 1
                const Expression1Type m_operand1;
                /// Operand 2
                const Expression2Type m_operand2;
            };

            //=============================================================================
            // TExp1DScalarOp
            //-----------------------------------------------------------------------------
            /// Scalar operator for 1D expressions
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type for 1D Expression
            /// @param OperationFunctorType Data Type for function pointer
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class ExpressionType, class OperationFunctorType>
            class TExp1DScalarOp
            {
            public:

                /// Value Type
                using value_type = ValueType;

                /// Shape Type
                using shape_type = typename ExpressionType::shape_type;

                /// Size type
                using size_type = vfc::int32_t;

                TExp1DScalarOp(const TExp1DScalarOp&) = default;

                ~TExp1DScalarOp() = default;

                /// no copy assignment operator desired
                TExp1DScalarOp&
                    operator=(
                    const TExp1DScalarOp<ValueType,
                    ExpressionType,
                    OperationFunctorType>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves reference to the operands
                /// @param f_operand1_r       Expression Data of type Expression1Type
                /// @param f_operand2_r       Expression Data of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DScalarOp(
                    const ExpressionType& f_operand1_r,
                    const ValueType& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r) { }

                //---------------------------------------------------------------------
                /// Evaluates OperationFunctorType for a single element
                /// @param f_row       Row number
                /// @return  Returns the OperationFunctorType of m_operand1 at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DScalarOp::eval");
                    return OperationFunctorType()(m_operand1[f_row], m_operand2);
                }

                //---------------------------------------------------------------------
                /// Returns dimension of the operand 1
                /// @param void
                /// @return  Returns dimension of the operand 1
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim(void) const
                {
                    return m_operand1.getDim();
                }

            private:
                /// First operand
                const ExpressionType m_operand1;
                /// Second Operand
                ValueType            m_operand2;    ///< second operand
            };

            //=============================================================================
            // TExp1DNegateOp
            //-----------------------------------------------------------------------------
            /// Negation operator for 1D Expressions
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class ExpressionType>
            class TExp1DNegateOp
            {
                public:

                    /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = typename ExpressionType::shape_type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DNegateOp(const TExp1DNegateOp&) = default;

                ~TExp1DNegateOp() = default;

                /// no copy assignment operator desired
                TExp1DNegateOp& operator=(const TExp1DNegateOp<ValueType, ExpressionType>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                /// @param f_operand_r       Expression Data of type ExpressionType
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                explicit TExp1DNegateOp(const ExpressionType& f_operand_r) : m_operand(f_operand_r) { }

                //---------------------------------------------------------------------
                /// Returns negation of single element
                /// @param f_row       Row number
                /// @return  Returns negation of single element
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DNegateOp::eval");
                    return -(m_operand[f_row]);
                }

                //---------------------------------------------------------------------
                /// Returns the dimension of the operand
                /// @param void
                /// @return  Returns the dimension of the operand
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim(void) const   { return m_operand.getDim(); }

            private:
                /// Operand
                const ExpressionType m_operand;
            };

            template<class ValueType, class Expression1Type, class Expression2Type, class ShapeType>
            class TExp1DDotProductImpl;


            //=============================================================================
            // TExp1DAbsOp
            //-----------------------------------------------------------------------------
            /// Abs operator for 1D Expressions
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class ExpressionType>
            class TExp1DAbsOp
            {
                public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = typename ExpressionType::shape_type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DAbsOp(const TExp1DAbsOp&) = default;

                ~TExp1DAbsOp() = default;

                /// no copy assignment operator desired
                TExp1DAbsOp& operator=(const TExp1DAbsOp<ValueType, ExpressionType>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// @param f_operand_r       Expression Data of type ExpressionType
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                explicit TExp1DAbsOp(const ExpressionType& f_operand_r) : m_operand(f_operand_r) { }

                //---------------------------------------------------------------------
                /// Returns abs of single element
                /// @param f_row       Row number
                /// @return  Returns abs of single element at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DAbsOp::eval");
                    return vfc::abs(m_operand[f_row]);
                }

                //---------------------------------------------------------------------
                /// Returns the dimension of the operand
                /// @param void
                /// @return  Returns the dimension of the operand
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim(void) const   { return m_operand.getDim(); }

            private:
                /// Operand
                const ExpressionType m_operand;
            };

            //=============================================================================
            // TExp1DMinOp
            //-----------------------------------------------------------------------------
            /// Min operator for 1D expressions
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type for 1D Expression
            /// @param Expression2Type      Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp1DMinOp
            {
            public:
                /// Value Type
                using value_type = ValueType;

                /// Shape Type after shape promotion
                using shape_type = typename TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DMinOp(const TExp1DMinOp&) = default;

                ~TExp1DMinOp() = default;

                /// no copy assignment operator desired
                TExp1DMinOp& operator=(
                    const TExp1DMinOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                /// @param f_operand1_r       Expression Data of type Expression1Type
                /// @param f_operand2_r       Expression Data of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DMinOp(const Expression1Type& f_operand1_r, const Expression2Type& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE(m_operand1.getDim() == m_operand2.getDim());
                }

                //---------------------------------------------------------------------
                /// Performs min operation for a single element
                /// @param f_row       Row number
                /// @return  Returns the min among m_operand1 and m_operand2 at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DMinOp::eval");
                    return stlalias::min(m_operand1[f_row], m_operand2[f_row]);
                }

                //---------------------------------------------------------------------
                /// Returns the Dimension of the Operands
                /// @param void
                /// @return  Returns the Dimension of the Operands
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const
                {
                    return m_operand1.getDim();
                }

            private:

                /// Operand 1
                const Expression1Type m_operand1;
                /// Operand 2
                const Expression2Type m_operand2;
            };

            //=============================================================================
            // TExp1DMaxOp
            //-----------------------------------------------------------------------------
            /// Max operator for 1D expressions
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type for 1D Expression
            /// @param Expression2Type      Data Type for 1D Expression
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp1DMaxOp
            {
            public:
                /// Value Type
                using value_type = ValueType;

                /// Shape Type after shape promotion
                using shape_type = typename TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DMaxOp(const TExp1DMaxOp&) = default;

                ~TExp1DMaxOp() = default;

                /// no copy assignment operator desired
                TExp1DMaxOp& operator=(
                    const TExp1DMaxOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the Dimension of the inputs is invalid.
                /// @param f_operand1_r       Expression Data of type Expression1Type
                /// @param f_operand2_r       Expression Data of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DMaxOp(const Expression1Type& f_operand1_r, const Expression2Type& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE(m_operand1.getDim() == m_operand2.getDim());
                }

                //---------------------------------------------------------------------
                /// Performs max operation for a single element
                /// @param f_row       Row number
                /// @return  Returns the max among m_operand1 and m_operand2 at index number
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp1DMaxOp::eval");
                    return stlalias::max(m_operand1[f_row], m_operand2[f_row]);
                }

                //---------------------------------------------------------------------
                /// Returns the Dimension of the Operands
                /// @param void
                /// @return  Returns the Dimension of the Operands
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const
                {
                    return m_operand1.getDim();
                }

            private:

                /// Operand 1
                const Expression1Type m_operand1;
                /// Operand 2
                const Expression2Type m_operand2;
            };

            template<class ValueType, class ExpressionType, class ShapeType>
            class TExp1DSumImpl;

            template<class ValueType, class ExpressionType, class ShapeType>
            class TExp1DNormLinfOpImpl;

            //=============================================================================
            // TExp1DSubViewFrom1DOp
            //-----------------------------------------------------------------------------
            /// SubView operator for 1D Expressions
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type for 1D Expression
            /// @param ShapeType            Data Type
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_common.hpp $
            //=============================================================================
            template <class ValueType, class ExpressionType, class ShapeType>
            class TExp1DSubViewFrom1DOp
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = typename ExpressionType::shape_type;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DSubViewFrom1DOp(const TExp1DSubViewFrom1DOp&) = default;

                ~TExp1DSubViewFrom1DOp() = default;

                /// no copy assignment operator desired
                TExp1DSubViewFrom1DOp& operator=(
                    const TExp1DSubViewFrom1DOp<ValueType, ExpressionType, ShapeType>&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                /// @param f_operand_r      Expression Data of type ExpressionType
                /// @param f_pos0           Index Position
                /// @param f_length         Vector length
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DSubViewFrom1DOp(const ExpressionType& f_operand_r,
                    size_type f_pos0, size_type f_length) :
                    m_operand(f_operand_r), m_nbStartPos(f_pos0), m_length(f_length)
                {
                    VFC_REQUIRE(0 <= f_pos0);
                    //check if the max size required is acceptanle
                    VFC_REQUIRE(f_length <= (m_operand.getDim() - f_pos0));
                }

                //---------------------------------------------------------------------
                /// Returns a single element at the given position in the subview.
                /// @param f_pos       Index Position
                /// @return  Returns a single element at the given position in the subview
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_pos) const
                {
                    VFC_REQUIRE(f_pos < m_length && 0 <= f_pos);
                    return m_operand[m_nbStartPos+f_pos];
                }

                //---------------------------------------------------------------------
                /// Returns the dimension of the expression
                /// @param void
                /// @return  Returns the dimension of the expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim(void) const   { return m_length; }

            private:
                /// Operand
                const ExpressionType m_operand;     ///< reference to expression
                size_type m_nbStartPos;             ///< start position in the expression
                size_type m_length;                 ///< size of the 1d expression
            };

        } // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

#endif // VFC_LINALG_EXP1D_COMMON_HPP_INCLUDED
