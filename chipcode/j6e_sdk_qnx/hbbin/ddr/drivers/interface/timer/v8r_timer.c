/**
 *  Horizon Robotics
 *
 *  Copyright (C) 2024 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * @file        v8a_timer.c
 * @brief       C code source file template
 * @details     header file to reference
 * @author      xiaolong.tang@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdbool.h>
#include "interface/sys_console.h"
#include "v8_timer.h"
#include <common/div64.h>
#include <stdint.h>
#include <io/sys_io.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define XTL_MCU_FREQ  40524288UL
//#define XTL_MCU_FREQ  6250000UL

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
 * @NO{S03E04C02U0023}
 * @ASIL{D}
 * @brief Get syscnt required clock for arm v8a architecture
 * @return Syscnt required clock
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t clk_get_syscnt_clk(void)
{
	/**
	 * Temp code, should be calculated from corresponding clock registers
	 */
	return XTL_MCU_FREQ;
}

/**
 * @NO{S03E04C02U0022}
 * @ASIL{D}
 * @brief Set syscnt clock for arm v8a architecture
 * @param[in] freq: Syscnt Clock
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static void arch_timer_set_cntfreq(uint32_t freq)
{
	uint32_t Rd = freq;
	uint32_t tmp;
	uint32_t tmp2;

	__asm(" mcr    p15, 0, %0, c14, c0, 0 ": "=r"(Rd): );
	tmp = 0x800;
	tmp2 = 0;
	__asm(" mcrr p15, 6, %0, %1, c14 ": "=r"(tmp), "=r"(tmp2): ); // CNTHP_CVAL: Counter-timer Hyp Physical CompareValue register
	tmp = 1;	// no mask timer interrupt and enable timer
	__asm(" mcr    p15, 4, %0, c14, c2, 1 ": "=r"(tmp): ); // CNTHP_CTL: Counter-timer Hyp Physical Timer Control register

	return;
}

/**
 * @NO{S03E04C02U0021}
 * @ASIL{D}
 * @brief Get syscnt current work clock for arm v8a architecture
 * @return Syscnt work clock
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t arch_timer_get_cntfreq(void)
{
	uint32_t Rd;
	__asm(" mrc p15, 0, %0, c14, c0, 0 ": "=r"(Rd): );

	return Rd;
}

/**
 * @NO{S03E04C02U0020}
 * @ASIL{D}
 * @brief Get syscnt current ticks for arm v8a architecture
 * @return Syscnt current ticks
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t arch_timer_get_ticks(void)
{
#if 0
	u64 cval;

	isb();
	asm volatile("mrrc p15, 0, %Q0, %R0, c14" : "=r" (cval));
	return cval;
#else
	uint32_t Rd, Rd2;
	uint64_t retVal;

	dsb();
	__asm("mrrc p15, 0, %0, %1, c14" : "=r" (Rd), "=r" (Rd2): );
	dsb();
	retVal = ((uint64_t)Rd2);
	retVal = (retVal << 32);
	dsb();
	retVal |= Rd;
	dsb();

	return retVal;
#endif
}

#define MCU_SYS_REG_BASE_ADDR               0x230f0000
#define MCU_SYSCNT_REG_BASE_ADDR            0x23110000
/**
 * @NO{S03E04C02U0019}
 * @ASIL{D}
 * @brief Arch timer init for arm v8a architecture
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void arch_timer_init(void)
{
	uint64_t freq = 0;
	uint32_t enable = 1;
	uint32_t rdata;

#if 1
	__asm("mcr p15, 0, %0, c14, c2, 1" : "=r" (enable): );

	freq = clk_get_syscnt_clk();
	arch_timer_set_cntfreq(freq);
	arch_timer_get_cntfreq();

	writel(readl(MCU_SYS_REG_BASE_ADDR+0x14) | 1<<14, MCU_SYS_REG_BASE_ADDR+0x14);         // syscnt apb cgm en
	rdata = readl(MCU_SYS_REG_BASE_ADDR+0x14);
	writel(0x02625a00, MCU_SYSCNT_REG_BASE_ADDR+0x10);                                        // count frequency 40M
	writel(readl(MCU_SYSCNT_REG_BASE_ADDR) | 1<<0, MCU_SYSCNT_REG_BASE_ADDR);              // syscnt count enable
#else
	asm("ldr r0, =0x026a5a00");                // 40M
	asm("mcr p15, 0, r0, c14, c0, 0");         // CNTFRQ: Counter-timer Frequency register
	asm("ldr r0, =0x800");
	asm("mov r1, #0");
	asm("mcrr p15, 6, r0, r1, c14");           // CNTHP_CVAL: Counter-timer Hyp Physical CompareValue register
	asm("mov r0, #1");                         // no mask timer interrupt and enable timer
	asm("mcr p15, 4, r0, c14, c2, 1");         // CNTHP_CTL: Counter-timer Hyp Physical Timer Control register
#endif
	return;
}

/**
 * @NO{S03E04C02U0018}
 * @ASIL{D}
 * @brief Get Syscnt state for arm v8a architecture
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
bool arch_timer_get_stat(void)
{
	uint64_t expect_freq = 0;
	uint64_t actual_freq = 0;
	uint64_t start_tick = 0;
	uint64_t end_tick = 0;

	start_tick = arch_timer_get_ticks();
	dmb();
	expect_freq = clk_get_syscnt_clk();
	actual_freq = arch_timer_get_cntfreq();
	if (actual_freq != expect_freq) {
		DDR_LOG(DDR_LOG_WARNING, "actual freq 0x%08x%08x not equal to expect freq 0x%08x%08x \n",
			(uint32_t)(actual_freq>>32), (uint32_t)(actual_freq & (~0x0)),
			(uint32_t)(expect_freq>>32), (uint32_t)(expect_freq & (~0x0)));
		//return UNINIT;
	}

	end_tick = arch_timer_get_ticks();
	if (start_tick == end_tick) {
		DDR_LOG(DDR_LOG_WARNING, "start tick 0x%08x%08x equal to expect end tick 0x%08x%08x \n",
			(uint32_t)(start_tick>>32), (uint32_t)(start_tick & (~0x0)),
			(uint32_t)(end_tick>>32), (uint32_t)(end_tick & (~0x0)));
		//return UNINIT;
	}

	return INITED;
}

/**
 * @NO{S03E04C02U0017}
 * @ASIL{D}
 * @brief Useconds delay for arm v8a architecture
 * @param[in] usec: Useconds count
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void udelay(uint32_t usec)
{
	uint64_t duration = 0;
	uint64_t t;
	uint64_t res;

	duration = arch_timer_get_ticks();
	res = (uint64_t)usec * arch_timer_get_cntfreq();
	do_div(res, MIC_SECS_PER_SECOND);
	duration += res;
	while (1) {
		t = arch_timer_get_ticks();
		if (t >= duration)
			break;
		continue;
		//break;
	}
	return;
}

/**
 * @NO{S03E04C02U0016}
 * @ASIL{D}
 * @brief Get the current time, return the current time microsecond count for v8a architecture
 * @return Microsecond count
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t arch_timer_get_usec(void)
{
	uint64_t tick = 0;
	uint64_t usec = 0;
	uint64_t result;

	tick = arch_timer_get_ticks();
	result = tick * MIC_SECS_PER_SECOND;
	do_div(result, clk_get_syscnt_clk());
	return result;
}
