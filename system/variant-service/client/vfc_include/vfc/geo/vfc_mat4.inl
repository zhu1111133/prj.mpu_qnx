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
*     $Source: vfc_mat4.inl $
*     $Revision: 1.6 $
*     $Author: gaj2kor $
*     $Date: 2009/02/09 06:29:36MEZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_MAT4_INL_INCLUDED
#define VFC_MAT4_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

#ifndef VFC_ASSERT_MAT4
#   define VFC_ASSERT_MAT4(col,row) VFC_ASSERT2( (0<=(col) && 0<=(row) && 3>=(col) && 3>= (row)),"mat4 idx out of bounds")
#endif

///////////////////////////////////////////////////////////////////////////////
// c'tors
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix4<ValueType>::TMatrix4
(   const ValueType& m00, const ValueType& m01, const ValueType& m02, const ValueType& m03,
    const ValueType& m10, const ValueType& m11, const ValueType& m12, const ValueType& m13,
    const ValueType& m20, const ValueType& m21, const ValueType& m22, const ValueType& m23,
    const ValueType& m30, const ValueType& m31, const ValueType& m32, const ValueType& m33
)
{
    set (   m00, m01, m02, m03,
            m10, m11, m12, m13,
            m20, m21, m22, m23,
            m30, m31, m32, m33
        );
}

template <class ValueType> template <class SourceType>
inline
vfc::TMatrix4<ValueType>::TMatrix4    (const TMatrix4<SourceType>& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4(TMatrix4)");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TMatrix4(TMatrix4)");

    set (   static_cast<ValueType>(rhs(0,0)), static_cast<ValueType>(rhs(0,1)), static_cast<ValueType>(rhs(0,2)), static_cast<ValueType>(rhs(0,3)), // PRQA S 3016 # Technical debt L2 id=01be3e3df80294f74d0e-45df6274733b56ea
            static_cast<ValueType>(rhs(1,0)), static_cast<ValueType>(rhs(1,1)), static_cast<ValueType>(rhs(1,2)), static_cast<ValueType>(rhs(1,3)), // PRQA S 3016 # Technical debt L2 id=01be5bd7a92be8414fe6-1686aa1525bc3050
            static_cast<ValueType>(rhs(2,0)), static_cast<ValueType>(rhs(2,1)), static_cast<ValueType>(rhs(2,2)), static_cast<ValueType>(rhs(2,3)), // PRQA S 3016 # Technical debt L2 id=01bec879843d5a214444-9128ed30f52bfee9
            static_cast<ValueType>(rhs(3,0)), static_cast<ValueType>(rhs(3,1)), static_cast<ValueType>(rhs(3,2)), static_cast<ValueType>(rhs(3,3)) // PRQA S 3016 # Technical debt L2 id=01bed741287af7bf4222-27b7319865cfc843
        );
}

///////////////////////////////////////////////////////////////////////////////
// set
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
void    vfc::TMatrix4<ValueType>::set (    const ValueType& val)
{
    set (   val, val, val, val,
            val, val, val, val,
            val, val, val, val,
            val, val, val, val
        );
}

template <class ValueType>
inline
void    vfc::TMatrix4<ValueType>::set
(   const ValueType& m00, const ValueType& m01, const ValueType& m02, const ValueType& m03,
    const ValueType& m10, const ValueType& m11, const ValueType& m12, const ValueType& m13,
    const ValueType& m20, const ValueType& m21, const ValueType& m22, const ValueType& m23,
    const ValueType& m30, const ValueType& m31, const ValueType& m32, const ValueType& m33
)
{
    m_data[0][0] = m00; m_data[0][1] = m01; m_data[0][2] = m02; m_data[0][3] = m03;
    m_data[1][0] = m10; m_data[1][1] = m11; m_data[1][2] = m12; m_data[1][3] = m13;
    m_data[2][0] = m20; m_data[2][1] = m21; m_data[2][2] = m22; m_data[2][3] = m23;
    m_data[3][0] = m30; m_data[3][1] = m31; m_data[3][2] = m32; m_data[3][3] = m33;
}

///////////////////////////////////////////////////////////////////////////////
// operator()
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
const    ValueType&    vfc::TMatrix4<ValueType>::operator()(int32_t row, int32_t col)    const
{
    VFC_ASSERT_MAT4(col,row);
    return m_data[row][col];
}

template <class ValueType>
inline
ValueType&    vfc::TMatrix4<ValueType>::operator()(int32_t row, int32_t col)
{
    VFC_ASSERT_MAT4(col,row);
    return m_data[row][col]; // PRQA S 4024 # Technical debt L2 id=00c143a086b97a514e70-c4ff2f4f9fe588f2
}

///////////////////////////////////////////////////////////////////////////////
// scalar ops
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::operator*= (const ValueType& rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4::operator*=(ValueType)");
    m_data[0][0] *= rhs; m_data[0][1] *= rhs; m_data[0][2] *= rhs; m_data[0][3] *= rhs;
    m_data[1][0] *= rhs; m_data[1][1] *= rhs; m_data[1][2] *= rhs; m_data[1][3] *= rhs;
    m_data[2][0] *= rhs; m_data[2][1] *= rhs; m_data[2][2] *= rhs; m_data[2][3] *= rhs;
    m_data[3][0] *= rhs; m_data[3][1] *= rhs; m_data[3][2] *= rhs; m_data[3][3] *= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::divide_assign(const ValueType& rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4::divide_assign");
    const ValueType    fac = static_cast<ValueType>(1)/rhs;

    return this->operator*=(fac);
}

template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::divide_assign(const ValueType& rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4::divide_assign");
    m_data[0][0] /= rhs; m_data[0][1] /= rhs; m_data[0][2] /= rhs; m_data[0][3] /= rhs;
    m_data[1][0] /= rhs; m_data[1][1] /= rhs; m_data[1][2] /= rhs; m_data[1][3] /= rhs;
    m_data[2][0] /= rhs; m_data[2][1] /= rhs; m_data[2][2] /= rhs; m_data[2][3] /= rhs;
    m_data[3][0] /= rhs; m_data[3][1] /= rhs; m_data[3][2] /= rhs; m_data[3][3] /= rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::operator/= (const ValueType& rhs)
{
    VFC_REQUIRE2(!isZero(rhs), "Division by zero");

    return divide_assign( rhs, typename TInt2Boolean<TIsFloating<ValueType>::value>::type());
}

///////////////////////////////////////////////////////////////////////////////
// matrix ops
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::operator+= (const TMatrix4<ValueType>& rhs) // PRQA S 2637 # Technical debt L4 id=01be7c6e1deb07c94e83-eb0635676db11d8e
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4::operator+=");
    m_data[0][0] += rhs.m_data[0][0]; m_data[0][1] += rhs.m_data[0][1]; m_data[0][2] += rhs.m_data[0][2];  m_data[0][3] += rhs.m_data[0][3];
    m_data[1][0] += rhs.m_data[1][0]; m_data[1][1] += rhs.m_data[1][1]; m_data[1][2] += rhs.m_data[1][2];  m_data[1][3] += rhs.m_data[1][3];
    m_data[2][0] += rhs.m_data[2][0]; m_data[2][1] += rhs.m_data[2][1]; m_data[2][2] += rhs.m_data[2][2];  m_data[2][3] += rhs.m_data[2][3];
    m_data[3][0] += rhs.m_data[3][0]; m_data[3][1] += rhs.m_data[3][1]; m_data[3][2] += rhs.m_data[3][2];  m_data[3][3] += rhs.m_data[3][3];

    return *this;
}
template <class ValueType>
inline
vfc::TMatrix4<ValueType>&    vfc::TMatrix4<ValueType>::operator-= (const TMatrix4<ValueType>& rhs) // PRQA S 2637 # Technical debt L4 id=01be176d82bde088473d-f87fb5f58f685e71
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix4::operator-=");
    m_data[0][0] -= rhs.m_data[0][0]; m_data[0][1] -= rhs.m_data[0][1]; m_data[0][2] -= rhs.m_data[0][2];  m_data[0][3] -= rhs.m_data[0][3];
    m_data[1][0] -= rhs.m_data[1][0]; m_data[1][1] -= rhs.m_data[1][1]; m_data[1][2] -= rhs.m_data[1][2];  m_data[1][3] -= rhs.m_data[1][3];
    m_data[2][0] -= rhs.m_data[2][0]; m_data[2][1] -= rhs.m_data[2][1]; m_data[2][2] -= rhs.m_data[2][2];  m_data[2][3] -= rhs.m_data[2][3];
    m_data[3][0] -= rhs.m_data[3][0]; m_data[3][1] -= rhs.m_data[3][1]; m_data[3][2] -= rhs.m_data[3][2];  m_data[3][3] -= rhs.m_data[3][3];

    return *this;
}

#endif //VFC_MAT4_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat4.inl  $
Revision 1.6 2009/02/09 06:29:36MEZ gaj2kor
-Removal of QAC++ warnings. (mantis2568)
Revision 1.5 2007/03/16 16:05:07IST Muehlmann Karsten (AE-DA/ESV1) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.4 2006/11/16 14:41:17CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/04/10 15:35:07CEST Dilipkrishna Natesan (RBIN/EAE3 AE-DA/ESA3) * (DIN1LR)
-included vfc_math.hpp and vfc_type_traits.hpp (mantis1050)
Revision 1.2 2005/11/07 18:20:59CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
