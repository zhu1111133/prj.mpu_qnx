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
#include "hb_vdsp_common.h"
#include "ns16550.h"

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_COREDUMP_DEV_ADDR				(0x22400000)
#else
#define VDSP_COREDUMP_DEV_ADDR				(0x00000004)
#endif

#define COREDUMP_THREAD_PRIO    		(8)
#define COREDUMP_THREAD_STACK			(XOS_STACK_MIN_SIZE + 0x1000)
#define COREDUMP_POSITION_DDR_TEST		(1)
#define COREDUMP_POSITION_DRAM0_TEST		(2)
#define COREDUMP_POSITION_DRAM1_TEST		(3)

int32_t hb_uart_getparam_test(void)
{
	int32_t ret = VDSP_OK;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ret = hb_uart_ns16550_get_param();
	if (VDSP_OK != ret) {
		return -1;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t hb_uart_check_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = VDSP_OK;
	uint32_t curuart = 0;
	uint32_t uartcom = 0;

	DSP_INFO("%s-%d: entry param[0]=%d.\n", __func__, __LINE__, param[0]);

	curuart = hb_uart_get_current_port();
	uartcom = hb_uart_ns16550_porttocom(curuart);
	DSP_INFO("%s-%d: curuart=0x%x, uartcom=%d.\n", __func__, __LINE__, curuart, uartcom);
	if (param[0] != uartcom) {
		return -1;
	} else {
		ret = VDSP_OK;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

extern int32_t hb_log_get_console_level(void);

int32_t hb_loglevel_check_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = VDSP_OK;
	int32_t cur_loglevel = 0;

	DSP_INFO("%s-%d: entry param[0]=%d.\n", __func__, __LINE__, param[0]);

	cur_loglevel = hb_log_get_console_level();
	DSP_INFO("%s-%d: current loglevel=%d.\n", __func__, __LINE__, cur_loglevel);
	if (param[0] != cur_loglevel) {
		return -1;
	} else {
		ret = VDSP_OK;
	}

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

static uint8_t __attribute__((section(".dram0.bss"), aligned(256))) dram0_thread_stack[COREDUMP_THREAD_STACK];
static uint8_t __attribute__((section(".dram1.bss"), aligned(256))) dram1_thread_stack[COREDUMP_THREAD_STACK];

// default thread running in ddr
static int32_t coredump_crash_func(void *arg, int32_t wake_value)
{
	int ret = 0;
	char *p = (char*)VDSP_COREDUMP_DEV_ADDR;
	*p = 0;
	return ret;
}

// thread running in ddr
static int32_t coredump_ddr_test(rpmsg_handle *handle_test, int32_t *param)
{
	return coredump_crash_func(NULL, 0);
}

// thread running in dram0
static int32_t coredump_dram0_test(rpmsg_handle *handle_test, int32_t *param)
{
	XosThread tthread_id;
	return xos_thread_create(&tthread_id, NULL,
				(XosThreadFunc *)coredump_crash_func, NULL,
				__func__,
				dram0_thread_stack,
				sizeof(dram0_thread_stack)/sizeof(dram0_thread_stack[0]),
				COREDUMP_THREAD_PRIO, NULL, 0);
}

// thread running in dram1
static int32_t coredump_dram1_test(rpmsg_handle *handle_test, int32_t *param)
{
	XosThread tthread_id;
	return xos_thread_create(&tthread_id, NULL,
				(XosThreadFunc *)coredump_crash_func, NULL,
				__func__,
				dram1_thread_stack,
				sizeof(dram1_thread_stack)/sizeof(dram1_thread_stack[0]),
				COREDUMP_THREAD_PRIO, NULL, 0);
}

int32_t hb_coredump_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	DSP_INFO("%s-%d: entry param[0]=%d.\n", __func__, __LINE__, param[0]);
	switch(param[0]) {
		case COREDUMP_POSITION_DDR_TEST:
			ret = coredump_ddr_test(handle_test, param);
			break;
		case COREDUMP_POSITION_DRAM0_TEST:
			ret = coredump_dram0_test(handle_test, param);
			break;
		case COREDUMP_POSITION_DRAM1_TEST:
			ret = coredump_dram1_test(handle_test, param);
			break;
		default:
			DSP_ERR("%s-%d: entry invlaid param[0]=%d.\n", __func__, __LINE__, param[0]);
			break;
	}

	return ret;
}
