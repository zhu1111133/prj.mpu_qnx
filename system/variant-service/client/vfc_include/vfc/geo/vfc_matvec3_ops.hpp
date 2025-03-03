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
*     $Source: vfc_matvec3_ops.hpp $
*     $Revision: 1.5 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (zvh2hi) $
*     $Date: 2007/07/23 09:45:51MESZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MATVEC3_OPS_HPP_INCLUDED
#define VFC_MATVEC3_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_vec3.hpp"
#include "vfc/geo/vfc_mat3.hpp"

namespace vfc
{    // namespace vfc opened

    //=============================================================================
    /// @defgroup vfc_group_geo_matvec3_ops
    /// Functions related to 3D geo matrix-vector operations such as multiplication operator or dyadic product
    //=============================================================================

    //-----------------------------------------------------------------------------
    /// calculates the dyadic product of specified 3-dim vectors.
    /// @dspec{942}         The SW component "vfc" shall calculate and return the 3-dim matrix
    ///                     which is the dyadic product of two given 3-dim vectors.
    /// @dsphinx{3D Matrix-Vector Operations - dyad(), FUNC_SW_VFC_MATRIX_VECTOR_OPS_3D_DYAD, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TVectors3 holds
    /// @param f_a_vec3     TVector3 that serves as the source for calculating the TMatrix3
    /// @param f_b_vec3     TVector3 that serves as the source for calculating the TMatrix3
    /// @return             Returns the dyadic product of two specified 3-dim vectors
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TMatrix3<ValueType>      dyad        (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3);

    //-----------------------------------------------------------------------------
    /// @dspec{943}         The SW component "vfc" shall calculate and return the 3-dim vector
    ///                     that results from the multiplication of a given 3-dim matrix with a
    ///                     given 3-dim vector.
    /// @dsphinx{3D Matrix-Vector Operations - multiplication operator, FUNC_SW_VFC_MATRIX_VECTOR_OPS_3D_MULTIPLICATION_OPERATOR, closed, REQ_SW_VFC_MATRIX_VECTOR}
    /// @tparam ValueType   The type of the data the source TMatrix3 and TVector3 holds
    /// @param f_mat3       TMatrix3 that serves as source matrix for matrix*vector
    /// @param f_vec3       TVector3 that serves as source vector for matrix*vector
    /// @return             Returns matrix*vector product.
    /// @author             zvh2hi
    /// @sa                 TVector3
    //-----------------------------------------------------------------------------
    template <class ValueType>
    TVector3<ValueType>      operator*    (const TMatrix3<ValueType>& f_mat3, const TVector3<ValueType>& f_vec3);

}    // namespace vfc closed

#include "vfc/geo/vfc_matvec3_ops.inl"

#endif //VFC_MATVEC3_OPS_HPP_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_matvec3_ops.hpp  $
Revision 1.5 2007/07/23 09:45:51MESZ Zitzewitz Henning von (CR/AEM5) (zvh2hi)
- doxygen grouping (mantis1744)
Revision 1.4 2006/11/16 14:41:07CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/08/08 16:07:31CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
-undone last revision (1.2) changes, functionality is already in vfc_mat3_ops implemented
Revision 1.2 2006/07/31 15:21:50CEST EXTERNAL Schick Friedrich (Werkstudent; AE-DA/ESA3) (SF71LR)
Added missing function setAVector getAVector (taken from BTC_RotMatrix)
Revision 1.1 2005/12/07 16:13:19CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
Initial revision
Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/geo/geo.pj
********************************************************************/
