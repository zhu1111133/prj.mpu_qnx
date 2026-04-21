//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: pym_vnode.c
 * @
 * @NO{S09E02C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "pym_vnode.h"
#include "hbn_pym_cfg.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"

/**
 * Purpose: so version
 * Value: NA
 * Range: pym_vnode.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static hbn_version_t g_pym_version = { 1, 2 };

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Open pym device node and bind context;
 *
 * @param[in] *vnode: point to vnode_entity_t instance;
 * @param[out] None
 *
 * @retval "< 0": failure
 * @retval "= 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t pym_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;

	(void)snprintf(vnode->name, sizeof(vnode->name), "pym%d", vnode->hw_id);
	(void)snprintf(name, sizeof(name), "/dev/pym%d_src", vnode->hw_id);
	vnode->ichn_fd[0] = vpf_node_open(name);
	if (vnode->ichn_fd[0] < 0) {
		vpf_err("Can't open PYM src fd [file path = %s]\n", name);
		ret = -HBN_STATUS_PYM_NODE_UNEXIST;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ichn_active |= 1u << 0u;

	(void)snprintf(name, sizeof(name), "/dev/pym%d_cap", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("Can't open PYM cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_PYM_NODE_UNEXIST;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vnode->ochn_active |= 1u << 0u;
	vnode->image_group = 1;

	ret = hbn_check_version(vnode->ichn_fd[0], &g_pym_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		ret = -HBN_STATUS_PYM_INVALID_VERSION;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("PYM src fd Can't bind ctx id %d\n", vnode->ctx_id);
		ret = -HBN_STATUS_PYM_INVALID_CTXID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("PYM cap fd Can't bind ctx id %d\n", vnode->ctx_id);
		ret = -HBN_STATUS_PYM_INVALID_CTXID;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	vpf_log("%s ctx%d ichn_active 0x%x, ochn_active 0x%x\n", vnode->name, vnode->ctx_id, vnode->ichn_active,
		vnode->ochn_active);
	return 0;

err2:
	vpf_node_close(vnode->ochn_fd[0]);
err1:
	vpf_node_close(vnode->ichn_fd[0]);
err:
	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief pym close callback function;
 *
 * @param[in] *vnode: point to vnode_entity_t instance;
 * @param[out] None
 *
 * @retval "< 0": failure
 * @retval "= 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t pym_vnode_close(vnode_entity_t *vnode)
{
	return 0;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *vflow: point to vflow_entity_t instance;
 * @param[in] *pym: point to root node;
 * @param[out] None
 *
 * @retval "<= 0": failure
 * @retval "> 0": success
 *
 * @data_read None
 * @data_updated None_cfg
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t pym_vnode_init(void *pym)
{
	int32_t ret = 0;
	pym_cfg_t *pym_cfg;
	hbn_vnode_handle_t vnode_magic_id;
	hbn_buf_alloc_attr_t alloc_attr;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	vnode_entity_t *vnode;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	pym_cfg = (pym_cfg_t *) pym;
	ret = hbn_vnode_open(HB_PYM, pym_cfg->hw_id, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	vnode = magic_fd_trans_vnode(vnode_magic_id);
	if (vnode == NULL) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vnode->expand_layer_en = pym_cfg->expand_layer_en;
#endif

	ret = hbn_vnode_set_attr(vnode_magic_id, pym_cfg);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, pym_cfg);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, pym_cfg);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	if (pym_cfg->output_buf_num > 0u) {
		memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
		alloc_attr.buffers_num = pym_cfg->output_buf_num;
		alloc_attr.is_contig = 1;
		alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
		if (pym_cfg->out_buf_noncached == 0u) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
			alloc_attr.flags |= (uint64_t)HB_MEM_USAGE_CACHED;
		}
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, 0, &alloc_attr);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err1;
		}
	}
	vpf_log("done cfg size %ld\n", sizeof(pym_cfg_t));

	return vnode_magic_id;
err1:
	hbn_vnode_close(vnode_magic_id);
err:
	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief pym vnode initialize with json cfg;
 *
 * @param[in] *root: point to pym json root node;
 * @param[out] None
 *
 * @retval "<= 0": failure
 * @retval "> 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
hbn_vnode_handle_t pym_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	pym_cfg_t pym_cfg;

	ret = pym_node_parser_config(root, &pym_cfg);
	if (ret < 0)
		return ret;

	return pym_vnode_init(&pym_cfg);
}