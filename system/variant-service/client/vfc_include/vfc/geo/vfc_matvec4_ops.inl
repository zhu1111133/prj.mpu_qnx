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
*     $Source: vfc_matvec4_ops.inl $
*     $Revision: 1.3 $
*     $Author: Muehlmann Karsten (CC/EYN2) (muk2lr) $
*     $Date: 2007/03/16 11:35:07MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MATVEC4_OPS_INL_INCLUDED
#define VFC_MATVEC4_OPS_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
inline
vfc::TMatrix4<ValueType>    vfc::dyad        (const TVector4<ValueType>& f_a_vec4, const TVector4<ValueType>& f_b_vec4) // PRQA S 2755 # Technical debt L6 id=01be8d94c49874794f83-706ff0f7a475a588
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dyad(TVector4,TVector4)");
    return TMatrix4<ValueType>  (   f_a_vec4.x()*f_b_vec4.x(), f_a_vec4.x()*f_b_vec4.y(),
                                    f_a_vec4.x()*f_b_vec4.z(), f_a_vec4.x()*f_b_vec4.w(),
                                    f_a_vec4.y()*f_b_vec4.x(), f_a_vec4.y()*f_b_vec4.y(),
                                    f_a_vec4.y()*f_b_vec4.z(), f_a_vec4.y()*f_b_vec4.w(),
                                    f_a_vec4.z()*f_b_vec4.x(), f_a_vec4.z()*f_b_vec4.y(),
                                    f_a_vec4.z()*f_b_vec4.z(), f_a_vec4.z()*f_b_vec4.w(),
                                    f_a_vec4.w()*f_b_vec4.x(), f_a_vec4.w()*f_b_vec4.y(),
                                    f_a_vec4.w()*f_b_vec4.z(), f_a_vec4.w()*f_b_vec4.w()
                                );

}


template <class ValueType>
inline
vfc::TVector4<ValueType>    vfc::operator*    (const TMatrix4<ValueType>& f_mat4, const TVector4<ValueType>& f_vec4) // PRQA S 4222 # Technical debt L2 id=01be149acee6fd7845e1-a1972d7135e627fb // PRQA S 2755 # Technical debt L6 id=01be7083a1406c25465d-57af199cf4b3645f
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrix4,TVector4)");
    return TVector4<ValueType>  (   f_mat4(0,0)*f_vec4.x() + f_mat4(0,1)*f_vec4.y() + f_mat4(0,2)*f_vec4.z() + f_mat4(0,3)*f_vec4.w(),
                                    f_mat4(1,0)*f_vec4.x() + f_mat4(1,1)*f_vec4.y() + f_mat4(1,2)*f_vec4.z() + f_mat4(1,3)*f_vec4.w(),
                                    f_mat4(2,0)*f_vec4.x() + f_mat4(2,1)*f_vec4.y() + f_mat4(2,2)*f_vec4.z() + f_mat4(2,3)*f_vec4.w(),
                                    f_mat4(3,0)*f_vec4.x() + f_mat4(3,1)*f_vec4.y() + f_mat4(3,2)*f_vec4.z() + f_mat4(3,3)*f_vec4.w()
                                );
}

template <class ValueType>
inline
vfc::TVector3<ValueType>    vfc::operator*    (const TMatrix4<ValueType>& f_mat4, const TVector3<ValueType>& f_vec3) // PRQA S 4222 # Technical debt L2 id=01beaf43757f64604788-29207fd1a0fc5cb9 // PRQA S 2755 # Technical debt L6 id=01be90e917d451c84843-a7706d8d82097ea6
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrix4,TVector3)");
    const ValueType  denom = f_mat4(3,0)*f_vec3.x()+f_mat4(3,1)*f_vec3.y()+f_mat4(3,2)*f_vec3.z()+f_mat4(3,3);

    VFC_REQUIRE2( !isZero(denom), "Division by zero");

    const ValueType    fac = static_cast<ValueType>(1)/denom;

    return TVector3<ValueType>  (   fac*(f_mat4(0,0)*f_vec3.x() + f_mat4(0,1)*f_vec3.y() + f_mat4(0,2)*f_vec3.z() + f_mat4(0,3)),
                                    fac*(f_mat4(1,0)*f_vec3.x() + f_mat4(1,1)*f_vec3.y() + f_mat4(1,2)*f_vec3.z() + f_mat4(1,3)),
                                    fac*(f_mat4(2,0)*f_vec3.x() + f_mat4(2,1)*f_vec3.y() + f_mat4(2,2)*f_vec3.z() + f_mat4(2,3))
                                );
}

#endif //VFC_MATVEC4_OPS_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_matvec4_ops.inl  $
Revision 1.3 2007/03/16 11:35:07MEZ Muehlmann Karsten (CC/EYN2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.2 2006/11/16 14:41:19CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
********************************************************************/
