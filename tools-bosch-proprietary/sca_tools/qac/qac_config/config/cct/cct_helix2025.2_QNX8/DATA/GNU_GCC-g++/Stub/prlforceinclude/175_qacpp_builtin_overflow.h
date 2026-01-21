// 150_qacpp_builtin_overflow.h
//

#ifndef INCLUDED_150_QACPP_BUILTIN_OVERFLOW
#define INCLUDED_150_QACPP_BUILTIN_OVERFLOW

//
// ADD
//

template <typename type1, typename type2, typename type3 = decltype(type1{}+type2{})>
constexpr bool __builtin_add_overflow (type1 a, type2 b, type3 *res)
{
  *res = a + b;
  return false;
}

constexpr bool __builtin_sadd_overflow (int a, int b, int *res) { return __builtin_add_overflow (a, b, res); }
constexpr bool __builtin_saddl_overflow (long a, long b, long *res) { return __builtin_add_overflow (a, b, res); }
constexpr bool __builtin_saddll_overflow (long long a, long long b, long long *res) { return __builtin_add_overflow (a, b, res); }
constexpr bool __builtin_uadd_overflow (unsigned a, unsigned b, unsigned *res) { return __builtin_add_overflow (a, b, res); }
constexpr bool __builtin_uaddl_overflow (unsigned long a, unsigned long b, unsigned long *res) { return __builtin_add_overflow (a, b, res); }
constexpr bool __builtin_uaddll_overflow (unsigned long long a, unsigned long long b, unsigned long long *res) { return __builtin_add_overflow (a, b, res); }


template <typename type1, typename type2, typename type3 = decltype(type1{}*type2{})>
constexpr bool __builtin_mul_overflow (type1 a, type2 b, type3 *res)
{
  *res = a * b;
  return false;
}

constexpr bool __builtin_smul_overflow (int a, int b, int *res) { return __builtin_mul_overflow (a, b, res); }
constexpr bool __builtin_smull_overflow (long a, long b, long *res) { return __builtin_mul_overflow (a, b, res); }
constexpr bool __builtin_smulll_overflow (long long a, long long b, long long *res) { return __builtin_mul_overflow (a, b, res); }
constexpr bool __builtin_umul_overflow (unsigned a, unsigned b, unsigned *res) { return __builtin_mul_overflow (a, b, res); }
constexpr bool __builtin_umull_overflow (unsigned long a, unsigned long b, unsigned long *res) { return __builtin_mul_overflow (a, b, res); }
constexpr bool __builtin_umulll_overflow (unsigned long long a, unsigned long long b, unsigned long long *res) { return __builtin_mul_overflow (a, b, res); }

template <typename type1, typename type2, typename type3 = decltype(type1{}-type2{})>
constexpr bool __builtin_sub_overflow (type1 a, type2 b, type3 *res)
{
  *res = a - b;
  return false;
}

constexpr bool __builtin_ssub_overflow (int a, int b, int *res) { return __builtin_sub_overflow (a, b, res); }
constexpr bool __builtin_ssubl_overflow (long a, long b, long *res) { return __builtin_sub_overflow (a, b, res); }
constexpr bool __builtin_ssubll_overflow (long long a, long long b, long long *res) { return __builtin_sub_overflow (a, b, res); }
constexpr bool __builtin_usub_overflow (unsigned a, unsigned b, unsigned *res) { return __builtin_sub_overflow (a, b, res); }
constexpr bool __builtin_usubl_overflow (unsigned long a, unsigned long b, unsigned long *res) { return __builtin_sub_overflow (a, b, res); }
constexpr bool __builtin_usubll_overflow (unsigned long long a, unsigned long long b, unsigned long long *res) { return __builtin_sub_overflow (a, b, res); }

#endif
