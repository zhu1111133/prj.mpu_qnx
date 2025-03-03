/// @copyright Copyright (C) 2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file

#ifndef RB_VFC_CCARC_HPP_INCLUDED
#define RB_VFC_CCARC_HPP_INCLUDED

#include "vfc/core/vfc_functionattributes.hpp"
#include "vfc/core/vfc_preprocessor.hpp"

/////////////////////////////////////
// version check
/////////////////////////////////////

#define VFC_COMPILER_CCARC
#define VFC_COMPILER_VERSION __CCAC__
#define VFC_COMPILER_STRING "MetaWare toolset version " VFC_STRINGIZE(VFC_COMPILER_VERSION)

#if defined(_ARCVER) && (_ARCVER == 0x54) // RA6 compiles with -av2hs -core4 options which sets _ARCVER to 0x54
    #define VFC_AV2HS_CORE4_DETECTED
    #define VFC_PROCESSOR_AV2HS_CORE4
    static_assert((0 != sizeof(vfc::attributes::SoftwareQualifiedType<bool>::Prototype::type_t)), "This compiler is only rated as Prototype");
#else
    static_assert(false, "unrecognized processor version")
#endif

// compiler is based on clang 14 so even c++17 should be supported
#if (__cplusplus >= 201402L)
#   define VFC_USE_CPP14_FEATURES

#if (__cplusplus >= 201703L)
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

#define VFC_HAS_STDINT_H

//////////////////////////////
// long long support
//////////////////////////////

#define VFC_HAS_LONG_LONG



//////////////////////////////
// endianess setup
//////////////////////////////

#if defined(_BE)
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


#endif // RB_VFC_CCARC_HPP_INCLUDED
