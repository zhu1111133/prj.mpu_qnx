/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_EXP1D_N_HPP_INCLUDED
#define VFC_LINALG_EXP1D_N_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_exp1d_common.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"

namespace vfc_cppunit {
    namespace linalg {
        template<class TType>
        class TVectorNTest;
    }
}

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {   // namespace intern  opened

            //=============================================================================
            // TExp1D
            //-----------------------------------------------------------------------------
            /// Static 1D Expression
            /// @param ValueType          Data Type
            /// @param OperatorType       Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template <class ValueType, class OperatorType,
                    vfc::int32_t RowValue>
            class TExp1D<ValueType, OperatorType,
                TStaticRectangle<RowValue, 1> >
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = TStaticRectangle<RowValue, 1>;
                /// Size Type
                using size_type = vfc::int32_t;

                enum {
                    NbRows = shape_type::NbRows,
                };

                TExp1D(const TExp1D&) = default;

                ~TExp1D() = default;

                /// no copy-assignment operator desired
                TExp1D& operator=(const TExp1D<ValueType, OperatorType, TStaticRectangle<RowValue, 1> >&) = delete;

                //---------------------------------------------------------------------
                /// Constructor to construct an expression from an operator
                /// Saves reference to the operator
                /// @param f_operand_r      Expression Data of type ExpressionType
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline
                explicit TExp1D(const OperatorType& f_operator_r)
                    : m_operator(f_operator_r) { }

                //---------------------------------------------------------------------
                /// Evaluates operator [] for single element
                /// @param f_row      Row number
                /// @return  Returns a single element at the given position
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline value_type operator[](size_type f_row) const
                {
                    return m_operator.eval(f_row);
                }

                //---------------------------------------------------------------------
                /// Returns dimension of the 1D Expression
                /// @param void
                /// @return  Returns dimension of the 1D Expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim() const { return NbRows; } // PRQA S 4212 # Technical debt L2 id=01c0b97f0763fcc74f1c-96eefc6a75b2db13

            private:
                // Operator
                const OperatorType m_operator;

                //Dummy function for suppression of QAC++ msg 2141
                //Msg 2141 : The subscript 'operator []' is not available in a non-const version.
                value_type operator[](size_type f_row);

            };

            //=============================================================================
            // TUnroll1DDotProductOp
            //-----------------------------------------------------------------------------
            /// Unrolls a 1D Expression to evaluate Dot Product
            /// @param ValueType          Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template<class ValueType, vfc::int32_t RowValue>
            class TUnroll1DDotProductOp
            {
            public:

                //---------------------------------------------------------------------
                /// Unrolls the 1D Expression
                /// Returns the Dot Product
                /// @param f_operand1_r         Expression of type Expression1Type
                /// @param f_operand2_r         Expression of type Expression2Type
                /// @return  Returns the Dot Product
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                template<class Expression1Type, class Expression2Type>
                static
                ValueType eval (
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r);
            };

            //=============================================================================
            // TUnroll1DDotProductOp
            //-----------------------------------------------------------------------------
            /// Unrolls a 1D Expression to evaluate Dot Product. Template Specialization
            /// @param ValueType          Data Type
            /// @param RowValue           1
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template <class ValueType>
            class TUnroll1DDotProductOp<ValueType, 1>
            {
            public:
                //---------------------------------------------------------------------
                /// Returns the Scalar Product
                /// @param f_arg1_r         Expression of type Expression1Type
                /// @param f_arg2_r         Expression of type Expression2Type
                /// @return  Returns the Scalar Product
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                template <class Expression1Type, class Expression2Type>
                inline
                static ValueType eval (
                    const Expression1Type& f_arg1_r,
                    const Expression2Type& f_arg2_r)
                {
                    return f_arg1_r[0]*f_arg2_r[0];
                }
            };

            //=============================================================================
            // TExp1DDotProductImpl
            //-----------------------------------------------------------------------------
            /// Dot product implementation for a static Vector/1D Expression
            /// @param ValueType          Data Type
            /// @param Expression1Type    Data Type
            /// @param Expression2Type    Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template<class ValueType, class Expression1Type, class Expression2Type, vfc::int32_t RowValue>
            class TExp1DDotProductImpl<ValueType, Expression1Type, Expression2Type, TStaticRectangle<RowValue, 1> >
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = TStaticRectangle<RowValue, 1>;
                /// Size Type
                using size_type = vfc::int32_t;

                //---------------------------------------------------------------------
                /// Evaluates the dot product of a static vector/1D expression
                /// Switches between with/without unrolling
                /// @param f_operand1_r         Expression of type Expression1Type
                /// @param f_operand2_r         Expression of type Expression2Type
                /// @return  Returns the dot Product
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static
                ValueType eval (
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r);
            private:

                //---------------------------------------------------------------------
                /// Returns the dot product using template unrolling
                /// @param f_operand1_r         Expression of type Expression1Type
                /// @param f_operand2_r         Expression of type Expression2Type
                /// @return  Returns the dot product using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r,
                    true_t);

                //---------------------------------------------------------------------
                /// Returns the dot product without using template unrolling
                /// @param f_operand1_r         Expression of type Expression1Type
                /// @param f_operand2_r         Expression of type Expression2Type
                /// @return  Returns the dot product without using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r,
                    false_t);
            };


            //=============================================================================
            // TExp1DSumImpl
            //---------------------------------------------------------------------
            /// Sum implementation for a static Vector/1D Expression
            /// @param ValueType          Data Type
            /// @param ExpressionType     Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template<class ValueType, class ExpressionType, vfc::int32_t RowValue>
            class TExp1DSumImpl<ValueType, ExpressionType, TStaticRectangle<RowValue, 1> >
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = TStaticRectangle<RowValue, 1>;
                /// Size Type
                using size_type = vfc::int32_t;

                //---------------------------------------------------------------------
                /// Evaluates the dot product of a static vector/1D expression
                /// Switches between with/without unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @return  Returns the dot Product
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static
                ValueType eval (const ExpressionType& f_operand_r);
            private:
                //---------------------------------------------------------------------
                /// Returns the sum using template unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @return  Returns the sum using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const ExpressionType& f_operand_r,
                    true_t);

                //---------------------------------------------------------------------
                /// Returns the sum without using template unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @return  Returns the sum without using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const ExpressionType& f_operand_r,
                    false_t);
            };

            //=============================================================================
            // TExp1DNormLinfOpImpl
            //---------------------------------------------------------------------
            /// Norm implementation for a static Vector/1D Expression
            /// @param ValueType          Data Type
            /// @param ExpressionType     Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template<class ValueType, class ExpressionType, vfc::int32_t RowValue>
            class TExp1DNormLinfOpImpl<ValueType, ExpressionType, TStaticRectangle<RowValue, 1> >
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = TStaticRectangle<RowValue, 1>;
                /// Size Type
                using size_type = vfc::int32_t;

                //---------------------------------------------------------------------
                /// Evaluates the dot product of a static vector/1D expression
                /// Switches between with/without unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @return  Returns the dot Product
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static
                ValueType eval (const ExpressionType& f_operand_r);
            private:
                //---------------------------------------------------------------------
                /// Returns the norm using template unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @param true_t
                /// @return  Returns the norm using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const ExpressionType& f_operand_r,
                    true_t);

                //---------------------------------------------------------------------
                /// Returns the norm without using template unrolling
                /// @param f_operand_r         Expression of type ExpressionType
                /// @param false_t
                /// @return  Returns the norm without using template unrolling
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const ExpressionType& f_operand_r,
                    false_t);

                template<class TType>
                friend class ::vfc_cppunit::linalg::TVectorNTest; // PRQA S 2107 # Technical debt L2 id=00c1026fff88a20b4e07-bbf9a1c43e2cfc90
            };

            //=============================================================================
            // TExp1DSubViewFrom1DOp
            //---------------------------------------------------------------------
            /// SubView operator for fixed size 1D Expressions
            /// @param ValueType          Data Type
            /// @param ExpressionType     Data Type
            /// @param RowValue           Number of Rows
            /// @ingroup  vfc_group_linalg
            /// @author   jat2hi
            /// $Source: vfc_linalg_exp1d_n.hpp $
            //=============================================================================
            template <class ValueType, class ExpressionType,
                vfc::int32_t RowValue>
            class TExp1DSubViewFrom1DOp<ValueType, ExpressionType,
                TStaticRectangle<RowValue, 1> >
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape Type
                using shape_type = TStaticRectangle<RowValue, 1>;

                /// Size Type
                using size_type = vfc::int32_t;

                TExp1DSubViewFrom1DOp(const TExp1DSubViewFrom1DOp&) = default;

                ~TExp1DSubViewFrom1DOp() = default;

                // no copy-assignment operator desired
                TExp1DSubViewFrom1DOp& operator=(
                    const TExp1DSubViewFrom1DOp<ValueType, ExpressionType,
                        TStaticRectangle<RowValue, 1> >&) = delete;

                //---------------------------------------------------------------------
                /// Constructor
                /// Saves references to the operands
                /// Asserts if the inputs do not have valid dimensions
                /// @param f_operand_r      Expression Data of type ExpressionType
                /// @param f_pos0           Index Position
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline
                TExp1DSubViewFrom1DOp(const ExpressionType& f_operand_r,
                    size_type f_pos0) :
                    m_operand(f_operand_r), m_nbStartPos(f_pos0)
                {
                    VFC_REQUIRE(0 <= f_pos0);
                    //check if the max size required is acceptanle
                    VFC_REQUIRE(shape_type::NbRows <= (ExpressionType::NbRows - f_pos0));
                }

                //---------------------------------------------------------------------
                /// Returns a single element at the given position in the subview
                /// @param f_pos         Index Position
                /// @return  Returns a single element at the given position in the subview
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_pos) const
                {
                    VFC_REQUIRE(f_pos < shape_type::NbRows && 0 <= f_pos);
                    return m_operand[m_nbStartPos+f_pos];
                }

                //---------------------------------------------------------------------
                /// Returns the dimension of the expression
                /// @param void
                /// @return  Returns the dimension of the expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp1d_n.hpp $
                //---------------------------------------------------------------------
                inline size_type getDim(void) const   { return shape_type::NbRows; } // PRQA S 4212 # Technical debt L2 id=01c0ab30f3c4e782436a-2daee27be3d93621

            private:
                /// Operand
                const ExpressionType m_operand;     ///< reference to expression
                size_type m_nbStartPos;             ///< start position in the expression
            };

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_exp1d_n.inl"

#endif //VFC_LINALG_EXP1D_N_HPP_INCLUDED
