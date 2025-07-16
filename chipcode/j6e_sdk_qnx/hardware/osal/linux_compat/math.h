#ifndef __COMPAT_MATH_H
#define __COMPAT_MATH_H 

#include "types.h"

# define do_div(n,base) ({					\
	uint32_t __base = (base);				\
	uint32_t __rem;						\
	__rem = (uint32_t)(((uint64_t)(n)) % __base);			\
	(n) = ((uint64_t)(n)) / __base;				\
	__rem;							\
 })

static inline u64 div_u64_rem(u64 dividend, u32 divisor, u32 *remainder)
{
	*remainder = do_div(dividend, divisor);
	return dividend;
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline u64 div_u64(u64 dividend, u32 divisor)
{
	u32 remainder;
	return div_u64_rem(dividend, divisor, &remainder);
}

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
static inline u64 div64_u64(u64 dividend, u64 divisor)
{
    return dividend / divisor;
}
#endif
