/// @copyright Copyright (C) 2006-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Definition of assertions: VFC_ASSERT, VFC_REQUIRE and VFC_ENSURE.

#ifndef VFC_ASSERT_HPP_INCLUDED
#define VFC_ASSERT_HPP_INCLUDED

// stdlib includes
#include <cassert>
// vfc includes
#include "vfc/core/vfc_config.hpp"

// Disable warning "controlling expression is constant"
// on ARM RVCT for VFC_ASSERT2, VFC_REQUIRE2 and VFC_ENSURE2
#ifdef VFC_COMPILER_ARMRVCT
#pragma diag_suppress 236
#endif

//=============================================================================
//  DOXYGEN ADDTOGROUP vfc_group_core_error
//-----------------------------------------------------------------------------
/// @addtogroup vfc_group_core_error
/// vfc and Design by contract.
/// !documentation in progress - add detailed description here!
/// @{

/// @def VFC_ASSERT
/// @brief general assertion macro.
/// @sa VFC_ASSERT2 if you want to specify an additional error string.
/// @sa VFC_ASSERT_EXPRESSION can control the evaluation of VFC_ASSERT
/// @sa VFC_ASSERTFUNC provides a mechanism to use custom assert-handling function

/// @def VFC_ASSERT2
/// @brief same as VFC_ASSERT with an additional error message string.
/// @sa VFC_ASSERT

/// @def VFC_REQUIRE
/// @brief macro for precondition checks.
/// @sa VFC_REQUIRE2 if you want to specify an additional error string.

/// @def VFC_REQUIRE2
/// @brief same as VFC_REQUIRE with an additional error message string.
/// @sa VFC_REQUIRE

/// @def VFC_ENSURE
/// @brief macro for post-condition checks.
/// @sa VFC_ENSURE2 if you want to specify an additional error string.

/// @def VFC_ENSURE2
/// @brief same as VFC_ENSURE with an additional error message string.
/// @sa VFC_ENSURE

/// @def VFC_ASSERT_EXPRESSION
/// @brief boolean expression to control evaluation and checking of VFC_ASSERT
/// This user customizable expression can be used for enabling (true) or disabling
/// calls to VFC_ASSERT.
/// The VFC_ASSERT_EXPRESSION defaults to "true".
/// This might be a constant, global variable, a callable expression or another macro.
/// It can be set globally via a user config file (@sa VFC_USER_CONFIG) or
/// via the build system via a preprocessor definition (different settings for different
/// compilation units might be possible).
/// Defining VFC_ASSERT_EXPRESSION enables assertion and (pre/post-)condition checking
/// even when NDEBUG is defined (i.e. in optimized non-debug builds).
/// @sa VFC_ASSERT

/// @def VFC_PRECOND_EXPRESSION
/// @brief boolean expression to control evaluation and checking of VFC_REQUIRE
/// Defaults to 'false' when VFC_NO_PRECHECKS is defined else defaults to VFC_ASSERT_EXPRESSION
/// @sa VFC_ASSERT_EXPRESSION
/// @sa VFC_REQUIRE

/// @def VFC_POSTCOND_EXPRESSION
/// @brief boolean expression to control evaluation and checking of VFC_ENSURE
/// Defaults to 'false' when VFC_NO_POSTCHECKS is defined else defaults to VFC_ASSERT_EXPRESSION
/// @sa VFC_ASSERT_EXPRESSION
/// @sa VFC_ENSURE

/// @def VFC_ASSERTFUNC
/// @brief custom function to use instead of assert, providing file, line and message information
/// The provided function will be called instread of assert when the assert-expression is false
/// and the VFC_ASSERT_EXPRESSION is also true.
/// The signature of the provided function must be compatible with
/// void (*)(int assertKind, const char* exprStr, int line, const char* filename, const char* message)
/// 'assertKind' is  0 for VFC_ASSERT,
///                 -1 for VFC_REQUIRE (precondition),
///              and 1 for VFC_ENSURE (postcondition).
///
/// Defining VFC_ASSERTFUNC enables assertion and (pre/post-)condition checking
/// even when NDEBUG is defined (i.e. in optimized non-debug builds).
/// @sa VFC_ASSERT

/// @}
//=============================================================================

// NDEBUG enables VFC_NDEBUG
#if defined (NDEBUG)
#  if !defined (VFC_NDEBUG)
#     define VFC_NDEBUG
#  endif
#endif
// VFC_NDEBUG disables all checks
#if defined (VFC_NDEBUG)
#  if !defined (VFC_NO_PRECHECKS)
#     define  VFC_NO_PRECHECKS
#  endif
#  if !defined (VFC_NO_POSTCHECKS)
#     define  VFC_NO_POSTCHECKS
#  endif
#  if !defined (VFC_NO_ASSERTS)
#     define  VFC_NO_ASSERTS
#  endif
#endif

#if (defined (VFC_NDEBUG) && (!defined (VFC_ASSERTFUNC)))
#   define VFC_USE_VAR_ONLY_IN_ASSERTION(VAR_NAME)
#else
#   define VFC_USE_VAR_ONLY_IN_ASSERTION(VAR_NAME) VAR_NAME // PRQA S 1030 # Technical debt L2 id=00c162f684d4e9f14f8c-1b0b9d3017f9a772
#endif

#if !defined (VFC_ASSERT_EXPRESSION)
#  if defined (VFC_NO_ASSERTS)
#   define VFC_ASSERT_EXPRESSION false
#  else
#   define VFC_ASSERT_EXPRESSION true
#  endif
#endif

#if !defined (VFC_PRECHECK_EXPRESSION)
#  if defined (VFC_NO_PRECHECKS)
#   define VFC_PRECHECK_EXPRESSION false
#  else
#   define VFC_PRECHECK_EXPRESSION VFC_ASSERT_EXPRESSION
#  endif
#endif

#if !defined (VFC_POSTCHECK_EXPRESSION)
#  if defined (VFC_NO_POSTCHECKS)
#   define VFC_POSTCHECK_EXPRESSION false
#  else
#   define VFC_POSTCHECK_EXPRESSION VFC_ASSERT_EXPRESSION
#  endif
#endif


// use this for general condition checking
#if RB_BUILD_SCA() && RB_BUILD_SCA_HELIX()
    // Helix understands assertions with this built-in
#   define VFC_ASSERT(EXP)          __qacpp_assert( static_cast<bool>( EXP ) )
#   define VFC_ASSERT2(EXP,MSG)     __qacpp_assert( static_cast<bool>( EXP ) )
#elif (defined (VFC_NO_ASSERTS) && (!defined (VFC_ASSERTFUNC)))
#   define VFC_ASSERT(EXP)          (static_cast<void>(0))
#   define VFC_ASSERT2(EXP,MSG)     (static_cast<void>(0))
#elif defined (VFC_ASSERTFUNC)
#   define VFC_ASSERT(EXP)          (static_cast<void>( ((false==(VFC_ASSERT_EXPRESSION)) || (EXP)) ? \
                                      (static_cast<void>(0)) : VFC_ASSERTFUNC(0, #EXP, __LINE__, __FILE__, "") ) )
#   define VFC_ASSERT2(EXP,MSG)     (static_cast<void>( ((false==(VFC_ASSERT_EXPRESSION)) || (EXP)) ? \
                                      (static_cast<void>(0)) : VFC_ASSERTFUNC(0, #EXP, __LINE__, __FILE__,MSG) ) )
#else
#   define VFC_ASSERT(EXP)          (static_cast<void>( ((false==(VFC_ASSERT_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) ) ) ) )
#   define VFC_ASSERT2(EXP,MSG)     (static_cast<void>( ((false==(VFC_ASSERT_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) && static_cast<bool>(MSG) ) ) ) )
#endif

// use this for checking of preconditions
#if RB_BUILD_SCA() && RB_BUILD_SCA_HELIX()
#   define VFC_REQUIRE(EXP)          VFC_ASSERT(EXP)
#   define VFC_REQUIRE2(EXP,MSG)     VFC_ASSERT2(EXP,MSG)
#elif defined (VFC_NO_PRECHECKS) && !defined (VFC_ASSERTFUNC)
#   define VFC_REQUIRE(EXP)          (static_cast<void>(0))
#   define VFC_REQUIRE2(EXP,MSG)     (static_cast<void>(0))
#elif defined (VFC_ASSERTFUNC)
#   define VFC_REQUIRE(EXP)          (static_cast<void>( ((false==(VFC_PRECHECK_EXPRESSION)) || (EXP)) ? \
                                       (static_cast<void>(0)) : VFC_ASSERTFUNC(-1, #EXP, __LINE__, __FILE__, "") ) )
#   define VFC_REQUIRE2(EXP,MSG)     (static_cast<void>( ((false==(VFC_PRECHECK_EXPRESSION)) || (EXP)) ? \
                                       (static_cast<void>(0)) : VFC_ASSERTFUNC(-1, #EXP, __LINE__, __FILE__,MSG) ) )
#else
#   define VFC_REQUIRE(EXP)         (static_cast<void>( ((false==(VFC_PRECHECK_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) ) ) ) )
#   define VFC_REQUIRE2(EXP,MSG)    (static_cast<void>( ((false==(VFC_PRECHECK_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) && static_cast<bool>(MSG) ) ) ) )
#endif

// use this for checking of postconditions
#if RB_BUILD_SCA() && RB_BUILD_SCA_HELIX()
#   define VFC_ENSURE(EXP)          VFC_ASSERT(EXP)
#   define VFC_ENSURE2(EXP,MSG)     VFC_ASSERT2(EXP,MSG)
#elif defined (VFC_NO_POSTCHECKS) && !defined (VFC_ASSERTFUNC)
#   define VFC_ENSURE(EXP)          (static_cast<void>(0))
#   define VFC_ENSURE2(EXP,MSG)     (static_cast<void>(0))
#elif defined (VFC_ASSERTFUNC)
#   define VFC_ENSURE(EXP)          (static_cast<void>( ((false==(VFC_POSTCHECK_EXPRESSION)) || (EXP)) ? \
                                      (static_cast<void>(0)) : VFC_ASSERTFUNC(1, #EXP, __LINE__, __FILE__, "") ) )
#   define VFC_ENSURE2(EXP,MSG)     (static_cast<void>( ((false==(VFC_POSTCHECK_EXPRESSION)) || (EXP)) ? \
                                      (static_cast<void>(0)) : VFC_ASSERTFUNC(1, #EXP, __LINE__, __FILE__,MSG) ) )
#else
#   define VFC_ENSURE(EXP)          (static_cast<void>( ((false==(VFC_POSTCHECK_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) ) ) ) )
#   define VFC_ENSURE2(EXP,MSG)     (static_cast<void>( ((false==(VFC_POSTCHECK_EXPRESSION)) ? (static_cast<void>(0)) : \
                                       assert ( (EXP) && static_cast<bool>(MSG) ) ) ) )
#endif



#endif // VFC_ASSERT_HPP_INCLUDED
