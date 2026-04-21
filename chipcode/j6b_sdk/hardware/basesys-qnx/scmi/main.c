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

#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <osal_debug.h>
#include <osal_time.h>

#include "scmi_inter.h"

static int scmi_smc_init(void)
{
	pthread_t scmi_smc_thread;

	if (pthread_create(&scmi_smc_thread, NULL, scmi_smc_main, NULL) != 0) {
		osal_pr_err("Create scmi_smc_main thread error\n");
		return -EFAULT;
	}

	while ((scmi_smc_server == NULL)) {
		osal_msleep(1);
	}

	return 0;
}

static int scmi_mb_init(void)
{
	pthread_t scmi_mb_thread;

	if (pthread_create(&scmi_mb_thread, NULL, scmi_mb_main, NULL) != 0) {
		osal_pr_err("Create scmi_mb_main thread error\n");
		return -EFAULT;
	}

	while ((scmi_mb_server == NULL)) {
		osal_msleep(1);
	}

	return 0;
}

int main(int argc, char *argv[])
{
	int ret;
	int enable_smc = 1;
	int enable_mb  = 1;

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "--smc-off") == 0) {
			enable_smc = 0;
		} else if (strcmp(argv[i], "--mb-off") == 0) {
			enable_mb = 0;
		} else {
			printf("Unknown option: %s\n", argv[i]);
			printf("Usage: %s [--smc-off] [--mb-off]\n", argv[0]);
			return 1;
		}
	}

	if (enable_smc == 1) {
		ret = scmi_smc_init();
		if (ret) {
			osal_pr_err("scmi smc init failed with %d\n", ret);
			return ret;
		}
	}

	if (enable_mb == 1) {
		ret = scmi_mb_init();
		if (ret) {
			osal_pr_err("scmi mb init failed with %d\n", ret);
			return ret;
		}
	}

	scmi_debugfs_create();

	while (true) {
		osal_msleep(10000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
