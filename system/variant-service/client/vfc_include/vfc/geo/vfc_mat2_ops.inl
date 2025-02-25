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
*     $Source: vfc_mat2_ops.inl $
*     $Revision: 1.7 $
*     $Author: Muehlmann Karsten (CC/EYN2) (muk2lr) $
*     $Date: 2007/03/16 11:35:08MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_MAT2_OPS_INL_INCLUDED
#define VFC_MAT2_OPS_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
inline
ValueType    vfc::det    (const TMatrix2<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for det(TMatrix2)");
    return    ( mat(0,0)*mat(1,1) - mat(1,0)*mat(0,1) );
}

template <class ValueType>
inline
ValueType    vfc::trace    (const TMatrix2<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for trace(TMatrix2)");
    return    ( mat(0,0) + mat(1,1) );
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>    vfc::inverse (const TMatrix2<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for inverse(TMatrix2)");
    // only support inverse for floating types
    VFC_STATIC_ASSERT(vfc::TIsFloating<ValueType>::value);

    const    ValueType   d    = det(mat);

    VFC_REQUIRE2(!isZero(d), "TMatrix2<ValueType> is singular");

    const    ValueType    oneOverDet = static_cast<ValueType>(1)/d;

    return TMatrix2<ValueType>   (   oneOverDet*mat(1,1), -oneOverDet*mat(0,1),
                                -oneOverDet*mat(1,0),  oneOverDet*mat(0,0)
                            );
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>    vfc::transpose (const TMatrix2<ValueType>& mat)
{
    return TMatrix2<ValueType>   (   mat(0,0), mat(1,0),
                                mat(0,1), mat(1,1)
                            );

}

template <class ValueType>
inline
void    vfc::identity (TMatrix2<ValueType>& mat)
{
    mat.set (   static_cast<ValueType>(1), static_cast<ValueType>(0),
                static_cast<ValueType>(0), static_cast<ValueType>(1)
            );
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>        vfc::operator-    (const TMatrix2<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrix2)");
    return TMatrix2<ValueType>   (   -mat(0,0), -mat(0,1),
                                -mat(1,0), -mat(1,1)
                            );
}

// binary

template <class ValueType>
inline
vfc::TMatrix2<ValueType>        vfc::operator*    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2) // PRQA S 4222 # Technical debt L2 id=01be4d04191cf0e642ab-4f15645530413ebd // PRQA S 2755 # Technical debt L6 id=01be99c0b3808a1b4aa3-1c903da85aee31be
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator*(TMatrix2,TMatrix2)");
    return TMatrix2<ValueType>   (   op1(0,0)*op2(0,0) + op1(0,1)*op2(1,0), op1(0,0)*op2(0,1) + op1(0,1)*op2(1,1),
                                op1(1,0)*op2(0,0) + op1(1,1)*op2(1,0), op1(1,0)*op2(0,1) + op1(1,1)*op2(1,1)
                            );
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>        vfc::operator+    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2) // PRQA S 4222 # Technical debt L2 id=01be68f853905bb046c8-633383e2f18578fd
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TMatrix2,TMatrix2)");
    return TMatrix2<ValueType>   (   op1(0,0) + op2(0,0), op1(0,1) + op2(0,1),
                                op1(1,0) + op2(1,0), op1(1,1) + op2(1,1)
                            );
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>        vfc::operator-    (const TMatrix2<ValueType>& op1, const TMatrix2<ValueType>& op2) // PRQA S 4222 # Technical debt L2 id=01be5597e4a93a3f4154-e5a2b7274383bbb9
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TMatrix2,TMatrix2)");
    return TMatrix2<ValueType>   (   op1(0,0) - op2(0,0), op1(0,1) - op2(0,1),
                                op1(1,0) - op2(1,0), op1(1,1) - op2(1,1)
                            );
}

#endif //VFC_MAT2_OPS_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat2_ops.inl  $
Revision 1.7 2007/03/16 11:35:08MEZ Muehlmann Karsten (CC/EYN2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.6 2006/11/16 14:41:07CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.5 2006/07/03 18:43:06CEST Muehlmann Karsten (AE-DA/ESA3) (muk2lr)
allow inverse only for floating point types (mantis1110)
Revision 1.4 2006/01/26 12:41:37CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added missing comma in operator-() (mantis:975)
Revision 1.3 2005/12/07 16:08:54CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added scalar-mat functions as friend
Revision 1.2 2005/11/30 09:59:50CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
Revision 1.1 2005/11/16 17:45:15CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
Initial revision
Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/geo/geo.pj
********************************************************************/
