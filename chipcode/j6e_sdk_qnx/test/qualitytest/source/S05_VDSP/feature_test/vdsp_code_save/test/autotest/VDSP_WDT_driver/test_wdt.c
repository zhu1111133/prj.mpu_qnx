/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xtutil.h>
#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "watchdog.h"

int32_t hb_wdt_init_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_is_inited();
	if (1 != ret) {
		return -1;
	} else {
		ret = 0;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_wdt_kick_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_is_kicked();
	if (1 != ret) {
		return -1;
	} else {
		ret = 0;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_wwdt_inject_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_is_injected();
	if (1 != ret) {
		return -1;
	} else {
		ret = 0;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_wwdt_enable_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_is_disable();

	if (WWDT_STATE_ENABLE != ret) {
		return -1;
	} else {
		ret = 0;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_wwdt_disable_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_is_disable();

	if (WWDT_STATE_DISABLE != ret) {
		return -1;
	} else {
		ret = 0;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_wwdt_get_status_test(void)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_wwdt_get_status();
	if (ret != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_get_status fail-%d.\n", __func__, ret);
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}




// #include <assert.h>
// #include <stdio.h>
// #include <sys/time.h>
// #include <xtensa/xos.h>
// #include <xtensa/xtutil.h>
// // #include "platform.h"
// #include "driver/platform.h"
// #include "hb_vdsp_log.h"
// #include "hb_vdsp_common.h"

// #define CONFIG_DW_WDT_CLOCK_KHZ 24000u

// #define AON_ADDR_SAFTY_CLKTOP (0x43810000)
// #define AON_WDT_BASE_ADDR(i) (0x43a00000 + i*0x10000)
// #define BASE_ADDR_SAFTY_SYS_REG (0x43850000)

// #define AON_WDT_CR(i) (AON_WDT_BASE_ADDR(i) + 0x00)
// #define AON_WDT_TORR(i) (AON_WDT_BASE_ADDR(i) + 0x04)
// #define AON_WDT_CCVR(i) (AON_WDT_BASE_ADDR(i) + 0x08)
// #define AON_WDT_CRR(i) (AON_WDT_BASE_ADDR(i) + 0x0c)

// #define REG_SAFTY_CLKTOP_CGM_SAFTY_NOC_CFG (AON_ADDR_SAFTY_CLKTOP + 0x0020)
// #define REG_SAFTY_CLKTOP_CGM_WTD_CFG (AON_ADDR_SAFTY_CLKTOP + 0x003c)

// #define REG_SAFTY_SYS_REG_AONSYS_CCLK_CFG0 (BASE_ADDR_SAFTY_SYS_REG + 0x0000)
// #define REG_SAFTY_SYS_REG_AONSYS_CCLK_CFG1 (BASE_ADDR_SAFTY_SYS_REG + 0x0004)

// #define INT_MODE 1

// #define WTD_THREAD_NAME     "watchdogT"
// #define MY_THREAD_NAME1     "mythread1"
// #define MY_THREAD_NAME2     "mythread2"
// #define MY_THREAD_NAME3     "mythread3"
// #define MY_THREAD_NAME4     "mythread4"
// #define MY_THREAD_NAME5     "mythread5"
// #define WTD_THREAD_PRIO     8
// #define MY_THREAD_PRIO     8

// static uint32_t g_target_count = 11;
// uint32_t g_timeout = WTD_TIMEOUT; //1000ms
// static XosThread wtd_thread_tcb;
// static XosThread my_thread_tcb1;
// static XosThread my_thread_tcb2;
// static XosThread my_thread_tcb3;
// static XosThread my_thread_tcb4;
// static XosThread my_thread_tcb5;
// static uint8_t wtd_thread_stack[HB_THREAD_STACK_SIZE_1];
// static uint8_t my_thread_stack1[HB_THREAD_STACK_SIZE_1];
// static uint8_t my_thread_stack2[HB_THREAD_STACK_SIZE_1];
// static uint8_t my_thread_stack3[HB_THREAD_STACK_SIZE_1];
// static uint8_t my_thread_stack4[HB_THREAD_STACK_SIZE_1];
// static uint8_t my_thread_stack5[HB_THREAD_STACK_SIZE_1];
// // extern XosEvent event_sync;

// void wdt_clk_cfg()
// {
// 	__raw_writel((__raw_readl(REG_SAFTY_SYS_REG_AONSYS_CCLK_CFG1) | 0x7ff0000),REG_SAFTY_SYS_REG_AONSYS_CCLK_CFG1);
// }

// void wdt_mode_cfg(uint32_t i, uint32_t mode)
// {
// 	__raw_writel((__raw_readl(AON_WDT_CR(i)) & ~(0x2u)), AON_WDT_CR(i));
// 	__raw_writel((__raw_readl(AON_WDT_CR(i)) | (mode <<1)), AON_WDT_CR(i));
// }

// void wdt_pulse_length_cfg(uint32_t i, uint32_t pulse_length)
// {
// 	__raw_writel((__raw_readl(AON_WDT_CR(i)) | (pulse_length <<2)), AON_WDT_CR(i));
// }

// void wdt_enable(void)
// {
// #ifdef CONFIG_VDSP0
// 	__raw_writel( ((1 << 5) | (1 << 0)), AON_WDT_CR(9));
// #elif CONFIG_VDSP1
// 	__raw_writel( ((1 << 5) | (1 << 0)), AON_WDT_CR(10));
// #else
// #endif
// }

// static  int32_t wdt_log_2_n_round_up(uint32_t n)
// {
// 	int32_t log2n = -1;
// 	uint32_t temp = n;

// 	while (temp!=0u) {
// 		log2n++;
// 		temp >>= 1;
// 	}

// 	if (((uint32_t)n & (uint32_t)(n - 1))!= 0u){
// 		return log2n + (int32_t)1;
// 	}

// 	return log2n;
// }

// void wdt_settimeout(uint32_t timeout)
// {
// 	int32_t i;

// 	/* calculate the timeout range value */
// 	i = (wdt_log_2_n_round_up(timeout * CONFIG_DW_WDT_CLOCK_KHZ)) - 16;
// 	if (i > 15) {
// 		i = 15;
// 	}
// 	if (i < 0) {
// 		i = 0;
// 	}
// #ifdef CONFIG_VDSP0
// 	__raw_writel( ((uint32_t)i | ((uint32_t)i << 4)),AON_WDT_TORR(9));
// #elif CONFIG_VDSP1
// 	__raw_writel( ((uint32_t)i | ((uint32_t)i << 4)),AON_WDT_TORR(10));
// #else
// #endif
// 	g_timeout = timeout;
// }

// static uint32_t wdt_is_enabled(void)
// {
// 	uint32_t val;

// #ifdef CONFIG_VDSP0
// 	val = __raw_readl(AON_WDT_CR(9));
// #elif CONFIG_VDSP1
// 	val = __raw_readl( AON_WDT_CR(10));
// #else
// #endif

// 	return val & 0x1;
// }

// void wdt_soft_pause(void)
// {
// 	uint32_t value;
// 	#ifdef CONFIG_VDSP0
// 		value = __raw_readl(0x43850028);
// 		value = (value | (1 << 9));
// 		__raw_writel(value, 0x43850028);
// 	#elif CONFIG_VDSP1
// 		value = __raw_readl(0x43850028);
// 		value = (value | (1 << 10));
// 		__raw_writel(value, 0x43850028);
// 	#else
// 	#endif
// }

// uint32_t is_wdt_pause(void)
// {
// 	uint32_t value;
// 	#ifdef CONFIG_VDSP0
// 		value = __raw_readl(0x43850028);
// 		value = (value & (1 << 9));
// 	#elif CONFIG_VDSP1
// 		value = __raw_readl(0x43850028);
// 		value = (value & (1 << 10));
// 	#else
// 	#endif

// 	return !!value;
// }

// void wdt_resume(void) {
// 	#ifdef CONFIG_VDSP0
// 		__raw_writel(__raw_readl(0x43850028) & (~(1u << 9)), 0x43850028);//resume wtd from top level
// 	#elif CONFIG_VDSP1
// 		__raw_writel(__raw_readl(0x43850028) & (~(1 << 10)), 0x43850028);//resume wtd from top level
// 	#else
// 	#endif
// }


// static void wdt_soft_reset(void){
// 	uint32_t value;
// 	#ifdef CONFIG_VDSP0
// 		value = __raw_readl(0x43850028);
// 		value = (value | (1 << 25));
// 		__raw_writel(value,0x43850028);
// 		xos_thread_sleep_msec(5);
// 		value = (value &(~(1 << 25)));
// 		__raw_writel(value,0x43850028);
// 	#elif CONFIG_VDSP1
// 		value = __raw_readl(0x43850028);
// 		value = (value | (1 << 26));
// 		__raw_writel(value,0x43850028);
// 		xos_thread_sleep_msec(5);
// 		value = (value &(~(1 << 26)));
// 		__raw_writel(value,0x43850028);
// 	#else
// 	#endif
// }


// int32_t wdt_init()
// {
// 	wdt_clk_cfg();
// 	wdt_resume();
// 	//wdt_soft_reset();
// 	wdt_settimeout(g_timeout);

// 	return 0;
// }

// int32_t wdt_config(uint32_t target_count)
// {
// 	g_target_count = target_count;
// 	return 0;
// }

// uint32_t wdt_get()
// {
// 	return g_target_count;
// }

// //kick the wtd
// void wtd_kick()
// {
// 	if ((wdt_is_enabled()!= 0u) && (0 == is_wdt_pause())) {
// 		#ifdef CONFIG_VDSP0
// 			__raw_writel(0x76, AON_WDT_CRR(9));
// 		#elif CONFIG_VDSP1
// 			__raw_writel(0x76, AON_WDT_CRR(10));
// 		#else
// 		#endif
// 	}
// }

// static int32_t wtd_thread_func(void * arg, int32_t unused){
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		xos_thread_sleep_msec(g_timeout);
// 	}
// }

// static int32_t wtd_thread_func1(void * arg, int32_t unused){
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		wtd_kick();
// 		xos_thread_sleep_msec(g_timeout);
// 	}
// }

// static int32_t wtd_thread_func2(void * arg, int32_t unused){
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		wtd_kick();
// 		xos_thread_sleep_msec(g_timeout);
// 	}
// }

// static int32_t wtd_thread_func3(void * arg, int32_t unused){
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		wtd_kick();
// 		xos_thread_sleep_msec(g_timeout/2);
// 	}
// }

// static int32_t wtd_thread_func4(void * arg, int32_t unused){
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		wtd_kick();
// 		xos_thread_sleep_msec(g_timeout-1);
// 	}
// }

// static int32_t wtd_thread_func5(void * arg, int32_t unused){
// 	uint32_t time_left = 0;
// 	wdt_enable();
// 	// xos_event_set(&event_sync, 0x2);
// 	wait_link_up();
// 	while(1) {
// 		wtd_kick();
// 		xos_thread_sleep_msec(g_timeout/3);
// 		// time_left = xos_wdt_get_time_left();
//         printf("WDT Remaining Time: %u milliseconds\n", time_left);
// 	}
// }


// void wdt_test_normal()
// {
// 	wdt_init();
// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(wtd_thread_stack, sizeof(wtd_thread_stack)/sizeof(wtd_thread_stack[0]));
// #endif
// 	(void)xos_thread_create(&wtd_thread_tcb, NULL, wtd_thread_func, NULL, WTD_THREAD_NAME, wtd_thread_stack,
// 			sizeof(wtd_thread_stack)/sizeof(wtd_thread_stack[0]), WTD_THREAD_PRIO, NULL, 0);
// }


// void wdt_test_kick_normal()
// {
// 	wdt_init();
// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(my_thread_stack1, sizeof(my_thread_stack1)/sizeof(my_thread_stack1[0]));
// #endif
// 	(void)xos_thread_create(&my_thread_tcb1, NULL, wtd_thread_func1, NULL, MY_THREAD_NAME1, my_thread_stack1,
// 			sizeof(my_thread_stack1)/sizeof(my_thread_stack1[0]), MY_THREAD_PRIO, NULL, 0);
// }

// void wdt_test_no_init_kick()
// {

// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(my_thread_stack2, sizeof(my_thread_stack2)/sizeof(my_thread_stack2[0]));
// #endif
// 	(void)xos_thread_create(&my_thread_tcb2, NULL, wtd_thread_func2, NULL, MY_THREAD_NAME2, my_thread_stack2,
// 			sizeof(my_thread_stack2)/sizeof(my_thread_stack2[0]), MY_THREAD_PRIO, NULL, 0);
// }

// void wdt_test_half_time_kick()
// {
// 	wdt_init();
// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(my_thread_stack3, sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]));
// #endif
// 	(void)xos_thread_create(&my_thread_tcb3, NULL, wtd_thread_func3, NULL, MY_THREAD_NAME3, my_thread_stack3,
// 			sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]), MY_THREAD_PRIO, NULL, 0);
// }

// void wdt_test_ready_timeout_kick()
// {
// 	wdt_init();
// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(my_thread_stack3, sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]));
// #endif
// 	(void)xos_thread_create(&my_thread_tcb3, NULL, wtd_thread_func4, NULL, MY_THREAD_NAME4, my_thread_stack3,
// 			sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]), MY_THREAD_PRIO, NULL, 0);
// }

// void wdt_test_get_kick_time()
// {
// 	wdt_init();
// #ifdef THREAD_STACK_CHECK
// 	(void)hb_enable_stack_track(my_thread_stack3, sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]));
// #endif
// 	(void)xos_thread_create(&my_thread_tcb3, NULL, wtd_thread_func5, NULL, MY_THREAD_NAME4, my_thread_stack3,
// 			sizeof(my_thread_stack3)/sizeof(my_thread_stack3[0]), MY_THREAD_PRIO, NULL, 0);
// }




// void wdt_off_reset()
// {
// //NOT disable wtd	
// 	wdt_soft_reset();
// }
