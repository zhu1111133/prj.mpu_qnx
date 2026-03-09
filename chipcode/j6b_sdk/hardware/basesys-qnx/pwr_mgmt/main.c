/**
 * @file main.c
 *
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2025 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <osal_debug.h>
#include <osal_time.h>
#include "hb_pd_notify_common.h"

int main(int argc, char *argv[])
{
	int32_t ret;
	//coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = pd_debugfs_create();
	if (ret) {
		osal_pr_err("%s:open pwr_mgmt failed\n", __func__);
		return ret;
	}

	while (true) {
		osal_msleep(10000);
	}
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}