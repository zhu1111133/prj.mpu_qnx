//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: sth_cfg.c
 * @
 * @NO{S09E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h>
#include "sth_cfg.h"
#include "vpf_log.h"
#include "vpf_cfg_parse.h"
#include "hbn_error.h"
#include "vpf_osal.h"
/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief dump stitch configure attributes
 * @param[in] setting: point to stitch_cfg_t instance
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void sth_print_cfg(struct stitch_base_attr *base_attr, struct stitch_ch_attr *inch_attr,
				struct stitch_ch_attr *och_attr)
{
	uint32_t i;
	uint32_t rois, imgs;

	rois = base_attr->roi_nums;
	imgs = base_attr->img_nums;
	vpf_dbg("*********************BASE INFO*****************");
	vpf_dbg("working mode:%d\n", base_attr->mode);
	vpf_dbg("roi_nums:%d\n", rois);
	vpf_dbg("img_nums:%d\n", imgs);
	vpf_dbg("alpha_lut.share_id:%d, alpha_lut.size:%lld\n", base_attr->alpha_lut.share_id,
		base_attr->alpha_lut.size);
	vpf_dbg("beta_lut.share_id:%d, beta_lut.size:%lld\n", base_attr->beta_lut.share_id,
		base_attr->beta_lut.size);

	vpf_dbg("*********************SRC FRAME INFO*****************");
	for (i = 0; i < imgs; i++) {
		vpf_dbg("src[%d] height:%d, width:%d\n", i, inch_attr[i].height, inch_attr[i].width);
		vpf_dbg("src[%d] strid[0]:%d, strid[1]:%d\n\n", i, inch_attr[i].strid[0],
			inch_attr[i].strid[1]);
	}
	vpf_dbg("*********************DST FRAME INFO*****************");
	vpf_dbg("dst height:%d\n", och_attr->height);
	vpf_dbg("dst width:%d\n", och_attr->width);
	vpf_dbg("dst strid[0]:%d, strid[1]:%d\n", och_attr->strid[0], och_attr->strid[1]);

	vpf_dbg("*********************BLENDING INFO*****************");
	for (i = 0; i < rois; i++) {
		vpf_dbg("roi[%d] mode:%d\n", i, base_attr->blending[i].blending_mode);
		vpf_dbg("roi[%d] direct:%d\n", i, base_attr->blending[i].direct);
		vpf_dbg("roi[%d] uv_en:%d\n", i, base_attr->blending[i].uv_en);
		vpf_dbg("roi[%d] margin:%d\n", i, base_attr->blending[i].margin);
		vpf_dbg("roi[%d] gain_src0, y_gain:%d, u_gain:%d, v_gain:%d\n", i,
			base_attr->blending[i].gain_src0_yuv[0],
			base_attr->blending[i].gain_src0_yuv[1],
			base_attr->blending[i].gain_src0_yuv[2]);
		vpf_dbg("roi[%d] gain_src1, y_gain:%d, u_gain:%d, v_gain:%d\n", i,
			base_attr->blending[i].gain_src1_yuv[1],
			base_attr->blending[i].gain_src1_yuv[1],
			base_attr->blending[i].gain_src1_yuv[2]);
		vpf_dbg("roi[%d] src0_index:%d\n", i, base_attr->blending[i].src0_index);
		vpf_dbg("roi[%d] src1_index:%d\n", i, base_attr->blending[i].src1_index);
		vpf_dbg("roi[%d] src0_x:%d, src0_y:%d\n", i,
			inch_attr[base_attr->blending[i].src0_index].rois[i].roi_x,
			inch_attr[base_attr->blending[i].src0_index].rois[i].roi_y);

		vpf_dbg("roi[%d] src1_x:%d, src1_y:%d\n", i,
			inch_attr[base_attr->blending[i].src1_index].rois[i].roi_x,
			inch_attr[base_attr->blending[i].src1_index].rois[i].roi_y);
		vpf_dbg("roi[%d] roi_w:%d, roi_h:%d\n\n", i,
			inch_attr[base_attr->blending[i].src0_index].rois[i].roi_w,
			inch_attr[base_attr->blending[i].src0_index].rois[i].roi_h);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t stitch_blending_check(uint32_t img_nums, struct blending_attr *blending)
{
	uint32_t roi_index, j;

	roi_index = blending->roi_index;
	// check blending attr
	if (blending->blending_mode > 5u || blending->blending_mode == 4u) {
		vpf_err("roi[%d] blending mode %d invalid\n", roi_index, blending->blending_mode);
		return -1;
	}
	if (blending->src0_index >= img_nums || blending->src1_index >= img_nums) {
		vpf_err("roi[%d] blending src index invalid, src0:%d src1:%d\n", roi_index, blending->src0_index,
			blending->src1_index);
		return -1;
	}
	if (blending->direct >= (uint32_t)BLENDING_DIRECT_MAX) {
		vpf_err("roi[%d] direct %d invalid\n", roi_index, blending->direct);
		return -1;
	}
	if (blending->uv_en > 1u) {
		vpf_err("roi[%d] blending uv_en = %d invalid\n", roi_index, blending->uv_en);
		return -1;
	}
	if (blending->blending_mode == (uint32_t)BLENDING_MODE_ONLINE) {
		if (blending->margin > MAX_STH_MARGIN ||
			(blending->margin == 0u && blending->margin_inv != 128u) ||
			(blending->margin != 0u && blending->margin_inv != (128u * 128u) / blending->margin)) {
			vpf_err("roi[%d] blending margin error, margin:%d margin_inv:%d \n", roi_index,
				blending->margin, blending->margin_inv);
			return -1;
		}
	}
	for (j = 0; j < 3u; j++) {
		if (blending->gain_src0_yuv[j] > MAX_STH_SRC_GAIN) {
			vpf_err("roi[%d] gain_src0_yuv[%d] invalid, gain_src0_yuv[%d]:%d\n", roi_index, j, j,
				blending->gain_src0_yuv[j]);
			return -1;
		}
		if (blending->gain_src1_yuv[j] > MAX_STH_SRC_GAIN) {
			vpf_err("roi[%d] gain_src1_yuv[%d] invalid, gain_src1_yuv[%d]:%d\n", roi_index, j, j,
				blending->gain_src1_yuv[j]);
			return -1;
		}
	}
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
static int32_t stitch_roi_check(struct blending_attr *blending, struct roi_info *src0_roi,
				struct roi_info *src1_roi, struct roi_info *dst_roi)
{
	uint32_t roi_index;

	roi_index = blending->roi_index;
	//check roi attr
	if (dst_roi->roi_w == 0u || dst_roi->roi_w > MAX_STH_ROI_WIDTH) {
		vpf_err("roi[%d] roi_w invalid, roi_w:%d\n", roi_index, dst_roi->roi_w);
		return -1;
	}

	if (dst_roi->roi_h == 0u || dst_roi->roi_h > MAXC_STH_ROI_HEIGHT) {
		vpf_err("roi[%d] roi_h invalid, roi_h:%d\n", roi_index, dst_roi->roi_h);
		return -1;
	}
	if (blending->blending_mode == (uint32_t)BLENDING_MODE_ONLINE && dst_roi->roi_h != dst_roi->roi_w) {
		vpf_err("roi[%d] mode is BLENDING_MODE_ONLINE, but roi_h(%d) != roi_w(%d)\n", roi_index, dst_roi->roi_h,
			dst_roi->roi_w);
		return -1;
	}
	if (blending->uv_en == 1u) {
		if (src0_roi->roi_x % 2u != 0u || src0_roi->roi_y % 2u != 0u) {
			vpf_err("roi[%d] src0 start pos error, uv_en is true, but xpos:%d, ypos:%d\n", roi_index,
				src0_roi->roi_x, src0_roi->roi_y);
			return -1;
		}
		if (src1_roi->roi_x % 2u != 0u || src1_roi->roi_y % 2u != 0u) {
			vpf_err("roi[%d] src1 start pos error, uv_en is true, but xpos:%d, ypos:%d\n", roi_index,
				src1_roi->roi_x, src1_roi->roi_y);
			return -1;
		}
		if (dst_roi->roi_x % 2u != 0u || dst_roi->roi_y % 2u != 0u) {
			vpf_err("roi[%d] dst start pos error, uv_en is true, but xpos:%d, ypos:%d\n", roi_index,
				dst_roi->roi_x, dst_roi->roi_y);
			return -1;
		}
		if (dst_roi->roi_w % 2u != 0u || dst_roi->roi_h % 2u != 0u) {
			vpf_err("roi[%d] roi size error, uv_en is true, but roi_w:%d, roi_h:%d\n", roi_index,
				dst_roi->roi_w, dst_roi->roi_h);
			return -1;
		}
	}
	return 0;
}

static inline int32_t roi_boundary_check(struct roi_info *roi, uint32_t width, uint32_t height)
{
	if (roi->roi_x >= width || roi->roi_x + roi->roi_w > width || roi->roi_y >= height ||
	    roi->roi_y + roi->roi_h > height) {
		return -1;
	}
	return 0;
}
static inline int32_t chn_attr_check(struct stitch_ch_attr *ch)
{
	if (ch->width > MAX_STH_IMG_WIDTH || ch->height > MAX_STH_IMG_HEIGHT ||
		ch->width > ch->strid[0]|| ch->width > ch->strid[1]) {
		return -1;
	}
	if (ch->strid[0] % 16u != 0u || ch->strid[1] % 16u != 0u) {
		return -1;
	}
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t sth_cfg_check(struct stitch_base_attr *base_attr, struct stitch_ch_attr *inch_attr,
				struct stitch_ch_attr *och_attr)
{
	uint32_t i;
	int32_t ret = 0;
	uint32_t roi_nums;
	uint32_t img_nums;
	struct roi_info *s0_roi;
	struct roi_info *s1_roi;
	struct roi_info *dst_roi;
	struct blending_attr *blending;
	uint32_t s0_index, s1_index;
	uint64_t needed_alpha_size = 0;
	uint64_t needed_beta_size = 0;

	roi_nums = base_attr->roi_nums;
	img_nums = base_attr->img_nums;
	blending = base_attr->blending;

	if (roi_nums > MAX_STH_ROI_NUMS || roi_nums == 0u) {
		vpf_err("roi num = %d is error\n", roi_nums);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	if (img_nums > MAX_STH_ICH || img_nums == 0u) {
		vpf_err("src frame num = %d is error\n", img_nums);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	// sth_print_cfg(base_attr, inch_attr, och_attr);  // for deug
	if (base_attr->mode >= (uint32_t)STH_MODE_INVAIL) {
		vpf_err("working mode = %d is error\n", base_attr->mode);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	for (i = 0; i < img_nums; i++) {
		ret = chn_attr_check(&inch_attr[i]);
		if (ret != 0) {
			vpf_err("inch_attr[%d] error, please check input size(%d %d) and Y_strid(%d) UV_strid(%d)\n",
					i, inch_attr[i].width, inch_attr[i].height,
					inch_attr[i].strid[0], inch_attr[i].strid[1]);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}
	ret = chn_attr_check(och_attr);
	if (ret != 0) {
		vpf_err("och_attr error, please check output size(%d %d) and Y_strid(%d) UV_strid(%d)\n",
					och_attr->width, och_attr->height,
					och_attr->strid[0], och_attr->strid[1]);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	for (i = 0; i < roi_nums; i++) {
		//check blending attr
		ret = stitch_blending_check(img_nums, &blending[i]);
		if (ret != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		//check roi attr
		s0_index = blending[i].src0_index;
		s1_index = blending[i].src1_index;
		s0_roi = &inch_attr[s0_index].rois[i];
		s1_roi = &inch_attr[s1_index].rois[i];
		dst_roi = &och_attr->rois[i];
		s0_roi->roi_w = dst_roi->roi_w;
		s0_roi->roi_h = dst_roi->roi_h;
		s1_roi->roi_w = dst_roi->roi_w;
		s1_roi->roi_h = dst_roi->roi_h;
		ret = stitch_roi_check(&blending[i], s0_roi, s1_roi, dst_roi);
		if (ret != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		//boundary check
		ret = roi_boundary_check(s0_roi, inch_attr[s0_index].width, inch_attr[s0_index].height);
		if (ret != 0) {
			vpf_err("roi[%d] exceeds the bounds of the s0 size, xpos:%d ypos:%d, s0_index = %d\n", i,
				s0_roi->roi_x, s0_roi->roi_y, s0_index);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		ret = roi_boundary_check(s1_roi, inch_attr[s1_index].width, inch_attr[s1_index].height);
		if (ret != 0) {
			vpf_err("roi[%d] exceeds the bounds of the s1 size, xpos:%d ypos:%d, s1_index=%d\n", i,
				s1_roi->roi_x, s1_roi->roi_y, s1_index);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		ret = roi_boundary_check(dst_roi, och_attr->width, och_attr->height);
		if (ret != 0) {
			vpf_err("roi[%d] exceeds the bounds of the output size, xpos:%d ypos:%d\n", i, dst_roi->roi_x,
				dst_roi->roi_y);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}

		//cal needed lut size
		if (blending[i].blending_mode == (uint32_t)BLENDING_MODE_ALPHA ||
			blending[i].blending_mode == (uint32_t)BLENDING_MODE_ALPHA_SRC) {
			needed_alpha_size += (uint64_t)dst_roi->roi_h * dst_roi->roi_w;
		}
		if (blending[i].blending_mode == (uint32_t)BLENDING_MODE_ALPHA_BETA) {
			needed_alpha_size += (uint64_t)dst_roi->roi_h * dst_roi->roi_w;
			needed_beta_size += (uint64_t)dst_roi->roi_h * dst_roi->roi_w;
		}
	}
	if (needed_alpha_size != 0u) {
		if (base_attr->alpha_lut.share_id == 0 ||
			base_attr->alpha_lut.size < needed_alpha_size) { //lut表size需要大于所需的
			vpf_err("shared id %d, offset %lld, alpha_lut.size:%lld, need alpha size:%lld\n",
				base_attr->alpha_lut.share_id, base_attr->alpha_lut.offset,
				base_attr->alpha_lut.size, needed_alpha_size);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}
	if (needed_beta_size != 0u) {
		if (base_attr->beta_lut.share_id == 0 ||
			base_attr->beta_lut.size < needed_beta_size) {
			vpf_err("shared id %d, offset %lld, beta_lut.size:%lld, need beta size:%lld\n",
				base_attr->beta_lut.share_id, base_attr->beta_lut.offset,
				base_attr->beta_lut.size, needed_alpha_size);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}
	return 0;
err:
	sth_print_cfg(base_attr, inch_attr, och_attr);
err1:
	vpf_err("An illegal configuration parameter was detected, please check\n");
	return -(int32_t)HBN_STATUS_STH_INVALID_PARAMETER;
}
/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief read attribute by parsering stitch configure json file
 * @param[in] *sth: point to cJSON instance
 * @param[in] *setting: point to stitch_cfg_t instance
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
osal_static int32_t sth_parser_config(cJSON *sth, stitch_cfg_t *setting)
{
	uint32_t i;
	int32_t ret = 0;
	cJSON *base;
	cJSON *roi_region;
	uint32_t node_count;
	cJSON *p_node_tmp;
	cJSON *p_node_array;
	uint32_t src1_index = 0, src0_index = 0;
	char name[50];

	if (sth == NULL || setting == NULL) {
		vpf_err("sth %p, setting %p.\n", sth, setting);
		return -HBN_STATUS_STH_INVALID_NULL_PTR;
	}
	base = cJSON_GetObjectItem(sth, "base");

	setting->base_attr.img_nums = (uint32_t)vpf_get_json_value(base, "src_nums");
	setting->base_attr.mode = (uint32_t)vpf_get_json_value(base, "work_mode");

	for (i = 0; i < (uint32_t)MAX_STH_ICH; i++) {
		(void)snprintf(name, sizeof(name), "src%u_w", i);
		setting->inch_attr[i].width = (uint32_t)vpf_get_json_value(base, name);
		(void)snprintf(name, sizeof(name), "src%u_h", i);
		setting->inch_attr[i].height = (uint32_t)vpf_get_json_value(base, name);
		setting->inch_attr[i].strid[0] = setting->inch_attr[i].width;
		setting->inch_attr[i].strid[1] = setting->inch_attr[i].width;
	}

	setting->och_attr.width = (uint32_t)vpf_get_json_value(base, "dst_w");
	setting->och_attr.height = (uint32_t)vpf_get_json_value(base, "dst_h");
	setting->och_attr.strid[0] = setting->och_attr.width;
	setting->och_attr.strid[1] = setting->och_attr.width;

	roi_region = cJSON_GetObjectItem(sth, "roi_region");
	p_node_array = cJSON_GetObjectItem(roi_region, "roi");
	node_count = (uint32_t)cJSON_GetArraySize(p_node_array);
	setting->base_attr.roi_nums = node_count;
	for (i = 0; i < node_count; i++) {
		p_node_tmp = cJSON_GetArrayItem(p_node_array, (int32_t)i);
		setting->base_attr.blending[i].roi_index = i;
		setting->base_attr.blending[i].blending_mode = (uint32_t)vpf_get_json_value(p_node_tmp, "mode");

		src0_index = (uint32_t)vpf_get_json_value(p_node_tmp, "src0_idx");
		setting->base_attr.blending[i].src0_index = src0_index;
		src1_index = (uint32_t)vpf_get_json_value(p_node_tmp, "src1_idx");
		setting->base_attr.blending[i].src1_index = src1_index;
		setting->base_attr.blending[i].direct = (uint32_t)vpf_get_json_value(p_node_tmp, "direct");
		setting->base_attr.blending[i].uv_en = (uint32_t)vpf_get_json_value(p_node_tmp, "UVen");
		setting->base_attr.blending[i].margin = (uint32_t)vpf_get_json_value(p_node_tmp, "margin");
		// setting->base_attr.blending[i].margin_inv= (uint32_t)vpf_get_json_value(p_node_tmp, "margin_inv");
		if (setting->base_attr.blending[i].margin == 0u) {
			setting->base_attr.blending[i].margin_inv = 128u;
		} else {
			setting->base_attr.blending[i].margin_inv =
				(128u * 128u) / setting->base_attr.blending[i].margin;
		}
		setting->base_attr.blending[i].gain_src0_yuv[0] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src0_gain_y");
		setting->base_attr.blending[i].gain_src0_yuv[1] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src0_gain_u");
		setting->base_attr.blending[i].gain_src0_yuv[2] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src0_gain_v");

		setting->base_attr.blending[i].gain_src1_yuv[0] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src1_gain_y");
		setting->base_attr.blending[i].gain_src1_yuv[1] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src1_gain_u");
		setting->base_attr.blending[i].gain_src1_yuv[2] =
			(uint32_t)vpf_get_json_value(p_node_tmp, "src1_gain_v");

		setting->inch_attr[src0_index].rois[i].roi_index = i;
		setting->inch_attr[src0_index].rois[i].roi_x = (uint32_t)vpf_get_json_value(p_node_tmp, "src0_x");
		setting->inch_attr[src0_index].rois[i].roi_y = (uint32_t)vpf_get_json_value(p_node_tmp, "src0_y");
		setting->inch_attr[src0_index].rois[i].roi_w = (uint32_t)vpf_get_json_value(p_node_tmp, "width");
		setting->inch_attr[src0_index].rois[i].roi_h = (uint32_t)vpf_get_json_value(p_node_tmp, "height");

		setting->inch_attr[src1_index].rois[i].roi_index = i;
		setting->inch_attr[src1_index].rois[i].roi_x = (uint32_t)vpf_get_json_value(p_node_tmp, "src1_x");
		setting->inch_attr[src1_index].rois[i].roi_y = (uint32_t)vpf_get_json_value(p_node_tmp, "src1_y");
		setting->inch_attr[src1_index].rois[i].roi_w = (uint32_t)vpf_get_json_value(p_node_tmp, "width");
		setting->inch_attr[src1_index].rois[i].roi_h = (uint32_t)vpf_get_json_value(p_node_tmp, "height");

		setting->och_attr.rois[i].roi_index = i;
		setting->och_attr.rois[i].roi_x = (uint32_t)vpf_get_json_value(p_node_tmp, "dst_x");
		setting->och_attr.rois[i].roi_y = (uint32_t)vpf_get_json_value(p_node_tmp, "dst_y");
		setting->och_attr.rois[i].roi_w = (uint32_t)vpf_get_json_value(p_node_tmp, "width");
		setting->och_attr.rois[i].roi_h = (uint32_t)vpf_get_json_value(p_node_tmp, "height");
	}

	sth_print_cfg(&setting->base_attr, setting->inch_attr, &setting->och_attr);

	return ret;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 * @param[in] *vflow: point to vflow_entity_t instance
 * @param[in] *sth: point to cJSON instance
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
static int32_t sth_parser_cfg_file(char *cfg_file, stitch_cfg_t *sth_cfg)
{
	int32_t ret = 0;
	size_t fread_ret;
	struct stat statbuf;
	char *filebuf = NULL;
	FILE *p_file = NULL;
	cJSON *root = NULL;

	vpf_log("sth cfg file:%s", cfg_file);
	p_file = fopen(cfg_file, "r");
	if (p_file == NULL) {
		vpf_err("sth cfg file open %s fail.", cfg_file);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	(void)stat(cfg_file, &statbuf);
	if (0 == statbuf.st_size) {
		vpf_err("cfg_file size is zero.\n");
		(void)fclose(p_file);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	filebuf = (char *)osal_malloc((size_t)statbuf.st_size);
	if (NULL == filebuf) {
		vpf_err("sth cfg file malloc buff fail.");
		(void)fclose(p_file);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	memset(filebuf, 0, (size_t)statbuf.st_size);
	fread_ret = fread(filebuf, (size_t)statbuf.st_size, 1, p_file);
	if (fread_ret < 1u) {
		vpf_err("fread json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(p_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)filebuf); /*PRQA S 5118*/
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vpf_log("filebuf read size : %ld", fread_ret);

	root = cJSON_Parse((const char *)filebuf);
	if (NULL == root) {
		vpf_err("Parse stitch_cfg_parser json failed.");
		(void)fclose(p_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(filebuf);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	ret = sth_parser_config(root, sth_cfg);
	(void)fclose(p_file);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(filebuf);
	cJSON_Delete(root);
	return ret;
err:
	return -HBN_STATUS_STH_JSON_PARSE_FAIL;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief parse stitch node config
 * @param[in] const void *root: point to cJSON instance
 * @param[in] stitch_cfg_t *sth_cfg: point to stitch config
 * @param[out] uint32_t* sth_node_id:stitch context id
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
int32_t sth_node_parser_config(const void *root, stitch_cfg_t *sth_cfg)
{
	int32_t ret = 0;
	uint32_t node_id = 0;
	cJSON *cfg_file_node;
	if ((NULL == root) || (NULL == sth_cfg)) {
		vpf_err("root %p, cfg %p.\n", root, sth_cfg);
		return -1;
	}
	memset(sth_cfg, 0, sizeof(stitch_cfg_t));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	node_id = (uint32_t)vpf_get_json_value(root, "sth_node_id");
	if (node_id >= MAX_VNODE_CTX) {
		return -HBN_STATUS_STH_INVALID_PARAMETER;
	}
	sth_cfg->ctx_id = node_id;
	vpf_log("stitch node id = %d\n", node_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg_file_node = cJSON_GetObjectItem(root, "cfg_file");
	if (cfg_file_node == NULL) {
		return -HBN_STATUS_STH_JSON_PARSE_FAIL;
	}
	vpf_log("stitch cfg file path = %s\n", cfg_file_node->valuestring);
	ret = sth_parser_cfg_file(cfg_file_node->valuestring, sth_cfg);
	if (ret < 0)
		return ret;

	return ret;
}