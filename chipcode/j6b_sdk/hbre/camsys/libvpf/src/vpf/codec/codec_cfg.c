//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/

#include "vpf_inter_interface.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
#include "vpf_cfg_parse.h"
#include "codec_vnode.h"

#define BUF_CONTIG 1
#define BUF_NO_CONTIG 0

/**
 * @struct codec_cfg_s
 * @brief codec cfg parameters.
 * @NO{S09E03C02}
 */
typedef struct codec_cfg_s {
	uint32_t input_width;
	uint32_t input_stride;
	uint32_t input_height;
	uint32_t output_width;
	uint32_t output_stride;
	uint32_t output_height;
	uint32_t buf_num;
	uint32_t fb_buf_num;
	uint32_t channel_idx;
} codec_cfg_t;

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Parse the configuration information of codec
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *root: codec's json node
 * @param[in] *cfg: codec config
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t codec_node_parser_config(const cJSON *root, codec_cfg_t *cfg)
{
	if ((NULL == root) || (NULL == cfg)) {
		vpf_err("root %p, cfg %p.\n", root, cfg);
		return -HBN_STATUS_INVALID_NULL_PTR;
	}

	vpf_dbg("--- codec info  in --- \n");
	cfg->input_width = (uint32_t)vpf_get_json_value(root, "input_width");
	cfg->input_height = (uint32_t)vpf_get_json_value(root, "input_height");
	cfg->output_width = (uint32_t)vpf_get_json_value(root, "output_width");
	cfg->output_height = (uint32_t)vpf_get_json_value(root, "output_height");
	cfg->buf_num = (uint32_t)vpf_get_json_value(root, "buf_num");
	cfg->fb_buf_num = (uint32_t)vpf_get_json_value(root, "fb_buf_num");
	cfg->input_stride = (uint32_t)vpf_get_json_value(root, "input_stride");
	cfg->channel_idx = (uint32_t)vpf_get_json_value(root, "channel_idx");
	if (cfg->input_stride == 0u) {
		cfg->input_stride = cfg->input_width;
	}
	cfg->output_stride = (uint32_t)vpf_get_json_value(root, "output_stride");
	if (cfg->output_stride == 0u) {
		cfg->output_stride = cfg->output_width;
	}

	if (cfg->input_height == 0u)
		cfg->input_height = cfg->output_height;

	if (cfg->input_width == 0u)
		cfg->input_width = cfg->output_width;

	return 0;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Initialize the codec device
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *vflow: point to vflow_entity_t instance
 * @param[in] *vse: vse's json node
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hbn_vnode_handle_t codec_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	codec_cfg_t codec_cfg;
	hbn_vnode_handle_t vnode_magic_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	ret = codec_node_parser_config(root, &codec_cfg);
	if (ret < 0) {
		vpf_err("codec_node_parser_config failed %d\n", ret);
		return ret;
	}

	ret = hbn_vnode_open(HB_CODEC, 0, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		vpf_err("hbn_vnode_open failed %d\n", ret);
		return ret;
	}

	ret = hbn_vnode_set_attr(vnode_magic_id, &codec_cfg);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_attr failed %d\n", ret);
		return ret;
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &codec_cfg);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_ichn_attr failed %d\n", ret);
		return ret;
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &codec_cfg);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_ochn_attr failed %d\n", ret);
		return ret;
	}

	return vnode_magic_id;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t codec_vnode_get_channel_idx(hbn_vnode_handle_t vnode_fd, int32_t encoder, int32_t *channel_idx)
{
	int32_t ret = 0;
	int32_t fd = 0;
	vnode_entity_t *vnode;
	codec_cfg_t codec_cfg;

	if (channel_idx == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("attr is null\n");
		return ret;
	}

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL || vnode->vnode_type != HB_CODEC) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpf_err("vnode is null\n");
		return ret;
	}

	if (encoder) {
		if (vnode->ichn_fd[0] <= 0) {
			ret = -HBN_STATUS_INVALID_ICHNID_FD;
			vpf_err("%s ctx %d vnode src fd error\n", vnode->name, vnode->ctx_id);
			return ret;
		}
		fd = vnode->ichn_fd[0];
	} else {
		if (vnode->ochn_fd[0] <= 0) {
			ret = -HBN_STATUS_INVALID_OCHNID_FD;
			vpf_err("%s ctx %d vnode src fd error\n", vnode->name, vnode->ctx_id);
			return ret;
		}
		fd = vnode->ochn_fd[0];
	}

	ret = vpf_ioc_get_attr(fd, &codec_cfg, sizeof(codec_cfg));
	if (ret < 0) {
		ret = -HBN_STATUS_ILLEGAL_ATTR;
		vpf_err("%s: vpf_ioc_get_attr failed\n", vnode->name);
		return ret;
	}

	*channel_idx = (int32_t)codec_cfg.channel_idx;
	vpf_log("%s ctx%d done, channel_idx: %d\n", vnode->name, vnode->ctx_id, codec_cfg.channel_idx);

	return ret;
}
