//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: sth_vnode.c
 * @
 * @NO{S09E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include <sys/stat.h>
#include <stdlib.h>
#include "sth_vnode.h"
#include "vpf_log.h"
#include "vpf_ioctl.h"
#include "vpf_cfg_parse.h"
#include "hbn_sth_cfg.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static hbn_version_t g_sth_version = { 1, 3 };
static hbn_vnode_handle_t g_sth_vnode_handle[MAX_VNODE_CTX] = { 0 }; //记录已经init的ctx

hobot_status sth_vnode_stop(vnode_entity_t *vnode);
hobot_status sth_vnode_start(vnode_entity_t *vnode);
/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief Open stitch device node and bind context
 * @param[in] *vnode: point to vnode_entity_t instance
 * @retval "< 0": failure
 * @retval "= 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t sth_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;
	uint32_t i;
	int32_t j;

	(void)snprintf(vnode->name, sizeof(vnode->name), "stitch%d", vnode->hw_id);
	for (i = 0; i < MAX_STH_ICH; i++) {
		(void)snprintf(name, sizeof(name), "/dev/stitch%d_ich%d", vnode->hw_id, i);
		vnode->ichn_fd[i] = vpf_node_open(name);
		if (vnode->ichn_fd[i] < 0) {
			vpf_err("Can't open sth src fd [file path = %s]\n", name);
			ret = -HBN_STATUS_STH_OPEN_ICHN_FAIL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		vnode->ichn_active |= 1u << i;
	}
	(void)snprintf(name, sizeof(name), "/dev/stitch%d_och", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("Can't open sth cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_STH_OPEN_OCHN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	ret = hbn_check_version(vnode->ichn_fd[0], &g_sth_version);
	if (ret < 0) {
		vpf_err("check version failed, ret = %d\n", ret);
		ret = -HBN_STATUS_STH_INVALID_VERSION;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	vnode->ochn_active |= 1u << 0u;
	for (i = 0; i < MAX_STH_ICH; i++) {
		ret = vpf_ioc_bind_ctx(vnode->ichn_fd[i], &vnode->ctx_id);
		if (ret < 0) {
			vpf_err("sth src fd Can't bind ctx id %d, ret = %d\n", vnode->ctx_id, ret);
			ret = -HBN_STATUS_STH_INIT_BIND_ERROR;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err2;
		}
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("sth cap fd Can't bind ctx id %d, ret = %d\n", vnode->ctx_id, ret);
		ret = -HBN_STATUS_STH_INIT_BIND_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	vnode->start_status = 0;
	vnode->vnode_start = sth_vnode_start;
	vnode->vnode_stop = sth_vnode_stop;
	vpf_log("%s ctx_id = %d, ichn_active 0x%x, ochn_active 0x%x\n", vnode->name, vnode->ctx_id, vnode->ichn_active,
		vnode->ochn_active);
	return 0;
err2:
	for (j = (int32_t)i; j >= 0; j--)
		vpf_node_close(vnode->ochn_fd[j]);
err1:
	vpf_node_close(vnode->ichn_fd[0]);
err:
	return ret;
}

int32_t sth_vnode_close(vnode_entity_t *vnode)
{
	vpf_log("ctx_id = %d, \n", vnode->ctx_id);
	g_sth_vnode_handle[vnode->ctx_id] = 0;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t sth_vnode_init(void *sth)
{
	uint32_t i;
	int32_t ret = 0;
	stitch_cfg_t *sth_cfg;
	hbn_vnode_handle_t cur_handle;
	hbn_buf_alloc_attr_t alloc_attr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	sth_cfg = (stitch_cfg_t *)sth;
	if (g_sth_vnode_handle[sth_cfg->ctx_id] != 0) {
		vpf_log("sth node[%d] allready init\n", sth_cfg->ctx_id);
		// hbn_vflow_add_vnode(vflow->magic_id, s_vnode_handle[sth_vnode_id]);
		return g_sth_vnode_handle[sth_cfg->ctx_id];
	}

	// ret = sth_cfg_check(&sth_cfg.base_attr, &sth_cfg.inch_attr, &sth_cfg.och_attr);
	// if (ret < 0)
	// 	return ret;

	ret = hbn_vnode_open(HB_STITCH, 0, (int32_t)sth_cfg->ctx_id, &cur_handle); // 由json指定绑定关系
	if (ret < 0)
		return ret;

	ret = hbn_vnode_set_attr(cur_handle, &sth_cfg->base_attr);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;

	for (i = 0; i < sth_cfg->base_attr.img_nums; i++) {
		ret = hbn_vnode_set_ichn_attr(cur_handle, i, &sth_cfg->inch_attr[i]);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
	}
	ret = hbn_vnode_set_ochn_attr(cur_handle, 0, &sth_cfg->och_attr);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;

	memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
	alloc_attr.buffers_num = 8;
	alloc_attr.is_contig = 1;
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN |
						(uint64_t)HB_MEM_USAGE_CACHED | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED);
	ret = hbn_vnode_set_ochn_buf_attr(cur_handle, 0, &alloc_attr);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;

	g_sth_vnode_handle[sth_cfg->ctx_id] = cur_handle;
	vpf_log("ok\n");
	return cur_handle;
err:
	hbn_vnode_close(cur_handle);
	return ret;
}

hbn_vnode_handle_t sth_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	stitch_cfg_t sth_cfg;

	ret = sth_node_parser_config(root, &sth_cfg);
	if (ret < 0)
		return ret;

	return sth_vnode_init(&sth_cfg);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status sth_vnode_start(vnode_entity_t *vnode)
{
	int32_t ret = 0;
	uint32_t i;

	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ERR_UNKNOW;
	}
	(void)pthread_mutex_lock(&vnode->lock);
	vpf_log("%s sth_vnode_start\n", vnode->name);
	if (vnode->start_status == 0) {
		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ichn_active & 1u << i) != 0u && (vnode->ichn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_start(vnode->ichn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
			if ((vnode->ochn_active & 1u << i) != 0u && (vnode->ochn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_start(vnode->ochn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		vpf_log("%s start done\n", vnode->name);
	}
	vnode->start_status += 1;
	if (vnode->start_status > (int32_t)MAX_STH_ICH) {
		vnode->start_status = (int32_t)MAX_STH_ICH;
		vpf_err("%s: status cnt mismatch\n", vnode->name);
		ret = -HBN_STATUS_ERR_UNKNOW;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
err:
	(void)pthread_mutex_unlock(&vnode->lock);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status sth_vnode_stop(vnode_entity_t *vnode)
{
	int32_t ret = 0;
	uint32_t i;

	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ERR_UNKNOW;
	}
	(void)pthread_mutex_lock(&vnode->lock);
	vpf_log("%s sth_vnode_stop\n", vnode->name);
	if (vnode->start_status == 1) {
		for (i = 0; i < MAX_CHN; i++) {
			if ((vnode->ichn_active & 1u << i) != 0u && (vnode->ichn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_stop(vnode->ichn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_stop failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
			if ((vnode->ochn_active & 1u << i) != 0u && (vnode->ochn_init_state & 1u << i) != 0u) {
				ret = vpf_ioc_stop(vnode->ochn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_stop failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		vpf_log("%s stop done\n", vnode->name);
	}
	vnode->start_status -= 1;
	if (vnode->start_status < 0) {
		vnode->start_status = 0;
		vpf_err("%s: status cnt mismatch\n", vnode->name);
		ret = -HBN_STATUS_ERR_UNKNOW;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
err:
	(void)pthread_mutex_unlock(&vnode->lock);
	return ret;
}