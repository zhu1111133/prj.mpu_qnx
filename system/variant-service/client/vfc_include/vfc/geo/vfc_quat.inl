//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorised copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/geo
//          Synopsis: Quaternion implementation
//  Target system(s):
//       Compiler(s): VC_71
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_quat.inl $
///     $Revision: 1.7 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/08/19 17:21:04MESZ $
///     $Locker:  $
///     $Name:  $
///     $State: in_work $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use "X" to mark):
///        - [ ] Formal Review
///        - [ ] Walkthrough
///        - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///        - [--.--.----] Preparation
///        - [--.--.----] Review audit
///        - [--.--.----] Integration of findings
///        - [--.--.----] Test
///        - [--.--.----] Verification of integration of findings
///        - [--.--.----] Review release
///    - Responsible:
///    - Review-Document:
//=============================================================================

#ifndef VFC_QUAT_INL_INCLUDED
#define VFC_QUAT_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_math.hpp"
#include "vfc/core/vfc_static_assert.hpp" // used for VFC_STATIC_ASSERT

template <class ValueType>
template <class SourceType>
inline
vfc::TQuaternion<ValueType>::TQuaternion    (const TQuaternion<SourceType>& f_rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::TQuaternion");
    static_assert(TIsValidArithmetic<SourceType>::value, "invalid arithmetic type used for TQuaternion::TQuaternion");

    set (   static_cast<ValueType>(f_rhs.x()),
            static_cast<ValueType>(f_rhs.y()),
            static_cast<ValueType>(f_rhs.z()),
            static_cast<ValueType>(f_rhs.w())
        );
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::operator*= (const ValueType& f_rhs)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::operator*=");
    m_data[0] *= f_rhs;
    m_data[1] *= f_rhs;
    m_data[2] *= f_rhs;
    m_data[3] *= f_rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::divide_assign(const ValueType& f_rhs, true_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::divide_assign");
    const ValueType fac = static_cast<ValueType>(1)/f_rhs;

    return this->operator*=(fac);
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::divide_assign (const ValueType& f_rhs, false_t)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::divide_assign");
    m_data[0] /= f_rhs;
    m_data[1] /= f_rhs;
    m_data[2] /= f_rhs;
    m_data[3] /= f_rhs;

    return *this;
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::operator/= (const ValueType& f_rhs)
{
    VFC_REQUIRE2(!vfc::isZero(f_rhs), "Division by zero");

    return divide_assign( f_rhs, typename vfc::TInt2Boolean<vfc::TIsFloating<ValueType>::value>::type());
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::operator+= (const TQuaternion<ValueType>& f_rhs) // PRQA S 2637 # Technical debt L4 id=01bec7f8088845eb47be-d5a939c897e19a61
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::operator+=");

    m_data[0] += f_rhs.m_data[0];
    m_data[1] += f_rhs.m_data[1];
    m_data[2] += f_rhs.m_data[2];
    m_data[3] += f_rhs.m_data[3];

    return *this;
}

template <class ValueType>
inline
vfc::TQuaternion<ValueType>&    vfc::TQuaternion<ValueType>::operator-= (const TQuaternion<ValueType>& f_rhs) // PRQA S 2637 # Technical debt L4 id=01bef28295c449424613-175a7b68c1df8d66
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for TQuaternion::operator-=");

    m_data[0] -= f_rhs.m_data[0];
    m_data[1] -= f_rhs.m_data[1];
    m_data[2] -= f_rhs.m_data[2];
    m_data[3] -= f_rhs.m_data[3];

    return *this;
}

template <class ValueType>
inline
void    vfc::TQuaternion<ValueType>::set    (    const ValueType& f_qx, const ValueType& f_qy, const ValueType& f_qz, const ValueType& f_qw)
{
    m_data[0] = f_qx;
    m_data[1] = f_qy;
    m_data[2] = f_qz;
    m_data[3] = f_qw;
}

template <class ValueType>
inline
void    vfc::TQuaternion<ValueType>::set    (const ValueType& f_qxyzw)
{
    m_data[0] = f_qxyzw;
    m_data[1] = f_qxyzw;
    m_data[2] = f_qxyzw;
    m_data[3] = f_qxyzw;
}

template <class ValueType>
inline
const    ValueType&    vfc::TQuaternion<ValueType>::operator[](int32_t f_idx)    const
{
    VFC_ASSERT(0<=f_idx && 3>=f_idx);
    return m_data[f_idx];
}

template <class ValueType>
inline
ValueType&    vfc::TQuaternion<ValueType>::operator[](int32_t f_idx)
{
    VFC_ASSERT(0<=f_idx && 3>=f_idx);
    return m_data[f_idx]; // PRQA S 4024 # Technical debt L2 id=00c185bae1cffc534ab5-805eff5372aafd65
}

#endif //VFC_QUAT_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_quat.inl  $
//  Revision 1.7 2014/08/19 17:21:04MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - vfc_quat uses isZero, but does not #include vfc_math (mantis0004657)
//  Revision 1.6 2011/01/21 12:53:31MEZ Jaeger Thomas (CC-DA/EPV2) (JAT2HI)
//  - sometimes .hpp or namespace qualifiers are missing (mantis3599)
//  Revision 1.5 2007/03/16 11:35:07MEZ Muehlmann Karsten (CC/ESV2) (muk2lr)
//  replaced exception by precondition (mantis1420)
//  Revision 1.4 2006/11/16 14:41:21CET Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.3 2006/10/13 10:00:25CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - changed header/footer template
//  - added documentation
//  Revision 1.2 2006/07/27 10:08:35CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  -added documentation
//  -following coding conventions
//=============================================================================
