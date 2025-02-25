/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_EXP2D_COMMON_HPP_INCLUDED
#define VFC_LINALG_EXP2D_COMMON_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_matrix.hpp"        // for TMatrix<ValueType>, dynamic size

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
            /// Template container for 2d expression, wraps 2D operators
            /// @param ValueType           Data Type
            /// @param OperatorType        Data Type
            /// @param ShapeType           Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class OperatorType, class ShapeType>
            class TExp2D
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = ShapeType;
                /// Size type
                using size_type = vfc::int32_t;

                enum {
                    NbRows = ShapeType::NbRows,
                };
                enum {
                    NbColumns = ShapeType::NbColumns,
                };

                //---------------------------------------------------------------------
                /// Constructs expression from given operator
                /// @param f_operator_r        2D Expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline
                explicit TExp2D(const OperatorType& f_operator_r) : m_operator(f_operator_r) { }

                //---------------------------------------------------------------------
                /// Evaluates operator() for single element
                /// @param f_row        Number of rows
                /// @param f_col        Number of column
                /// @returns Returns value of expression at specific row and column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type operator()(size_type f_row, size_type f_col) const
                {
                    return m_operator.eval(f_row, f_col);
                }

                //---------------------------------------------------------------------
                /// Returns column dimension 2D expression
                /// @param void
                /// @returns Returns number of column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns() const { return m_operator.getNbColumns(); }

                //---------------------------------------------------------------------
                /// Returns row dimension 2D expression
                /// @param void
                /// @returns Returns number of row
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows() const { return m_operator.getNbRows(); }
            private:
                const OperatorType m_operator; ///< operator wrapped in the expression to be evaluated
            };

            //=====================================================================
            // TExp2DAddOp
            //---------------------------------------------------------------------
            /// 2D expression add operator
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type
            /// @param Expression2Type      Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp2DAddOp
            {
            public:

                /// Value Type
                using value_type = ValueType;
                /// Shape type after shape promotion
                using shape_type = typename vfc::linalg::TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;
                /// Size type
                using size_type = vfc::int32_t;

                TExp2DAddOp(const TExp2DAddOp&) = default;

                ~TExp2DAddOp() = default;

                /// no copy assignment operator desired
                TExp2DAddOp& operator=(
                    const TExp2DAddOp<ValueType, Expression1Type, Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Saves refernces to both operands, asserts if operands dimensions does not fit.
                /// @param f_operand1_r     2D Expresstion of type Expression1Type
                /// @param f_operand2_r     2D Expresstion of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline TExp2DAddOp(const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r) :
                        m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE( f_operand1_r.getNbRows() == f_operand2_r.getNbRows() && \
                        f_operand1_r.getNbColumns() == f_operand2_r.getNbColumns() );
                }

                //---------------------------------------------------------------------
                /// Evaluates addition operation for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns addition of (single element) m_operand1 with m_operand2
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval (size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DAddOp::eval");
                    return m_operand1(f_row, f_col) + m_operand2(f_row, f_col);
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of columns
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns() const { return m_operand1.getNbColumns(); }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of row
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows() const { return m_operand1.getNbRows(); }

            private:
                const Expression1Type m_operand1;    ///< first operand
                const Expression2Type m_operand2;    ///< second operand
            };

            //=====================================================================
            // TExp2DSubOp
            //---------------------------------------------------------------------
            /// 2D expression subtraction operator
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type
            /// @param Expression2Type      Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp2DSubOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type after shape promotion
                using shape_type = typename TBinaryShapePromotion<
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type>::type;
                /// Size type
                using size_type = vfc::int32_t;

                TExp2DSubOp(const TExp2DSubOp&) = default;

                ~TExp2DSubOp() = default;

                /// no copy assignment operator desired
                TExp2DSubOp& operator=(const TExp2DSubOp<ValueType, Expression1Type,
                    Expression2Type>&) = delete;

                //---------------------------------------------------------------------
                /// Saves referencess to both operands, asserts if operands dimensions does not fit.
                /// @param f_operand1_r     2D Expression of type Expression1Type
                /// @param f_operand2_r     2D Expression of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline TExp2DSubOp(const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r) :
                        m_operand1(f_operand1_r), m_operand2(f_operand2_r)
                {
                    VFC_REQUIRE( f_operand1_r.getNbRows() == f_operand2_r.getNbRows() && \
                        f_operand1_r.getNbColumns() == f_operand2_r.getNbColumns() );
                }

                //---------------------------------------------------------------------
                /// Evaluates subtraction operation for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns subtraction of (single element) m_operand1 with m_operand2
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval (size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DSubOp::eval");
                    return m_operand1(f_row, f_col) - m_operand2(f_row, f_col);
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of columns
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns() const { return m_operand1.getNbColumns(); }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of row
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                size_type getNbRows() const { return m_operand1.getNbRows(); }

            private:

                const Expression1Type m_operand1;    ///< first operand
                const Expression2Type m_operand2;    ///< second operand
            };

            //=====================================================================
            // TExp2DNegateOp
            //---------------------------------------------------------------------
            /// 2D expression negate operator
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType>
            class TExp2DNegateOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = typename ExpressionType::shape_type;
                /// Size type
                using size_type = vfc::int32_t;
                /// constructor, saves the refernce to operand
                explicit inline TExp2DNegateOp(const ExpressionType& f_operand_r)
                    : m_operand(f_operand_r) { }

                TExp2DNegateOp(const TExp2DNegateOp&) = default;

                ~TExp2DNegateOp() = default;

                /// no copy assignment operator desired
                TExp2DNegateOp& operator=(const TExp2DNegateOp<ValueType,
                    ExpressionType>&) = delete;

                //---------------------------------------------------------------------
                /// Evaluates negate operation for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns negate of single element
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DNegateOp::eval");
                    return -(m_operand(f_row, f_col));
                }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of rows
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows(void) const   { return m_operand.getNbRows(); }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type  getNbColumns(void) const   { return m_operand.getNbColumns(); }

            private:
                const ExpressionType m_operand;    ///< operand
            };

            //=====================================================================
            // TExp2DTransposeOp
            //---------------------------------------------------------------------
            /// 2D expression transpose operator
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType>
            class TExp2DTransposeOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type of the transposed matrix
                using shape_type = typename
                     TTransposeMatrixShapePromotion<typename
                        ExpressionType::shape_type>::shape_type;
                /// Size type
                using size_type = vfc::int32_t;

                TExp2DTransposeOp(const TExp2DTransposeOp&) = default;

                ~TExp2DTransposeOp() = default;

                /// no copy assignment operator desired
                TExp2DTransposeOp& operator=(const TExp2DTransposeOp<ValueType,
                    ExpressionType>&) = delete;

                //---------------------------------------------------------------------
                /// Saves refernces to operand
                /// @param f_operand_r     2D Expresstion of type ExpressionType
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                explicit inline TExp2DTransposeOp(const ExpressionType& f_operand_r)
                    : m_operand(f_operand_r)     { }

                //---------------------------------------------------------------------
                /// Evaluates transpose operation for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns value at specific row and column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row, size_type f_col) const
                {
                    return (m_operand(f_col, f_row));
                }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of row
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows(void) const { return m_operand.getNbColumns(); }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns(void) const { return m_operand.getNbRows(); }

            private:
                const ExpressionType m_operand;    ///< first operator
            };

            //=====================================================================
            // TExp2DScalarOp
            //---------------------------------------------------------------------
            /// 2D expression scalar operator used by scalar multiplication and division
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type
            /// @param OperationFunctorType Data Type for function pointer
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType, class OperationFunctorType>
            class TExp2DScalarOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = typename ExpressionType::shape_type;
                /// Size type
                using size_type = vfc::int32_t;

                TExp2DScalarOp(const TExp2DScalarOp&) = default;

                ~TExp2DScalarOp() = default;

                /// no copy assignment operator desired
                TExp2DScalarOp& operator=(const TExp2DScalarOp<ValueType,
                    ExpressionType, OperationFunctorType>&) = delete;

                //---------------------------------------------------------------------
                /// Saves refernces to both operands
                /// @param f_operand1_r     2D Expresstion of type Expression1Type
                /// @param f_operand2_r     2D Expresstion of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline TExp2DScalarOp(const ExpressionType& f_operand1_r,
                    const ValueType& f_operand2_r)
                    : m_operand1(f_operand1_r), m_operand2(f_operand2_r) { }

                //---------------------------------------------------------------------
                /// Evaluates static operator func for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns static operator func for single element
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DScalarOp::eval");
                    return OperationFunctorType()(m_operand1(f_row, f_col),
                        m_operand2);
                }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of rows
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows(void) const
                {
                    return m_operand1.getNbRows();
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns(void) const
                {
                    return m_operand1.getNbColumns();
                }

            private:
                const ExpressionType m_operand1;    ///< first operand
                value_type            m_operand2;    ///< second operand
            };

            //=====================================================================
            // TExp2DDivScalarOp
            //---------------------------------------------------------------------
            /// 2D expression scalar operator used by scalar multiplication and division
            /// @param ValueType            Data Type
            /// @param ExpressionType       Data Type
            /// @param OperationFunctorType Data Type for function pointer
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType, class OperationFunctorType>
            class TExp2DDivScalarOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = typename ExpressionType::shape_type;
                /// Size type
                using size_type = vfc::int32_t;

                TExp2DDivScalarOp(const TExp2DDivScalarOp&) = default;

                ~TExp2DDivScalarOp() = default;

                /// no copy assignment operator desired
                TExp2DDivScalarOp& operator=(const TExp2DDivScalarOp<ValueType,
                    ExpressionType, OperationFunctorType>&) = delete;

                //---------------------------------------------------------------------
                /// Saves refernces to both operands
                /// @param f_operand1_r     2D Expresstion of type Expression1Type
                /// @param f_operand2_r     2D Expresstion of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline TExp2DDivScalarOp(const ExpressionType& f_operand1_r,
                    const ValueType& f_operand2_r)
                    : m_operand1(f_operand1_r)
                {
                    setScalarIntern(f_operand2_r, typename vfc::TInt2Boolean<vfc::TIsFloating<value_type>::value>::type());
                }

                //---------------------------------------------------------------------
                /// Evaluates static operator func for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns static operator func for single element
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval(size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DDivScalarOp::eval");
                    //return OperationFunctorType()(m_operand1(f_row, f_col),
                    //    m_operand2);
                    return evalIntern(f_row, f_col, typename vfc::TInt2Boolean<vfc::TIsFloating<value_type>::value>::type());
                }

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of row
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows(void) const
                {
                    return m_operand1.getNbRows();
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns number of column
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns(void) const
                {
                    return m_operand1.getNbColumns();
                }

            private:

                //---------------------------------------------------------------------
                /// Set m_operand2 with inverse of f_scalar
                /// @param f_scalar     Scalar value
                /// @param true_t
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline
                void    setScalarIntern(const value_type& f_scalar, true_t)
                {
                    m_operand2 = static_cast<value_type>(1)/f_scalar;
                }

                //---------------------------------------------------------------------
                /// Set m_operand2 with f_scalar (Overloaded function).
                /// @param f_scalar     Scalar value
                /// @param false_t
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline
                void    setScalarIntern(const value_type& f_scalar, false_t)
                {
                    m_operand2 = f_scalar;
                }

                //---------------------------------------------------------------------
                /// Returns product of m_operand1 with m_operand2.
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @param true_t
                /// @returns Returns product of m_operand1 with m_operand2.
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline
                value_type  evalIntern (size_type f_row, size_type f_col, true_t) const
                {
                    return m_operand1(f_row,f_col)*m_operand2;
                }

                //---------------------------------------------------------------------
                /// Returns Division of m_operand1 with m_operand2.
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @param false_t
                /// @returns Returns Division of m_operand1 with m_operand2.
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline
                value_type  evalIntern (size_type f_row, size_type f_col, false_t) const
                {
                    return m_operand1(f_row,f_col)/m_operand2;
                }

                const ExpressionType m_operand1;    ///< first operand
                value_type           m_operand2;    ///< second operand
            };


            //=====================================================================
            // TExp2DMulOpImpl
            //---------------------------------------------------------------------
            /// Forward declaration, implementation present
            /// in dynmic or static. The Shape defines the specialization that
            /// would be used
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type
            /// @param Expression2Type      Data Type
            /// @param ShapeType            Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template<typename ValueType, class Expression1Type, class Expression2Type,
                class ShapeType>
            class TExp2DMulOpImpl;


            /// Forward declaration
            template<class ExpressionType>
            struct TIsExp2DMul;

            //=====================================================================
            // TExp2DMulCache
            //---------------------------------------------------------------------
            /// Forward declaration
            /// Caching class for more than 2 matrices
            /// @tparam ValueType            DataType of matrix expression
            /// @tparam ExpressionType       Type of expression to be potentially cached
            /// @tparam UseCache             Boolean flag if cache is to be used.
            /// @ingroup vfc_group_linalg
            ///
            /// If the expression is a 2D (i.e. non-scalar) multiplication
            /// UseCache is true and caching will be performed. Otherwise the
            /// Expression itself will be stored.
            template <class ValueType, class ExpressionType, bool UseCache=TIsExp2DMul<ExpressionType>::value>
            class TExp2DMulCache;

            //=====================================================================
            // TExp2DMulOp
            //---------------------------------------------------------------------
            /// 2D expression matrix multiplication operator.
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type
            /// @param Expression2Type      Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class Expression1Type, class Expression2Type>
            class TExp2DMulOp
            {
            public:
                /// Value Type
                using value_type = ValueType;
                /// Shape type
                using shape_type = typename TMulShapePromotion <
                    typename Expression1Type::shape_type,
                    typename Expression2Type::shape_type >::type;
                /// Size type
                using size_type  = vfc::int32_t;

                /// no need for special handling during destruction
                ~TExp2DMulOp() = default;
                /// need default copy constructor as it can be part of a
                /// composite expression
                TExp2DMulOp(const TExp2DMulOp&) = default;

                /// no need for empty default multiplication expression
                TExp2DMulOp() = delete;
                /// no need to re-assign expression
                TExp2DMulOp& operator=(const TExp2DMulOp&) = delete;

                //---------------------------------------------------------------------
                /// Saves refernces to both operands, Asserts if operands dimensions does not fit
                /// @param f_operand1_r     2D Expresstion of type Expression1Type
                /// @param f_operand2_r     2D Expresstion of type Expression2Type
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline TExp2DMulOp(const Expression1Type& f_operand1_r,
                    const Expression2Type& f_operand2_r)
                    : m_op1_cache(f_operand1_r), m_op2_cache(f_operand2_r)
                {
                    VFC_REQUIRE(f_operand1_r.getNbColumns() == f_operand2_r.getNbRows());
                }

                //---------------------------------------------------------------------
                /// Evaluates multiplication operator func for single element
                /// @param f_row     Number of rows
                /// @param f_col     Number of column
                /// @returns Returns multiplication of m_operand1 with m_operand2.
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline value_type eval (size_type f_row, size_type f_col) const
                {
                    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TExp2DMulOp::eval");
                    return TExp2DMulOpImpl<ValueType, typename cache1_type::data_type, typename cache2_type::data_type,
                        shape_type>::eval(m_op1_cache.getOperand(), m_op2_cache.getOperand(), f_row, f_col);
                }

                //---------------------------------------------------------------------
                /// Returns column dimension of resulting 2D expression
                /// @param void
                /// @returns Returns column dimension of resulting 2D expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbColumns() const { return m_op2_cache.getOperand().getNbColumns();}

                //---------------------------------------------------------------------
                /// Returns row dimension of resulting 2D expression
                /// @param void
                /// @return Returns row dimension of resulting 2D expression
                /// @author  jat2hi
                /// $Source: vfc_linalg_exp2d_common.hpp $
                //---------------------------------------------------------------------
                inline size_type getNbRows() const { return m_op1_cache.getOperand().getNbRows();}

            private:
                using cache1_type = TExp2DMulCache<ValueType, Expression1Type>;
                using cache2_type = TExp2DMulCache<ValueType, Expression2Type>;

                cache1_type m_op1_cache;
                cache2_type m_op2_cache;
            };

            //=====================================================================
            // TIsExp2DMul
            //---------------------------------------------------------------------
            /// base template that determines if expression needs cache
            template<class ExpressionType>
            struct TIsExp2DMul : vfc::false_t
            {
            };

            //=====================================================================
            // TIsExp2DMul
            //---------------------------------------------------------------------
            /// partial specialization for all TExp2DMulOp templates
            template<class ValueType, class Expression1Type, class Expression2Type, class ShapeType>
            struct TIsExp2DMul<TExp2D<ValueType,TExp2DMulOp<ValueType,Expression1Type,Expression2Type>,
                ShapeType > > : vfc::true_t
            {
            };

            //=====================================================================
            // CNoCache
            //---------------------------------------------------------------------
            /// empty class to use when no cache is required
            class CNoCache
            {
                // intentionally left blank
            };

            /// @brief caching class for 2D multiplication
            ///
            /// @tparam ValueType Type of entries of expression type.
            /// @tparam ExpressionType Type of expression to be potentially
            /// cached.
            /// @tparam UseCase Boolean flag is cache is to be used, derived
            /// from TIsExp2DMul<ExpressionType>.
            ///
            /// When multiplying more then 2 matrices the intermediate results
            /// will be calculated multiple times. To avoid this complexity
            /// we will cache the results of a subexpression if the subexpression
            /// is already a multiplication expression.
            /// The default implementation will use caching, the specialization
            /// for UseCache==false will store the expression itself instead.
            template <class ValueType, class ExpressionType, bool UseCache>
            class TExp2DMulCache
            {
                using shape_type  = typename ExpressionType::shape_type;
                /// matrix type used for cache, fixed size is possible
                using matrix_type = typename TIf<(0 < shape_type::NbRows) && (0 < shape_type::NbColumns),
                    TMatrixMN<ValueType, shape_type::NbRows, shape_type::NbColumns>,
                    TMatrix<ValueType> >::type;

            public:
                /// externally visible data_type: the type of the cached matrix
                using  data_type = matrix_type;

                /// constructor
                explicit TExp2DMulCache(const ExpressionType& f_initVal)
                    : m_cache{f_initVal}
                {
                }
                /// return cached value
                auto getOperand() const -> const matrix_type&
                {
                    return m_cache;
                }
            private:
                matrix_type m_cache;
            };

            /// @brief Specialization for non-caching case saves original expression as
            /// a member.
            /// @tparam ValueType Type of entries of expression type.
            /// @tparam ExpressionType Type of expression to be potentially
            /// cached.
            template <class ValueType, class ExpressionType>
            class TExp2DMulCache<ValueType, ExpressionType, false>
            {
            public:
                /// Externally visible data_type: the type of the original expression.
                using  data_type = ExpressionType;

                /// constructor
                explicit TExp2DMulCache(const ExpressionType& f_initVal)
                    : m_expression(f_initVal)
                {
                }

                /// return cached expression
                auto getOperand() const -> const ExpressionType&
                {
                    return m_expression;
                }
            private:
                ExpressionType m_expression;
            };

            //=====================================================================
            // TExp2DSubMatrixOp
            //---------------------------------------------------------------------
            /// Forward declaration of the 2D expression submatrix operator.
            /// Implementation is dynamic/static specific and located in
            /// the corresponding files.
            /// @param ValueType            Data Type
            /// @param Expression1Type      Data Type
            /// @param Expression2Type      Data Type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_exp2d_common.hpp $
            //=====================================================================
            template <class ValueType, class ExpressionType, class ShapeType>
            class TExp2DSubMatrixOp;

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

#endif // VFC_LINALG_EXP2D_COMMON_HPP_INCLUDED
