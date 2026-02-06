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

int32_t hb_coredump_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	char *p = (char*)VDSP_COREDUMP_DEV_ADDR;
	*p = 0;
	return ret;
}
