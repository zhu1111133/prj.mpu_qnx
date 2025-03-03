//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2006 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//  D E S C R I P T I O N
//-----------------------------------------------------------------------------
//       Projectname: vfc/linalg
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
//        Name: zvh2hi
//  Department: CR/AEM
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_linalg_matrix44_ops.inl $
///     $Revision: 1.2 $
///     $Author: gaj2kor $
///     $Date: 2008/08/29 15:04:51MESZ $
///     $Locker:  $
///     $Name: 0032 RC1  $
///     $State: in_work $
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

#ifndef VFC_LINALG_MATRIX44_OPS_INL_INCLUDED
#define VFC_LINALG_MATRIX44_OPS_INL_INCLUDED

#include "vfc/core/vfc_math.hpp"            // used for isZero()
#include "vfc/core/vfc_type_traits.hpp"   // used for TIsValidArithmetic
#include "vfc/core/vfc_static_assert.hpp"   // used for VFC_STATIC_ASSERT()
#include "vfc/core/vfc_assert.hpp"   // used for VFC_ASSERT2()
#include "vfc/core/vfc_metaprog.hpp"        // used for TIsFloating<>

template <class ValueType>
inline
ValueType    vfc::linalg::det    (const TMatrix44<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for det(TMatrix44)");

    using determinant = intern::Determinant<ValueType>;

    return intern::det(mat, determinant::a(mat), determinant::b(mat), determinant::c(mat), 
                            determinant::d(mat), determinant::e(mat), determinant::f(mat));
}

template <class ValueType>
inline
ValueType    vfc::linalg::trace    (const TMatrix44<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for trace(TMatrix44)");
    return    ( mat(0,0) + mat(1,1) + mat(2,2) + mat(3,3) );
}

template <class ValueType>
inline
vfc::linalg::TMatrix44<ValueType>    vfc::linalg::inverse (const TMatrix44<ValueType>& mat)
{
    static_assert(TIsValidArithmetic<ValueType>::value, "invalid arithmetic type used for inverse(TMatrix44)");
    // only support inverse for floating types
    VFC_STATIC_ASSERT(vfc::TIsFloating<ValueType>::value);

    using determinant = intern::Determinant<ValueType>;

    const ValueType determinant_a = determinant::a(mat);
    const ValueType determinant_b = determinant::b(mat);
    const ValueType determinant_c = determinant::c(mat);
    const ValueType determinant_d = determinant::d(mat);
    const ValueType determinant_e = determinant::e(mat);
    const ValueType determinant_f = determinant::f(mat);
    const ValueType determinant_g = determinant::g(mat);
    const ValueType determinant_h = determinant::h(mat);
    const ValueType determinant_i = determinant::i(mat);
    const ValueType determinant_j = determinant::j(mat);
    const ValueType determinant_k = determinant::k(mat);
    const ValueType determinant_l = determinant::l(mat);
    const ValueType determinant_m = determinant::m(mat);
    const ValueType determinant_n = determinant::n(mat);
    const ValueType determinant_o = determinant::o(mat);
    const ValueType determinant_p = determinant::p(mat);
    const ValueType determinant_q = determinant::q(mat);
    const ValueType determinant_r = determinant::r(mat);
    const ValueType determinant_s = determinant::s(mat);
    const ValueType determinant_t = determinant::t(mat);
    const ValueType determinant_u = determinant::u(mat);

    const ValueType d = intern::det(mat, determinant_a, determinant_b, determinant_c, determinant_d, determinant_e, determinant_f);

    VFC_REQUIRE2(!isZero(d),"TMatrix44<ValueType> is singular");

    const ValueType oneOverDet = static_cast<ValueType>(1)/d;

    return TMatrix44<ValueType>(oneOverDet*(  mat(1,1) * determinant_g - mat(2,1) * determinant_h + mat(3,1) * determinant_i),
                                oneOverDet*(- mat(0,1) * determinant_g + mat(2,1) * determinant_p - mat(3,1) * determinant_q),
                                oneOverDet*(  mat(0,1) * determinant_h - mat(1,1) * determinant_p + mat(3,1) * determinant_a),
                                oneOverDet*(- mat(0,1) * determinant_i + mat(1,1) * determinant_q - mat(2,1) * determinant_a),
        
                                oneOverDet*(- mat(1,0) * determinant_g + mat(2,0) * determinant_h - mat(3,0) * determinant_i),
                                oneOverDet*(  mat(0,0) * determinant_g - mat(2,0) * determinant_p + mat(3,0) * determinant_q),
                                oneOverDet*(- mat(0,0) * determinant_h + mat(1,0) * determinant_p - mat(3,0) * determinant_a),
                                oneOverDet*(  mat(0,0) * determinant_i - mat(1,0) * determinant_q + mat(2,0) * determinant_a),
        
                                oneOverDet*(  mat(1,0) * determinant_j - mat(2,0) * determinant_k + mat(3,0) * determinant_l),
                                oneOverDet*(- mat(0,0) * determinant_j + mat(2,0) * determinant_r - mat(3,0) * determinant_s),
                                oneOverDet*(  mat(0,0) * determinant_k - mat(1,0) * determinant_r + mat(3,0) * determinant_b),
                                oneOverDet*(- mat(0,0) * determinant_l + mat(1,0) * determinant_s - mat(2,0) * determinant_b),
        
                                oneOverDet*(- mat(1,0) * determinant_m + mat(2,0) * determinant_n - mat(3,0) * determinant_o),
                                oneOverDet*(  mat(0,0) * determinant_m - mat(2,0) * determinant_t + mat(3,0) * determinant_u),
                                oneOverDet*(- mat(0,0) * determinant_n + mat(1,0) * determinant_t - mat(3,0) * determinant_c),
                                oneOverDet*(  mat(0,0) * determinant_o - mat(1,0) * determinant_u + mat(2,0) * determinant_c));
}

#endif //VFC_LINALG_MATRIX44_OPS_INL_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_linalg_matrix44_ops.inl  $
//  Revision 1.2 2008/08/29 15:04:51MESZ gaj2kor
//  Addition of doxygen ingroup comment  (Mantis :2269)
//  Revision 1.1 2007/05/09 13:51:21IST Jaeger Thomas (CC-DA/ESV1) (jat2hi)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/include/vfc/linalg/linalg.pj
//=============================================================================
