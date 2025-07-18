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


int32_t mpu_test(void)
{
	int32_t ret = XOS_OK;
	char *ptr;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	ptr = 0x00000000;
	*(ptr) = 0x5A;

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

int32_t smmu_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = XOS_OK;
	uint8_t *ptr = (uint8_t *)param[0];

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);
	DSP_INFO("%s: param 0x%x.\n", __func__, param[0]);

	*(ptr) = 0x5A;

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}