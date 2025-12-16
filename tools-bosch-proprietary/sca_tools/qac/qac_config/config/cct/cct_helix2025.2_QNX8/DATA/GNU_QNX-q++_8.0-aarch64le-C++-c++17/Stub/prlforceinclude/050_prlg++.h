#ifndef PRLGCC_FI_H
#define PRLGCC_FI_H

#ifndef __QACPP_MAJOR__
#error "PRLGCC requires __QACPP_MAJOR__ and __QACPP_MINOR__ version numbers"
#elif ((__QACPP_MAJOR__ < 32) || ((__QACPP_MAJOR__ == 32) && (__QACPP_MINOR__ < 1)))
#error "PRLGCC requires QA C++ version 3.2 or later"
#endif

// for some installations of g++ these implicit macros may not be
// included in the 'g++' output
#ifndef __cplusplus
# define __cplusplus 199811
#endif

#ifndef __STDC__
#  define __STDC__ 1
#endif

#ifndef _GNU_SOURCE
#  define _GNU_SOURCE
#endif

// CR-15557 statement expressions
#define sigsetjmp sigsetjmp
#define siglongjmp siglongjmp
template <typename sigjmp_buf> extern int sigsetjmp (sigjmp_buf, int);
template <typename sigjmp_buf> extern void siglongjmp (sigjmp_buf, int);

// FD_ISSET and FD_ZERO macros
#define __FD_ISSET(fd, fdsp) ((fd)!=0)
extern "C" void* memset(void*, int, PRQA_SIZE_T) noexcept ( true ) ;
#define FD_ZERO(p) memset((p),0,sizeof(*(p)))

#define __WAIT_INT(status) (status)

// These types are defined using __attributes__ and so end up being
// different to 'float' and 'double'.
typedef volatile float __m128;
typedef volatile double __m128d;
typedef volatile int __m128i;


// PR-16183
#define __builtin_offsetof(type, member) __qacpp_offsetof(type, member)

// Extension keywords
#define _Complex
#define __FUNCTION__                              __func__
#define __builtin_FUNCTION()                      __func__
#define __PRETTY_FUNCTION__                       __qacpp_pretty_function
#define __asm                                     asm
#define __asm__                                   asm
#if !defined(__clang__) || !defined(_MSC_VER)
#define asm                                       _ignore_paren
#endif
#define __attribute                               __attribute__
#define __attribute__                             _ignore_paren
#define __const                                   __const__
#define __const__                                 const
#define __declspec(x)                             __attribute__((x))
#define __decltype                                decltype
#define __extension__
#define __imag__
#define __inline                                  __inline__
#define __inline__                                inline
#define __null                                    0
#define __real__
#define __restrict                                __restrict__
#define __restrict__
#define __signed                                  __signed__
#define __signed__                                signed
#define __thread
#define __volatile                                __volatile__
#define __volatile__                              volatile

#define __alignof                                 __alignof__
#if ( ( __QACPP_MAJOR__ < 42 ) || ( defined( __clang__ ) && ( __cplusplus < 201103L ) ) )
#  define __alignof__                             sizeof
#  if ( defined( __clang__ ) && ( __cplusplus < 201103L ) )
#    define _Alignof __alignof__
#  endif
#else
#  define __alignof__                             alignof
#endif

#if ((__QACPP_MAJOR__ < 42) || ((__QACPP_MAJOR__ == 42) && (__QACPP_MINOR__ < 1)))
#define thread_local
#endif

// TR1 functions
#define __has_nothrow_assign                      __qacpp_has_nothrow_assign
#define __has_nothrow_constructor                 __qacpp_has_nothrow_constructor
#define __has_nothrow_copy                        __qacpp_has_nothrow_copy
#define __has_trivial_assign                      __qacpp_has_trivial_assign
#define __has_trivial_constructor                 __qacpp_has_trivial_constructor
#define __has_trivial_copy                        __qacpp_has_trivial_copy
#define __has_trivial_destructor                  __qacpp_has_trivial_destructor
#define __has_virtual_destructor                  __qacpp_has_virtual_destructor
#define __is_abstract                             __qacpp_is_abstract
#define __is_same_as                              __qacpp_is_same
#define __is_same                                 __qacpp_is_same
#define __is_class                                __qacpp_is_class
#define __is_convertible_to                       __qacpp_is_convertible
#define __is_convertible(...)                     __qacpp_is_convertible(__VA_ARGS__)
#define __is_empty                                __qacpp_is_empty
#define __is_enum                                 __qacpp_is_enum
#define __is_pod                                  __qacpp_is_pod
#define __is_polymorphic                          __qacpp_is_polymorphic
#define __is_union                                __qacpp_is_union
#define __is_standard_layout                      __qacpp_is_standard_layout

// is_aggregate is supported
#define __is_aggregate                            __qacpp_is_aggregate

#if (__QACPP_MAJOR__ < 65)
#define __is_base_of(x,y)                         __qacpp_is_base_of(x,y) || \
                                                    (!__qacpp_is_union(x) && \
                                                      __qacpp_is_same(typename __qacpp_remove_cv<x>::type, typename __qacpp_remove_cv<y>::type))
#else
#define __is_base_of                              __qacpp_is_base_of
#endif

#if (__cplusplus >= 202002L) && (__QACPP_MAJOR__ >= 54)
#define __is_layout_compatible                    __qacpp_is_layout_compatible
#define __is_pointer_interconvertible_base_of     __qacpp_is_pointer_interconvertible_base_of
#endif

#define __has_assign(x)                           false
#define __has_copy(x)                             false
#define __has_finalizer(x)                        false
#define __has_user_destructor(x)                  false
#define __has_unique_object_representations(x)    false
#define __is_delegate(x)                          false
#define __is_interface_class(x)                   false
#define __is_ref_array(x)                         false
#define __is_ref_class(x)                         false
#define __is_sealed(x)                            false
#define __is_simple_value_class(x)                false
#define __is_value_class(x)                       false
#define __must_be_array(x)                        false

#if (__QACPP_MAJOR__ < 42)
#define __is_literal_type(x)                      false
#else
#define __is_literal_type                         __qacpp_is_literal
#endif
#define __is_literal                              __is_literal_type

#define __is_trivial(x)                           (__is_pod(x) || __has_trivial_constructor(x) && __has_trivial_copy(x) && __has_trivial_destructor(x))

#if (__QACPP_MAJOR__ < 42)
#define __is_trivially_copyable(x)                (__has_trivial_copy(x) && __has_trivial_destructor(x))
#define __is_trivially_constructible(x,y)         false
#define __is_trivially_assignable(x,y)            false
#define __is_trivially_destructible(x)            false
#else
#define __is_trivially_copyable                   __qacpp_is_trivially_copyable
#define __is_trivially_constructible              __qacpp_is_trivially_constructible
#define __is_trivially_assignable                 __qacpp_is_trivially_assignable
#define __is_trivially_destructible               __qacpp_has_trivial_destructor
#endif

#if (__QACPP_MAJOR__ < 42)
#define __is_final(x)                             false
#else
#define __is_final                                __qacpp_is_final
#endif
#if (__QACPP_MAJOR__ < 40)
#define __underlying_type(x)                      int
#else
#define __underlying_type                         __qacpp_underlying_type
#endif
#if (__QACPP_MAJOR__ < 42)
#define static_assert                             _ignore_semi
#endif
#if ( defined( __clang__ ) && ( __cplusplus < 201103L ) )
#define _Static_assert                            _ignore_semi
#endif


// Updates for TR1 MATH
#define GLIBCXX_USE_C99_MATH_TR1

#if (__QACPP_MAJOR__ < 44)
// C '1x
#define _Pragma                                   _ignore_paren
#endif

// Forward declaration of 'type_info' (implicitly available in g++)
namespace std
{
  class type_info;
}

// Remove declarations that refer to __int128
#ifdef __GLIBCXX_TYPE_INT_N_0
#  undef __GLIBCXX_TYPE_INT_N_0
#endif

#if (__QACPP_MAJOR__ < 80) && (defined __SIZEOF_INT128__)

//
// QCT-57159: It is not possible to use a wrapper type for __int128 everywhere
#  undef __SIZEOF_INT128__

//
// This macro should always expand to nothing
#  ifdef _GLIBCXX_INT_N_TRAITS
#    undef _GLIBCXX_INT_N_TRAITS
#  endif
#  define _GLIBCXX_INT_N_TRAITS(...)
#  define _GLIBCXX_INT_N_TRAITS _ignore_modification

#endif

// we don't have a distinct __float32 type
#define __HAVE_FLOAT32 0
#define __HAVE_FLOAT32 _ignore_modification

// we don't have a distinct __float64 type
#define __HAVE_FLOAT64 0
#define __HAVE_FLOAT64 _ignore_modification

// we don't have a distinct __float128 type
#define __HAVE_FLOAT128 0
#define __HAVE_FLOAT128 _ignore_modification

// we don't have a distinct __float32x type
#define __HAVE_FLOAT32X 0
#define __HAVE_FLOAT32X _ignore_modification

// we don't have a distinct __float64x type
#define __HAVE_FLOAT64X 0
#define __HAVE_FLOAT64X _ignore_modification

// we don't have a distinct __float128x type
#define __HAVE_FLOAT128X 0
#define __HAVE_FLOAT128X _ignore_modification

// we don't support variable templates prior to QA-C++ 4.2
#if (__QACPP_MAJOR__ < 42) && defined(__cpp_variable_templates)
#  undef __cpp_variable_templates
#endif

// we don't support __has_include
#ifdef __has_include
#  undef __has_include
#endif

// we don't support __has_include_next
#ifdef __has_include_next
#  undef __has_include_next
#endif

// QAC++ from 4.1 onwards has __PRQA_COUNTER__ that can be used for __COUNTER__
#if (__QACPP_MAJOR__ >= 41)
#define __COUNTER__ __PRQA_COUNTER__
#endif

#if defined (__CYGWIN__) || defined (__MINGW32__) || defined (__WIN32)
/* gcc on windows requires additional workarounds */
#include "prlgcc_windows.h"
#endif

// =======================================================================================
//
// Work Around Flags
//
// =======================================================================================

//Brace-initialization
#if (__QACPP_MAJOR__ < 40)
#  define PRL_GCC_01
#endif

// Generalized Constant Expressions
#define PRL_GCC_02

// Reference to qualified name in primary specialization (PR-21834)
#define PRL_GCC_03

// Late parsing of exception specifications not finding functions (PR-21835)
#define PRL_GCC_04

// Pre standard rvalue reference
#define PRL_GCC_05

// Explicit 'const' on constexpr begin member
#define PRL_GCC_06

// GCC Statement Expressions
#if ((__QACPP_MAJOR__ < 40) || ((__QACPP_MAJOR__ == 40) && (__QACPP_MINOR__ < 1)))
#  define PRL_GCC_07
#endif

// GCC Void* Pointer Arithmetic
#define PRL_GCC_08

// Lambdas
#if (__QACPP_MAJOR__ < 40)
#  define PRL_GCC_09
#endif

// Deduction issue with aliases PR23313
#define PRL_GCC_10

// Unicode character types
#if (__QACPP_MAJOR__ < 41)
#  define PRL_GCC_11
#endif

// __STRICT_ANSI__ resulting in redefinition of inline keyword
#define PRL_GCC_12

// Use of numeric_limits::max in a context that requires a constant expression.
#if (__QACPP_MAJOR__ < 42)
#  define PRL_GCC_13
#endif

#if defined(__qacpp_cpp_noexcept_function_type)
// noexcept type deduction workaround
#define PRL_GCC_14 1

#endif

#if defined(__clang__) && defined(_MSC_VER)
#include "050_clang_msvc_type_traits.h"
#endif

#if defined(__QACPP__cpp_consteval)

// treat consteval as constexpr
#define consteval constexpr

#endif

/* Support for ?: */
struct __qacpp_to_any
{
  template <typename T>
  operator T () const
  {
    return { };
  }
};

#if defined (__QACPP_MAJOR__) && (__QACPP_MAJOR__ <= 70 )

#  define PRQA_BUILTIN__qacpp_is_layout_compatible 1
#  define PRQA_BUILTIN__qacpp_is_aggregate 1
#  define PRQA_BUILTIN__qacpp_is_pointer_interconvertible_base_of 1
#  define PRQA_BUILTIN__qacpp_has_trivial_destructor 1

#endif


#endif // PRLGCC_FI_H
