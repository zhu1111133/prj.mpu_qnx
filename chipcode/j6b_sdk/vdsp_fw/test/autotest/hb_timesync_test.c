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
#include "hb_time_sync.h"

int32_t hb_getsystimes_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = XOS_OK;
	uint32_t *ptr = (uint32_t *)param[0];
	uint32_t time_s = 0, time_us = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);
	DSP_INFO("%s: param 0x%x.\n", __func__, param[0]);

	hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_SYSTIME);
	*(ptr) = time_s;
	*(ptr+1) = time_us;
	xthal_dcache_region_writeback_inv((void *)param[0], 2);

	DSP_INFO("%s: time_s-%u, time_us-%u.\n", __func__, time_s, time_us);

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}