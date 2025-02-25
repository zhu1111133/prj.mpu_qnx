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
*     $Source: vfc_mat2.inl $
*     $Revision: 1.6 $
*     $Author: gaj2kor $
*     $Date: 2009/02/02 05:47:13MEZ $
*     $Locker:  $
*     $Name: 0032 RC1  $
*     $State: in_work $
*/
/*******************************************************************/

#ifndef VFC_MAT2_INL_INCLUDED
#define VFC_MAT2_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

#ifndef VFC_ASSERT_MAT2
#   define    VFC_ASSERT_MAT2(col,row) VFC_ASSERT2( (0<=(col) && 0<=(row) && 1>=(col) && 1>= (row)),"mat2 idx out of bounds")
#endif

///////////////////////////////////////////////////////////////////////////////
// c'tors
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix2<ValueType>::TMatrix2  (const ValueType& m00, const ValueType& m01,
                                     const ValueType& m10, const ValueType& m11)
{
    set (   m00, m01,
            m10, m11);
}

template <class ValueType> 
template <class SourceType>
inline
vfc::TMatrix2<ValueType>::TMatrix2    (const TMatrix2<SourceType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2(TMatrix2)");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TMatrix2(TMatrix2)");
    set (   static_cast<ValueType>(rhs(0,0)), static_cast<ValueType>(rhs(0,1)), // PRQA S 3016 # Technical debt L2 id=01be7d0848000b414de7-1b8ef81aa0ddeb7b
            static_cast<ValueType>(rhs(1,0)), static_cast<ValueType>(rhs(1,1))); // PRQA S 3016 # Technical debt L2 id=01be86928a9e44514500-565ee6053325b227
}

///////////////////////////////////////////////////////////////////////////////
// set
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
void    vfc::TMatrix2<ValueType>::set (const ValueType& val)
{
    set (   val, val,
            val, val);
}

template <class ValueType>
inline
void    vfc::TMatrix2<ValueType>::set
(   const ValueType& m00, const ValueType& m01,
    const ValueType& m10, const ValueType& m11
)
{
    m_data[0][0] = m00; m_data[0][1] = m01;
    m_data[1][0] = m10; m_data[1][1] = m11;
}

///////////////////////////////////////////////////////////////////////////////
// operator()
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
const    ValueType&    vfc::TMatrix2<ValueType>::operator()(int32_t row, int32_t col)    const
{
    VFC_ASSERT_MAT2(col,row);
    return m_data[row][col];
}

template <class ValueType>
inline
ValueType&    vfc::TMatrix2<ValueType>::operator()(int32_t row, int32_t col)
{
    VFC_ASSERT_MAT2(col,row);
    return m_data[row][col]; // PRQA S 4024 # Technical debt L2 id=00c151131a7c631d481a-c4ff2f4f9fe588f2
}

///////////////////////////////////////////////////////////////////////////////
// scalar ops
///////////////////////////////////////////////////////////////////////////////

template <class ValueType>
inline
vfc::TMatrix2<ValueType>&    vfc::TMatrix2<ValueType>::operator*= (const ValueType& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2::operator*=(const ValueType&)");
    m_data[0][0] *= rhs; m_data[0][1] *= rhs;
    m_data[1][0] *= rhs; m_data[1][1] *= rhs;

    return *this;
}

template <class ValueType>
inline
void vfc::TMatrix2<ValueType>::divide_assign(const ValueType& rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2::divide_assign");
    const ValueType    fac = static_cast<ValueType>(1)/rhs;
    
    this->operator*=(fac);
}

template <class ValueType>
inline
void vfc::TMatrix2<ValueType>::divide_assign(const ValueType& rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2::divide_assign");
    m_data[0][0] /= rhs; m_data[0][1] /= rhs;
    m_data[1][0] /= rhs; m_data[1][1] /= rhs;
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>&    vfc::TMatrix2<ValueType>::operator/= (const ValueType& rhs)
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
vfc::TMatrix2<ValueType>&    vfc::TMatrix2<ValueType>::operator+= (const TMatrix2<ValueType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2::operator+=");
    m_data[0][0] += rhs.m_data[0][0]; m_data[0][1] += rhs.m_data[0][1];
    m_data[1][0] += rhs.m_data[1][0]; m_data[1][1] += rhs.m_data[1][1];

    return *this;
}

template <class ValueType>
inline
vfc::TMatrix2<ValueType>&    vfc::TMatrix2<ValueType>::operator-= (const TMatrix2<ValueType>& rhs) 
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TMatrix2::operator-=");
    m_data[0][0] -= rhs.m_data[0][0]; m_data[0][1] -= rhs.m_data[0][1];
    m_data[1][0] -= rhs.m_data[1][0]; m_data[1][1] -= rhs.m_data[1][1];

    return *this;
}

#endif //VFC_MAT2_INL_INCLUDED

/*******************************************************************
|-------------------------------------------------------------------|
| R E V I S I O N   H I S T O R Y
|-------------------------------------------------------------------|
$Log: vfc_mat2.inl  $
Revision 1.6 2009/02/02 05:47:13MEZ gaj2kor
-Removal of QAC++ warnings.
(Mantis : 0002494)
Revision 1.5 2007/03/16 16:05:08IST Muehlmann Karsten (CC-DA/ESV2) (muk2lr)
replaced exception by precondition (mantis1420)
Revision 1.4 2006/11/16 14:41:06CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
- replaced tabs with 4 spaces (mantis1294)
Revision 1.3 2006/04/10 15:34:13CEST Dilipkrishna Natesan (RBIN/EAE3 AE-DA/ESA3) * (DIN1LR)
-included vfc_math.hpp (mantis1049)
Revision 1.2 2005/11/07 18:20:56CET Zitzewitz Henning von (CR/AEM5) * (ZVH2HI)
-changed project name to vfc/geo
********************************************************************/
