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
//       Projectname: vfc/core
//          Synopsis:
//  Target system(s): cross platform
//       Compiler(s): c++ std
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Thomas Jaeger
//  Department: CC-DA/ESV1
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_ivs_arm64.hpp $
///     $Revision: 1.1 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/01/28 14:47:29MEZ $
///     $Locker:  $
///     $Name:  $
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

#ifndef VFC_IVS_ARM64_HPP_INCLUDED
#define VFC_IVS_ARM64_HPP_INCLUDED

////////////////////////////////////
// arm specific config options
////////////////////////////////////

#define VFC_PLATFORM_STRING "ivs_arm64"

#ifndef VFC_PLATFORM_IVS_ARM64
#   define VFC_PLATFORM_IVS_ARM64
#endif

// provide vfc::float64_t
#define VFC_ENABLE_FLOAT64_TYPE

// add more config code here ...

#endif //VFC_IVS_ARM64_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_ivs_arm64.hpp  $
//  Revision 1.1 2016/01/28 14:47:29MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/PC/video_mpc2/svc2pr/syssw/isw/pc_mpc2_vfc/include/vfc/core/config/platform/platform.pj
//=============================================================================
