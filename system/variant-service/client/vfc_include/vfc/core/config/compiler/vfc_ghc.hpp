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
//       Projectname: vfc/core/config/compiler
//          Synopsis:
//  Target system(s):
//       Compiler(s): GreenHills
//=============================================================================
//  N O T E S
//-----------------------------------------------------------------------------
//  Notes:
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name:
//  Department:
//=============================================================================
//  R E V I S I O N   I N F O R M A T I O N
//-----------------------------------------------------------------------------
/// @file
/// @par Revision History:
///     $Source: vfc_ghc.hpp $
///     $Revision: 1.11 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2016/07/11 18:20:51MESZ $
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

#ifndef VFC_GHC_HPP_INCLUDED
#define VFC_GHC_HPP_INCLUDED

#include "vfc/core/vfc_preprocessor.hpp"
//////////////////////////////
// versions check
//////////////////////////////

// we don't know GHC prior to version 201517:
#if (__GHS_VERSION_NUMBER < 201517)
    static_assert(false, "Greenhills compiler version not supported or configured");
#endif

// last known and checked version is 202214:
#if (__GHS_VERSION_NUMBER > 202214)
    static_assert(false, "Unknown compiler version");
#endif

///////////////////////////////
//  GreenHills C++ compiler setup
///////////////////////////////

#define VFC_COMPILER_VERSION VFC_STRINGIZE(__GHS_VERSION_NUMBER)
#define VFC_COMPILER_STRING  "GreenHills version " VFC_COMPILER_VERSION

#if defined(__RH850__)
#   define VFC_RH850_DETECTED
#elif defined(__V850)
#   define VFC_V850_DETECTED
#elif defined(__ppc__)
#   define VFC_EPPC_DETECTED
#elif defined(__Tricore)
#   define VFC_TRICORE_DETECTED
#elif defined(__ARM__)
#   define VFC_ARM_DETECTED
#elif defined(__ARM64__)
#   define VFC_ARM64_DETECTED
#endif

#ifndef VFC_COMPILER_GHS
#   define VFC_COMPILER_GHS
#endif

//////////////////////////////
// exception handling
//////////////////////////////

#ifndef __EXCEPTIONS
#   define VFC_NO_EXCEPTIONS
#endif

//////////////////////////////
// stdint.h support
//////////////////////////////

#define __STDC_LIMIT_MACROS
#define VFC_HAS_STDINT_H

//////////////////////////////
// long long support
//////////////////////////////

#ifndef __NO_LONGLONG
#   define VFC_HAS_LONG_LONG
#endif

////////////////////////////////////
// processor identification
////////////////////////////////////

#if defined(__RH850__)
#   define VFC_PROCESSOR_RH850
#elif defined(__V800)
#   define VFC_PROCESSOR_V8XX
#elif defined(__ppc)
#   define VFC_EPPC_DETECTED
#elif defined(__Tricore)
#   define VFC_PROCESSOR_TRICORE
#elif defined(__ARM__)
#   define VFC_PROCESSOR_ARM
#elif defined(__ARM64__)
#   define VFC_PROCESSOR_ARM64
#else
    static_assert(false, "processor not supported");
#endif

////////////////////////////////////
// VFC needs namespace support
////////////////////////////////////

#ifndef __NAMESPACES
    static_assert(false, "VFC needs namespace support, see build_{v800,ppc}.{pdf,chm}");
#endif

////////////////////////////////////
// floating point support
////////////////////////////////////

#ifdef __NoFloat
    static_assert( false, "Compiler support for floats needed." );
#endif

// ghs for Tricore has float16 support as of 201713_testversion1i
// when the compiler option -half_precision_type is given
#if defined(VFC_TRICORE_DETECTED) && (__GHS_VERSION_NUMBER >= 201713) && defined(__FP16_BIT)
#   define VFC_NATIVE_FLOAT16_TYPE __fp16
#endif

//macro abstraction for linker statements
#define VFC_LINKER_SECT1 __attribute__
#define VFC_LINKER_SECT(sect_name) __attribute__((used,section(sect_name)))

#ifndef VFC_DECL_FORCEINLINE
#   define VFC_DECL_FORCEINLINE inline __attribute__((always_inline))
#endif

#define VFC_TYPE_ALIGNMENT_PREFIX(val)
#define VFC_TYPE_ALIGNMENT_SUFFIX(val) __attribute__((aligned(val)))

#ifndef VFC_ATR_DEPRECATED
#   define VFC_ATR_DEPRECATED(EXP) __attribute__((deprecated)) EXP
#endif

#ifndef VFC_ATR_DEPRECATED2
#   define VFC_ATR_DEPRECATED2(EXP, MSG) __attribute__((deprecated(MSG))) EXP
#endif

#ifndef VFC_ATR_NODISCARD
#   define VFC_ATR_NODISCARD __attribute__((warn_unused_result))
#endif

// To enable the no-inline feature on ghs the compiler option "--enable_noinline" has
// to be used during compiler invocation
#ifndef VFC_ATR_NOINLINE_REQUEST
#   define VFC_ATR_NOINLINE_REQUEST __attribute__((noinline))
#endif

#endif //VFC_GHC_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_ghc.hpp  $
//  Revision 1.11 2016/07/11 18:20:51MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - ghs compiler: Target identification is lacking "defined(...)" (mantis0004920)
//  Revision 1.10 2016/07/06 08:08:47MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Support GHS compiler for Tricore target (mantis0005105)
//  Revision 1.9 2016/06/30 15:58:58MESZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Support GHS 201419 with PPC target (mantis0005266)
//  Revision 1.8 2013/01/01 11:37:51MEZ Jaeger Thomas (CC-DA/ENV1) (JAT2HI)
//  - Provide macro abstraction for compiler-spezific alignment settings (mantis4171)
//  Revision 1.7 2012/03/28 16:38:11IST Vanitha Nagarajan (RBEI/ESD1) (NVA1COB)
//  - macro abstraction for linker statements(mantis:3976)
//  Revision 1.6 2011/12/19 13:36:43IST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - change the v850 detection to use V850_DETECTED (mantis0003861)
//  Revision 1.5 2011/01/21 12:42:20MEZ Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - Support compiler GHS 5.17d for NEC target  (mantis3600)
//  Revision 1.4 2010/10/13 13:28:56IST Gaurav Jain (RBEI/ESB2) (gaj2kor)
//  - Resolved Greenhills compiler config elif/else bug. (mantis 0003443)
//  Revision 1.3 2010/08/11 17:17:14CEST Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - merge the ghs support branch (mantis0003063)
//  Revision 1.2 2010/05/05 08:48:54MESZ Jaeger Thomas (CC/EPV2) (JAT2HI)
//  - mantis 0003306
//  Revision 1.1 2010/01/22 10:22:41CET Jaeger Thomas (CC/ESV2) (JAT2HI)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs2/appl_sw/versatile/pc_ivs2_vfc/devl/include/vfc/core/config/compiler/compiler.pj
//  Revision 1.1 2009/10/14 07:09:46CEST Sandeep Patil (RBEI/EAC1) (spp3kor)
//  Initial revision
//  Member added to project d:/MKS_Data/Projects/platform-components/ivs/algo/pc_ivs_vfc/proposals/ghs_nec/ghs_nec.pj
//=============================================================================
