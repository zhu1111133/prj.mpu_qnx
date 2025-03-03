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
*     $Source: vfc_matvec4_ops.hpp $
*     $Revision: 1.3 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:46:11MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MATVEC4_OPS_HPP_INCLUDED
#define VFC_MATVEC4_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_vec3.hpp"
#include "vfc/geo/vfc_vec4.hpp"
#include "vfc/geo/vfc_mat4.hpp"

namespace vfc
{    // namespace vfc opened

    //=============================================================================
    /// @defgroup vfc_group_geo_matvec4_ops
    /// Functions related to 4D geo matrix-vector operations such as multiplication operator or dyadic product
    //=============================================================================

    //-----------------------------------------------------------------------------
    /// calculates the dyadic product of specified 4-dim vectors.
    /// @dspec{945}         The SW component "vfc" shall calculate and return the 4-dim vector
    ///                     that results from the multiplication of a given 4-dim matrix with
    ///                     a given 4-dim vector.
    /// @dsphinx{4D Matrix-Vector Operations - dyad(), FUNC_SW_VFC_MATRIX_VECTOR_OPS_4D_DYAD, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TVectors4 holds
    /// @param f_a_vec4     TVector4 that serves as the source for calculating the TMatrix4
    /// @param f_b_vec4     TVector4 that serves as the source for calculating the TMatrix4
    /// @return             Returns the dyadic product of two specified 4-dim vectors
    /// @author             zvh2hi
    /// @sa                 TVector4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix4<ValueType>        dyad        (const TVector4<ValueType>& f_a_vec4, const TVector4<ValueType>& f_b_vec4);

    //-----------------------------------------------------------------------------
    /// @dspec{946}         The SW component "vfc" shall calculate the multiplication of a given
    ///                     4-dim matrix with a given 3-dim vector which is extended to a 4-dim
    ///                     vector with homogenous component w=1 and divide each entry of the resulting
    ///                     4-dim vector by its w-component and return the first 3 entries of this 4-dim
    ///                     vector as a 3-dim vector.
    /// @dsphinx{4D Matrix-Vector Operations - multiplication operator, FUNC_SW_VFC_MATRIX_VECTOR_OPS_4D_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TMatrix4 and TVector4 holds
    /// @param f_mat4       TMatrix4 that serves as source matrix for matrix*vector
    /// @param f_vec4       TVector4 that serves as source vector for matrix*vector
    /// @return             Returns matrix*vector product.
    /// @author             zvh2hi
    /// @sa                 TVector4
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TVector4<ValueType>        operator*    (const TMatrix4<ValueType>& f_mat4, const TVector4<ValueType>& f_vec4);

    //-----------------------------------------------------------------------------
    /// @dspecref{946}
    /// @dsphinx{4D Matrix- 3D Vector Operations - multiplication operator, FUNC_SW_VFC_MATRIX_VECTOR_OPS_4D_MAT_3D_VEC_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_MATRIX_VECTOR, REQ_SW_VFC_SECURITY_TESTS}
    /// @tparam ValueType   The type of the data the source TMatrix4 and TVector3 holds
    /// @param f_mat4       TMatrix4 that serves as source matrix for matrix*vector
    /// @param f_vec3       TVector3 that serves as source vector for matrix*vector
    /// @return             Returns matrix*vector product, augments 3-dim vector with homogeneous
    ///                     component w=1.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>        operator*    (const TMatrix4<ValueType>& f_mat4, const TVector3<ValueType>& f_vec3);


}    // namespace vfc closed

#include "vfc/geo/vfc_matvec4_ops.inl"

#endif //VFC_MATVEC4_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_matvec4_ops.hpp  $
Revision 1.3 2007/07/23 09:46:11MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.2 2006/11/16 14:41:13CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
********************************************************************/
