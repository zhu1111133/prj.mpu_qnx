#ifndef __GPIO_OSDEP_H__
#define __GPIO_OSDEP_H__

#include "osal.h"

#define MAX_BANK 	(5u)
#define BANK_SZ 	(8u)
#define MAX_LINE	(MAX_BANK * BANK_SZ)

#define __KERNEL_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))

#define BITS_PER_TYPE(type)	(sizeof(type) * BITS_PER_BYTE)

#define BITMAP_LAST_WORD_MASK(nbits) (~0UL >> ((unsigned int)(-(nbits)) & ((unsigned int)BITS_PER_LONG - 1U)))

#define DECLARE_BITMAP(name, bits) \
	unsigned long name[BITS_TO_LONGS(bits)]

#define bitmap_size(nbits)	(ALIGN(nbits, BITS_PER_LONG) / BITS_PER_BYTE)

#define for_each_set_bit(bit, addr, size) \
	for ((bit) = osal_find_first_bit((addr), (unsigned long)(size));		\
	     (bit) < (size);					\
	     (bit) = osal_find_next_bit((addr), (unsigned long)(size), (unsigned long)(bit) + 1UL))

#define osal_list_for_each_safe_reverse(pos, n, head) \
    for (pos = (head)->prev, n = pos->prev; pos != (head); \
         pos = n, n = pos->prev)


/**
 * assign_bit - Assign value to a bit in memory
 * @nr: the bit to set
 * @addr: the address to start counting from
 * @value: the value to assign
 */
static inline void assign_bit(long nr, volatile unsigned long *addr,
				       bool value)
{
	if (value)
		osal_set_bit((unsigned int)nr, addr);
	else
		osal_clear_bit((unsigned int)nr, addr);
}

static inline void bitmap_copy(unsigned long *dst, const unsigned long *src,
			unsigned int nbits)
{
	*dst = *src;
}

static inline bool bitmap_and(unsigned long *dst, const unsigned long *src1,
			const unsigned long *src2, unsigned int nbits)
{
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return (*dst = *src1 & *src2 & BITMAP_LAST_WORD_MASK((int)nbits)) != 0;
}

static inline void bitmap_or(unsigned long *dst, const unsigned long *src1,
			const unsigned long *src2, unsigned int nbits)
{
	*dst = *src1 | *src2;
}

static inline bool bitmap_empty(const unsigned long *src, unsigned int nbits)
{
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return ! (*src & BITMAP_LAST_WORD_MASK(nbits));
}

static inline void bitmap_xor(unsigned long *dst, const unsigned long *src1,
			const unsigned long *src2, unsigned int nbits)
{
	*dst = *src1 ^ *src2;
}

static inline void bitmap_zero(unsigned long *dst, unsigned int nbits)
{
	*dst = 0;
}
#endif