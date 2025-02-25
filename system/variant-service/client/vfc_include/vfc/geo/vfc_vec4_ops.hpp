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
//       Projectname: vfc/geo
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
//        Name: Christian Renner (rec1lr)
//  Department: AE-DA/ESA3
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_vec4_ops.hpp $
///     $Revision: 1.5 $
///     $Author: Zitzewitz Henning von (CR/AEM5) (ZVH2HI) $
///     $Date: 2006/11/16 14:41:12MEZ $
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

#ifndef VFC_VEC4_OPS_HPP_INCLUDED
#define VFC_VEC4_OPS_HPP_INCLUDED

#include "vfc/geo/vfc_vec4.hpp"

namespace vfc
{    // namespace vfc opened

    ///////////////////////////////////////////////////////////////////////////
    // overloaded ops
    ///////////////////////////////////////////////////////////////////////////

    //-------------------------------------------------------------------------
    /// binary minus operator.
    /// @dspec{1046}        The SW component "vfc" shall subtract the first given 4-dim vector
    ///                     from the second given 4-dim vector componentwise and return the resulting
    ///                     4-dim vector.
    /// @dsphinx{TVector4 operations - binary minus operator, FUNC_SW_VFC_GEO_VECTOR4_OPS_BINARY_MINUS_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector4 holds
    /// @param f_a_vec4     TVector4 that serves as first vector of componentwise substraction
    /// @param f_b_vec4     TVector4 that serves as second vector of componentwise substraction
    /// @return             Componentwise substraction of the specified vectors
    /// @sa                 TVector4
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector4<ValueType>    operator-    (const TVector4<ValueType>& f_a_vec4, const TVector4<ValueType>& f_b_vec4);

    //-------------------------------------------------------------------------
    /// binary plus operator.
    /// @dspec{1047}        The SW component "vfc" shall add two given 4-dim vectors componentwise
    ///                     and return the resulting 4-dim vector.
    /// @dsphinx{TVector4 operations - binary plus operator, FUNC_SW_VFC_GEO_VECTOR4_OPS_BINARY_PLUS_OPERATOR, closed, REQ_SW_VFC_4D_VECTOR}
    /// @tparam ValueType   The type of the data the source TVector4 holds
    /// @param f_a_vec4     TVector4 that serves as first vector of componentwise addition
    /// @param f_b_vec4     TVector4 that serves as second vector of componentwise addition
    /// @return             Componentwise addition of the specified vectors
    /// @sa                 TVector4
    //-------------------------------------------------------------------------
    template <class ValueType>
    TVector4<ValueType>    operator+    (const TVector4<ValueType>& f_a_vec4, const TVector4<ValueType>& f_b_vec4);
}    // namespace vfc closed

#include "vfc/geo/vfc_vec4_ops.inl"

#endif //VFC_VEC4_OPS_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_vec4_ops.hpp  $
//  Revision 1.5 2006/11/16 14:41:12MEZ Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced tabs with 4 spaces (mantis1294)
//  Revision 1.4 2006/10/30 08:34:52CET Renner Christian (AE-DA/ESA3) * (rec1lr)
//  (mantis ID 1221)
//  deleted unnessesary unary-() operator
//  Revision 1.3 2006/10/20 10:18:44CEST Zitzewitz Henning von (CR/AEM5) (ZVH2HI)
//  - replaced header/footer templates
//  Revision 1.2 2006/10/19 11:11:13CEST Renner Christian (AE-DA/ESA3) * (rec1lr)
//  - deleted unneeded include
//  Revision 1.1 2006/10/18 16:00:50CEST Renner Christian (AE-DA/ESA3) * (rec1lr)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-projects/ppj_ivs_ldw/IntegrationTestWin/vfc/geo/geo.pj
//=============================================================================
