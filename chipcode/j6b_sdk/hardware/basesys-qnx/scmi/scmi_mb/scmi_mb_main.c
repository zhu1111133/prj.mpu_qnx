/**
 * @file scmi_mb_main.c
 *
 * @NO{S15E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <errno.h>
#include <stdlib.h>
#include <stdio.h>

#include "../include/scmi_common.h"
#include "../include/hb_scmi.h"
#include "../scmi_inter.h"

#define SCMI_MB_DEV_NAME "/dev/scmi_mb"
#define SCMI_MB_DRV_COMPATIBLE "hobot,scmi"

extern int scmi_clock_config_set(struct scmi_protocol *proto, uint32_t clk_id,
		      uint32_t config, bool atomic);

#define	CLOCK_ENABLE	BIT(0)
#define CLK_MCU_IDX_TOP_BPU_BPU_1X_D2 (21)

struct hb_scmi_server *scmi_mb_server = NULL;

static int bpu_smmu_clk_on(struct hb_scmi_server *scmi_server)
{
	struct scmi_protocol *scmi_proto;
	struct scmi_drv *scmi_driver = NULL;
	int32_t proto_id = 0;
	int ret = 0;

	scmi_mb_server = scmi_server;

	scmi_driver = scmi_server->scmi_driver;
	proto_id = (int)SCMI_PROTOCOL_CLOCK - (int)SCMI_PROTOCOL_BASE;
	scmi_proto = &scmi_driver->proto[proto_id];

	ret = scmi_clock_config_set(scmi_proto, CLK_MCU_IDX_TOP_BPU_BPU_1X_D2, (uint32_t)CLOCK_ENABLE, true);
	if (ret) {
		osal_pr_err("ERROR: CLK_MCU_IDX_TOP_BPU_BPU_1X_D2, err:%d\n", ret);
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *scmi_mb_main(void *args)
{
	scmi_server_init(SCMI_MB_DEV_NAME, SCMI_MB_DRV_COMPATIBLE, bpu_smmu_clk_on);

	return NULL;
}
