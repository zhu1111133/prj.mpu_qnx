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
*   Projectname: vfc/geo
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
*     $Source: vfc_vec2_ops.inl $
*     $Revision: 1.15 $
*     $Author: Zitzewitz Henning von (CR/AEM5) (ZVH2HI) $
*     $Date: 2008/10/07 14:02:21MESZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_VEC2_OPS_INL_INCLUDED
#define VFC_VEC2_OPS_INL_INCLUDED

// vfc/core includes
#include "vfc/core/vfc_algorithm.hpp"     // used for minNaNPropagate / maxNaNPropagate
#include "vfc/core/vfc_math.hpp"          // abs, sqrt
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::abs    (const TVector2<ValueType>& vec)
{
    return TVector2<ValueType>  (   abs(vec.x()),
                                    abs(vec.y())
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::min    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for min(TVector2)");
    return TVector2<ValueType>  (   vfc::min(op1.x(),op2.x()),
                                    vfc::min(op1.y(),op2.y())
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::minNaNPropagate    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidFloating<ValueType>::value, "non floating type used for minNaNPropagate(TVector2)");
    return TVector2<ValueType>  (   vfc::minNaNPropagate(op1.x(),op2.x()),
                                    vfc::minNaNPropagate(op1.y(),op2.y())
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::max    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for max(TVector2)");
    return TVector2<ValueType>  (   vfc::max(op1.x(),op2.x()),
                                    vfc::max(op1.y(),op2.y())
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::maxNaNPropagate    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidFloating<ValueType>::value, "non floating type used for maxNaNPropagate(TVector2)");
    return TVector2<ValueType>  (   vfc::maxNaNPropagate(op1.x(),op2.x()),
                                    vfc::maxNaNPropagate(op1.y(),op2.y())
                                );
}

template <class ValueType>
inline
ValueType    vfc::sum    (const TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for sum(TVector2)");
    return (vec.x()+vec.y());
}

template <class ValueType>
inline
ValueType    vfc::dot    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for dot(TVector2, TVector2)");
    return (op1.x()*op2.x() + op1.y()*op2.y());
}

template <class ValueType>
inline
ValueType    vfc::cross        (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for cross(TVector2, TVector2)");
    return (    op1.x()*op2.y()
            -   op1.y()*op2.x());
}

template <class ValueType>
inline
ValueType    vfc::norm_L1      (const TVector2<ValueType>& vec)
{
    return sum(abs(vec));
}

template <class ValueType>
inline
ValueType    vfc::norm_L2      (const TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_L2(TVector2)");
    return static_cast<ValueType>(vfc::sqrt(dot(vec,vec))); // PRQA S 3016 # Technical debt L2 id=01be08268ceba43e4fed-cb2975aa776edfe9
}

template <class ValueType>
inline
ValueType    vfc::norm_Linf    (const TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for norm_Linf(TVector2)");
    return (stlalias::max)(abs(vec.x()),abs(vec.y()));
}

template <class ValueType>
inline
ValueType    vfc::length       (const TVector2<ValueType>& vec)
{
    return norm_L2(vec);
}

template <class ValueType>
inline
vfc::TVector2<ValueType>        vfc::normalized    (const TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalized(TVector2)");
    return vec/length(vec);
}

template <class ValueType>
inline
ValueType    vfc::normalize    (TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for normalize(TVector2)");
    const ValueType len = length(vec);
    vec/=len;
    return len;
}

template <class ValueType>
inline
vfc::TRadian<ValueType>     vfc::angle    (const TVector2<ValueType>& f_op1, const TVector2<ValueType>& f_op2)
{
    static_assert(TIsValidFloatingForFunction<ValueType>::value, "invalid floating type used for angle(TVector2,TVector2)");

    const ValueType num     = static_cast<ValueType>(dot(f_op1,f_op2));
    const ValueType denom   = vfc::sqrt(dot(f_op1,f_op1) * dot(f_op2,f_op2) );

    VFC_REQUIRE( notZero(denom) );
    VFC_REQUIRE( denom >= vfc::abs(num) );

    return vfc::acos<TRadian>(num/denom);
}

#ifdef VFC_ENABLE_QM_MATH
template <class ValueType>
inline
vfc::TRadian<ValueType>      vfc::only_qm::angle(const TVector2<ValueType>& f_op1, const TVector2<ValueType>& f_op2)
{
    const ValueType num = static_cast<ValueType>(dot(f_op1, f_op2));
    const ValueType denom = vfc::sqrt(dot(f_op1, f_op1) * dot(f_op2, f_op2));

    VFC_REQUIRE(notZero(denom));
    VFC_REQUIRE(denom >= vfc::abs(num));

    return vfc::only_qm::acos<TRadian, ValueType>(num / denom);
}
#endif

template <class ValueType>
inline
ValueType    vfc::area    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2)
{
    return cross(op1,op2);
}

template <class ValueType>
inline
vfc::TVector2<ValueType>    vfc::operator-    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2) // PRQA S 4222 # Technical debt L2 id=01be67a8cc60392d45f3-bf50551462aa29c7
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TVector2,TVector2)");
    return TVector2<ValueType>  (   op1.x()-op2.x(),
                                    op1.y()-op2.y()
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>    vfc::operator+    (const TVector2<ValueType>& op1, const TVector2<ValueType>& op2) // PRQA S 4222 # Technical debt L2 id=01be53ef06ef0968425f-19d1d2ff512a303f
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator+(TVector2,TVector2)");
    return TVector2<ValueType>  (   op1.x()+op2.x(),
                                    op1.y()+op2.y()
                                );
}

template <class ValueType>
inline
vfc::TVector2<ValueType>    vfc::operator-    (const TVector2<ValueType>& vec)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for operator-(TVector2)");
    return TVector2<ValueType>  (   -vec.x(),
                                    -vec.y()
                                );
}

#endif //VFC_VEC2_OPS_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_vec2_ops.inl  $
Revision 1.15 2008/10/07 14:02:21MESZ Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- rewrote vfc::angle() function (mantis 2369)
Revision 1.14 2008/07/11 10:52:27CEST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- Removed paranthesis added by mistake (mantis2168)
Revision 1.13 2008/07/10 17:37:20IST Dilip Krishna (RBEI/EAE6) (dkn2kor)
- fixed min/max errors due to macro definitions of min & max (mantis2168)
Revision 1.12 2007/03/29 19:04:41IST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced ::std with stlalias (mantis1534)
Revision 1.11 2007/03/16 11:35:08CET Muehlmann Karsten (AE-DA/ESA3) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.10 2006/11/16 14:41:19CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.9 2006/03/03 10:39:37CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added missing <algorithm> include (mantis1015)
Revision 1.8 2006/01/26 12:38:13CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-fixed bug in normalized() function (mantis:967)
Revision 1.7 2005/12/19 15:38:55CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-normalize() returns old length again
Revision 1.6 2005/12/19 15:21:15CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-renamed as_normalized() to normalized()
Revision 1.5 2005/12/07 16:11:48CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-restructuring
Revision 1.4 2005/11/30 16:18:16CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-fixed l2 norm calculation
Revision 1.3 2005/11/30 09:59:49CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-more ops
Revision 1.2 2005/11/08 12:19:42CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-update
********************************************************************/
