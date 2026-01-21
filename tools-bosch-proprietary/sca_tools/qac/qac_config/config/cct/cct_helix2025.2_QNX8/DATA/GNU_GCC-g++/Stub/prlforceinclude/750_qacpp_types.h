// qacpp_types.h
//

#ifndef PRLGCC_INCLUDED_QACPP_TYPES
#define PRLGCC_INCLUDED_QACPP_TYPES

namespace QACPP_TypeSizeHelper
{
  template <typename Type> struct Def;

  // Dummy Placeholder type for when the size is not an exact match for a type setting
  template <> struct Def<void> {
    typedef signed int INT_TYPE;
    typedef unsigned int UINT_TYPE;
    static const unsigned int size = 0;
  };

  template <> struct Def<long long> {
    typedef signed long long INT_TYPE;
    typedef unsigned long long UINT_TYPE;
    static const unsigned long long size = sizeof(long long)*8;
    typedef Def<void> NEXT_TYPE;
  };

  template <> struct Def<long> {
    typedef signed long INT_TYPE;
    typedef unsigned long UINT_TYPE;
    static const unsigned long size = sizeof(long)*8;
    typedef Def<long long> NEXT_TYPE;
  };

  template <> struct Def<int> {
    typedef signed int INT_TYPE;
    typedef unsigned int UINT_TYPE;
    static const unsigned int size = sizeof(int)*8;
    typedef Def<long> NEXT_TYPE;
  };

  template <> struct Def<short> {
    typedef signed short INT_TYPE;
    typedef unsigned short UINT_TYPE;
    static const unsigned int size = sizeof(short)*8;
    typedef Def<int> NEXT_TYPE;
  };

  template <> struct Def<char> {
    typedef signed char INT_TYPE;
    typedef unsigned char UINT_TYPE;
    static const unsigned int size = sizeof(char)*8;
    typedef Def<short> NEXT_TYPE;
  };


  //
  // Search for the type that matches the number of bits specified.
  // Will use sizes for 'int' if one cannot be found.
  template <typename Def, unsigned int S, unsigned int N> struct Search {
    typedef typename Def::NEXT_TYPE NEXT_TYPE;
    typedef typename Search <NEXT_TYPE, NEXT_TYPE::size, N>::TYPE TYPE;
  };

  template <unsigned int S, unsigned int N> struct Search <Def<void>, S, N> {
    typedef Def<void> TYPE;
  };

  template <typename Def, unsigned int S> struct Search <Def, S, S> {
    typedef Def TYPE;
  };
}

# define __intN_t(N, MODE) \
  typedef QACPP_TypeSizeHelper::Search <QACPP_TypeSizeHelper::Def<char>            \
                                        , QACPP_TypeSizeHelper::Def<char>::size    \
                                        , N>::TYPE::INT_TYPE int##N##_t;

# define __u_intN_t(N, MODE) \
  typedef QACPP_TypeSizeHelper::Search <QACPP_TypeSizeHelper::Def<char>            \
                                        , QACPP_TypeSizeHelper::Def<char>::size    \
                                        , N>::TYPE::UINT_TYPE u_int##N##_t;


template < typename Kind, typename Type, typename PromType >
struct __qacpp_type_prom_type {
  typedef Type type;
};

template < typename Kind, typename PromType, unsigned Size = 8>
struct __qacpp_type {
  typedef __qacpp_type<Kind, PromType, Size> self;
  typedef typename __qacpp_type_prom_type<Kind, self, PromType> :: type ArithOpResultType;

  constexpr __qacpp_type ( ) = default;

  template <bool> struct enable_if_helper;
  template <> struct enable_if_helper<true> { typedef void type; } ;

  template < typename K2, typename PT2, unsigned S2 >
  constexpr static bool is_qacpp_type (__qacpp_type<K2, PT2, S2>) { return true; }
  constexpr static bool is_qacpp_type (...) { return false; }

  template <typename T, typename = typename enable_if_helper <__qacpp_is_convertible(T, PromType) >::type >
  constexpr __qacpp_type ( T t ) : m_value ( t ) { }

  template <typename T, typename = typename enable_if_helper <__qacpp_is_convertible(PromType, T) && ! is_qacpp_type (T()) >::type >
  constexpr operator T ( ) const noexcept { return m_value; }
  template <typename T, typename = typename enable_if_helper <__qacpp_is_same(PromType, T) >::type >
  constexpr operator T & ( ) & noexcept { return m_value ; }

  friend constexpr bool              operator <   ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value < rhs.m_value; }
  friend constexpr bool              operator <=  ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value <= rhs.m_value; }
  friend constexpr bool              operator >   ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value > rhs.m_value; }
  friend constexpr bool              operator >=  ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value >= rhs.m_value; }
  friend constexpr bool              operator ==  ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value == rhs.m_value; }
  friend constexpr bool              operator !=  ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value != rhs.m_value; }

#if defined (__cpp_impl_three_way_comparison)
  friend constexpr auto              operator <=> ( __qacpp_type lhs, __qacpp_type rhs ) { return lhs.m_value <=> rhs.m_value; }
#endif

  friend constexpr ArithOpResultType operator -   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value - rhs.m_value; }
  friend constexpr ArithOpResultType operator +   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value + rhs.m_value; }
  friend constexpr ArithOpResultType operator *   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value * rhs.m_value; }
  friend constexpr ArithOpResultType operator /   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value / rhs.m_value; }
  friend constexpr ArithOpResultType operator %   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value % rhs.m_value; }

  friend constexpr ArithOpResultType operator &   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value & rhs.m_value; }
  friend constexpr ArithOpResultType operator |   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value | rhs.m_value; }
  friend constexpr ArithOpResultType operator ^   ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value ^ rhs.m_value; }
  friend constexpr ArithOpResultType operator <<  ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value << rhs.m_value; }
  friend constexpr ArithOpResultType operator >>  ( __qacpp_type lhs, __qacpp_type rhs) { return lhs.m_value >> rhs.m_value; }

  friend constexpr __qacpp_type &    operator -=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value -= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator +=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value += rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator *=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value *= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator /=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value /= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator %=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value %= rhs.m_value; return lhs; }

  friend constexpr __qacpp_type &    operator &=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value &= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator |=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value |= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator ^=  ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value ^= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator <<= ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value <<= rhs.m_value; return lhs; }
  friend constexpr __qacpp_type &    operator >>= ( __qacpp_type lhs, __qacpp_type rhs) { lhs.m_value >>= rhs.m_value; return lhs; }

  constexpr ArithOpResultType        operator ~   ( ) const { return ~m_value; }
  constexpr ArithOpResultType        operator -   ( ) const { return -m_value; }
  constexpr ArithOpResultType        operator +   ( ) const { return +m_value; }
  constexpr bool                     operator !   ( ) const { return ! m_value; }

  constexpr __qacpp_type &           operator++()    { ++m_value; return *this; }
  constexpr __qacpp_type             operator++(int) { __qacpp_type tmp = *this; ++m_value; return tmp; }
  constexpr __qacpp_type &           operator--()    { --m_value; return *this; }
  constexpr __qacpp_type             operator--(int) { __qacpp_type tmp = *this; --m_value; return tmp; }

private:
#if defined (__cplusplus) && (__cplusplus >= 201103L)
  static_assert (Size >= 8 && ((Size % 8) == 0), "Size should be size in bits and assumes 8 bits per byte");
#endif
  union {
    PromType m_value;
    unsigned char m_data [ Size / 8 ];
  };
} ;

#if ( ( __QACPP_MAJOR__ < 41 ) || ( defined( __clang__ ) && ( __cplusplus < 201103L ) ) )

class __qacpp_char16_type;
class __qacpp_char32_type;

template < typename IntegralType, typename PromType >
struct __qacpp_type_prom_type<__qacpp_char16_type, IntegralType, PromType> { typedef PromType type; };

template < typename IntegralType, typename PromType >
struct __qacpp_type_prom_type<__qacpp_char32_type, IntegralType, PromType> { typedef PromType type; };

#  if ( defined( __clang__ ) && ( __cplusplus < 201103L ) )
typedef __qacpp_type < __qacpp_char16_type, int, 16 > __char16_t ;
typedef __qacpp_type < __qacpp_char32_type, int, 32 > __char32_t ;
#  else
typedef __qacpp_type < __qacpp_char16_type, int, 16 > char16_t ;
typedef __qacpp_type < __qacpp_char32_type, int, 32 > char32_t ;
#  endif

#elif defined( __clang__ )

typedef char16_t __char16_t ;
typedef char32_t __char32_t ;

#endif

// PR-25924:  Very limited support for the 128 bit types. (see also -cre in ver-all.ext)
typedef __qacpp_type < class __qacpp_int128_type, long long, 128 > __int128 ;
typedef __qacpp_type < class __qacpp_uint128_type, unsigned long long, 128 > __qacpp_uint128 ;
typedef __int128 __int128_t;
typedef __qacpp_uint128 __uint128_t;

// QCT-57159:  Very limited support for extended floating point types

typedef __qacpp_type < class __qacpp_binary_float16_type, float, 16 > __qacpp_bf16 ;

namespace __gnu_cxx
{
  constexpr __qacpp_bf16 operator""bf16 (long double f) { return __qacpp_bf16 ( f ); }
}

#  if ! defined (_Float16) && defined (__FLT16_DIG__)
typedef __qacpp_type < class __qacpp_float_type, float, 16 > __qacpp_Float16;
constexpr __qacpp_Float16 operator""F16 (long double f) { return __qacpp_Float16 ( f ); }
#define _Float16 __qacpp_Float16
#  endif
#  if ! defined (_Float32) && defined (__FLT32_DIG__)
typedef __qacpp_type < class __qacpp_float_type, float, 32 > __qacpp_Float32;
constexpr __qacpp_Float32 operator""F32 (long double f) { return __qacpp_Float32 ( f ); }
constexpr __qacpp_Float32 __builtin_huge_valf32 () { return __qacpp_Float32 ( __FLT32_MAX__ ); }
constexpr __qacpp_Float32 __builtin_nanf32 ( const char * ) { return __qacpp_nan(float); }
constexpr __qacpp_Float32 __builtin_nansf32 ( const char * ) { return __qacpp_nan(float); }
#define _Float32 __qacpp_Float32
#  endif
#  if ! defined (_Float32x) && defined (__FLT32X_DIG__)
typedef __qacpp_type < class __qacpp_float_type, float, 32 > __qacpp_Float32x;
#define _Float32x __qacpp_Float32x
#  endif
#  if ! defined (_Float64) && defined (__FLT64_DIG__)
typedef __qacpp_type < class __qacpp_float_type, double, 64 > __qacpp_Float64;
constexpr __qacpp_Float64 operator""F64 (long double f) { return __qacpp_Float64 ( f ); }
constexpr __qacpp_Float64 __builtin_huge_valf64 () { return __qacpp_Float64 ( __FLT64_MAX__ ); }
constexpr __qacpp_Float64 __builtin_nanf64 ( const char * ) { return __qacpp_nan(double); }
constexpr __qacpp_Float64 __builtin_nansf64 ( const char * ) { return __qacpp_nan(double); }
#define _Float64 __qacpp_Float64
#  endif
#  if ! defined (_Float64x) && defined (__FLT64X_DIG__)
typedef __qacpp_type < class __qacpp_float_type, double, 64 > __qacpp_Float64x;
#define _Float64x __qacpp_Float64x
#  endif
#  if ! defined (_Float128) && defined (__FLT128_DIG__)
typedef __qacpp_type < class __qacpp_float_type, long double, 128 > __qacpp_Float128;
constexpr __qacpp_Float128 operator""F128 (long double f) { return __qacpp_Float128 ( f ); }
constexpr __qacpp_Float128 __builtin_huge_valf128 () { return __qacpp_Float128 ( __FLT128_MAX__ ); }
constexpr __qacpp_Float128 __builtin_nanf128 ( const char * ) { return __qacpp_nan(long double); }
constexpr __qacpp_Float128 __builtin_nansf128 ( const char * ) { return __qacpp_nan(long double); }
#define _Float128 __qacpp_Float128
#  endif
#  if ! defined (_Float128x) && defined (__FLT128X_DIG__)
typedef __qacpp_type < class __qacpp_float_type, long double, 128 > __qacpp_Float128x;
#define _Float128x __qacpp_Float128x
#  endif

#endif
