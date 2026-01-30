/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_BITOPS_H__
#define __OSAL_QNX_BITOPS_H__

#include "../common/inc/osal_common_bitops.h"
/**
 * @brief set a bit to 1
 *
 * @param[in] nr: indicate which bit to set
 * @param[out] p:  the start memory to operate
 */
static inline void osal_set_bit(uint32_t nr, volatile uint64_t *p)
{
	osal_cmn_set_bit(nr, p);
}

/**
 * @brief clear a bit to 0
 *
 * @param[in] nr: indicate which bit to clear
 * @param[out] p: the start memory to operate
 */
static inline void osal_clear_bit(uint32_t nr, volatile uint64_t *p)
{
	osal_cmn_clear_bit(nr, p);
}

/**
 * @brief change a bit from 0 to 1 or 1 to 0
 *
 * @param[in] nr: indicate which bit to change
 * @param[out] p: the start memory to operate
 */
static inline void osal_change_bit(uint32_t nr, volatile uint64_t *p)
{
	osal_cmn_change_bit(nr, p);
}

/**
 * @brief check if the bit is 1 and set if not
 *
 * @param[in] nr: indicate which bit to check
 * @param[out] p: the start memory to operate
 *
 * @return true if old bit is 1, false if old bit is 0
 */
static inline bool osal_test_and_set_bit(uint32_t nr, volatile uint64_t *p)
{
	return (osal_cmn_test_and_set_bit(nr, p) != 0U) ? true : false;
}

/**
 * @brief check if the bit is 1, clear it if it is.
 *
 * @param[in] nr: indicate which bit to check
 * @param[out] p: the start memory to operate
 *
 * @return true if old bit is 1, false if old bit is 0
 */
static inline bool osal_test_and_clear_bit(uint32_t nr, volatile uint64_t *p)
{
	return (osal_cmn_test_and_clear_bit(nr, p) != 0) ? true : false;
}

/**
 * @brief check if the bit nr is 1.
 *
 * @param[in] nr: indicate which bit to check
 * @param[out] p: the start memory to operate
 *
 * @return true if bit nr is 1, false if bit nr is 0
 */
static inline bool osal_test_bit(uint32_t nr, const volatile uint64_t *p)
{
	return (osal_cmn_test_bit(nr, p) != 0U) ? true : false;
}

/**
 * @brief check if the bit is 1, change it if it is.
 *
 * @param[in] nr: indicate which bit to check
 * @param[out] p: the start memory to operate
 *
 * @return true if old bit is 1, false if old bit is 0
 */
static inline bool osal_test_and_change_bit(uint32_t nr, volatile uint64_t *p)
{
	return (osal_cmn_test_and_change_bit(nr, p) != 0U) ? true : false;
}

/**
 * @brief find the position of first bit 1 from a memory address
 *
 * @param[in] size: max number of bits to find
 * @param[in] p: the start memory to find
 *
 * @return [0,size): the postion of bit 1
 *             size: bit 1 is not found
 */
static inline size_t osal_find_first_bit(const uint64_t *addr, size_t size)
{
	return osal_cmn_find_first_bit(addr, size);
}

/**
 * @brief find the position of first bit 0 from a memory address
 *
 * @param[in] size: max number of bits to find
 * @param[in] p: the start memory to find
 *
 * @return [0,size): the postion of bit 0
 *             size: bit 0 is not found
 */
static inline size_t osal_find_first_zero_bit(const uint64_t *addr, size_t size)
{
	return osal_cmn_find_first_zero_bit(addr, size);
}

#define BITOP_WORD(nr)		((nr) / BITS_PER_LONG)
/**
 * @brief find the next set bit 1 in a memory region
 *
 * @param[in] addr: The address to base the search on
 * @param[in] offset: The bitnumber to start searching at
 * @param[in] size: The maximum size to search
 *
 * @return [offset, size): the postion of bit 1
 *             size: bit 1 is not found
 */
static inline unsigned long osal_find_next_bit(const unsigned long *addr, unsigned long size,
		unsigned long offset)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	const unsigned long *p = addr + BITOP_WORD(offset);
	unsigned long result = offset & ~(BITS_PER_LONG-1UL);
	unsigned long tmp;

	if (offset >= size)
		return size;
	size -= result;
	offset %= BITS_PER_LONG;
	if (offset) {
		tmp = *(p++);
		tmp &= (~0UL << offset);
		if (size < BITS_PER_LONG)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_first;
		if (tmp)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_middle;
		size -= BITS_PER_LONG;
		result += BITS_PER_LONG;
	}
	while (size & ~(BITS_PER_LONG-1UL)) {
		if ((tmp = *(p++)))
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_middle;
		result += BITS_PER_LONG;
		size -= BITS_PER_LONG;
	}
	if (size == 0UL)
		return result;
	tmp = *p;

found_first:
	tmp &= (~0UL >> (BITS_PER_LONG - size));
	if (tmp == 0UL) 	/* Are any bits set? */
		return result + size;	/* Nope. */
found_middle:
	return result + (unsigned long)ffsl((long)tmp) - 1UL;
}

/**
 * @brief find the next zero set 0 in a memory region
 *
 * @param[in] addr: The address to base the search on
 * @param[in] offset: The bitnumber to start searching at
 * @param[in] size: The maximum size to search
 *
 * @return [offset, size): the postion of bit 0
 *             size: bit 0 is not found
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static inline long osal_find_next_zero_bit(const unsigned long *addr, unsigned long size,
		unsigned long offset)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	const unsigned long *p = addr + BITOP_WORD(offset);
	unsigned long result = offset & ~(BITS_PER_LONG-1UL);
	unsigned long tmp;

	if (offset >= size)
		return (long)size;
	size -= result;
	offset %= BITS_PER_LONG;
	if (offset) {
		tmp = *(p++);
		tmp |= ~0UL >> (BITS_PER_LONG - offset);
		if (size < BITS_PER_LONG)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_first;
		if (~tmp)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_middle;
		size -= BITS_PER_LONG;
		result += BITS_PER_LONG;
	}
	while (size & ~(BITS_PER_LONG-1UL)) {
		if (~(tmp = *(p++)))
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto found_middle;
		result += BITS_PER_LONG;
		size -= BITS_PER_LONG;
	}
	if (size == 0UL)
		return (long)result;
	tmp = *p;

found_first:
	tmp |= ~0UL << size;
	if (tmp == ~0UL)	/* Are any bits zero? */
		return ((long)result + (long)size);	/* Nope. */
found_middle:
	tmp = ~tmp;
	return ((long)result + (long)ffsl((long)tmp) - 1L);
}
#endif
