/**
 * @file main.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdbool.h>
#include <errno.h>
#include <pthread.h>
#include <osal_debug.h>
#include <osal_time.h>

#include "scmi_inter.h"

int main(int argc, char *argv[])
{
	pthread_t scmi_smc_thread;
	pthread_t scmi_mb_thread;

	if (pthread_create(&scmi_smc_thread, NULL, scmi_smc_main, NULL) != 0) {
		osal_pr_err("Create scmi_smc_main thread error\n");
		return -EFAULT;
	}

	if (pthread_create(&scmi_mb_thread, NULL, scmi_mb_main, NULL) != 0) {
		osal_pr_err("Create scmi_mb_main thread error\n");
		return -EFAULT;
	}

	while ((scmi_mb_server == NULL) || (scmi_smc_server == NULL)) {
		osal_msleep(1);
	}

	scmi_debugfs_create();

	while (true) {
		osal_msleep(10000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}