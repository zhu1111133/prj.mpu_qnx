/**
 * @file scmi_smc_main.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{D}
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

extern int scmi_proto_pd_power(struct scmi_protocol *proto, uint32_t id, bool power_on);

#define PD_IDX_CAM_TOP (12)
#define PD_IDX_CAM_CPE0 (13)
#define PD_IDX_CAM_CPE1 (14)

#define PD_IDX_BPU_CLUST0_TOP (15)

struct hb_scmi_server *scmi_smc_server = NULL;

int smmu_power_on(struct hb_scmi_server *scmi_server)
{
	struct scmi_protocol *scmi_proto;
	struct scmi_drv *scmi_drv = NULL;
	int32_t proto_id = 0;
	int ret = 0;

	scmi_smc_server = scmi_server;

	scmi_drv = scmi_server->scmi_drv;
	proto_id = SCMI_PROTOCOL_POWER - SCMI_PROTOCOL_BASE;
	scmi_proto = &scmi_drv->proto[proto_id];

	ret = scmi_proto_pd_power(scmi_proto, PD_IDX_BPU_CLUST0_TOP, true);
	if (ret) {
		osal_pr_err("ERROR: PD_IDX_BPU_CLUST0_TOP, err:%d\n", ret);
	}

	ret = scmi_proto_pd_power(scmi_proto, PD_IDX_CAM_TOP, true);
	if (ret) {
		osal_pr_err("ERROR: PD_IDX_CAM_TOP, err:%d\n", ret);
	}

	usleep(1);
	ret = scmi_proto_pd_power(scmi_proto, PD_IDX_CAM_CPE0, true);
	if (ret) {
		osal_pr_err("ERROR: PD_IDX_CAM_CPE0, err:%d\n", ret);
	}

	usleep(1);
	ret = scmi_proto_pd_power(scmi_proto, PD_IDX_CAM_CPE1, true);
	if (ret) {
		osal_pr_err("ERROR: PD_IDX_CAM_CPE1, err:%d\n", ret);
	}

	return 0;
}

void *scmi_smc_main(void *args)
{
	scmi_server_init(SCMI_SMC_DEV_NAME, SCMI_SMC_DRV_COMPATIBLE, smmu_power_on);

	return NULL;
}