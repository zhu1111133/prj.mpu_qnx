// SPDX-License-Identifier: GPL-2.0
/*
 * System Control and Management Interface (SCMI) System Power Protocol
 *
 * Copyright (C) 2020 ARM Ltd.
 */

#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "hb_hwctrl_ioctl.h"
#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "../../scmi_inter.h"

#define SCMI_SYSTEM_NUM_SOURCES		1

enum scmi_system_protocol_cmd {
	SYSTEM_POWER_STATE_NOTIFY = 0x5,
};

struct scmi_system_power_state_notify {
	__le32 notify_enable;
};

struct scmi_system_power_state_notifier_payld {
	__le32 agent_id;
	__le32 flags;
	__le32 system_state;
};

struct scmi_system_info {
	u32 version;
};

int scmi_proto_system_init(struct scmi_drv *scmi_drv)
{
	u32 version = 0;
	int ret = 0;
	struct scmi_system_info *pinfo;
	struct scmi_protocol *proto =
		&scmi_drv->proto[SCMI_PROTOCOL_SYSTEM - SCMI_PROTOCOL_BASE];

	proto->id = SCMI_PROTOCOL_SYSTEM;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;

	ret = proto->xfer_ops->version_get(proto, &version);
	if (ret != 0)
		return ret;

	osal_pr_info("System SysPower Version %d.%d\n",
		PROTOCOL_REV_MAJOR(version), PROTOCOL_REV_MINOR(version));

	pinfo = calloc(1, sizeof(*pinfo));
	if (pinfo == NULL)
		return -ENOMEM;

	pinfo->version = version;
	proto->proto_priv = pinfo;

	return 0;
}
