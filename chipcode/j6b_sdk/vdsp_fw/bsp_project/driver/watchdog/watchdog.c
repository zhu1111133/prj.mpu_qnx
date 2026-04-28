/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_vdsp_common.h"
#include "hb_hardware_cfg.h"
#include "platform.h"
#include "watchdog.h"

#define WDT_THREAD_NAME				"watchdogT"
#define WDT_THREAD_PRIO				(15)
#ifdef CONFIG_J6X_SPARKLER
#define WDT_THREAD_KICK_PERIOD			(600U)
#else
#define WDT_THREAD_KICK_PERIOD			(30U)
#endif
#define WDT_KICK_RETRY_CNT			(33U)
#define WDT_KICK_RETRY_INTERVAL			(50000U) //unit: count

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
// wwdt of v130(j6b) is nmi interrupt no need register with xos_register_interrupt_handler
#else
#define CONFIG_WWDT_INTR_HANDLER_REGISTER
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static XosThread wtd_thread_tcb;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t wtd_thread_stack[HB_THREAD_STACK_SIZE_1] __attribute__((aligned(8)));

static int8_t g_wwdt_injected = 0;
static int8_t g_wwdt_inited = 0;
static int8_t g_wwdt_thread_created = 0;
static XosSem g_wwdt_sem;

#define WWDT_INJECT_STA			(0x281U)

/* just for gtest begin */
static int8_t g_wwdt_kicked = 0;
int32_t hb_wwdt_is_kicked(void)
{
	return g_wwdt_kicked;
}

int32_t hb_wwdt_is_injected(void)
{
	return g_wwdt_injected;
}

/* just for gtest end */

static inline void hb_delay_count(uint32_t count)
{
	uint32_t start_count = XT_RSR_CCOUNT();
	while (XT_RSR_CCOUNT() <= count + start_count);
}

/* wwdt inject & clear only run once before wwdt inited */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t wdt_inject_test(void)
{
	int32_t ret = WWDT_TEST_OK;
	uint32_t wwdt_inject_sta = 0U;
	uint32_t status = 0U;

	if (1 == g_wwdt_injected) {
		DSP_DBG("%s-%d: had injected.\n", __func__, __LINE__);
		return WWDT_TEST_OK;
	}

	DSP_DBG("%s-%d: entry.\n", __func__, __LINE__);

	ret = hb_wwdt_test_mode();
	if (ret != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_test_mode fail-%d.\n", __func__, ret);
		return WWDT_TEST_INJECTFAIL;
	} else {
		DSP_DBG("%s hb_wwdt_test_mode success.\n", __func__);
	}

	ret = hb_wwdt_inject_error();
	if (ret != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_inject_error fail-%d.\n", __func__, ret);
		return WWDT_TEST_INJECTFAIL;
	} else {
		DSP_DBG("%s hb_wwdt_inject_error success.\n", __func__);
	}

	g_wwdt_injected = 1;

	//STATUS register should become 0x281.
	wwdt_inject_sta = WWDT_READ_STATUS();
	DSP_DBG("%s-%d: WWDT_READ_STATUS should be 0x%x wwdt_inject_sta=0x%x.\n", __func__, __LINE__, WWDT_INJECT_STA, wwdt_inject_sta);

	ret = hb_wwdt_clear_error();
	if (ret != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_clear_error fail-%d.\n", __func__, ret);
		return WWDT_TEST_INJECTFAIL;
	} else {
		DSP_DBG("%s hb_wwdt_clear_error success.\n", __func__);
	}

	status = WWDT_READ_STATUS();
	if (status != 0U) {
		DSP_ERR("%s WWDT_READ_STATUS fail-%d.\n", __func__, status);
		return WWDT_TEST_INJECTFAIL;
	} else {
		DSP_DBG("%s WWDT_READ_STATUS success.\n", __func__);
	}

	if (WWDT_INJECT_STA == wwdt_inject_sta) {
		ret = WWDT_TEST_OK;
	} else {
		ret = WWDT_TEST_INJECTFAIL;
	}

	return ret;
}

int8_t hb_wwdt_is_inited(void)
{
	DSP_DBG("%s g_wwdt_inited=%d.\n", __func__, g_wwdt_inited);

	return g_wwdt_inited;
}

#if defined CONFIG_WWDT_INTR_HANDLER_REGISTER
static void wwdt_timeout_handler(void *arg)
{
	UNUSED(arg);
	// do nothing, wwdt need a custom handler otherwise will report pfatal error
}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t wdt_init(void)
{
	int32_t result = 0;
	uint32_t retrycnt = 0U;

	result = hb_wwdt_get_status();
	if (result != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_get_status fail-%d.\n", __func__, result);
		return VDSP_ERR_FAULT;
	} else {
		DSP_DBG("%s hb_wwdt_get_status success.\n", __func__);
	}

	result = wdt_inject_test();
	if (result != WWDT_TEST_OK) {
		DSP_ERR("%s wdt_inject_test fail-%d.\n", __func__, result);
		return VDSP_ERR_FAULT;
	} else {
		DSP_DBG("%s wdt_inject_test success.\n", __func__);
	}

	result = hb_wwdt_init(HB_WWDT_INITIAL, HB_WWDT_BOUND, HB_WWDT_RESET);
	if (result != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_init fail-%d.\n", __func__, result);
		return VDSP_ERR_FAULT;
	} else {
		DSP_DBG("%s hb_wwdt_init success.\n", __func__);
	}

	result = hb_wwdt_readback_check(HB_WWDT_INITIAL, HB_WWDT_BOUND, HB_WWDT_RESET);
	if (result != WWDT_TEST_OK) {
		DSP_ERR("%s hb_wwdt_readback_check fail-%d.\n", __func__, result);
		return VDSP_ERR_FAULT;
	} else {
		DSP_DBG("%s hb_wwdt_readback_check success.\n", __func__);
	}

	for (retrycnt = 0U; retrycnt < WDT_KICK_RETRY_CNT; retrycnt++) {
		result = hb_wwdt_kick(HB_WWDT_BOUND);
		if (WWDT_TEST_OK == result) {
			g_wwdt_kicked = 1;
			DSP_DBG("%s-%d: hb_wwdt_kick success.\n", __func__, __LINE__);
			break;
		}
		if (WWDT_TEST_OUTOFWINDOW == result) {
			//xos_thread_sleep_msec cannot be run here
			DSP_INFO("%s-%d: hb_wwdt_kick outofwindow, will retry cnt=%d.\n", __func__, __LINE__, retrycnt);
			hb_delay_count(WDT_KICK_RETRY_INTERVAL);
		}
	}

	if (WWDT_TEST_OK != result) {
		DSP_ERR("%s-%d: hb_wwdt_kick fail, retry cnt=%d, reult=%d.\n", __func__, __LINE__, retrycnt, result);
		return result;
	}

#if defined CONFIG_WWDT_INTR_HANDLER_REGISTER
	result = xos_register_interrupt_handler(XCHAL_WWDT_INTERRUPT, wwdt_timeout_handler, NULL);
	if (result != XOS_OK) {
		DSP_ERR("xos_register_interrupt XCHAL_WWDT_INTERRUPT failed ret:%d\n", result);
	}
#endif

	return result;
}

/**
 * @NO{S05E04C04U}
 * @ASIL{B}
 * @brief wwdt thread loop.
 *
 * @param[in] arg: private data
 * @param[in] unused: None
 *
 * @retval "0": thread break
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wtd_thread_func(void * arg, int32_t unused){
	int32_t ret = 0;

	while(hb_is_thread_stop() != 1) {
		if (hb_wwdt_is_inited()) {
			ret = hb_wwdt_get_status();
			if (ret != WWDT_TEST_OK) {
				DSP_ERR("%s hb_wwdt_get_status fail-%d.\n", __func__, ret);
				break;
			}
			ret = hb_wwdt_kick(HB_WWDT_BOUND);
			if (WWDT_TEST_FAULT == ret) {
				DSP_ERR("%s hb_wwdt_kick fail-%d.\n", __func__, ret);
			}
			xos_thread_sleep_msec(WDT_THREAD_KICK_PERIOD);
		} else {
			xos_sem_get(&g_wwdt_sem);
		}
	}
	g_wwdt_thread_created = 0;
	DSP_INFO("%s exit.\n", __func__);

	return VDSP_OK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_wdt_on(void)
{
	int32_t ret = VDSP_OK;
	uint32_t status = 0U;

	DSP_INFO("%s entry.\n", __func__);

	status = hb_wwdt_is_disable();
	if (WWDT_STATE_DISABLE == status) {
		DSP_ERR("%s-%d: wwdt is disable, cannot hb_wdt_on.\n", __func__, __LINE__);
		return VDSP_ERR_FAULT;
	}

	if (0 == g_wwdt_inited) {
		ret = wdt_init();
		if (ret != VDSP_OK) {
			DSP_ERR("%s wdt_init fail-%d.\n", __func__, ret);
			return VDSP_ERR_FAULT;
		}
		g_wwdt_inited = 1;
		DSP_INFO("%s wdt_init success.\n", __func__);
	} else {
		DSP_WARN("%s wwdt has been inited=%d.\n", __func__, g_wwdt_inited);
	}

	if (0 == g_wwdt_thread_created) {
		ret = xos_sem_create(&g_wwdt_sem, 0, 0);
		if (ret != XOS_OK) {
			DSP_ERR("%s xos_sem_create fail-%d.\n", __func__, ret);
			return VDSP_ERR_FAULT;
		} else {
			DSP_INFO("%s xos_sem_create success.\n", __func__);
		}
#ifdef THREAD_STACK_CHECK
		(void)hb_enable_stack_track(wtd_thread_stack, sizeof(wtd_thread_stack)/sizeof(wtd_thread_stack[0]));
#endif
		ret = xos_thread_create(&wtd_thread_tcb, NULL, wtd_thread_func, NULL, WDT_THREAD_NAME, wtd_thread_stack,
				sizeof(wtd_thread_stack)/sizeof(wtd_thread_stack[0]), WDT_THREAD_PRIO, NULL, 0);
		if (ret != XOS_OK) {
			//There is no interface about wdt_deint
			DSP_ERR("%s xos_thread_create fail-%d.\n", __func__, ret);
			return VDSP_ERR_FAULT;
		}
		DSP_DBG("%s xos_thread_create success.\n", __func__);
		g_wwdt_thread_created = 1;
	}

	if (1 == g_wwdt_thread_created) {
		ret = xos_sem_put(&g_wwdt_sem);
		if (ret != XOS_OK) {
			DSP_ERR("%s xos_sem_put fail-%d.\n", __func__, ret);
			xos_sem_delete(&g_wwdt_sem);
			xos_thread_delete(&wtd_thread_tcb);
			g_wwdt_thread_created = 0;
			return VDSP_ERR_FAULT;
		} else {
			DSP_DBG("%s xos_sem_put success.\n", __func__);
		}
	}

	ret = vdsp_server_ready(BOOT_COMPLETE_EVENT_MASK_BIT0);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_ready watchdog fail.\n");
		xos_sem_delete(&g_wwdt_sem);
		xos_thread_delete(&wtd_thread_tcb);
		g_wwdt_thread_created = 0;
		return VDSP_ERR_FAULT;
	} else {
		DSP_INFO("vdsp_server_ready watchdog success.\n");
	}

	DSP_INFO("%s success.\n", __func__);

	return ret;
}

//hb_wdt_off can only be called by acore, and the wwdt disable register is used first 
int32_t hb_wdt_off(void)
{
	int32_t ret = VDSP_OK;

	DSP_DBG("%s entry.\n", __func__);

	if (g_wwdt_inited) {
		g_wwdt_inited = 0;
		DSP_INFO("%s success.\n", __func__);
	} else {
		DSP_WARN("%s not inited=%d.\n", __func__, g_wwdt_inited);
		ret = VDSP_ERR_FAULT;
	}

	return ret;
}
