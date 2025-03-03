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
//       Compiler(s): clang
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
///     $Source: vfc_gcc.hpp $
///     $Revision: 1.27 $
///     $Author: Jaeger Thomas (CC-DA/ENV1) (JAT2HI) $
///     $Date: 2014/02/18 13:19:36MEZ $
///     $Locker: Jaeger Thomas (CC-DA/ENV1) (JAT2HI)(2014/09/17 15:30:24MESZ) $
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

#ifndef VFC_CLANG_HPP_INCLUDED
#define VFC_CLANG_HPP_INCLUDED

#include <cstddef>
#include "vfc/core/vfc_preprocessor.hpp"

////////////////////////////////////
// processor identification
////////////////////////////////////

#if defined (__amd64__)
#   define VFC_PROCESSOR_IX86_64
#elif defined(__aarch64__)
#   define VFC_ARM64_DETECTED
#   define VFC_PROCESSOR_ARM64
#else
    static_assert(false, "processor not supported");
#endif

//////////////////////////////
// versions check
//////////////////////////////

// helper definition for readable version numbers, see
// https://gcc.gnu.org/onlinedocs/cpp/Common-Predefined-Macros.html
#define VFC_CLANG_VERSION (__clang_major__ * 10000 \
                           + __clang_minor__ * 100 \
                           + __clang_patchlevel__)

// we don't know clang prior to version 3.5.0:
static_assert(VFC_CLANG_VERSION >= 30500, "Compiler not supported or configured");

// last known and checked version is 16.0.2
// as clang follows semver, we ignore patch versions
static_assert(VFC_CLANG_VERSION <= 160099, "Unknown compiler version");

///////////////////////////////
//  CLANG C++ compiler setup
///////////////////////////////

#define VFC_COMPILER_STRING "Clang version " VFC_STRINGIZE(__clang_major__)

#ifndef VFC_COMPILER_CLANG
#   define VFC_COMPILER_CLANG
#endif

///////////////////////////////
//  C++ version setup
///////////////////////////////

// C++14 is supported by Clang >=3.4 see http://clang.llvm.org/cxx_status.html
#if (__cplusplus >= 201402L) && (VFC_CLANG_VERSION >= 30400)
#   define VFC_USE_CPP14_FEATURES

// C++17 is supported by Clang >= 4 see http://clang.llvm.org/cxx_status.html
#if (__cplusplus >= 201703L) && (VFC_CLANG_VERSION >= 50000)
#   define VFC_USE_CPP17_FEATURES
#endif

#endif



//////////////////////////////
// exception handling
//////////////////////////////

#if !__has_feature(cxx_exceptions)
#   define VFC_NO_EXCEPTIONS
#endif

//////////////////////////////
// stdint.h support
//////////////////////////////

#ifdef _GLIBCXX_HAVE_STDINT_H
    #define VFC_HAS_STDINT_H
#endif

//////////////////////////////
// long long support
//////////////////////////////

#ifdef _GLIBCXX_USE_LONG_LONG
    #define VFC_HAS_LONG_LONG
#endif

//////////////////////////////
// endianess setup
//////////////////////////////

#ifdef VFC_EPPC_DETECTED
#   define VFC_BIG_ENDIAN
#endif

//macro abstraction for linker statements
#define VFC_LINKER_SECT(sect_name) __attribute__((section(sect_name)))

#ifndef VFC_DECL_FORCEINLINE
#   define VFC_DECL_FORCEINLINE inline __attribute__((always_inline))
#endif

#ifndef VFC_ATR_NOINLINE_REQUEST
#   define VFC_ATR_NOINLINE_REQUEST __attribute__((noinline))
#endif

#define VFC_TYPE_ALIGNMENT_PREFIX(val)
#define VFC_TYPE_ALIGNMENT_SUFFIX(val) __attribute__((aligned(val)))

#ifndef VFC_ATR_DEPRECATED
#  ifdef VFC_USE_CPP17_FEATURES
#   define VFC_ATR_DEPRECATED(EXP) [[deprecated]] EXP
#  else
#   define VFC_ATR_DEPRECATED(EXP) __attribute((deprecated)) EXP
#  endif
#endif

#ifndef VFC_ATR_DEPRECATED2
#  ifdef VFC_USE_CPP17_FEATURES
#   define VFC_ATR_DEPRECATED2(EXP, MSG) [[deprecated(MSG)]] EXP
#  else
#   define VFC_ATR_DEPRECATED2(EXP, MSG) __attribute((deprecated(MSG))) EXP
#  endif
#endif

#ifndef VFC_ATR_POST_DEPRECATED
#  ifdef VFC_USE_CPP17_FEATURES
#   define VFC_ATR_POST_DEPRECATED(EXP) EXP [[deprecated]]
#  else
#   define VFC_ATR_POST_DEPRECATED(EXP) EXP __attribute((deprecated))
#  endif
#endif

#ifndef VFC_ATR_POST_DEPRECATED2
#  ifdef VFC_USE_CPP17_FEATURES
#   define VFC_ATR_POST_DEPRECATED2(EXP, MSG) EXP [[deprecated(MSG)]]
#  else
#   define VFC_ATR_POST_DEPRECATED2(EXP, MSG) EXP __attribute((deprecated(MSG)))
#  endif
#endif

#ifndef VFC_ATR_DEPRECATED_ENUM_VALUE
#   define VFC_ATR_DEPRECATED_ENUM_VALUE(EXP) VFC_ATR_POST_DEPRECATED(EXP)
#endif

#ifndef VFC_ATR_DEPRECATED_ENUM_VALUE2
#   define VFC_ATR_DEPRECATED_ENUM_VALUE2(EXP, MSG) VFC_ATR_POST_DEPRECATED2(EXP, MSG)
#endif

#ifndef VFC_ATR_DEPRECATED_NAMESPACE
#ifdef VFC_USE_CPP17_FEATURES // [[deprecated]] attribute has to be before the name of the namespace
#   define VFC_ATR_DEPRECATED_NAMESPACE(EXP) VFC_ATR_DEPRECATED(EXP)
#else
#   define VFC_ATR_DEPRECATED_NAMESPACE(EXP) VFC_ATR_POST_DEPRECATED(EXP)
#endif
#endif

#ifndef VFC_ATR_DEPRECATED_NAMESPACE2
#ifdef VFC_USE_CPP17_FEATURES // [[deprecated]] attribute has to be before the name of the namespace
#   define VFC_ATR_DEPRECATED_NAMESPACE2(EXP, MSG) VFC_ATR_DEPRECATED2(EXP, MSG)
#else
#   define VFC_ATR_DEPRECATED_NAMESPACE2(EXP, MSG) VFC_ATR_POST_DEPRECATED2(EXP, MSG)
#endif
#endif

#ifndef VFC_ATR_NODISCARD
#   define VFC_ATR_NODISCARD __attribute__((warn_unused_result))
#endif

#endif //VFC_CLANG_HPP_INCLUDED

//=============================================================================
//  R E V I S I O N   H I S T O R Y
//-----------------------------------------------------------------------------
//  $Log: vfc_clang.hpp  $
//=============================================================================
