/**
 * @file scmi_smc_main.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include "osal_debug.h"
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/neutrino.h>

#include "../include/scmi_common.h"
#include "../include/hb_scmi.h"
#include "../scmi_inter.h"

#define SCMI_SMC_DEV_NAME "/dev/scmi_smc"
#define SCMI_SMC_DRV_COMPATIBLE "arm,scmi-smc"

struct hb_scmi_server *scmi_smc_server = NULL;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int scmi_smc_init(struct hb_scmi_server *scmi_server)
{
	scmi_smc_server = scmi_server;

	return 0;
}

void *scmi_smc_main(void *args)
{
	scmi_server_init(SCMI_SMC_DEV_NAME, SCMI_SMC_DRV_COMPATIBLE, scmi_smc_init);

	return NULL;
}
