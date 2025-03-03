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
*     $Source: vfc_mat4_ops.hpp $
*     $Revision: 1.6 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:43:07MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MAT4_OPS_HPP_INCLUDED
#define VFC_MAT4_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_mat4.hpp"

namespace vfc
{    // namespace vfc opened

    //-----------------------------------------------------------------------------
    /// @dspec{932}         The SW component "vfc" shall calculate and return the determinant of
    ///                     a given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - det(), FUNC_SW_VFC_MATRIX4_OPS_DETERMINANT, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for calculating the determinant
    /// @return             Returns the determinant of specified matrix.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                det            (const TMatrix4<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{933}         The SW component "vfc" shall calculate and return the trace of a
    ///                     given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - trace(), FUNC_SW_VFC_MATRIX4_OPS_TRACE, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for calculating the trace
    /// @return             Returns trace of specified matrix.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    ValueType                trace        (const TMatrix4<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{934}         The SW component "vfc" shall calculate and return the inverse
    ///                     4-dim matrix of a given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - inverse(), FUNC_SW_VFC_MATRIX4_OPS_INVERSE, closed, REQ_SW_VFC_4D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for calculating the inverse
    /// @return             Returns inverse of specified matrix.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      inverse        (const TMatrix4<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// @dspec{935}         The SW component "vfc" shall calculate and return a transposed 4-dim
    ///                     matrix of a given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - transpose(), FUNC_SW_VFC_MATRIX4_OPS_TRANSPOSE, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for calculating the transpose
    /// @return             Returns specified matrix transposed.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      transpose    (const TMatrix4<ValueType>& mat);

    //-----------------------------------------------------------------------------
    /// sets specified matrix to identity.
    /// @dspec{1865}        The SW component "vfc" shall set all entries of a given 4-dim matrix
    ///                     to the corresponding entries of the 4-dim matrix that represents the
    ///                     identity mapping.
    /// @dsphinx{TMatrix4 operations - identity(), FUNC_SW_VFC_MATRIX4_OPS_IDENTITY, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param[out] f_mat   TMatrix4 that serves as the destination for identity
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    void                identity    (TMatrix4<ValueType>& mat);

    // unary
    //-----------------------------------------------------------------------------
    /// unary minus operator.
    /// @dspec{936}         The SW component "vfc" shall return a 4-dim matrix that is the
    ///                     component-wise negation of a given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - unary negation operator, FUNC_SW_VFC_MATRIX4_OPS_UNARY_NEGATION_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source of component-wise negation
    /// @return             The component-wise negation of specified matrix
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      operator-    (const TMatrix4<ValueType>& mat);

    // binary

    //-----------------------------------------------------------------------------
    /// @dspec{940}         The SW component "vfc" shall return a 4-dim matrix where each entry
    ///                     is the product of a given scalar value and the corresponding entry of
    ///                     a given 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - mul_scalar(), FUNC_SW_VFC_MATRIX4_OPS_MULTIPLICATION_SCALAR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for matrix multiplication
    /// @param fac          ValueType type value that serves as factor for matrix multiplication
    /// @return             Returns specified matrix multiplied by specified scalar.
    /// @author             zvh2hi
    /// @sa        Matrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      mul_scalar    (const TMatrix4<ValueType>& mat, const ValueType& fac);

    //-----------------------------------------------------------------------------
    /// @dspec{941}         The SW component "vfc" shall return a 4-dim matrix where each entry
    ///                     is taken from the corresponding entry of a given 4-dim matrix and divided
    ///                     by a given scalar value.
    /// @dsphinx{TMatrix4 operations - div_scalar(), FUNC_SW_VFC_MATRIX4_OPS_DIVISION_SCALAR, closed, REQ_SW_VFC_4D_MATRIX, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_mat        TMatrix4 that serves as the source for matrix division
    /// @param fac          ValueType type value that serves as factor for matrix division
    /// @return             Returns specified matrix divided by specified scalar.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      div_scalar    (const TMatrix4<ValueType>& mat, const ValueType& fac);

    //-----------------------------------------------------------------------------
    /// @dspec{937}         The SW component "vfc" shall multiply two given 4-dim matrices
    ///                     using the matrix product and return the resulting 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - multiplication operator, FUNC_SW_VFC_MATRIX4_OPS_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_op1        TMatrix4 that serves as first matrix of componentwise addition
    /// @param f_op2        TMatrix4 that serves as second matrix of componentwise addition
    /// @return             Returns matrix*matrix product.
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      operator*    (const TMatrix4<ValueType>& op1, const TMatrix4<ValueType>& op2);

    //-----------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{938}         The SW component "vfc" shall add two given 4-dim matrices componentwise
    ///                     and return the resulting 4-dim matrix.
    /// @dsphinx{TMatrix4 operations - addition operator, FUNC_SW_VFC_MATRIX4_OPS_ADDITION_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_op1        TMatrix4 that serves as first matrix of componentwise addition
    /// @param f_op2        TMatrix4 that serves as second matrix of componentwise addition
    /// @return             Componentwise addition of the specified matrices
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      operator+    (const TMatrix4<ValueType>& op1, const TMatrix4<ValueType>& op2);

    //-----------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{939}         The SW component "vfc" shall subtract the second given 4-dim matrix
    ///                     componentwise from the first given 4-dim matrix  and return the resulting
    ///                     4-dim matrix.
    /// @dsphinx{TMatrix4 operations - subtraction operator, FUNC_SW_VFC_MATRIX4_OPS_SUBTRACTION_OPERATOR, closed, REQ_SW_VFC_4D_MATRIX}
    /// @tparam ValueType   The type of the data the source TMatrix4 holds
    /// @param f_op1        TMatrix4 that serves as first matrix of componentwise substraction
    /// @param f_op2        TMatrix4 that serves as second matrix of componentwise substraction
    /// @return             Componentwise substraction of the specified matrices
    /// @author             zvh2hi
    /// @sa        TMatrix4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>      operator-    (const TMatrix4<ValueType>& op1, const TMatrix4<ValueType>& op2);

}    // namespace vfc closed

#include "vfc/geo/vfc_mat4_ops.inl"



#endif //VFC_MAT4_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat4_ops.hpp  $
Revision 1.6 2007/07/23 09:43:07MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.5 2006/11/16 14:41:18CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.4 2005/12/07 16:11:46CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-restructuring
Revision 1.3 2005/11/30 11:09:45CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added mat4*vec3
Revision 1.2 2005/11/30 09:59:48CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
********************************************************************/
