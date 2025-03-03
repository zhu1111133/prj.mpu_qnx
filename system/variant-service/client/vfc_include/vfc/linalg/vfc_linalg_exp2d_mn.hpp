/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_EXP2D_MN_HPP_INCLUDED
#define VFC_LINALG_EXP2D_MN_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_exp2d_common.hpp"
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_exp2d.hpp"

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
            // TExp2D
            //---------------------------------------------------------------------
            /// TExp2D class specialized for static matrices
            /// @param ValueType     Data Type
            /// @param OperatorType  Data Type
            /// @param RowValue      Number of rows
            /// @param ColValue      Number of column
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_mn.hpp $
            //=====================================================================
            template <class ValueType, class OperatorType,
                    vfc::int32_t RowValue,  vfc::int32_t ColValue>
            class TExp2D<ValueType, OperatorType,
                TStaticRectangle<RowValue, ColValue> >
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = TStaticRectangle<RowValue, ColValue>;
                /// Size type

                using size_type = vfc::int32_t;

                enum {
                    NbRows = shape_type::NbRows,
                };
                enum {
                    NbColumns = shape_type::NbColumns,
                };

                TExp2D(const TExp2D&) = default;

                ~TExp2D() = default;

                /// no copy assignment operator desired
                TExp2D& operator=(const TExp2D<ValueType, OperatorType,
                    TStaticRectangle<RowValue, ColValue> >&) = delete;

                //---------------------------------------------------------------------
                /// Constructs expression from given operator
                /// @param f_operand_r     2D Expresstion of type Expression1Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                explicit inline TExp2D(const OperatorType& f_operator_r)
                    : m_operator(f_operator_r) { }

                //---------------------------------------------------------------------
                /// Evaluates operator for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @return Returns value at specific row and column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline value_type operator()(size_type f_row, size_type f_col) const
                {
                    return m_operator.eval(f_row, f_col);
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @return Returns column dimension of resulting 2D expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns() const { return NbColumns; } // PRQA S 4212 # Technical debt L2 id=01c08e50815533fb4e3f-13a42d19a35cd64f

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @return Returns row dimension of resulting 2D expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows() const { return NbRows; } // PRQA S 4212 # Technical debt L2 id=01c09f78cae5ded346c9-e305bad043675684

            private:
                const OperatorType m_operator;  ///< operator wrapped in the expression to be evaluated
            };

            //=====================================================================
            // TExp2DMulOpImpl
            //---------------------------------------------------------------------
            /// 2D expression matrix multiplication operator implementation for static matrices
            /// @param ValueType        Data Type
            /// @param Expression1Type  Data Type
            /// @param Expression2Type  Data Type
            /// @param ShapeType        Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_mn.hpp $
            //=====================================================================
            template<class ValueType, class Expression1Type,
                class Expression2Type, class ShapeType>
            class TExp2DMulOpImpl
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = ShapeType;
                /// Size type
                using size_type = vfc::int32_t;

                //---------------------------------------------------------------------
                /// Evaluates multiplication value single element
                /// @param f_operand1_r     Expression of type Expression1Type
                /// @param f_operand2_r     Expression of type Expression2Type
                /// @param f_row            Row number
                /// @param f_col            Column number
                /// @return Returns multiplication of f_operand1_r with f_operand2_r
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                static ValueType eval (
                    const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r,
                    size_type f_row, size_type f_col);
            };

            //=====================================================================
            // TExp2DSubMatrixOp
            //---------------------------------------------------------------------
            /// Subamtrix expression operator for static matrices
            /// @param ValueType        Data Type
            /// @param ExpressionType   Data Type
            /// @param RowValue         Numbre of rows
            /// @param ColValue         Number of columns
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_mn.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType,
                vfc::int32_t RowValue, vfc::int32_t ColValue>
            class TExp2DSubMatrixOp<ValueType, ExpressionType,
                TStaticRectangle<RowValue, ColValue> >
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = TStaticRectangle<RowValue, ColValue>;
                /// Size type
                using size_type = vfc::int32_t;

                enum {
                    NbRows = shape_type::NbRows,
                };
                enum {
                    NbColumns = shape_type::NbColumns,
                };

                //---------------------------------------------------------------------
                /// Saves refernce to the operand, asserts if operand dimensions does not fit
                /// @param f_operand_r     2D Expresstion of type Expression1Type
                /// @param f_row0          Number of rows
                /// @param f_column0       Number of columns
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline TExp2DSubMatrixOp(const ExpressionType& f_operand_r,
                    size_type f_row0, size_type f_column0)
                        : m_expression(f_operand_r), m_nbRowZero(f_row0),
                            m_nbColumnZero(f_column0)
                {
                    VFC_REQUIRE( (f_row0 + NbRows <= f_operand_r.getNbRows()) && \
                        (f_column0 + NbColumns <= f_operand_r.getNbColumns()) );
                }

                //---------------------------------------------------------------------
                /// Evaluates the value of the submatrix for single element. asserts if the dimension is not OK
                /// @param f_row          Number of rows
                /// @param f_column       Number of columns
                /// @return Returns multiplication of f_operand1_r with f_operand2_r
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline value_type eval (size_type f_row, size_type f_col)  const
                {
                    VFC_REQUIRE(f_row < NbRows && f_col < NbColumns);
                    return m_expression(f_row + m_nbRowZero,
                        f_col + m_nbColumnZero);
                }

                //---------------------------------------------------------------------
                /// Returns number of rows
                /// @param void
                /// @return Returns number of rows
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline size_type  getNbRows(void) const { return NbRows; } // PRQA S 4212 # Technical debt L2 id=01c096e0186b2bed4e08-9b0653590c867ce2

                //---------------------------------------------------------------------
                /// Returns number of columns
                /// @param void
                /// @return Returns number of columns
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_mn.hpp $
                //---------------------------------------------------------------------
                inline size_type  getNbColumns(void) const { return NbColumns; } // PRQA S 4212 # Technical debt L2 id=01c0936c2d40d15c4d46-4bf0a8d3346bd3a5

            private:
                const ExpressionType m_expression;  ///< reference to expression
                size_type m_nbRowZero;              ///< 0th row position
                size_type m_nbColumnZero;           ///< 0th column position

            };

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed


}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_exp2d_mn.inl"

#endif // VFC_LINALG_EXP2D_MN_HPP_INCLUDED
