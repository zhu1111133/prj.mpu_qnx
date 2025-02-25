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
*     $Source: vfc_vec3.inl $
*     $Revision: 1.5 $
*     $Author: Muehlmann Karsten (CC/EYN2) (muk2lr) $
*     $Date: 2007/03/16 11:35:08MEZ $
*     $Locker:  $
*     $Name: 0032 RC1 Hello KW07  $
*     $State: In_Development $
*/
/*******************************************************************/

#ifndef VFC_VEC3_INL_INCLUDED
#define VFC_VEC3_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
template <class SourceType>
inline
vfc::TVector3<ValueType>::TVector3    (const TVector3<SourceType>& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3(TVector3)");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TVector3(TVector3)");
    set(    static_cast<ValueType>(rhs[0]),
            static_cast<ValueType>(rhs[1]),
            static_cast<ValueType>(rhs[2])
        );
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::operator*= (const ValueType& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3::operator*=(ValueType)");
    m_data[0] *= rhs;
    m_data[1] *= rhs;
    m_data[2] *= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::divide_assign(const ValueType& rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3::divide_assign(ValueType)");
    const ValueType fac = static_cast<ValueType>(1)/rhs;

    return this->operator*=(fac);
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::divide_assign (const ValueType& rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3::divide_assign(ValueType)");
    m_data[0] /= rhs;
    m_data[1] /= rhs;
    m_data[2] /= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::operator/= (const ValueType& rhs)
{
    VFC_REQUIRE2(!isZero(rhs), "Division by zero");

    return divide_assign( rhs, typename TInt2Boolean<TIsFloating<ValueType>::value>::type());
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::operator+= (const TVector3<ValueType>& rhs) // PRQA S 2637 # Technical debt L4 id=01bec6d4de23fae14e5d-eab39507341b6966
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3::operator+=(ValueType)");
    m_data[0] += rhs.m_data[0];
    m_data[1] += rhs.m_data[1];
    m_data[2] += rhs.m_data[2];

    return *this;
}

template <class ValueType>
inline
vfc::TVector3<ValueType>&    vfc::TVector3<ValueType>::operator-= (const TVector3<ValueType>& rhs) // PRQA S 2637 # Technical debt L4 id=01bec4a077d3ba384e69-795d841784c4bc40
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TVector3::operator-=(ValueType)");
    m_data[0] -= rhs.m_data[0];
    m_data[1] -= rhs.m_data[1];
    m_data[2] -= rhs.m_data[2];

    return *this;
}

template <class ValueType>
inline
void    vfc::TVector3<ValueType>::set    (const ValueType& val1, const ValueType& val2, const ValueType& val3)
{
    m_data[0] = val1;
    m_data[1] = val2;
    m_data[2] = val3;
}

template <class ValueType>
inline
void    vfc::TVector3<ValueType>::set    (const ValueType& val)
{
    m_data[0] = val;
    m_data[1] = val;
    m_data[2] = val;
}

template <class ValueType>
inline
const    ValueType&    vfc::TVector3<ValueType>::operator[](int32_t idx)    const
{
    VFC_ASSERT(0<=idx && 2>=idx);
    return m_data[idx];
}

template <class ValueType>
inline
ValueType&    vfc::TVector3<ValueType>::operator[](int32_t idx)
{
    VFC_ASSERT(0<=idx && 2>=idx);
    return m_data[idx]; // PRQA S 4024 # Technical debt L2 id=00c18b25bf588b3849b6-bf8e401a7dc3637e
}

#endif //VFC_VEC3_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_vec3.inl  $
Revision 1.5 2007/03/16 11:35:08MEZ Muehlmann Karsten (CC/EYN2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.4 2006/11/16 14:41:17CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/01/11 11:37:52CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-added missing include file
Revision 1.2 2005/11/07 18:21:02CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
