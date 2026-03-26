//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/

#include "vpf_inter_data_info.h"
#include "codec_vnode.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
osal_static hbn_version_t g_codec_version = { 1, 0 };

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief open codec device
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
int32_t codec_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;

	(void)snprintf(vnode->name, sizeof(vnode->name), "codec%d", vnode->hw_id);
	(void)snprintf(name, sizeof(name), "/dev/codec%d_src", vnode->hw_id);
	vnode->ichn_fd[0] = vpf_node_open(name);
	if (vnode->ichn_fd[0] < 0) {
		vpf_err("Can't open codec src fd [file path = %s]\n", name);
		ret = -HBN_STATUS_ERR_UNKNOW;
		return ret;
	}
	vnode->ichn_active |= 1u << 0u;

	(void)snprintf(name, sizeof(name), "/dev/codec%d_cap", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("Can't open codec cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_ERR_UNKNOW;
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	vnode->ochn_active |= 1u << 0u;

	ret = hbn_check_version(vnode->ichn_fd[0], &g_codec_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("codec src fd Can't bind ctx id %d\n", vnode->ctx_id);
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("codec cap fd Can't bind ctx id %d\n", vnode->ctx_id);
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}

	vpf_log("%s ichn_active 0x%x, ochn_active 0x%x\n", vnode->name, vnode->ichn_active, vnode->ochn_active);
	return 0;
}

int32_t codec_vnode_close(vnode_entity_t *vnode)
{
	return 0;
}
