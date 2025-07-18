/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <platform.h>
#include <rpmsg_env.h>
#include <xtensa/xos.h>
#include "platform/j6/rpmsg_platform.h"
//#include "hwspinlock/hwspinlock.h"

#if defined(RL_USE_ENVIRONMENT_CONTEXT) && (RL_USE_ENVIRONMENT_CONTEXT == 1)
#error "This RPMsg-Lite port requires RL_USE_ENVIRONMENT_CONTEXT set to 0"
#endif

#define APP_MU_IRQ_PRIORITY (3U)
#define DSP_ID_ERROR        (-1)
#define TIMEOUT_ERROR       (-2)

#define SLEEP_TIME (1) // ms
#define WAIT_ACORE_COMPLETION_TIME (5) //ms
#define TRY_SLEEP_TIMES ((WAIT_ACORE_COMPLETION_TIME)/(SLEEP_TIME)) //times

#if 0
static void platform_global_isr_disable(void)
{
	__asm volatile("cpsid i");
}

static void platform_global_isr_enable(void)
{
	__asm volatile("cpsie i");
}
#endif

int32_t platform_init_interrupt(uint32_t vector_id, void *isr_data)
{
	(void)env_register_isr(vector_id, isr_data);
	return 0;
}

int32_t platform_deinit_interrupt(uint32_t vector_id)
{
	(void)env_unregister_isr(vector_id);
 	return 0;
}

void platform_notify(uint32_t vector_id)// This is rpmsg framework func,NO need change
{
	int32_t ret;
	uint32_t dsp_id;

	dsp_id = xthal_get_prid();
	ret = vdsp_vic_int_to_acore(dsp_id, IPI_REASON_RPMSG);
	if(ret) {
		printf("vdsp_vic_int_to_acore failed, ret = %d\n", ret);
	}
}

#if 0
/**
 * platform_time_delay
 *
 * param num_msec Delay time in ms.
 *
 * This is not an accurate delay, it ensures at least num_msec passed when return.
 */
void platform_time_delay(uint32_t num_msec)
{

}

/**
 * platform_in_isr
 *
 * Return whether CPU is processing IRQ
 *
 * return True for IRQ, false otherwise.
 *
 */
int32_t platform_in_isr(void)
{
	return 0;
}
#endif

/**
 * platform_interrupt_enable
 *
 * Enable peripheral-related interrupt
 *
 * param vector_id Virtual vector ID that needs to be converted to IRQ number
 *
 * return vector_id Return value is never checked.
 *
 */
int32_t platform_interrupt_enable(uint32_t vector_id) // This is rpmsg framework func,NO need change
{
	return 0;
}

/**
 * platform_interrupt_disable
 *
 * Disable peripheral-related interrupt.
 *
 * param vector_id Virtual vector ID that needs to be converted to IRQ number
 *
 * return vector_id Return value is never checked.
 *
 */

int32_t platform_interrupt_disable(uint32_t vector_id)// This is rpmsg framework func,NO need change
{
	return 0;
}


#if 0
/**
 * platform_map_mem_region
 *
 * Dummy implementation
 *
 */
void platform_map_mem_region(uint32_t vrt_addr, uint32_t phy_addr, uint32_t size, uint32_t flags)
{
}

/**
 * platform_cache_all_flush_invalidate
 *
 * Dummy implementation
 *
 */
void platform_cache_all_flush_invalidate(void)
{
}

/**
 * platform_cache_disable
 *
 * Dummy implementation
 *
 */
void platform_cache_disable(void)
{
}

#endif

/**
 * platform_vatopa
 *
 * Dummy implementation
 */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t platform_vatopa(void *addr) //NOT be const ,because it will convert
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return ((uint32_t)addr);
}

/**
 * platform_patova
 *
 * Dummy implementation
 *
 */
void *platform_patova(uint32_t addr)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return ((void *)addr);
}
