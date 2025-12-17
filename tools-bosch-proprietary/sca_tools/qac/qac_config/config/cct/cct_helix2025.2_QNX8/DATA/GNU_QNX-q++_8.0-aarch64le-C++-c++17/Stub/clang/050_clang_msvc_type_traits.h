#ifndef _clang_msvc_type_traits_INCLUDE
#define _clang_msvc_type_traits_INCLUDE

// Fix some problems with type_traits when using MSVS headers with Clang.
// This is based on some MS stub headers.
#if _MSC_VER >= 1913
#define _EMIT_CLRCALL(FUNC, OPT1, OPT2, OPT3)
#define _EMIT_FASTCALL(FUNC, OPT1, OPT2, OPT3)
#define _EMIT_STDCALL(FUNC, OPT1, OPT2, OPT3)
#define _EMIT_THISCALL(FUNC, OPT1, OPT2, OPT3)
#define _EMIT_VECTORCALL(FUNC, OPT1, OPT2, OPT3)
#else
#define _EMIT_CLRCALL(FUNC, OPT1, OPT2)
#define _EMIT_FASTCALL(FUNC, OPT1, OPT2)
#define _EMIT_STDCALL(FUNC, OPT1, OPT2)
#define _EMIT_THISCALL(FUNC, OPT1, OPT2)
#define _EMIT_VECTORCALL(FUNC, OPT1, OPT2)
#endif

#if (defined __QACPP_MAJOR__) && (__QACPP_MAJOR__ <= 70)

#  define __is_constructible(X, ...) (::__qacpp_helpers::is_constructible<X, ## __VA_ARGS__>::value)
#  define __is_trivially_constructible(X, ...) (__is_constructible(X, ## __VA_ARGS__) && __qacpp_is_trivially_constructible(X, ## __VA_ARGS__))
#  define __is_destructible(X) (::__qacpp_helpers::is_destructible<X>::value)
#  define __is_trivially_assignable(X,Y) __qacpp_is_trivially_assignable(X, Y)
#  define __is_assignable(X,Y) (::__qacpp_helpers::is_assignable<X, Y>::value)
#  define __is_nothrow_constructible(x,...) true
#  define __is_nothrow_assignable(x,y) true
#  define __is_nothrow_destructible(x) true
#  define __is_trivially_destructible(T) false
#  define __has_trivial_destructor(T) (::__qacpp_helpers::is_trivially_destructible<T>::value)

#else

#  define __is_constructible            __qacpp_is_constructible
#  define __is_trivially_constructible  __qacpp_is_trivially_constructible
#  define __is_nothrow_constructible    __qacpp_is_nothrow_constructible

#  define __is_destructible             __qacpp_is_destructible
#  define __is_trivially_destructible   __qacpp_is_trivially_destructible
#  define __is_nothrow_destructible     __qacpp_is_nothrow_destructible
#  define __has_trivial_destructor      __qacpp_has_trivial_destructor

#  define __is_trivially_assignable     __qacpp_is_trivially_assignable
#  define __is_assignable               __qacpp_is_assignable
#  define __is_nothrow_assignable       __qacpp_is_nothrow_assignable

#endif

#define __has_unique_object_representations(x) true

#if ! defined (__builtin_bit_cast)

template<typename _T1, typename _T2>
constexpr _T1 __qacpp_bit_cast(_T2 from)
{
  return from;
}
#  define __builtin_bit_cast(_T1, _val) __qacpp_bit_cast<_T1>(_val)

#endif

#define __is_member_function_pointer(x) _Is_memfunptr < remove_cv_t < x >> :: _Bool_type :: value
#define __is_member_object_pointer(x) _Is_member_object_pointer < remove_cv_t < x >> ::value
#define __is_member_pointer(x) __is_member_object_pointer(x) || __is_member_function_pointer(x)

#define __builtin_rotateleft8(x,y) 1
#define __builtin_rotateleft16(x,y) 1
#define __builtin_rotateleft32(x,y) 1
#define __builtin_rotateleft64(x,y) 1
#define __builtin_rotateright8(x,y) 1
#define __builtin_rotateright16(x,y) 1
#define __builtin_rotateright32(x,y) 1
#define __builtin_rotateright64(x,y) 1

#define __cpp_noexcept_function_type 201510
#define _HAS_CONDITIONAL_EXPLICIT 0
#define __is_aggregate(type) __qacpp_is_aggregate(type)

#endif // _clang_msvc_type_traits_INCLUDE
