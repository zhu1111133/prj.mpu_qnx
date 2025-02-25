/********************************************************************
* C O P Y R I G H T
*--------------------------------------------------------------------
* Copyright (c) 2005 by Robert Bosch GmbH. All rights reserved.
*
* This file is property of Robert Bosch GmbH. Any unauthorised copy,
* use or distribution is an offensive act against international law
* and may me prosecuted under federal law. Its content is company
* confidential.
*--------------------------------------------------------------------
* D E S C R I P T I O N
*--------------------------------------------------------------------
*   Projectname: ..\..\..\..\vfc\dummy\win32\vc_71\vfc_dummy
*      Synopsis:
* Target system:
*      Compiler: VS7.1
*--------------------------------------------------------------------
* N O T E S
*--------------------------------------------------------------------
* Notes:
*--------------------------------------------------------------------
* I N I T I A L   A U T H O R   I D E N T I T Y
*--------------------------------------------------------------------
*       Name:
* Department:
*--------------------------------------------------------------------
* R E V I S I O N   I N F O R M A T I O N
*------------------------------------------------------------------*/
/*!   \file
*     \par Revision History
*     $Source: vfc_mat2_ops.hpp $
*     $Revision: 1.5 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:41:04MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MAT2_OPS_HPP_INCLUDED
#define VFC_MAT2_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_vec2.hpp"
#include "vfc/geo/vfc_mat2.hpp"

namespace vfc
{    // namespace vfc opened

    //-----------------------------------------------------------------------------
    /// @dspec{896}         The SW component "vfc" shall calculate and return the determinant of a
    ///                     given 2-dim matrix.
    /// @dsphinx{TMatrix2 operations - det(), FUNC_SW_VFC_MATRIX2_OPS_DETERMINANT, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param mat          TMatrix2 that serves as the source for calculating the determinant
    /// @return             Returns the determinant of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                det            (const TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{897}         The SW component "vfc" shall calculate and return the trace of a given
    ///                     2-dim matrix.
    /// @dsphinx{TMatrix2 - trace(), FUNC_SW_VFC_MATRIX2_OPS_TRACE, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param mat          TMatrix2 that serves as the source for calculating the trace
    /// @return             Returns trace of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                trace        (const TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{898}         The SW component "vfc" shall calculate and return the inverse 2-dim matrix
    ///                     of a given 2-dim matrix.
    /// @dsphinx{TMatrix2 - inverse(), FUNC_SW_VFC_MATRIX2_OPS_INVERSE, closed, REQ_SW_VFC_2D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param mat          TMatrix2 that serves as the source for calculating the inverse
    /// @return             Returns inverse of specified matrix.
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      inverse        (const TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{899}         The SW component "vfc" shall calculate and return a transposed 2-dim
    ///                     matrix of a given 2-dim matrix.
    /// @dsphinx{TMatrix2 - transpose(), FUNC_SW_VFC_MATRIX2_OPS_TRANSPOSE, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param mat          TMatrix2 that serves as the source for calculating the transpose
    /// @return             Returns specified matrix transposed.
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      transpose    (const TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{900}     The SW component "vfc" shall set all entries of a given 2-dim matrix
    ///                 to the corresponding entries of the 2-dim matrix that represents the
    ///                 identity mapping.
    /// sets specified matrix to identity.
    /// @dsphinx{TMatrix2 - identity(), FUNC_SW_VFC_MATRIX2_OPS_IDENTITY, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param[out] mat     TMatrix2 that serves as the destination for identity
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void                identity    (TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// unary minus operator.
    /// @dspec{901}         The SW component "vfc" shall return a 2-dim matrix that is the
    ///                     componentwise negation of a given 2-dim matrix.
    /// @dsphinx{TMatrix2 - unary negation operator, FUNC_SW_VFC_MATRIX2_OPS_UNARY_NEGATION_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param mat          TMatrix2 that serves as the source of componentwise negation
    /// @return             The componentwise negation of specified matrix
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      operator-    (const TMatrix2<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{902}         The SW component "vfc" shall multiply two given 2-dim matrices using the
    ///                     matrix product and return the resulting 2-dim matrix.
    /// @dsphinx{TMatrix2 - multiplication operator, FUNC_SW_VFC_MATRIX2_OPS_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param op1          TMatrix2 that serves as first matrix of componentwise addition
    /// @param op2          TMatrix2 that serves as second matrix of componentwise addition
    /// @return             Returns matrix*matrix product.
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      operator*    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2);

    //-----------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{903}         The SW component "vfc" shall add two given 2-dim matrices componentwise
    ///                     and return the resulting 2-dim matrix.
    /// @dsphinx{TMatrix2 - addition operator, FUNC_SW_VFC_MATRIX2_OPS_ADDITION_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param op1          TMatrix2 that serves as first matrix of componentwise addition
    /// @param op2          TMatrix2 that serves as second matrix of componentwise addition
    /// @return             Componentwise addition of the specified matrices
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      operator+    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2);

    //-----------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{904}         The SW component "vfc" shall subtract the second given 2-dim matrix
    ///                     componentwise from the first given 2-dim matrix and return the resulting
    ///                     2-dim matrix.
    /// @dsphinx{TMatrix2 - subtraction operator, FUNC_SW_VFC_MATRIX2_OPS_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_2D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix2 holds
    /// @param op1          TMatrix2 that serves as first matrix of componentwise substraction
    /// @param op2          TMatrix2 that serves as second matrix of componentwise substraction
    /// @return             Componentwise substraction of the specified matrices
    /// @author             zvh2hi
    /// @sa                 TMatrix2
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix2<ValueType>      operator-    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2);

}    // namespace vfc closed

#include "vfc/geo/vfc_mat2_ops.inl"

#endif //VFC_MAT2_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat2_ops.hpp  $
Revision 1.5 2007/07/23 09:41:04MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping
Revision 1.4 2006/11/16 14:41:18CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2005/12/07 16:08:51CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added scalar-mat functions as friend
Revision 1.2 2005/11/30 09:59:49CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
********************************************************************/
