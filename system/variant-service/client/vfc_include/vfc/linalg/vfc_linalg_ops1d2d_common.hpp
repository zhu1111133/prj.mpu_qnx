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
///     $Source: vfc_linalg_ops1d2d_common.hpp $
///     $Revision: 1.4 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2011/01/21 12:53:29MEZ $
///     $Locker:  $
///     $Name:  $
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

#ifndef VFC_LINALG_OPS1D2D_COMMON_HPP_INCLUDED
#define VFC_LINALG_OPS1D2D_COMMON_HPP_INCLUDED

#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_exp1d_common.hpp"
#include "vfc/linalg/vfc_linalg_exp2d_common.hpp"
#include "vfc/linalg/vfc_linalg_exp1d2d_common.hpp"
#include "vfc/linalg/vfc_linalg_exp1d2d_mn.hpp"
#include "vfc/linalg/vfc_linalg_vectorn.hpp"
#include "vfc/linalg/vfc_linalg_matrixmn.hpp"

// forward declarations
namespace vfc
{
    namespace linalg
    {
        template<class ValueType, class DerivedType, class ShapeType>
        class TVectorBase;

        template<class ValueType, class DerivedType, class ShapeType>
        class TMatrixBase;

        template <class ValueType, class DerivedType, class ShapeType>
        class TVectorConstRef;

        template <class ValueType, class DerivedType, class ShapeType>
        class TMatrixConstRef;
    }
}

namespace vfc
{
    namespace linalg
    {
        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg
        /// @{
        //-------------------------------------------------------------------------
        /// @defgroup vfc_group_linalg_ops1d2d_common
        /// Functions related to linalg matrix-vector operations such as multiplication or dyad product
        //---------------------------------------------------------------------
        /// * operator overload to perform matrix * vector
        /// Asserts if invalid operands are provided
        /// @dspec{679}     The SW component "vfc" shall create and return a linalg 1D matrix-vector
        ///                 multiplication expression of two given elements, where the first given element
        ///                 is a matrix or 2D linalg expression and the second element is a vector or a 1D
        ///                 linalg expression.
        /// @dsphinx{Linalg 1D-2D operations - multiplication operator: matrix * vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTIPLICATION_OPERATOR_MATRIX_VECTOR, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  MatrixType          Type of matrix
        /// @tparam  VectorType          Type of vector
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TMatrixBase
        /// @param   f_op2_r             Object of TVectorBase
        /// @return  Returns             matrix * vector.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class MatrixType, class VectorType,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp1D<ValueType,
        intern::TExp2D1DMulOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                TVectorConstRef<ValueType, VectorType, Shape2Type> >,
            typename TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
            operator* (const TMatrixBase<ValueType, MatrixType, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// * operator overload to perform matrix * 1D Expression
        /// Asserts if invalid operands are provided
        /// @dspecref{679}
        /// @dsphinx{Linalg 1D-2D operations - multiplication operator: matrix * 1D expression, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTIPLICATION_OPERATOR_MATRIX_EXP1D, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  MatrixType          Type of matrix
        /// @tparam  OperatorType        Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TMatrixBase
        /// @param   f_op2_r             Object of TExp1D
        /// @return  Returns             matrix * 1D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class MatrixType, class OperatorType,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp1D<ValueType,
            intern::TExp2D1DMulOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType, Shape1Type>,
                intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
            typename TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
        operator* (const TMatrixBase<ValueType, MatrixType, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// * operator overload to perform 2D Expression * vector
        /// Asserts if invalid operands are provided
        /// @dspecref{679}
        /// @dsphinx{Linalg 1D-2D operations - multiplication operator: 2D expression * vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTIPLICATION_OPERATOR_EXP2D_VECTOR, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  VectorType          Type of vector
        /// @tparam  OperatorType        Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TExp2D
        /// @param   f_op2_r             Object of TMatrixBase
        /// @return  Returns             2D Expression * vector.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp1D<ValueType,
            intern::TExp2D1DMulOp<ValueType,
                intern::TExp2D<ValueType, OperatorType, Shape1Type>,
                TVectorConstRef<ValueType, VectorType, Shape2Type> >,
            typename TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
        operator* (const intern::TExp2D<ValueType, OperatorType, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// * operator overload to perform 2D Expression * 1D Expression
        /// Asserts if invalid operands are provided
        /// @dspecref{679}
        /// @dsphinx{Linalg 1D-2D operations - multiplication operator: 2D expression * 1D expression, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTIPLICATION_OPERATOR_EXP2D_EXP1D, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  Operator1Type       Type of operator
        /// @tparam  Operator2Type       Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TExp2D
        /// @param   f_op2_r             Object of TExp1D
        /// @return  Returns             2D Expression * 1D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Operator1Type, class Operator2Type,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp1D<ValueType,
            intern::TExp2D1DMulOp<ValueType,
                intern::TExp2D<ValueType, Operator1Type, Shape1Type>,
                intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
            typename TExp2D1DMulShapePromotion<Shape1Type, Shape2Type>::type >
        operator* (const intern::TExp2D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// dyad function overload:
        /// Generates dyad product of Vector and Vector
        /// and returns 2D Expression
        /// @dspec{1141}     The SW component "vfc" shall create and return a linalg 2D dyad product
        ///                  expression of two given elements, where the elements can be an arbitrary
        ///                  combination of vector and linalg 1D expression.
        /// @dsphinx{Linalg 1D-2D operations - dyad() of vector and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_DYAD_VECTOR_VECTOR, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  Vector1Type         Type of vector
        /// @tparam  Vector2Type         Type of vector
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TVectorBase
        /// @param   f_op2_r             Object of TVectorBase
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Vector1Type, class Vector2Type,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DDyadProductOp<ValueType,
                TVectorConstRef<ValueType, Vector1Type, Shape1Type>,
                TVectorConstRef<ValueType, Vector2Type, Shape2Type> >,
            typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
        dyad (
            const TVectorBase<ValueType, Vector1Type, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, Vector2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// dyad function overload:
        /// Generates dyad product of Vector and 1D Expression
        /// and returns 2D Expression
        /// @dspecref{1141}
        /// @dsphinx{Linalg 1D-2D operations - dyad() of vector and 1D expression, FUNC_SW_VFC_LINALG_1D_2D_OPS_DYAD_VECTOR_EXP1D, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  VectorType          Type of vector
        /// @tparam  OperatorType        Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TVectorBase
        /// @param   f_op2_r             Object of TExp1D
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DDyadProductOp<ValueType,
                TVectorConstRef<ValueType, VectorType, Shape1Type>,
                intern::TExp1D<ValueType, OperatorType, Shape2Type> >,
            typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
        dyad (
            const TVectorBase<ValueType, VectorType, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, OperatorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// dyad function overload:
        /// Generates dyad product of 1D Expression and Vector
        /// and returns 2D Expression
        /// @dspecref{1141}
        /// @dsphinx{Linalg 1D-2D operations - dyad() of 1D expression and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_DYAD_EXP1D_VECTOR, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  VectorType          Type of vector
        /// @tparam  OperatorType        Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TExp1D
        /// @param   f_op2_r             Object of TVectorBase
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class VectorType, class OperatorType,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DDyadProductOp<ValueType,
                intern::TExp1D<ValueType, OperatorType, Shape1Type>,
                TVectorConstRef<ValueType, VectorType, Shape2Type> >,
            typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
        dyad (
            const intern::TExp1D<ValueType, OperatorType, Shape1Type>& f_op1_r,
            const TVectorBase<ValueType, VectorType, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// dyad function overload:
        /// Generates dyad product of 1D Expression and 1D Expression
        /// and returns 2D Expression
        /// @dspecref{1141}
        /// @dsphinx{Linalg 1D-2D operations - dyad() of 1D expression and 1D expression, FUNC_SW_VFC_LINALG_1D_2D_OPS_DYAD_EXP1D_EXP1D, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType           Type of value
        /// @tparam  Operator1Type       Type of operator
        /// @tparam  Operator2Type       Type of operator
        /// @tparam  Shape1Type          Type of shape
        /// @tparam  Shape2Type          Type of shape
        /// @param   f_op1_r             Object of TExp1D
        /// @param   f_op2_r             Object of TExp1D
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <class ValueType, class Operator1Type, class Operator2Type,
            class Shape1Type, class Shape2Type>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DDyadProductOp<ValueType,
                intern::TExp1D<ValueType, Operator1Type, Shape1Type>,
                intern::TExp1D<ValueType, Operator2Type, Shape2Type> >,
            typename TVectorDyadProductShapePromotion<Shape1Type, Shape2Type>::type >
        dyad (
            const intern::TExp1D<ValueType, Operator1Type, Shape1Type>& f_op1_r,
            const intern::TExp1D<ValueType, Operator2Type, Shape2Type>& f_op2_r);

        //---------------------------------------------------------------------
        /// explicit, non-lazy Matrix Vector multiplication function for square matrices.
        /// This is the base template.
        /// @dspec{1586}     The SW component "vfc" shall compute and return the matrix-vector product
        ///                  of a given matrixmn instance and a given vectorn instance and return the resulting vector.
        /// @dsphinx{Linalg 1D-2D operations - multAx() of matrix and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTAX, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @tparam  ValueType      Type of value
        /// @tparam  DimValue       Value of dim
        /// @param   f_matA         Object of TMatrixMN
        /// @param   f_vec_x        Object of TVectorN
        /// @return  TVectorN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<class ValueType, vfc::int32_t DimValue>
        TVectorN<ValueType, DimValue>
        multAx(const TMatrixMN<ValueType, DimValue, DimValue>& f_matA,
               const TVectorN<ValueType, DimValue>& f_vec_x);

        //---------------------------------------------------------------------
        /// explicit, non-lazy Matrix Vector multiplication function for square matrices.
        /// Specialization for DimValue == 2 and ValueType float32_t.
        /// @dspecref{1586}
        /// @dsphinx{Linalg 1D-2D operations - multAx() of matrix and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTAX_FLOAT32_DIM2, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @param   f_matA      Object of TMatrixMN
        /// @param   f_vec_x     Object of TVectorN
        /// @return  TVectorN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<>
        TVectorN<vfc::float32_t, 2>
        multAx(const TMatrixMN<vfc::float32_t, 2, 2>& f_matA,
               const TVectorN< vfc::float32_t, 2>& f_vec_x);

        //---------------------------------------------------------------------
        /// explicit, non-lazy Matrix Vector multiplication function for square matrices.
        /// Specialization for DimValue == 3 and ValueType float32_t
        /// @dspecref{1586}
        /// @dsphinx{Linalg 1D-2D operations - multAx() of matrix and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTAX_FLOAT32_DIM3, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @param   f_matA      Object of TMatrixMN
        /// @param   f_vec_x     Object of TVectorN
        /// @return  TVectorN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<>
        TVectorN<vfc::float32_t, 3>
        multAx(const TMatrixMN<vfc::float32_t, 3, 3>& f_matA,
               const TVectorN< vfc::float32_t, 3>& f_vec_x);

        //---------------------------------------------------------------------
        /// explicit, non-lazy Matrix Vector multiplication function for square matrices.
        /// Specialization for DimValue == 4 and ValueType float32_t
        /// @dspecref{1586}
        /// @dsphinx{Linalg 1D-2D operations - multAx() of matrix and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTAX_FLOAT32_DIM4, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @param   f_matA      Object of TMatrixMN
        /// @param   f_vec_x     Object of TVectorN
        /// @return  TVectorN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<>
        TVectorN<vfc::float32_t, 4>
        multAx(const TMatrixMN<vfc::float32_t, 4, 4>& f_matA,
               const TVectorN< vfc::float32_t, 4>& f_vec_x);

        //---------------------------------------------------------------------
        /// explicit, non-lazy Matrix Vector multiplication function for square matrices.
        /// Specialization for DimValue == 6 and ValueType float32_t
        /// @dspecref{1586}
        /// @dsphinx{Linalg 1D-2D operations - multAx() of matrix and vector, FUNC_SW_VFC_LINALG_1D_2D_OPS_MULTAX_FLOAT32_DIM6, closed, REQ_SW_VFC_1D_2D_LINEAR_OP}
        /// @param   f_matA      Object of TMatrixMN
        /// @param   f_vec_x     Object of TVectorN
        /// @return  TVectorN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<>
        TVectorN<vfc::float32_t, 6>
        multAx(const TMatrixMN<vfc::float32_t, 6, 6>& f_matA,
               const TVectorN< vfc::float32_t, 6>& f_vec_x);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------

    }
}
#include "vfc/linalg/vfc_linalg_ops1d2d_common.inl"

#endif //VFC_LINALG_OPS1D2D_COMMON_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_ops1d2d_common.hpp  $
//  Revision 1.4 2011/01/21 12:53:29MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - sometimes .hpp or namespace qualifiers are missing (mantis3599)
//  Revision 1.3 2008/08/29 15:04:57MESZ Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:39IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:23IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

