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
*     $Source: vfc_matvec3_ops.inl $
*     $Revision: 1.4 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (ZVH2HI) $
*     $Date: 2006/11/16 14:41:11MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MATVEC3_OPS_INL_INCLUDED
#define VFC_MATVEC3_OPS_INL_INCLUDED

#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
inline
vfc::TMatrix3<ValueType>    vfc::dyad        (const TVector3<ValueType>& f_a_vec3, const TVector3<ValueType>& f_b_vec3)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TVector3,TVector3)");
    return TMatrix3<ValueType>  (   f_a_vec3.x()*f_b_vec3.x(), f_a_vec3.x()*f_b_vec3.y(), f_a_vec3.x()*f_b_vec3.z(),
                                    f_a_vec3.y()*f_b_vec3.x(), f_a_vec3.y()*f_b_vec3.y(), f_a_vec3.y()*f_b_vec3.z(),
                                    f_a_vec3.z()*f_b_vec3.x(), f_a_vec3.z()*f_b_vec3.y(), f_a_vec3.z()*f_b_vec3.z()
                                );

}


template <class ValueType>
inline
vfc::TVector3<ValueType>    vfc::operator*    (const TMatrix3<ValueType>& f_mat3, const TVector3<ValueType>& f_vec3) // PRQA S 4222 # Technical debt L2 id=01be23a95796748d4770-37486b13f32f92c5 // PRQA S 2755 # Technical debt L6 id=01beac6a97d01bfd4e22-ad19b6aac6c89080
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrix3,TVector3)");
    return TVector3<ValueType>  (   f_mat3(0,0)*f_vec3.x() + f_mat3(0,1)*f_vec3.y() + f_mat3(0,2)*f_vec3.z(),
                                    f_mat3(1,0)*f_vec3.x() + f_mat3(1,1)*f_vec3.y() + f_mat3(1,2)*f_vec3.z(),
                                    f_mat3(2,0)*f_vec3.x() + f_mat3(2,1)*f_vec3.y() + f_mat3(2,2)*f_vec3.z()
                                );
}

#endif //VFC_MATVEC3_OPS_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_matvec3_ops.inl  $
Revision 1.4 2006/11/16 14:41:11MEZ Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/08/08 16:07:31CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
-undone last revision (1.2) changes, functionality is already in vfc_mat3_ops implemented
Revision 1.2 2006/07/31 15:21:51CEST EXTERNAL Schick Friedrich (Werkstudent; AE-DA/ESA3) (SF71LR)
Added missing function setAVector getAVector (taken from BTC_RotMatrix)
Revision 1.1 2005/12/07 16:13:19CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
Initial revision
Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/geo/geo.pj
********************************************************************/
