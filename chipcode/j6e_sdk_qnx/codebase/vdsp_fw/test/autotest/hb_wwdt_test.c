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
