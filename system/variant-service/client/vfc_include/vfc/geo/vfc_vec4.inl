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
*     $Source: vfc_vec4.inl $
*     $Revision: 1.6 $
*     $Author: Muehlmann Karsten (CC/EYN2) (muk2lr) $
*     $Date: 2007/03/16 11:35:08MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_VEC4_INL_INCLUDED
#define VFC_VEC4_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>    template <class SourceType>
inline
vfc::TVector4<ValueType>::TVector4    (const TVector4<SourceType>& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4(TVector4)");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TVector4(TVector4)");

    set (   static_cast<ValueType>(rhs.x()),
            static_cast<ValueType>(rhs.y()),
            static_cast<ValueType>(rhs.z()),
            static_cast<ValueType>(rhs.w())
        );
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::operator*= (const ValueType& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4::operator*=(ValueType)");
    m_data[0] *= rhs;
    m_data[1] *= rhs;
    m_data[2] *= rhs;
    m_data[3] *= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::divide_assign(const ValueType& rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4::divide_assign(ValueType)");
    const ValueType fac = static_cast<ValueType>(1)/rhs;

    return this->operator*=(fac);
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::divide_assign (const ValueType& rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4::divide_assign(ValueType)");
    m_data[0] /= rhs;
    m_data[1] /= rhs;
    m_data[2] /= rhs;
    m_data[3] /= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::operator/= (const ValueType& rhs)
{
    VFC_REQUIRE2(!isZero(rhs), "Division by zero");

    return divide_assign( rhs, typename TInt2Boolean<TIsFloating<ValueType>::value>::type());
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::operator+= (const TVector4<ValueType>& rhs)  // PRQA S 2637 # Technical debt L4 id=01be9c8144b8eb424b3a-3b3749f589cbb40b
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4::operator+=(ValueType)");
    m_data[0] += rhs.m_data[0];
    m_data[1] += rhs.m_data[1];
    m_data[2] += rhs.m_data[2];
    m_data[3] += rhs.m_data[3];

    return *this;
}

template <class ValueType>
inline
vfc::TVector4<ValueType>&    vfc::TVector4<ValueType>::operator-= (const TVector4<ValueType>& rhs) // PRQA S 2637 # Technical debt L4 id=01bec1f5b28f0e674007-8f891f894a8f0f82
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector4::operator-=(ValueType)");
    m_data[0] -= rhs.m_data[0];
    m_data[1] -= rhs.m_data[1];
    m_data[2] -= rhs.m_data[2];
    m_data[3] -= rhs.m_data[3];

    return *this;
}

template <class ValueType>
inline
void    vfc::TVector4<ValueType>::set    (const ValueType& val1, const ValueType& val2, const ValueType& val3, const ValueType& val4)
{
    m_data[0] = val1;
    m_data[1] = val2;
    m_data[2] = val3;
    m_data[3] = val4;
}

template <class ValueType>
inline
void    vfc::TVector4<ValueType>::set    (const ValueType& val)
{
    m_data[0] = val;
    m_data[1] = val;
    m_data[2] = val;
    m_data[3] = val;
}

template <class ValueType>
inline
const    ValueType&    vfc::TVector4<ValueType>::operator[](int32_t idx)    const
{
    VFC_ASSERT(0<=idx && 3>=idx);
    return m_data[idx];
}

template <class ValueType>
inline
ValueType&    vfc::TVector4<ValueType>::operator[](int32_t idx)
{
    VFC_ASSERT(0<=idx && 3>=idx);
    return m_data[idx]; // PRQA S 4024 # Technical debt L2 id=00c1a87c1a10c8564b25-bf8e401a7dc3637e
}

#endif //VFC_VEC4_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_vec4.inl  $
Revision 1.6 2007/03/16 11:35:08MEZ Muehlmann Karsten (CC/EYN2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.5 2006/11/16 14:41:12CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.4 2006/01/11 11:37:53CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added missing include file
Revision 1.3 2005/11/30 11:13:53CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed implementation of generalized copy c'tor
Revision 1.2 2005/11/07 18:21:03CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
