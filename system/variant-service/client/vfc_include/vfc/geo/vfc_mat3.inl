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
*     $Source: vfc_mat3.inl $
*     $Revision: 1.6 $
*     $Author: gaj2kor $
*     $Date: 2009/02/02 05:53:55MEZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_MAT3_INL_INCLUDED
#define VFC_MAT3_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

#ifndef    VFC_ASSERT_MAT3
#   define    VFC_ASSERT_MAT3(col,row) VFC_ASSERT2( (0<=(col) && 0<=(row) && 2>=(col) && 2>= (row)),"mat3 idx out of bounds")
#endif

///////////////////////////////////////////////////////////////////////////////
// c'tors
///////////////////////////////////////////////////////////////////////////////

template <class ValueType> template <class SourceType>
inline
vfc::TMatrix3<ValueType>::TMatrix3(const TMatrix3<SourceType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3(TMatrix3)");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TMatrix3(TMatrix3)");

    set (   static_cast<ValueType>(rhs(0,0)), static_cast<ValueType>(rhs(0,1)), static_cast<ValueType>(rhs(0,2)), // PRQA S 3016 # Technical debt L2 id=01be9b150263243644c2-741dbbde3073b984
            static_cast<ValueType>(rhs(1,0)), static_cast<ValueType>(rhs(1,1)), static_cast<ValueType>(rhs(1,2)), // PRQA S 3016 # Technical debt L2 id=01be9974c42d5e6d46e7-78698d8159d04cf7
            static_cast<ValueType>(rhs(2,0)), static_cast<ValueType>(rhs(2,1)), static_cast<ValueType>(rhs(2,2))); // PRQA S 3016 # Technical debt L2 id=01be97e85e5926ee4a3f-cec9f09fa55377d9
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>::TMatrix3
(   const ValueType& m00, const ValueType& m01, const ValueType& m02,
    const ValueType& m10, const ValueType& m11, const ValueType& m12,
    const ValueType& m20, const ValueType& m21, const ValueType& m22
)
{
    set (   m00, m01, m02,
            m10, m11, m12,
            m20, m21, m22);
}

///////////////////////////////////////////////////////////////////////////////
// set
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
void    vfc::TMatrix3<ValueType>::set (    const ValueType& val)
{
    set (   val, val, val,
            val, val, val,
            val, val, val);
}

template <class ValueType>
inline
void    vfc::TMatrix3<ValueType>::set
(   const ValueType& m00, const ValueType& m01, const ValueType& m02,
    const ValueType& m10, const ValueType& m11, const ValueType& m12,
    const ValueType& m20, const ValueType& m21, const ValueType& m22
)
{
    m_data[0][0] = m00; m_data[0][1] = m01; m_data[0][2] = m02;
    m_data[1][0] = m10; m_data[1][1] = m11; m_data[1][2] = m12;
    m_data[2][0] = m20; m_data[2][1] = m21; m_data[2][2] = m22;
}

///////////////////////////////////////////////////////////////////////////////
// operator()
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
const    ValueType&    vfc::TMatrix3<ValueType>::operator()(int32_t row, int32_t col)    const
{
    VFC_ASSERT_MAT3(col,row);
    return m_data[row][col];
}

template <class ValueType>
inline
ValueType&    vfc::TMatrix3<ValueType>::operator()(int32_t row, int32_t col)
{
    VFC_ASSERT_MAT3(col,row);
    return m_data[row][col]; // PRQA S 4024 # Technical debt L2 id=00c14629929c1a184a07-c4ff2f4f9fe588f2
}

///////////////////////////////////////////////////////////////////////////////
// scalar ops
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix3<ValueType>&    vfc::TMatrix3<ValueType>::operator*= (const ValueType& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3::operator*=");
    m_data[0][0] *= rhs; m_data[0][1] *= rhs; m_data[0][2] *= rhs;
    m_data[1][0] *= rhs; m_data[1][1] *= rhs; m_data[1][2] *= rhs;
    m_data[2][0] *= rhs; m_data[2][1] *= rhs; m_data[2][2] *= rhs;

    return *this;
}

template <class ValueType>
inline
void vfc::TMatrix3<ValueType>::divide_assign(const ValueType& rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3::divide_assign");
    const ValueType    fac = static_cast<ValueType>(1)/rhs;
    this->operator*=(fac);
}

template <class ValueType>
inline
void vfc::TMatrix3<ValueType>::divide_assign(const ValueType& rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3::divide_assign");
    m_data[0][0] /= rhs; m_data[0][1] /= rhs; m_data[0][2] /= rhs;
    m_data[1][0] /= rhs; m_data[1][1] /= rhs; m_data[1][2] /= rhs;
    m_data[2][0] /= rhs; m_data[2][1] /= rhs; m_data[2][2] /= rhs;
}

template <class ValueType>
inline
vfc::TMatrix3<ValueType>&    vfc::TMatrix3<ValueType>::operator/= (const ValueType& rhs) 
{
    VFC_REQUIRE2(!isZero(rhs), "Division by zero");
    divide_assign( rhs, typename TInt2Boolean<TIsFloating<ValueType>::value>::type());

    return *this;
}

///////////////////////////////////////////////////////////////////////////////
// matrix ops
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix3<ValueType>&    vfc::TMatrix3<ValueType>::operator+= (const TMatrix3<ValueType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3::operator+=");
    m_data[0][0] += rhs.m_data[0][0]; m_data[0][1] += rhs.m_data[0][1]; m_data[0][2] += rhs.m_data[0][2];
    m_data[1][0] += rhs.m_data[1][0]; m_data[1][1] += rhs.m_data[1][1]; m_data[1][2] += rhs.m_data[1][2];
    m_data[2][0] += rhs.m_data[2][0]; m_data[2][1] += rhs.m_data[2][1]; m_data[2][2] += rhs.m_data[2][2];

    return *this;
}
template <class ValueType>
inline
vfc::TMatrix3<ValueType>&    vfc::TMatrix3<ValueType>::operator-= (const TMatrix3<ValueType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix3::operator-=");
    m_data[0][0] -= rhs.m_data[0][0]; m_data[0][1] -= rhs.m_data[0][1]; m_data[0][2] -= rhs.m_data[0][2];
    m_data[1][0] -= rhs.m_data[1][0]; m_data[1][1] -= rhs.m_data[1][1]; m_data[1][2] -= rhs.m_data[1][2];
    m_data[2][0] -= rhs.m_data[2][0]; m_data[2][1] -= rhs.m_data[2][1]; m_data[2][2] -= rhs.m_data[2][2];

    return *this;
}

#endif //VFC_MAT3_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat3.inl  $
Revision 1.6 2009/02/02 05:53:55MEZ gaj2kor
-Removal of QAC++ warnings.
(Mantis : 0002494)
Revision 1.5 2007/03/16 16:05:07IST Muehlmann Karsten (CC-DA/ESV2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.4 2006/11/16 14:41:20CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/04/10 15:35:07CEST Dilipkrishna Natesan (RBIN/EAE3 AE-DA/ESA3) * (DIN1LR)
-included vfc_math.hpp and vfc_type_traits.hpp (mantis1050)
Revision 1.2 2005/11/07 18:20:58CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
