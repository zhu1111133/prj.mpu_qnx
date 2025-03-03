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
//       Projectname:
//          Synopsis:
//  Target system(s):
//       Compiler(s): VS7.1
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: dkn2kor
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_vectorbase_dyn.inl $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (jat2hi) $
///     $Date: 2007/05/09 10:21:30MESZ $
///     $Locker:  $
///     $Name: 0032 RC1 Hello KW07  $
///     $State: In_Development $
///
/// @par Review Information:
/// - Reviewed version:
/// - Type (use 'X' to mark):
///     - [ ] Formal Review
///     - [ ] Walkthrough
///     - [ ] Inspection
/// - State including date (DD.MM.YYYY)
///     - [--.--.----] Preparation
///     - [--.--.----] Review audit
///     - [--.--.----] Integration of findings
///     - [--.--.----] Test
///     - [--.--.----] Verification of integration of findings
///     - [--.--.----] Review release
/// - Responsible:
/// - Review-Document:
//=============================================================================

#ifndef VFC_LINALG_VECTORBASE_DYN_INL_INCLUDED
#define VFC_LINALG_VECTORBASE_DYN_INL_INCLUDED

template<class ValueType, class DerivedType>
inline const ValueType&
vfc::linalg::TVectorBase<ValueType, DerivedType,
    vfc::linalg::CDynamicRectangle>::operator[]
    (size_type f_row) const
{
    // Coding rule violation (downcasting not allowed):
    // Makes use of the "curiously recurring template pattern" to avoid
    // virtual function calls when using operators via the TVectorBase type.
    // As we know our derived_type here at compile time, it is guaranteed
    // that the static_cast casts to the correct type (i.e. derived_type).
    // By this, we achieve the effect of virtual functions without the runtime
    // cost (vtable)
    const derived_type* me = static_cast<const derived_type*>(this); // PRQA S 3070 # Technical debt L4 id=00c17b1fcbfe4b58441f-2731a8a1d93bce0a
    return me->operator [](f_row);
}

template<class ValueType, class DerivedType>
inline ValueType&
vfc::linalg::TVectorBase<ValueType, DerivedType,
    vfc::linalg::CDynamicRectangle>::operator[]
    (size_type f_row)
{
    // Coding rule violation (downcasting not allowed):
    // Makes use of the "curiously recurring template pattern" to avoid
    // virtual function calls when using operators via the TVectorBase type.
    // As we know our derived_type here at compile time, it is guaranteed
    // that the static_cast casts to the correct type (i.e. derived_type).
    // By this, we achieve the effect of virtual functions without the runtime
    // cost (vtable)
    derived_type* me = static_cast<derived_type*>(this); // PRQA S 3070 # Technical debt L4 id=00c1993fd045bb0649e9-85096b69ea7f39f3
    return me->operator [](f_row);
}

template<class ValueType, class DerivedType>
inline vfc::int32_t
vfc::linalg::TVectorBase<ValueType, DerivedType,
    vfc::linalg::CDynamicRectangle>::getDim(void) const
{
    const derived_type* me = static_cast<const derived_type*>(this); // PRQA S 3070 # Technical debt L4 id=00c137ee7cbdcf8d48fa-2731a8a1d93bce0a
    return me->getDim();
}

#endif //VFC_LINALG_VECTORBASE_DYN_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_vectorbase_dyn.inl  $
//  Revision 1.1 2007/05/09 10:21:30MESZ Jaeger Thomas (CC-DA/ENV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
