#ifndef __GPIO_OSDEP_H__
#define __GPIO_OSDEP_H__

#include "osal.h"

#define MAX_BANK 5
#define BANK_SZ 8
#define MAX_LINE	(MAX_BANK * BANK_SZ)

#define __KERNEL_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))

#define BITS_PER_TYPE(type)	(sizeof(type) * BITS_PER_BYTE)

#define BITMAP_LAST_WORD_MASK(nbits) (~0UL >> (-(nbits) & (BITS_PER_LONG - 1)))

#define DECLARE_BITMAP(name, bits) \
	unsigned long name[BITS_TO_LONGS(bits)]

#define bitmap_size(nbits)	(ALIGN(nbits, BITS_PER_LONG) / BITS_PER_BYTE)

#define for_each_set_bit(bit, addr, size) \
	for ((bit) = osal_find_first_bit((addr), (size));		\
	     (bit) < (size);					\
	     (bit) = osal_find_next_bit((addr), (size), (bit) + 1))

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
		osal_set_bit(nr, addr);
	else
		osal_clear_bit(nr, addr);
}

static inline void bitmap_copy(unsigned long *dst, const unsigned long *src,
			unsigned int nbits)
{
	*dst = *src;
}

static inline bool bitmap_and(unsigned long *dst, const unsigned long *src1,
			const unsigned long *src2, unsigned int nbits)
{
	return (*dst = *src1 & *src2 & BITMAP_LAST_WORD_MASK(nbits)) != 0;
}

static inline void bitmap_or(unsigned long *dst, const unsigned long *src1,
			const unsigned long *src2, unsigned int nbits)
{
	*dst = *src1 | *src2;
}

static inline bool bitmap_empty(const unsigned long *src, unsigned nbits)
{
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