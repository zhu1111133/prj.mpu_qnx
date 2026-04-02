/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2024 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        v8r_cache.c
 * @brief       C code source file vallate
 * @details     header file to reference
 * @author      peng.liu@horizon.ai
 * @date        2024-05-16
 * @version     v2.0.0
 */

 /*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <common/sys_common.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define CCSIDR_LINE_SIZE_BIT          0U
#define CCSIDR_LINE_SIZE_FIELD        0x7U
#define CCSIDR_ASSOCIATIVITY_BIT      3U
#define CCSIDR_ASSOCIATIVITY_FIELD    0x3ffU
#define CCSIDR_NUM_SETS_BIT           13UL
#define CCSIDR_NUM_SETS_FIELD         0x7fffU
#define CCSIDR_WA_BIT                 28U
#define CCSIDR_WA_FIELD               0x1U
#define CCSIDR_RA_BIT                 29U
#define CCSIDR_RA_FIELD               0x1U
#define CCSIDR_WB_BIT                 30U
#define CCSIDR_WB_FIELD               0x1U
#define CCSIDR_WT_BIT                 31U
#define CCSIDR_WT_FIELD               0x1U

#define DCACHE_WAYS                   (4U)
#define DCACHE_WAY_SHIFT              (30U)
#define DCACHE_WAY_MASK               (3UL << DCACHE_WAY_SHIFT)
#define DCACHE_SETS                   (128U)
#define DCACHE_SET_SHIFT              (6U)
#define DCACHE_SET_MASK               (0x7FUL << DCACHE_SET_SHIFT)

#define CACHE_LINE_SIZE               64U

/* @brief Cache management instructions */
#define DCIVAC(a)               __asm volatile ("mcr p15, 0, %0, c7, c6, 1" : : "r" (a))
#define DCISW(a)                __asm volatile ("mcr p15, 0, %0, c7, c6, 2" : : "r" (a))
#define DCCIMVAC(a)             __asm volatile ("mcr p15, 0, %0, c7, c14, 1" : : "r" (a))
#define DCCISW(a)               __asm volatile ("mcr p15, 0, %0, c7, c14, 2" : : "r" (a))
#define DCCMVAU(a)              __asm volatile ("mcr p15, 0, %0, c7, c11, 1" : : "r" (a))
#define DCCSW(a)                __asm volatile ("mcr p15, 0, %0, c7, c10, 2" : : "r" (a))
#define ICIALLU(a)              __asm volatile ("mcr p15, 0, %0, c7, c5, 0" : : "r" (a))

#define READ_CCSIDR(a)         __asm volatile("mrc p15, 1, %0, c0, c2, 0" : "=r" (val))

#define ALIGNMENT_UP(x, a)        ((x + a - 1)&~((a)-1))
#define ALIGNMENT_DOWN(x, a)        ((x)&~((a)-1))

#define ALIGN_MASK_U32(a)        ((uint32_t)(~((uint32_t)(a) - 1u)))

#define ALIGNMENT_UP_U32(x, a)   ((uint32_t)(((uint32_t)(x) + (uint32_t)(a) - 1u) & ALIGN_MASK_U32(a)))
#define ALIGNMENT_DOWN_U32(x, a) ((uint32_t)((uint32_t)(x) & ALIGN_MASK_U32(a)))

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @NO{S03E04C02U0008}
 * @ASIL{D}
 * @brief The function invalidate data cache by address
 * @param[in] address: invalidate address.
 * @param[in] clean: Clean or not.
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void dcache_invalidate_by_address(uintptr_t address, bool clean)
{
	if(clean) {
		DCCIMVAC(address);
	} else {
		DCIVAC(address);
	}
	dsb();
	isb();
}

/**
 * @NO{S03E04C02U0007}
 * @ASIL{D}
 * @brief The function invalidate data cache by address range
 * @param[in] addr: invalidate start address.
 * @param[in] size: address range
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void dcache_invalidate_range(uint32_t addr, uint32_t size)
{
	uint32_t op_size = ALIGNMENT_UP_U32(size, CACHE_LINE_SIZE);
	uint32_t op_addr = ALIGNMENT_DOWN_U32(addr, CACHE_LINE_SIZE);

	if (size == 0U)
		return;

	do {
		dcache_invalidate_by_address((uintptr_t)op_addr, false);
		op_addr += CACHE_LINE_SIZE;
		op_size -= CACHE_LINE_SIZE;
	} while ( op_size > 0U );
	dsb();
	isb();
}
