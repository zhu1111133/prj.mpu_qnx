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
///     $Source: vfc_linalg_ops2d_mn.hpp $
///     $Revision: 1.3 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:05:00MESZ $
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

#ifndef VFC_LINALG_OPS2D_MN_HPP_INCLUDED
#define VFC_LINALG_OPS2D_MN_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_type_traits.hpp"         // used for TAlignmentOf
#include "vfc/core/vfc_static_assert.hpp"       // used for VFC_STATIC_ASSERT
#include "vfc/linalg/vfc_linalg_shapepromotion.hpp"
#include "vfc/linalg/vfc_linalg_ops2d_common.hpp"
#include "vfc/linalg/vfc_linalg_exp2d_mn.hpp"

namespace vfc
{   // namespace vfc opened

    namespace linalg
    {   // namespace linalg opened

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_fixed BEGIN
        //-------------------------------------------------------------------------
        /// @addtogroup vfc_group_linalg_fixed
        /// @{
        //-------------------------------------------------------------------------
        /// @defgroup vfc_group_linalg_ops2d_static
        /// Functions related to linalg matrix operations with static sizes
        //---------------------------------------------------------------------
        /// Submatrix function for mat type, returns resulting 2d expression. asserts if invalid
        /// @dspec{689}     The SW component "vfc" shall create and return a linalg 2d view from a given matrix or 2D
        ///                 linalg expression with the given origin column and given origin row positions and given
        ///                 view width and given view height.
        /// @dsphinx{Linalg 2D operations - submatrix() with fixed size matrix, FUNC_SW_VFC_LINALG_2D_OPS_SUBMATRIX_WITH_MATRIX_FIXED, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @tparam  SubMatrixRowValue   Value of sub matrix row
        /// @tparam  SubMatrixColValue   Value of sub matrix column
        /// @tparam  ValueType           Type of value
        /// @tparam  MatrixType          Type of matrix
        /// @tparam  RowValue            Value of row
        /// @tparam  ColValue            Value of column
        /// @param   f_src_r             Object of TMatrixBase
        /// @param   f_row0              Number of rows
        /// @param   f_col0              Number of columns
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        //---------------------------------------------------------------------
        template <vfc::int32_t SubMatrixRowValue, vfc::int32_t SubMatrixColValue,
            class ValueType, class MatrixType, vfc::int32_t RowValue,
                vfc::int32_t ColValue>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DSubMatrixOp<ValueType,
                TMatrixConstRef<ValueType, MatrixType,
                    TStaticRectangle<RowValue, ColValue> >,
                TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
            TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >
        submatrix(const TMatrixBase<ValueType, MatrixType,
            TStaticRectangle<RowValue, ColValue> >& f_src_r,
            vfc::int32_t f_row0, vfc::int32_t f_col0);


        //---------------------------------------------------------------------
        /// Submatrix function for expr type, returns resulting 2d expression. asserts if invalid
        /// @dspecref{689}
        /// @dsphinx{Linalg 2D operations - submatrix() with fixed size 2D expression, FUNC_SW_VFC_LINALG_2D_OPS_SUBMATRIX_WITH_EXP2D_FIXED, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @tparam  SubMatrixRowValue   Value of sub matrix row
        /// @tparam  SubMatrixColValue   Value of sub matrix column
        /// @tparam  ValueType           Type of value
        /// @tparam  OperatorType        Type of operator
        /// @tparam  RowValue            Value of row
        /// @tparam  ColValue            Value of column
        /// @param   f_src_r             Object of TExp2D
        /// @param   f_row0              Number of rows
        /// @param   f_col0              Number of columns
        /// @return  Returns             2D Expression.
        /// @author  jat2hi
        /// $Source: vfc_linalg_ops2d_mn.hpp $
        //---------------------------------------------------------------------
        template <vfc::int32_t SubMatrixRowValue, vfc::int32_t SubMatrixColValue,
            class ValueType, class OperatorType, vfc::int32_t RowValue,
                vfc::int32_t ColValue>
        const
        intern::TExp2D<ValueType,
            intern::TExp2DSubMatrixOp<ValueType,
                intern::TExp2D<ValueType, OperatorType,
                    TStaticRectangle<RowValue, ColValue> >,
                TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >,
            TStaticRectangle<SubMatrixRowValue, SubMatrixColValue> >
        submatrix(const intern::TExp2D<ValueType, OperatorType,
            TStaticRectangle<RowValue, ColValue> >& f_src_r,
            vfc::int32_t f_row0, vfc::int32_t f_col0);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t.
        /// This overload is for non-square matrices and can be used to change matrix dimensions
        /// with a suitable choice of a rectangular matrix A.
        /// @dspec{1589}     The SW component "vfc" shall compute and return the resulting matrix of the matrix product
        ///                  formula A*B*transpose(A) where A and B are given matrices.
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @tparam  ValueType   Item type for matrix entries
        /// @tparam  DimN        Number of rows of matrix A
        /// @tparam  DimB        Number of rows and colums of matrix B and of columns of matrix A
        /// @param   f_matA      matrix A with DimN rows and DimB colums
        /// @param   f_matB      matrix B with DimB rows and colums
        /// @return  Returns     the product A*B*A^t as TMatrixMN of dimension NxN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template <typename ValueType, vfc::int32_t DimN, vfc::int32_t DimB>
        TMatrixMN<ValueType, DimN, DimN>
        multABAt(const TMatrixMN<ValueType, DimN, DimB>& f_matA,
                 const TMatrixMN<ValueType, DimB, DimB>& f_matB);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t
        /// Specialization for float32_t and DimValue == 2
        /// @dspecref{1589}
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT_FLOAT32_DIM2, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @param f_matA      matrix A
        /// @param f_matB      matrix B
        /// @param ValueType   item type for matrix entries
        /// @param DimValue    Number of rows and number columns (only square matrices)
        /// @return  Returns the product A*B*A^t as TMatrixMN
        /// @author  hrp2lr
        //---------------------------------------------------------------------
        template<>
        TMatrixMN<vfc::float32_t, 2, 2>
        multABAt(const TMatrixMN<vfc::float32_t, 2, 2>& f_matA,
                 const TMatrixMN<vfc::float32_t, 2, 2>& f_matB);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t
        /// Specialization for float32_t and DimValue == 3
        /// @dspecref{1589}
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT_FLOAT32_DIM3, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @param f_matA      matrix A
        /// @param f_matB      matrix B
        /// @param ValueType   item type for matrix entries
        /// @param DimValue    Number of rows and number columns (only square matrices)
        /// @return  Returns the product A*B*A^t as TMatrixMN
        /// @author  hrp2lr
        /// $Source: vfc_linalg_ops2d_mn.hpp $
        //---------------------------------------------------------------------
        template<>
        TMatrixMN<vfc::float32_t, 3, 3>
        multABAt(const TMatrixMN<vfc::float32_t, 3, 3>& f_matA,
                 const TMatrixMN<vfc::float32_t, 3, 3>& f_matB);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t
        /// Specialization for float32_t and DimValue == 4
        /// @dspecref{1589}
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT_FLOAT32_DIM4, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @param f_matA      matrix A
        /// @param f_matB      matrix B
        /// @param ValueType   item type for matrix entries
        /// @param DimValue    Number of rows and number columns (only square matrices)
        /// @return  Returns the product A*B*A^t as TMatrixMN
        /// @author  hrp2lr
        /// $Source: vfc_linalg_ops2d_mn.hpp $
        //---------------------------------------------------------------------
        template<>
        TMatrixMN<vfc::float32_t, 4, 4>
        multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>& f_matA,
                 const vfc::linalg::TMatrixMN<vfc::float32_t, 4, 4>& f_matB);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t
        /// Specialization for float32_t and DimValue == 6
        /// @dspecref{1589}
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT_FLOAT32_DIM6, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @param f_matA      matrix A
        /// @param f_matB      matrix B
        /// @param ValueType   item type for matrix entries
        /// @param DimValue    Number of rows and number columns (only square matrices)
        /// @return  Returns the product A*B*A^t as TMatrixMN
        /// @author  hrp2lr
        /// $Source: vfc_linalg_ops2d_mn.hpp $
        //---------------------------------------------------------------------
        template<>
        TMatrixMN<vfc::float32_t, 6, 6>
        multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>& f_matA,
                 const vfc::linalg::TMatrixMN<vfc::float32_t, 6, 6>& f_matB);

        //---------------------------------------------------------------------
        /// Combined multiplication function for two TMatrixMN instances, returning A*B*A^t
        /// Specialization for float32_t and DimValue == 8
        /// @dspecref{1589}
        /// @dsphinx{Linalg 2D operations - multABAt(), FUNC_SW_VFC_LINALG_2D_OPS_MULT_ABAT_FLOAT32_DIM8, closed, REQ_SW_VFC_2D_LINEAR_OP}
        /// @param f_matA      matrix A
        /// @param f_matB      matrix B
        /// @param ValueType   item type for matrix entries
        /// @param DimValue    Number of rows and number columns (only square matrices)
        /// @return  Returns the product A*B*A^t as TMatrixMN
        /// @author  hrp2lr
        /// $Source: vfc_linalg_ops2d_mn.hpp $
        //---------------------------------------------------------------------
        template<>
        TMatrixMN<vfc::float32_t, 8, 8>
        multABAt(const vfc::linalg::TMatrixMN<vfc::float32_t, 8, 8>& f_matA,
                 const vfc::linalg::TMatrixMN<vfc::float32_t, 8, 8>& f_matB);

        //=========================================================================
        //  DOXYGEN ADDTOGROUP vfc_group_linalg_fixed END
        //-------------------------------------------------------------------------
        /// @}
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed

#include "vfc/linalg/vfc_linalg_ops2d_mn.inl"

#endif //VFC_LINALG_OPS2D_MN_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_ops2d_mn.hpp  $
//  Revision 1.3 2008/08/29 15:05:00MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.2 2008/07/31 14:08:43IST Vinaykumar Setty (RBEI/EAE6) (vmr1kor)
//  doxy comments added ( Mantis :- 1744 )
//  Revision 1.1 2007/05/09 13:51:25IST Jaeger Thomas (AE-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================

