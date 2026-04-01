//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: ynr_cfg.c
 * @
 * @NO{S09E01C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "ynr_cfg.h"
#include "ynr_vnode.h"
#include "vpf_log.h"
#include "vpf_cfg_parse.h"
#include <stdio.h>


struct max_size_s {
	uint32_t max_w;
	uint32_t max_h;
	uint32_t max_2d3d_w;
	uint32_t max_2d3d_h;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct max_size_s ynr_max_size[YNR_MAX_HWID] = {
	{	//J6P ynr0
		.max_w = 5696,
		.max_h = 5696,
		.max_2d3d_w = 5696,
		.max_2d3d_h = 5696,
	},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	{	//J6E ynr1
		.max_w = 4096,
		.max_h = 4096,
		.max_2d3d_w = 2048,
		.max_2d3d_h = 2048,
	},
#else
	{	//J6P ynr1
		.max_w = 5696,
		.max_h = 5696,
		.max_2d3d_w = 5696,
		.max_2d3d_h = 5696,
	},
#endif
	{	//J6P ynr2
		.max_w = 5696,
		.max_h = 5696,
		.max_2d3d_w = 5696,
		.max_2d3d_h = 5696
	},
	{	//J6P ynr3
		.max_w = 4096,
		.max_h = 4096,
		.max_2d3d_w = 4096,
		.max_2d3d_h = 4096,
	},
};





/**
 * @NO{S09E01C02}
 * @ASIL{B}
 * @brief ynr configuration parameter information debugging
 * @retval None
 * @param[in] *info: ynr configuration parameter information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static void ynr_print_cfg(ynr_info_t *info)
{
	vpf_dbg("               link_mode:%d", info->link_mode);
	vpf_dbg("               slot_id:%d", info->slot_id);
	vpf_dbg("            ch_img_width:%d", info->ch_img_width);
	vpf_dbg("           ch_img_height:%d", info->ch_img_height);
}

/**
 * @NO{S09E01C02}
 * @ASIL{B}
 * @brief Parse the configuration information of ynr
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *ynr: ynr's json node
 * @param[in] *info: ynr configuration parameter information
 * @param[out] None
 * @data_read None
 * @data_updated *info
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ynr_node_parser_config(void *ynr, ynr_info_t *info)
{
	int32_t err_count = 0;
	cJSON *config;
	struct max_size_s max_size = {0};
	if (ynr == NULL || info == NULL) {
		vpf_err("%s ynr or ynr_info_t is NULL", __func__);
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	config = cJSON_GetObjectItem(ynr, "config");
	info->hw_id = (uint32_t)vpf_get_json_value(config, "hw_id");
	if (info->hw_id >= YNR_MAX_HWID) {
		vpf_err("%s %d ynr hw_id should be [0-%d).", __func__, __LINE__, YNR_MAX_HWID);
		return -1;
	}
	max_size = ynr_max_size[info->hw_id];

	vpf_dbg("max_w = %d, max_h = %d, max_2d3d_w  = %d, max_2d3d_h = %d\n ", max_size.max_w,
			max_size.max_h, max_size.max_2d3d_w, max_size.max_2d3d_h);
	info->link_mode = (uint32_t)vpf_get_json_value(config, "link_mode");
	if ((info->link_mode > MAX_LINK_MODE_MAX)) {
		vpf_err("%s %d link_mode should be [0-%d].", __func__, __LINE__, MAX_LINK_MODE_MAX);
		err_count++;
	}

	info->slot_id = (uint32_t)vpf_get_json_value(config, "slot_id");
	if (info->link_mode != MAX_LINK_MODE_MAX) {
		if ((info->slot_id > MAX_SLOT_ID_MAX)) {
			vpf_err("%s %d ynr slot should be [0-%d].", __func__, __LINE__, MAX_SLOT_ID_MAX);
			err_count++;
		}
	}

	info->ch_img_width = (uint32_t)vpf_get_json_value(config, "ch_img_width");
	if ((info->ch_img_width < MAX_IMG_WIDTH_MIN) ||
		(info->ch_img_width > max_size.max_w) || (info->ch_img_width % MAX_IMG_WIDTH_STEP != 0u)) {
		vpf_err("%s %d ch_img_width should be a multiple of %d, and valid range is [%d-%d].", __func__,
				__LINE__, MAX_IMG_WIDTH_STEP, MAX_IMG_WIDTH_MIN, max_size.max_w);
		err_count++;
	}

	info->ch_img_height = (uint32_t)vpf_get_json_value(config, "ch_img_height");
	if ((info->ch_img_height < MAX_IMG_HEIGHT_MIN) ||
		(info->ch_img_height > max_size.max_h) || (info->ch_img_height % MAX_IMG_HEIGHT_STEP != 0u)) {
		vpf_err("%s %d ch_img_height should be a multiple of %d, and valid range is [%d-%d].", __func__,
				__LINE__, MAX_IMG_HEIGHT_STEP, MAX_IMG_HEIGHT_MIN, max_size.max_h);
		err_count++;
	}
	info->nr2d_en = (uint32_t)vpf_get_json_value(config, "nr2d_en");
	if ((info->nr2d_en > 1u)) {
		vpf_err("%s %d nr2d_en should be [0-1].", __func__, __LINE__);
		err_count++;
	}
	info->nr3d_en = (uint32_t)vpf_get_json_value(config, "nr3d_en");
	if ((info->nr3d_en > 1u)) {
		vpf_err("%s %d nr2d_en should be [0-1].", __func__, __LINE__);
		err_count++;
	}

	if ((info->nr3d_en == 1u || info->nr2d_en == 1u)
		&& (info->ch_img_width > max_size.max_2d3d_w || info->ch_img_height > max_size.max_2d3d_h)) {
		vpf_err("%s %d ch_img_width & ch_img_height should be < %d\n", __func__, __LINE__, max_size.max_2d3d_w);
		err_count++;
	}

	info->debug_en = (uint32_t)vpf_get_json_value(config, "debug_en");
	if ((info->debug_en > 1u)) {
		vpf_err("%s %d debug_en should be [0-1].", __func__, __LINE__);
		err_count++;
	}

	ynr_print_cfg(info);

	if (err_count != 0) {
		vpf_err("%s %d %d of ynr's json configuration parameters are illegal.", __func__, __LINE__, err_count);
		return -1;
	} else {
		vpf_log("%s %d ynr's json configuration check passed", __func__, __LINE__);
	}
	return 0;
}

/**
 * @NO{S09E01C02}
 * @ASIL{B}
 * @brief Initialize the ynr device
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *vflow: point to vflow_entity_t instance
 * @param[in] *ynr: ynr's json node
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t ynr_vnode_init(void *ynr)
{
	int32_t ret = 0;
	hobot_status status;
	hbn_vnode_handle_t vnode_magic_id;
	ynr_info_t *info;
	// struct hobot_ynr_init_config ynr_init_cfg;
	struct ynr_init_attr attr;
	struct hobot_ynr_channel_output_config channel_output_cfg = {0};
	struct hobot_ynr_channel_input_config channel_input_cfg = {0};
	hbn_buf_alloc_attr_t alloc_attr;
	vnode_entity_t *vnode;

	if (ynr == NULL) {
		vpf_err("%s YNR configuration is empty.", __func__);
		return -1;
	}
	memset(&attr, 0, sizeof(struct ynr_init_attr));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	info = (ynr_info_t *)ynr;
	attr.work_mode = info->link_mode;
	attr.height = info->ch_img_height;
	attr.width = info->ch_img_width;
	attr.slot_id = info->slot_id;
	attr.debug_en = info->debug_en;
	attr.nr3d_en = info->nr3d_en;
	attr.nr2d_en = info->nr2d_en;
	attr.nr_static_switch = (attr.nr3d_en << 1) | (attr.nr2d_en);

	attr.in_stride[0] = ALIGN_UP(info->ch_img_width, 16u);
	attr.in_stride[1] = ALIGN_UP(info->ch_img_width, 16u);

	attr.dma_output_en = attr.nr3d_en;

	ret = hbn_vnode_open(HB_YNR, info->hw_id, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		vpf_log("YNR hbn_vnode_open failed.\n");
		return -1;
	} else {
		vpf_log("YNR hbn_vnode_open succeed.\n");
	}
	vnode = magic_fd_trans_vnode(vnode_magic_id);
	if (vnode != NULL && attr.debug_en == 1u) {
		vnode->image_group = 1;
	}

	status = hbn_vnode_set_attr(vnode_magic_id, &attr);
	if (status < 0) {
		vpf_log("YNR hbn_vnode_set_attr failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto error;
	} else {
		vpf_log("YNR hbn_vnode_set_attr succeed.\n");
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &channel_input_cfg);
	if (ret < 0) {
		vpf_log("YNR hbn_vnode_set_ichn_attr failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto error;
	} else {
		vpf_log("YNR hbn_vnode_set_ichn_attr succeed.\n");
	}
	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 1, &channel_input_cfg);
	if (ret < 0) {
		vpf_log("YNR hbn_vnode_set_ichn_attr failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto error;
	} else {
		vpf_log("YNR hbn_vnode_set_ichn_attr succeed.\n");
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &channel_output_cfg);
	if (ret < 0) {
		vpf_log("YNR hbn_vnode_set_ochn_attr failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto error;
	} else {
		vpf_log("YNR hbn_vnode_set_ochn_attr succeed.\n");
	}

	if (attr.nr3d_en == 1u) {
		/* Apply for comparison frame buffer for YNR */
		alloc_attr.buffers_num = YNR_ALLOC_BUFFER_NUM;
		alloc_attr.is_contig = 1;
		alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN |
			(uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED);
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, 0, &alloc_attr);
		if (ret < 0) {
			vpf_log("YNR hbn_vnode_set_ochn_buf_attr failed.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto error;
		}
	}

	return vnode_magic_id;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6.01
error:
	hbn_vnode_close(vnode_magic_id);
	return -1;
}

/**
 * @NO{S09E01C02}
 * @ASIL{B}
 * @brief YNR configuration initialization
 * @retval < 0: failure
 * @retval >= 0: success
 * @param[in] *root: Root Information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
hbn_vnode_handle_t ynr_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	ynr_info_t info;

	ret = ynr_node_parser_config(root, &info);
	if (ret < 0)
		return ret;

	return ynr_vnode_init(&info);
}
