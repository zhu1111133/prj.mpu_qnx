/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Definitions and checks for gcc compilers.
/// Original Author: Henning von Zitzewitz (CR/AEM) (ZVH2HI)

#ifndef RB_VFC_GCC_HPP_INCLUDED
#define RB_VFC_GCC_HPP_INCLUDED

#include <cstddef>
#include "vfc/core/vfc_preprocessor.hpp"

////////////////////////////////////
// GCC (and derived) compilers
//
// QNX platform uses GCC too. Command to get all compiler predefined macros is:
// /c/TCC/Tools/qnx_build_tools/7.0.0.SGA201702151847-safety2.0b-1_WIN64/qnx700/host/win64/x86_64/usr/bin/x86_64-pc-nto-qnx7.0.0-g++.exe -dM -E -x c++ - < /dev/null
////////////////////////////////////


////////////////////////////////////
// processor identification
////////////////////////////////////

#ifdef __i386__
#   define VFC_PROCESSOR_IX86
#elif defined (__x86_64__)
#   define VFC_PROCESSOR_IX86_64
#elif defined(__PPC)
#   define VFC_PROCESSOR_PPC
#   define VFC_EPPC_DETECTED
#elif defined (__MICROBLAZE__)
#   define VFC_PROCESSOR_MICROBLAZE
#   define VFC_EMB_DETECTED
#elif defined (__arm__)
#   if defined(__ARM_ARCH_6__) || defined(__ARM_ARCH_6J__) || defined(__ARM_ARCH_6k__) || defined(__ARM_ARCH_6Z__) || defined(__ARM_ARCH_6ZK__) || defined(__ARM_ARCH_6T2__)
#      define VFC_ARM_DETECTED
#      define VFC_PROCESSOR_ARM
#      define VFC_PROCESSOR_ARMV6
#   elif (__ARM_ARCH == 7)
#      define VFC_ARM_DETECTED
#      define VFC_PROCESSOR_ARM
#      define VFC_PROCESSOR_ARMV7
#      if (mcpu == cortex-a8)
#          define VFC_PROCESSOR_ARM_CORTEXA8
#      endif
#   elif (__ARM_ARCH == 8)
#      define VFC_ARM_DETECTED
#      define VFC_PROCESSOR_ARM
#      define VFC_PROCESSOR_ARMV8
#   else
        static_assert(false, "this arm processor is not supported");
#   endif
#elif defined (__aarch64__)
#      define VFC_ARM64_DETECTED
#      define VFC_PROCESSOR_ARM64
#      define VFC_PROCESSOR_ARMV8
#elif defined (__TRICORE__)
#   define VFC_PROCESSOR_TRICORE
#   define VFC_TRICORE_DETECTED
#else
    static_assert(false, "processor not supported");
#endif

//////////////////////////////
// versions check
//////////////////////////////

namespace vfc {
namespace intern {

    // detected compiler version
    using CompilerVersion    = vfc::TSemanticVersion<__GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__>;

    // we don't know gcc prior to version 5.4.0:
    using CompilerVersionMin = vfc::TSemanticVersion<5,  4, 0>;
    static_assert(majorMinorLessEqual<CompilerVersionMin, CompilerVersion>(),
        "GCC compiler version not supported or configured, need at least version 5.4.0");

    //    last known and checked version is 12.2.0:
    using CompilerVersionMax = vfc::TSemanticVersion<12, 2, 0>;
    static_assert(majorMinorLessEqual<CompilerVersion, CompilerVersionMax>(),
        "Unknown GCC compiler version, latest known version is 12.2.0");
}
}

//////////////////////////////
// C++ version check
//////////////////////////////

#define VFC_GCC_VERSION_MAYOR __GNUC__
#define VFC_GCC_VERSION_MINOR __GNUC_MINOR__
#define VFC_GCC_VERSION_PATCH __GNUC_PATCHLEVEL__

// all of our supported gcc versions also support C++14
#if (__cplusplus >= 201402L)
#   define VFC_USE_CPP14_FEATURES

// the first gcc version to support all c++17 features seem to be 7
// see https://gcc.gnu.org/projects/cxx-status.html#cxx17
#if (__cplusplus >= 201703L) && (VFC_GCC_VERSION_MAYOR >= 7)
#   define VFC_USE_CPP17_FEATURES

#endif

#endif


///////////////////////////////
//  GNU C++ compiler setup
///////////////////////////////

#define VFC_COMPILER_STRING "GNU C++ version " __VERSION__

#ifndef VFC_COMPILER_GCC
#   define VFC_COMPILER_GCC
#endif

#if defined(__HIGHTEC__)
#   define VFC_COMPILER_HIGHTEC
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

#if defined(_GLIBCXX_HAVE_STDINT_H) || defined(__QNX__)
    // QNX on Windows seems to have a stdint.h without defining _GLIBCXX_HAVE_STDINT_H
    #define VFC_HAS_STDINT_H
#endif

//////////////////////////////
// long long support
//////////////////////////////

#if defined(_GLIBCXX_USE_LONG_LONG) || defined(__LONG_LONG_MAX__)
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
#  if defined(VFC_USE_CPP17_FEATURES)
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

#if (__GNUC__ > 6)

#ifndef VFC_ATR_POST_DEPRECATED
#   define VFC_ATR_POST_DEPRECATED(EXP) EXP __attribute__((deprecated))
#endif

#ifndef VFC_ATR_POST_DEPRECATED2
#   define VFC_ATR_POST_DEPRECATED2(EXP, MSG) EXP __attribute__((deprecated(MSG)))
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

#endif

#ifndef VFC_ATR_NODISCARD
#   define VFC_ATR_NODISCARD __attribute__((warn_unused_result))
#endif

#endif //RB_VFC_GCC_HPP_INCLUDED
