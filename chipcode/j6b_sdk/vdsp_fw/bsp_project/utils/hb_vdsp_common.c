/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <assert.h>
#include <stdio.h>
#include <xtensa/xos.h>
#include "platform.h"
#include "hb_vdsp_log.h"

// Fill stack with a pattern to keep track of how much gets used
int32_t hb_enable_stack_track(uint8_t * stack, uint32_t cnt)
{
	uint8_t * q;

	if ((stack == NULL) || (cnt == 0U)) {
		printf("Invalid parameters.\n");
		return -1;
	}

	q = stack;
	while (cnt != 0U) {
		*q++ = THREAD_STACK_CONST_VAL;
		cnt--;
	}

	return 0;
}
