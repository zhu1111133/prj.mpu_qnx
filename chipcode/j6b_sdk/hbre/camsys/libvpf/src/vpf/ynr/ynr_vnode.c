//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/** 
 * @file: ynr_vnode.c
 * @
 * @NO{S09E01C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */

#include "ynr_vnode.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static hbn_version_t g_ynr_version = { .major = 1, .minor = 2 };

/**
 * @NO{S09E01C02}
 * @ASIL{B}
 * @brief open ynr device
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *vnode: point to vnode_entity_t instance
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ynr_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;

	vpf_log("%s", __func__);
	(void)snprintf(vnode->name, sizeof(vnode->name), "ynr%d", vnode->hw_id);
	(void)snprintf(name, sizeof(name), "/dev/ynr%d_src", vnode->hw_id);
	vnode->ichn_fd[0] = vpf_node_open(name);
	if (vnode->ichn_fd[0] < 0) {
		vpf_err("Can't open ynr src fd [file path = %s]\n", name);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ichn_active |= 1u << 0u;

	(void)snprintf(name, sizeof(name), "/dev/ynr%d_ref", vnode->hw_id);
	vnode->ichn_fd[1] = vpf_node_open(name);
	if (vnode->ichn_fd[1] < 0) {
		vpf_err("Can't open ynr ref fd [file path = %s]\n", name);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ichn_active |= 1u << 1u;
	(void)snprintf(name, sizeof(name), "/dev/ynr%d_cap", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("Can't open ynr cap fd [file path = %s]\n", name);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vnode->ochn_active |= 1u << 0u;

	vpf_log("The ynr HAL version is v%d.%d", g_ynr_version.major, g_ynr_version.minor);
	ret = hbn_check_version(vnode->ichn_fd[0], &g_ynr_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("YNR src fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[1], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("YNR ref fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("YNR cap fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	vpf_log("%s ichn_active 0x%x, ochn_active 0x%x\n", vnode->name, vnode->ichn_active, vnode->ochn_active);
	return 0;
err2:
	vpf_node_close(vnode->ochn_fd[0]);
err1:
	vpf_node_close(vnode->ichn_fd[0]);
err:
	return ret;
}

int32_t ynr_vnode_close(vnode_entity_t *vnode)
{
	return 0;
}
