//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: gdc_vnode.c
 * @
 * @NO{S09E03C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "vpf_inter_data_info.h"
#include "gdc_vnode.h"
#include "vpf_error.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static hbn_version_t g_gdc_version = { 1, 1 };

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Open gdc device node and bind context;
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
int32_t gdc_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;

	(void)snprintf(vnode->name, sizeof(vnode->name), "gdc%d", vnode->hw_id);
	(void)snprintf(name, sizeof(name), "/dev/gdc%d_src", vnode->hw_id);
	vnode->ichn_fd[0] = vpf_node_open(name);
	if (vnode->ichn_fd[0] < 0) {
		vpf_err("Can't open gdc src fd [file path = %s]\n", name);
		ret = -HBN_STATUS_GDC_NODE_UNEXIST;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ichn_active |= 1u << 0u;

	(void)snprintf(name, sizeof(name), "/dev/gdc%d_cap", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("Can't open gdc cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_GDC_NODE_UNEXIST;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vnode->ochn_active |= 1u << 0u;

	ret = hbn_check_version(vnode->ichn_fd[0], &g_gdc_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		ret = -HBN_STATUS_GDC_INVALID_VERSION;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		ret = -HBN_STATUS_GDC_BIND_NODE_FAIL;
		vpf_err("gdc src fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		ret = -HBN_STATUS_GDC_BIND_NODE_FAIL;
		vpf_err("gdc cap fd Can't bind ctx id %d\n", vnode->ctx_id);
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

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief gdc close callback function;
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
int32_t gdc_vnode_close(vnode_entity_t *vnode)
{
	return 0;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief transform gdc cfg to gdc setting parameters
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *gdc_cfg: gdc cfg parameters
 * @param[in] *gdc_setting: gdc setting parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t gdc_config_trans_setting(gdc_cfg_t *gdc_cfg, gdc_settings_t *gdc_setting)
{
	uint32_t multiplier = 1u;
	uint8_t divisor = 0;

	if (gdc_cfg->format == GDC_SIGIB_Y10_UV88_FORMAT || gdc_cfg->format == GDC_SIGIB_Y12_UV88_FORMAT) {
		multiplier = 2u;
		divisor = 1u;
	}

	memset(gdc_setting, 0, sizeof(gdc_settings_t));
	gdc_setting->gdc_config.input_height = gdc_cfg->input_height;
	gdc_setting->gdc_config.input_width = gdc_cfg->input_width;
	gdc_setting->gdc_config.input_stride = ALIGN_UP(gdc_cfg->input_width, 16u) * multiplier;
	gdc_setting->gdc_config.total_planes = 2;
	gdc_setting->gdc_config.output_height = gdc_cfg->output_height;
	gdc_setting->gdc_config.output_width = gdc_cfg->output_width;
	gdc_setting->gdc_config.output_stride = ALIGN_UP(gdc_cfg->output_width, 16u) * multiplier;
	gdc_setting->gdc_config.div_width = divisor;
	gdc_setting->gdc_config.sequential_mode = (uint8_t)gdc_cfg->format;
	gdc_setting->magicNumber = MAGIC_NUMBER;

	vpf_log("--- done --- \n");

	return 0;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Initialize the gdc device
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *vflow: point to vflow_entity_t instance
 * @param[in] *gdc: gdc's json node
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t gdc_vnode_init(void *gdc)
{
	int32_t ret = 0;
	gdc_cfg_t *gdc_cfg;
	gdc_settings_t gdc_setting;
	hbn_vnode_handle_t vnode_magic_id;
	hbn_buf_alloc_attr_t alloc_attr;
	vnode_entity_t *vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	gdc_cfg = (gdc_cfg_t *) gdc;
	gdc_config_trans_setting(gdc_cfg, &gdc_setting);

	ret = hbn_vnode_open(HB_GDC, gdc_cfg->hw_id, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode = magic_fd_trans_vnode(vnode_magic_id);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null %s %s\n", vpf_err_type(ret), vpf_err_info(ret));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	vnode->time_out = gdc_cfg->time_out;

	ret = hbn_vnode_set_attr(vnode_magic_id, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	if (gdc_cfg->buf_num > 0u) {
		memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
		alloc_attr.buffers_num = gdc_cfg->buf_num;
		alloc_attr.is_contig = 1;
		alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN |
				(uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED);
		if (gdc_cfg->out_buf_noncached == 0u) {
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

	vpf_log("done cfg size %ld\n", sizeof(gdc_cfg_t));
	return vnode_magic_id;

err1:
	hbn_vnode_close(vnode_magic_id);
err:
	return ret;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief GDC vnode initialize with json cfg;
 *
 * @param[in] *root: point to gdc json root node;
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
hbn_vnode_handle_t gdc_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	gdc_cfg_t gdc_cfg;

	ret = gdc_node_parser_config(root, &gdc_cfg);
	if (ret < 0)
		return ret;

	return gdc_vnode_init(&gdc_cfg);
}
