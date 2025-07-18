/*
 * Copyright 2022, Horizon Robotics
 */

#ifndef __osal_BITOPS_H__
#define __osal_BITOPS_H__

#ifdef OSAL_FREERTOS
#include <stdint.h>
#include <stddef.h>
#endif

#include "osal_common_atomic.h"

//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
#define BITS_PER_BYTE  8UL
#define BYTES_PER_32BIT 4UL
#define BYTES_PER_LONG __SIZEOF_LONG__
#define BITS_PER_LONG ((unsigned long)BYTES_PER_LONG * BITS_PER_BYTE)
#define BITS_PER_LONG_LONG 64

#define BIT_MASK(nr)        ((size_t)(1) << ((nr) % BITS_PER_LONG))
#define BIT_WORD(nr)        ((nr) / BITS_PER_LONG)
#define BIT(nr)         (1UL << (nr))
#define BIT_ULL(nr)     (1ULL << (nr))
#define BIT_ULL_MASK(nr)    (1ULL << ((nr) % BITS_PER_LONG_LONG))
#define BIT_ULL_WORD(nr)    ((nr) / BITS_PER_LONG_LONG)

#define BITS_PER_TYPE(type)     (sizeof(type) * BITS_PER_BYTE)
#define DIV_ROUND_UP(n, d)  	(((n) + (d) - 1U) / (d))
#define BITS_TO_LONGS(nr)       DIV_ROUND_UP(nr, BITS_PER_TYPE(long))
#define BITS_TO_U64(nr)         DIV_ROUND_UP(nr, BITS_PER_TYPE(uint64_t))
#define BITS_TO_U32(nr)         DIV_ROUND_UP(nr, BITS_PER_TYPE(uint32_t))
#define BITS_TO_BYTES(nr)       DIV_ROUND_UP(nr, BITS_PER_TYPE(char))

#define GENMASK_INPUT_CHECK(h, l) 0

#define __GENMASK_ULL(h, l) \
	(((~(0ULL)) - ((1ULL) << (l)) + 1) & \
	 (~(0ULL) >> (BITS_PER_LONG_LONG - 1 - (h))))
#define GENMASK_ULL(h, l) \
	(GENMASK_INPUT_CHECK(h, l) + __GENMASK_ULL(h, l))


static inline uint32_t __osal_cmn_ffs(uint64_t word)
{
    return (uint32_t)__builtin_ctzll(word);
}

static inline uint32_t __osal_cmn_ffz(uint64_t word)
{
    return (uint32_t)__builtin_ctzll(~word);
}

static inline uint32_t __osal_cmn_fls(uint64_t word)
{
    return (uint32_t)BITS_PER_LONG - (uint32_t)__builtin_clzll(word) - 1U;
}

#define __osal_bitops_min(a, b) ((a) > (b) ? (b) : (a))


/**
 * @brief set a bit to 1
 *
 * @param[in] nr: indicate which bit to set
 * @param[in]  p:  the start memory to operate
 */
static inline void osal_cmn_set_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t mask = (size_t)BIT_MASK(bit);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_or((osal_atomic_t *)p, (osal_atomic_t)mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_long_or((osal_atomic_long_t *)p, (osal_atomic_long_t)mask);
	}
}

/**
 * @brief clear a bit to 0
 *
 * @param[in] nr: indicate which bit to clear
 * @param[in]  p: the start memory to operate
 */
static inline void osal_cmn_clear_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t mask = (size_t)BIT_MASK(bit);
	size_t tmp_mask = ~mask;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_and((osal_atomic_t *)p, (osal_atomic_t)tmp_mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_long_and((osal_atomic_long_t *)p, (osal_atomic_long_t)tmp_mask);
	}
}

/**
 * @brief change a bit from 0 to 1 or 1 to 0
 *
 * @param[in] nr: indicate which bit to change
 * @param[in]  p: the start memory to operate
 */
static inline void osal_cmn_change_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t mask = (size_t)BIT_MASK(bit);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_xor((osal_atomic_t *)p, (osal_atomic_t)mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)__osal_cmn_atomic_long_xor((osal_atomic_long_t *)p, (osal_atomic_long_t)mask);
	}
}

/**
 * @brief check if the bit is 1 and set if not
 *
 * @param[in] nr: indicate which bit to check
 * @param[in]  p: the start memory to operate
 *
 * @return 1 if old bit is 1, 0 if old bit is 0
 */
static inline uint32_t osal_cmn_test_and_set_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t old;
	size_t mask = (size_t)BIT_MASK(bit);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_or((osal_atomic_t *)p, (osal_atomic_t)mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_long_or((osal_atomic_long_t *)p, (osal_atomic_long_t)mask);
	}
	return (((old & mask) != 0UL) ? 1U : 0U);
}

/**
 * @brief check if the bit is 1, clear it if it is.
 *
 * @param[in] nr: indicate which bit to check
 * @param[in]  p: the start memory to operate
 *
 * @return 1 if old bit is 1, 0 if old bit is 0
 */
static inline int32_t osal_cmn_test_and_clear_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t old;
	size_t mask = (size_t)BIT_MASK(bit);
	size_t tmp_mask = ~mask;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_and((osal_atomic_t *)p, (osal_atomic_t)tmp_mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_long_and((osal_atomic_long_t *)p, (osal_atomic_long_t)tmp_mask);
	}

	return (((old & mask) != 0UL) ? 1 : 0);
}

/**
 * @brief check if the bit is 1, change it if it is.
 *
 * @param[in] nr: indicate which bit to check
 * @param[in]  p: the start memory to operate
 *
 * @return 1 if old bit is 1, 0 if old bit is 0
 */
static inline uint32_t osal_cmn_test_and_change_bit(uint32_t bit, volatile uint64_t *p)
{
	size_t old;
	size_t mask = (size_t)BIT_MASK(bit);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = (size_t *)p + BIT_WORD(bit);

	if (sizeof((size_t)0) == BYTES_PER_32BIT) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_xor((osal_atomic_t *)p, (osal_atomic_t)mask);
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		old = (size_t)__osal_cmn_atomic_long_xor((osal_atomic_long_t *)p, (osal_atomic_long_t)mask);
	}

	return (((old & mask) != 0UL) ? 1U : 0U);
}

/**
 * @brief check if the bit is 1.
 *
 * @param[in] nr: indicate which bit to check
 * @param[out] p: the start memory to operate
 *
 * @return 1 if bit nr is 1, 0 if bit nr is 0
 */
static inline uint32_t osal_cmn_test_bit(uint32_t bit, const volatile uint64_t *p)
{
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return ((1UL & (((size_t *)p)[BIT_WORD(bit)] >> (bit & (BITS_PER_LONG-1UL)))) == 1UL) ? 1U : 0U;
}

/**
 * @brief find the position of first bit 1 from a memory address
 *
 * @param[in] size: max number of bits to find
 * @param[in] p: the start memory to find
 *
 * @return [0,size): the position of bit 1
 *             size: bit 1 is not found
 */
static inline size_t osal_cmn_find_first_bit(const uint64_t *addr, size_t size)
{
	size_t i;

	for (i = 0UL; i * BITS_PER_LONG < size; i++) {
		if (addr[i])
			return __osal_bitops_min(i * BITS_PER_LONG + __osal_cmn_ffs(addr[i]), size);
	}

	return size;
}

/**
 * @brief find the position of first bit 0 from a memory address
 *
 * @param[in] size: max number of bits to find
 * @param[in]    p: the start memory to find
 *
 * @return [0,size): the postion of bit 0
 *             size: bit 0 is not found
 */
static inline size_t osal_cmn_find_first_zero_bit(const uint64_t *addr, size_t size)
{
	size_t i;

	for (i = 0UL; i * BITS_PER_LONG < size; i++) {
		if (addr[i] != ~0UL)
			return __osal_bitops_min(i * BITS_PER_LONG + __osal_cmn_ffz(addr[i]), size);
	}

	return size;
}

#endif
