// qacpp_int128_type_traits.h
//

#ifndef INCLUDED_QACPP_INT128_TYPE_TRAITS
#define INCLUDED_QACPP_INT128_TYPE_TRAITS

#  if defined (__GLIBCXX__)
//
// Helper that adds specializations for extended types so that they return the
// same response as the compiler for the types

namespace std
{
  template <> struct __is_integral_helper< __int128_t > : true_type { };
  template <> struct __is_integral_helper< __uint128_t > : true_type { };

  template <> struct __is_signed_helper< __int128_t, true > : true_type { };
  template <> struct __is_signed_helper< __uint128_t, true > : false_type { };
}

#  endif

#endif
