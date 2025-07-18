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

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define XTL_MCU_FREQ  40000000UL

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
 * @NO{S03E04C03U0023}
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

static void arch_timer_set_cntfreq(uint64_t freq)
{
	asm volatile ("msr cntfrq_el0, %0" ::"r"(freq));
	return;
}

/**
 * @NO{S03E04C03U0021}
 * @ASIL{D}
 * @brief Get syscnt current work clock for arm v8a architecture
 * @return Syscnt work clock
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t arch_timer_get_cntfreq(void)
{
	uint64_t freq;
	asm volatile ("mrs %0, cntfrq_el0" : "=r"(freq));
	return freq;
}

/**
 * @NO{S03E04C03U0020}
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
	uint64_t tick = 0;
	asm volatile ("mrs %0, cntpct_el0" : "=r"(tick));
	return tick;
}

/**
 * @NO{S03E04C03U0019}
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

	freq = clk_get_syscnt_clk();
	arch_timer_set_cntfreq(freq);
	return;
}

/**
 * @NO{S03E04C03U0018}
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
	uint64_t freq = 0;

	freq = clk_get_syscnt_clk();
	if (arch_timer_get_cntfreq() != freq)
		return UNINIT;
	return INITED;
}

/**
 * @NO{S03E04C03U0017}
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

	duration = arch_timer_get_ticks();
	duration += (usec * arch_timer_get_cntfreq()) / MIC_SECS_PER_SECOND;
	while (arch_timer_get_ticks() < duration) {
		continue;
	}
	return;
}

/**
 * @NO{S03E04C03U0016}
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

	tick = arch_timer_get_ticks();
	usec = (tick * MIC_SECS_PER_SECOND) / arch_timer_get_cntfreq();
	return usec;
}
