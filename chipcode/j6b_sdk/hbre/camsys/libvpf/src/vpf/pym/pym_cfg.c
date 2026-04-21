//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: pym_cfg.c
 * @
 * @NO{S09E02C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "pym_cfg.h"
#include "vpf_cfg_parse.h"
#include "vpf_log.h"
#include "hbn_error.h"
#include "pym_vnode.h"

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Print downscaler parameters;
 *
 * @param[in] *pym_cfg: point to pym_cfg_t instance;
 * @param[out] None
 *
 * @retval None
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
osal_static void pym_cfg_info_print_ds(const pym_cfg_t *pym_cfg)
{
	const chn_ctrl_t *chn_ctrl;

	chn_ctrl = &pym_cfg->chn_ctrl;
	vpf_dbg("ds_roi_en = %u\n", chn_ctrl->ds_roi_en);
	vpf_dbg("ds_roi_uv_bypass = %u\n", chn_ctrl->ds_roi_uv_bypass);
	vpf_dbg("bl_max_layer_en = %u\n", chn_ctrl->bl_max_layer_en);
	for (uint32_t i = 0; i < MAX_DS_NUM; i++) {
		vpf_dbg("ds_roi_sel[%d]= %u\n", i, chn_ctrl->ds_roi_sel[i]);
		vpf_dbg("ds_roi_layer[%d]= %u\n", i, chn_ctrl->ds_roi_layer[i]);
		vpf_dbg("ds_roi_info[%d].start_top= %u\n", i, chn_ctrl->ds_roi_info[i].start_top);
		vpf_dbg("ds_roi_info[%d].start_left= %u\n", i, chn_ctrl->ds_roi_info[i].start_left);
		vpf_dbg("ds_roi_info[%d].region_width= %u\n", i, chn_ctrl->ds_roi_info[i].region_width);
		vpf_dbg("ds_roi_info[%d].region_height= %u\n", i, chn_ctrl->ds_roi_info[i].region_height);
		vpf_dbg("ds_roi_info[%d].wstride_uv= %u\n", i, chn_ctrl->ds_roi_info[i].wstride_uv);
		vpf_dbg("ds_roi_info[%d].wstride_y= %u\n", i, chn_ctrl->ds_roi_info[i].wstride_y);
		vpf_dbg("ds_roi_info[%d].vstride= %u\n", i, chn_ctrl->ds_roi_info[i].vstride);
		vpf_dbg("ds_roi_info[%d].step_v= %u\n", i, chn_ctrl->ds_roi_info[i].step_v);
		vpf_dbg("ds_roi_info[%d].step_h= %u\n", i, chn_ctrl->ds_roi_info[i].step_h);
		vpf_dbg("ds_roi_info[%d].out_width= %u\n", i, chn_ctrl->ds_roi_info[i].out_width);
		vpf_dbg("ds_roi_info[%d].out_height= %u\n", i, chn_ctrl->ds_roi_info[i].out_height);
		vpf_dbg("ds_roi_info[%d].phase_y_v= %u\n", i, chn_ctrl->ds_roi_info[i].phase_y_v);
		vpf_dbg("ds_roi_info[%d].phase_y_h= %u\n", i, chn_ctrl->ds_roi_info[i].phase_y_h);
	}
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Print pym configuration paramters;
 *
 * @param[in] *pym_cfg: point to pym_cfg_t instance;
 * @param[out] None
 *
 * @retval None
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
osal_static void pym_cfg_info_print(const pym_cfg_t *pym_cfg)
{
	vpf_dbg("--- pym_pym_cfg_info_print in ---\n");

	vpf_dbg("hw_id = %u\n", pym_cfg->hw_id);
	vpf_dbg("pym_mode = %u\n", pym_cfg->pym_mode);
	vpf_dbg("output_buf_num = %u\n", pym_cfg->output_buf_num);
	vpf_dbg("timeout = %u\n", pym_cfg->timeout);
	vpf_dbg("slot_id = %u\n", pym_cfg->slot_id);
	vpf_dbg("out_buf_noinvalid = %u\n", pym_cfg->out_buf_noinvalid);
	vpf_dbg("out_buf_noncached = %u\n", pym_cfg->out_buf_noncached);
	vpf_dbg("in_buf_noclean = %u\n", pym_cfg->in_buf_noclean);
	vpf_dbg("in_buf_noncached = %u\n", pym_cfg->in_buf_noncached);
	vpf_dbg("pingpong_ring = %u\n", pym_cfg->pingpong_ring);
	vpf_dbg("buf_consecutive = %u\n", pym_cfg->buf_consecutive);
	vpf_dbg("layer_num_trans_next = %d\n", pym_cfg->layer_num_trans_next);
	vpf_dbg("layer_num_share_prev = %d\n", pym_cfg->layer_num_share_prev);

	pym_cfg_info_print_ds(pym_cfg);

	vpf_dbg("--- pym_pym_cfg_info_print out  ---\n");
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Calculate downscale layer ratio;
 *
 * @param[in] roi_size: input roi size;
 * @param[in] tgt_size: target size;
 * @param[out] *step: sample step value;
 * @param[out] *phase: sample phase value;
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
osal_static int32_t pym_downscale_ratio(uint32_t roi_size, uint32_t tgt_size, uint32_t *step, uint32_t *phase)
{
	uint32_t precision;
	uint32_t tmp;
	uint32_t step_tmp;

	precision = (uint32_t)1 << PYM_STEP_PREC;
	step_tmp = (precision * roi_size) / tgt_size - precision;
	tmp = (precision * roi_size) - (step_tmp + precision) * tgt_size;

	if (step_tmp >= ((uint32_t)1u << PYM_STEP_PREC)) {
		vpf_err("downscale ratio beyond (0.5,1], please check the size(%u->%u) again\n", roi_size, tgt_size);
		return -1;
	}
	*step = step_tmp;
	*phase = 0;

	vpf_dbg("DS tmp = %u, step = %u, phase = %u\n", tmp, *step, *phase);

	return 0;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the ROI paramters are valid or not;
 *
 * @param[in] roi_box: ROI info array;
 * @param[in] chn: channel id;
 * @param[out] *err_count: error count;
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
osal_static void pym_check_roi_box_info(const roi_box_t *roi_box, uint32_t chn, uint32_t *err_count)
{
	if ((roi_box->region_height < PYM_MIN_HEIGHT) || (roi_box->region_width < PYM_MIN_WIDTH)) {
		vpf_err("Wrong ds[%d] roi size, w = %d, should >= 32; h = %d, should >= 32\n", chn,
			roi_box->region_width, roi_box->region_height);
		(*err_count)++;
	}

	if (((roi_box->region_height % PYM_SIZ_DIVIDE_2) != 0u) || ((roi_box->region_width % PYM_SIZ_DIVIDE_2) != 0u)) {
		vpf_err("Wrong ds[%d] roi size, w(%d) and h(%d) should 2 align", chn, roi_box->region_width,
			roi_box->region_height);
		(*err_count)++;
	}

	if ((roi_box->out_height < PYM_MIN_HEIGHT) || (roi_box->out_width < PYM_MIN_WIDTH)) {
		vpf_err("Wrong ds[%d] target size range, w = %d, should >= 32; h= %d, should >= 32;\n", chn,
			roi_box->out_width, roi_box->out_height);
		(*err_count)++;
	}

	if (((roi_box->out_height % PYM_SIZ_DIVIDE_2) != 0u) || ((roi_box->out_width % PYM_SIZ_DIVIDE_2) != 0u)) {
		vpf_err("Wrong ds[%d] target size, w(%d)and h(%d) should be 2 align", chn, roi_box->out_width,
			roi_box->out_height);
		(*err_count)++;
	}

	if ((roi_box->wstride_y < roi_box->out_width) || (roi_box->wstride_uv < roi_box->out_width) ||
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	    (roi_box->wstride_y > 2u * PYM_MAX_WIDTH) || (roi_box->wstride_uv > 2u * PYM_MAX_WIDTH)) {
#else
	    (roi_box->wstride_y > PYM_MAX_WIDTH) || (roi_box->wstride_uv > PYM_MAX_WIDTH)) {
#endif
		vpf_err("Wrong ds stride, y = %d, uv = %d, should >= width %d, and < MAX_WIDTH %d\n",
			roi_box->wstride_y, roi_box->wstride_uv, roi_box->out_width, PYM_MAX_WIDTH);
		(*err_count)++;
	}

	if (((roi_box->wstride_y % PYM_SIZ_DIVIDE_16) != 0u) || ((roi_box->wstride_uv % PYM_SIZ_DIVIDE_16) != 0u)) {
		vpf_err("Wrong ds stride, y=%d and uv=%d should be 16 align", roi_box->wstride_y, roi_box->wstride_uv);
		(*err_count)++;
	}

	if ((roi_box->region_height < roi_box->out_height) || (roi_box->region_width < roi_box->out_width)) {
		vpf_err("ds[%d] wrong roi size, width(%d) < tgt_width(%d) or height(%d) < tgt_height(%d)", chn,
			roi_box->region_width, roi_box->out_width, roi_box->region_height, roi_box->out_height);
		(*err_count)++;
	}
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the DS info paramters are valid or not;
 *
 * @param[in] chn_ctrl: point to chn_ctrl_t instance;
 * @param[in] chn: channel id;
 * @param[out] *err_count: error count;
 *
 * @retval None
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
osal_static void pym_ds_info_check_part(const chn_ctrl_t *chn_ctrl, uint32_t chn, uint32_t *err_count)
{
	uint8_t layer_index;
	uint8_t cfg_sel;
	uint32_t width, height;
	uint32_t start_x, start_y;
	uint32_t src_in_width, src_in_height;
	uint32_t bl_base_width, bl_base_height;

	src_in_width = chn_ctrl->src_in_width;
	src_in_height = chn_ctrl->src_in_height;
	width = chn_ctrl->ds_roi_info[chn].region_width;
	height = chn_ctrl->ds_roi_info[chn].region_height;
	start_x = chn_ctrl->ds_roi_info[chn].start_left;
	start_y = chn_ctrl->ds_roi_info[chn].start_top;
	layer_index = chn_ctrl->ds_roi_layer[chn];
	cfg_sel = chn_ctrl->ds_roi_sel[chn];

	pym_check_roi_box_info(&chn_ctrl->ds_roi_info[chn], chn, err_count);

	if (cfg_sel >= (uint8_t)PYM_CFG_SEL_MAX) {
		vpf_err("ds[%d] wrong ds_roi_sel %d, please check it.\n", chn, cfg_sel);
		(*err_count)++;
	}

	if (chn_ctrl->bl_max_layer_en > MAX_BL_NUM) {
		vpf_err("bl_max_layer_en %d beyond [0, 5], please check it.\n", chn_ctrl->bl_max_layer_en);
		(*err_count)++;
	}

	if (cfg_sel == (uint8_t)PYM_SRC_SEL) {
		if (layer_index == 0u) {
			if (start_y >= src_in_height || start_x >= src_in_width) {
				vpf_err("wrong xy(%d, %d) beyond (%d, %d)\n",
					start_x, start_y, src_in_width, src_in_height);
				(*err_count)++;
			}
			if (((height + start_y) > src_in_height) || ((width + start_x) > src_in_width)) {
				vpf_err("Wrong ds roi size, w(%d) + x(%d) > src_w(%d) or h(%d) + y(%d) > src_h(%d)",
					width, start_x, src_in_width, height, start_y, src_in_height);
				(*err_count)++;
			}
		} else {
			vpf_err("ds[%d] wrong ds_roi_layer %d, please check it.\n", chn, layer_index);
			(*err_count)++;
		}
	} else {
		if (layer_index < chn_ctrl->bl_max_layer_en) {
			bl_base_width = src_in_width >> (layer_index + 1u);
			bl_base_height = src_in_height >> (layer_index + 1u);

			if (start_y >= bl_base_height || start_x >= bl_base_width) {
				vpf_err("ds[%d] wrong xy(%d, %d) beyond (%d, %d)\n",
					layer_index, start_x, start_y, bl_base_width, bl_base_height);
				(*err_count)++;
			}

			if (((height + start_y) > bl_base_height) || ((width + start_x) > bl_base_width)) {
				vpf_err("ds[%d] wrong roi size, w(%d) + x(%d) > src_w(%d) or h(%d) + y(%d) > src_h(%d)",
					chn, width, start_x, bl_base_width, height, start_y, bl_base_height);
				(*err_count)++;
			}
		} else {
			vpf_err("ds[%d] wrong ds_roi_layer %d, please check it.\n", chn, layer_index);
			(*err_count)++;
		}
	}
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the downscale paramters are valid or not;
 *
 * @param[in] *chn_ctrl: point to chn_ctrl_t instance;
 * @param[out] None
 *
 * @retval "> 0": failure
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
osal_static uint32_t pym_ds_info_check(chn_ctrl_t *chn_ctrl)
{
	int32_t ret;
	uint32_t i;
	uint32_t err_count = 0;
	uint32_t width, height;
	uint32_t tgt_width, tgt_height;

	if (chn_ctrl->ds_roi_en >= (1u << MAX_DS_NUM)) {
		vpf_err("Wrong ds_roi_en %d > 63\n", chn_ctrl->ds_roi_en);
		err_count++;
	}
	if (chn_ctrl->ds_roi_uv_bypass >= (1u << MAX_DS_NUM)) {
		vpf_err("Wrong ds_roi_uv_bypass %d > 63\n", chn_ctrl->ds_roi_uv_bypass);
		err_count++;
	}

	for (i = 0; i < MAX_DS_NUM; i++) {
		if ((chn_ctrl->ds_roi_en & (uint8_t)(1u << i)) != 0u) {
			width = chn_ctrl->ds_roi_info[i].region_width;
			height = chn_ctrl->ds_roi_info[i].region_height;
			tgt_height = chn_ctrl->ds_roi_info[i].out_height;
			tgt_width = chn_ctrl->ds_roi_info[i].out_width;
			pym_ds_info_check_part(chn_ctrl, i, &err_count);

			ret = pym_downscale_ratio(height, tgt_height, &chn_ctrl->ds_roi_info[i].step_v,
						  &chn_ctrl->ds_roi_info[i].phase_y_v);
			if (ret != 0) {
				err_count++;
			}

			ret = pym_downscale_ratio(width, tgt_width, &chn_ctrl->ds_roi_info[i].step_h,
						  &chn_ctrl->ds_roi_info[i].phase_y_h);
			if (ret != 0) {
				err_count++;
			}
		}
	}
	return err_count;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the source input related paramters are valid or not;
 *
 * @param[in] *chn_ctrl: point to chn_ctrl_t instance;
 * @param[out] None
 *
 * @retval "> 0": failure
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
osal_static uint32_t pym_src_info_check(const chn_ctrl_t *chn_ctrl)
{
	uint32_t err_count = 0;
	uint32_t src_in_width, src_in_height;
	uint32_t src_in_stride_y, src_in_stride_uv;

	src_in_width = chn_ctrl->src_in_width;
	src_in_height = chn_ctrl->src_in_height;
	src_in_stride_y = chn_ctrl->src_in_stride_y;
	src_in_stride_uv = chn_ctrl->src_in_stride_uv;
	if ((src_in_height < PYM_MIN_HEIGHT) || (src_in_width < PYM_MIN_WIDTH) || (src_in_height > PYM_MAX_HEIGHT) ||
	    (src_in_width > PYM_MAX_WIDTH)) {
		vpf_err("Wrong input size, w = %d [%d,%d]; h = %d [%d,%d];\n", src_in_width, PYM_MIN_WIDTH,
			PYM_MAX_WIDTH, src_in_height, PYM_MIN_HEIGHT, PYM_MAX_HEIGHT);
		err_count++;
	}

	if (((src_in_height % PYM_SIZ_DIVIDE_2) != 0u) || ((src_in_width % PYM_SIZ_DIVIDE_2) != 0u)) {
		vpf_err("Wrong src input size, w(%d) and h(%d) should 2 align", src_in_width, src_in_height);
		err_count++;
	}

	if ((src_in_stride_y < src_in_width) || (src_in_stride_uv < src_in_width) ||
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	    (src_in_stride_y > 2u * PYM_MAX_WIDTH) || (src_in_stride_uv > 2u *PYM_MAX_WIDTH)) {
#else
	    (src_in_stride_y > PYM_MAX_WIDTH) || (src_in_stride_uv > PYM_MAX_WIDTH)) {
#endif
		vpf_err("Wrong src input stride, y = %d, uv = %d, should >= width(%d), and < MAX_WIDTH(%d)\n",
			src_in_stride_y, src_in_stride_uv, src_in_width, PYM_MAX_WIDTH);
		err_count++;
	}

	if (((src_in_stride_y % PYM_SIZ_DIVIDE_16) != 0u) || ((src_in_stride_uv % PYM_SIZ_DIVIDE_16) != 0u)) {
		vpf_err("Wrong src input stride, y(%d) and uv(%d) should 16 align", src_in_stride_y, src_in_stride_uv);
		err_count++;
	}

	if ((chn_ctrl->suffix_hb_val < PYM_SUFFIX_HB_MIN) || (chn_ctrl->suffix_hb_val > PYM_SUFFIX_HB_MAX)) {
		vpf_err("suffix_hb_val out of range %d\n", chn_ctrl->suffix_hb_val);
		err_count++;
	}

	if (chn_ctrl->prefix_hb_val > PYM_PREFIX_HB_MAX) {
		vpf_err("prefix_hb_val out of range %d\n", chn_ctrl->prefix_hb_val);
		err_count++;
	}

	if (chn_ctrl->suffix_vb_val > PYM_SUFFIX_VB_MAX) {
		vpf_err("suffix_vb_val out of range %d\n", chn_ctrl->suffix_vb_val);
		err_count++;
	}

	if (chn_ctrl->prefix_vb_val > PYM_PREFIX_VB_MAX) {
		vpf_err("prefix_vb_val out of range %d\n", chn_ctrl->prefix_vb_val);
		err_count++;
	}

	return err_count;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief check whether parameters of chn_ctrl_t are valid or not;
 *
 * @param[in] *json: point to json node;
 * @param[in] chn_ctrl_t: point to chn_ctrl instance;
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
osal_static int32_t pym_chn_ctrl_check(chn_ctrl_t *chn_ctrl)
{
	int32_t ret = 0;
	uint32_t err_count = 0;

	err_count += pym_src_info_check(chn_ctrl);
	err_count += pym_ds_info_check(chn_ctrl);

	if (err_count > 0u) {
		ret = -HBN_STATUS_PYM_INVALID_PARAMETER;
		vpf_err("PYM chn parameters have some error(%d)\n", err_count);
	}

	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Parse downscale parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] chn_ctrl_t: point to chn_ctrl instance;
 * @param[out] None
 *
 * @retval None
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
osal_static int32_t pym_json_parse_ds_cfg(const cJSON *json, chn_ctrl_t *chn_ctrl)
{
	cJSON *p_node_array, *p_node_tmp;
	int32_t nCount, nloop;

	p_node_array = cJSON_GetObjectItem(json, "ds_roi");
	if (p_node_array == NULL) {
		vpf_err("no ds_roi.");
		return -1;
	}

	nCount = cJSON_GetArraySize(p_node_array);
	vpf_dbg("ds_roi array size = %d", nCount);
	if (nCount > (int32_t)MAX_DS_NUM) {
		vpf_warn("ds_roi array size (%d) than max ds number %d.", nCount, MAX_DS_NUM);
		nCount = (int32_t)MAX_DS_NUM;
	}

	chn_ctrl->ds_roi_en = (uint8_t)vpf_get_json_value(json, "ds_roi_en");
	chn_ctrl->bl_max_layer_en = (uint8_t)vpf_get_json_value_default(json, "bl_max_layer_en", DEF_BL_MAX_EN);
	chn_ctrl->ds_roi_uv_bypass = (uint8_t)vpf_get_json_value(json, "ds_roi_uv_bypass");
	for (nloop = 0; nloop < nCount; nloop++) {
		p_node_tmp = cJSON_GetArrayItem(p_node_array, nloop);
		chn_ctrl->ds_roi_sel[nloop] = (uint8_t)vpf_get_json_value(p_node_tmp, "ds_roi_sel");
		chn_ctrl->ds_roi_layer[nloop] = (uint8_t)vpf_get_json_value(p_node_tmp, "ds_roi_layer");
		chn_ctrl->ds_roi_info[nloop].start_left = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_start_left");
		chn_ctrl->ds_roi_info[nloop].start_top = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_start_top");
		chn_ctrl->ds_roi_info[nloop].region_width =
			(uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_region_width");
		chn_ctrl->ds_roi_info[nloop].region_height =
			(uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_region_height");
		chn_ctrl->ds_roi_info[nloop].wstride_uv = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_wstride_uv");
		chn_ctrl->ds_roi_info[nloop].wstride_y = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_wstride_y");
		chn_ctrl->ds_roi_info[nloop].out_width = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_out_width");
		chn_ctrl->ds_roi_info[nloop].out_height = (uint32_t)vpf_get_json_value(p_node_tmp, "ds_roi_out_height");
		chn_ctrl->ds_roi_info[nloop].vstride = (uint32_t)vpf_get_json_value_default(
			p_node_tmp, "ds_roi_vstride", (int32_t)chn_ctrl->ds_roi_info[nloop].out_height);
	}

	return 0;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Parse all configuration parameters of pym;
 *
 * @param[in] *json: point to json node;
 * @param[in] chn_ctrl_t: point to pym_cfg_t instance;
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
osal_static int32_t pym_json_parse_ctrl_cfg(const cJSON *root, chn_ctrl_t *chn_ctrl)
{
	int32_t ret;

	if (root == NULL) {
		vpf_err("chn is null.\n");
		return -1;
	}

	chn_ctrl->pixel_num_before_sol = (uint32_t)vpf_get_json_value_default(root,
			"pixel_num_before_sol", DEF_PIX_NUM_BF_SOL);
	chn_ctrl->invalid_head_lines = (uint32_t)vpf_get_json_value(root, "invalid_head_lines");
	chn_ctrl->src_in_width = (uint32_t)vpf_get_json_value(root, "src_in_width");
	chn_ctrl->src_in_height = (uint32_t)vpf_get_json_value(root, "src_in_height");
	chn_ctrl->src_in_stride_y = (uint32_t)vpf_get_json_value(root, "src_in_stride_y");
	chn_ctrl->src_in_stride_uv = (uint32_t)vpf_get_json_value(root, "src_in_stride_uv");
	chn_ctrl->suffix_hb_val = (uint32_t)vpf_get_json_value_default(root, "suffix_hb_val", DEF_SUFFIX_HB);
	chn_ctrl->prefix_hb_val = (uint32_t)vpf_get_json_value_default(root, "prefix_hb_val", DEF_PREFIX_HB);
	chn_ctrl->suffix_vb_val = (uint32_t)vpf_get_json_value_default(root, "suffix_vb_val", DEF_SUFFIX_VB);
	chn_ctrl->prefix_vb_val = (uint32_t)vpf_get_json_value_default(root, "prefix_vb_val", DEF_PREFIX_VB);

	chn_ctrl->pre_int_set_y[PRE_INT_0_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_0_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_1_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_1_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_2_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_2_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_3_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_3_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_4_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_4_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_5_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_5_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_6_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_6_set_y");
	chn_ctrl->pre_int_set_y[PRE_INT_7_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_7_set_y");

	chn_ctrl->pre_int_set_uv[PRE_INT_0_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_0_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_1_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_1_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_2_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_2_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_3_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_3_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_4_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_4_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_5_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_5_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_6_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_6_set_uv");
	chn_ctrl->pre_int_set_uv[PRE_INT_7_SET] = (uint32_t)vpf_get_json_value(root, "pre_line_int_7_set_uv");
	ret = pym_json_parse_ds_cfg(root, chn_ctrl);

	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Parse common configuration parameters of pym;
 *
 * @param[in] *json: point to json node;
 * @param[in] chn_ctrl_t: point to pym_cfg_t instance;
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
osal_static int32_t pym_json_parse_cfg(const cJSON *root, pym_cfg_t *pym_cfg)
{
	int32_t ret = 0;

	if (root == NULL) {
		vpf_err("common is null.\n");
		return -1;
	}

	pym_cfg->hw_id = (uint8_t)vpf_get_json_value(root, "hw_id");
	pym_cfg->pym_mode = (uint8_t)vpf_get_json_value(root, "pym_mode");
	pym_cfg->slot_id = (uint8_t)vpf_get_json_value(root, "slot_id");
	pym_cfg->pingpong_ring = (uint8_t)vpf_get_json_value(root, "pingpong_ring");
	pym_cfg->output_buf_num = (uint32_t)vpf_get_json_value(root, "output_buf_num");
	pym_cfg->fb_buf_num = (uint32_t)vpf_get_json_value_default(root, "fb_buf_num", 2);
	pym_cfg->timeout = (uint32_t)vpf_get_json_value(root, "time_out");
	pym_cfg->threshold_time = (uint32_t)vpf_get_json_value(root, "threshold_time");
	pym_cfg->layer_num_trans_next = vpf_get_json_value_default(root, "layer_num_trans_next", -1);
	pym_cfg->layer_num_share_prev = vpf_get_json_value_default(root, "layer_num_share_prev", -1);
	pym_cfg->out_buf_noinvalid = (uint8_t)vpf_get_json_value_default(root, "out_buf_noinvalid", 1);
	pym_cfg->out_buf_noncached = (uint8_t)vpf_get_json_value(root, "out_buf_noncached");
	pym_cfg->in_buf_noclean = (uint8_t)vpf_get_json_value_default(root, "in_buf_noclean", 1);
	pym_cfg->in_buf_noncached = (uint8_t)vpf_get_json_value(root, "in_buf_noncached");

	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the common paramters are right or not;
 *
 * @param[in] chn_ctrl_t: point to pym_cfg_t instance;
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01, SYSSW_V_HIS_VOCF_01
osal_static int32_t pym_common_config_check(pym_cfg_t *pym_cfg)
{
	int32_t ret = 0;
	int32_t layer_num;
	uint32_t err_count = 0;

	if (pym_cfg->hw_id >= PYM_MAX_HW_ID) {
		vpf_err("Pym cfg wrong, hw_id %d beyond %d.\n", pym_cfg->hw_id, PYM_MAX_HW_ID);
		err_count++;
	}

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pym_cfg->hw_id >= PYM4_HW_ID) {
		if (pym_cfg->pym_mode != (uint8_t)PYM_M2M_MODE) {
			vpf_err("Pym cfg wrong, pym%d could not set online check pls.\n", pym_cfg->hw_id);
			err_count++;
		}
	}
#endif
	if (pym_cfg->output_buf_num > PYM_MAX_BUF_NUM) {
		vpf_err("Pym cfg wrong, pym out put number config err = %d, check pls.", pym_cfg->output_buf_num);
		err_count++;
	}
	if (pym_cfg->fb_buf_num > PYM_MAX_ADJUST_SRC_BUFFER_NUM) {
		vpf_err("Pym cfg wrong, pym fb number config err = %d, check pls.", pym_cfg->fb_buf_num);
		err_count++;
	}

	if (pym_cfg->timeout > PYM_MAX_TIMEOUT) {
		vpf_err("Pym cfg get data timeout =%d, wrong range [0,10000], check pls.\n", pym_cfg->timeout);
		err_count++;
	}

	if (pym_cfg->pym_mode > PYM_M2M_MODE) {
		vpf_err("Wrong pym_mode =%d, range [0,3], check pls.\n", pym_cfg->pym_mode);
		err_count++;
	}

	if (pym_cfg->pym_mode == PYM_AUTO_MODE && pym_cfg->slot_id >= MAX_SHADOW_NUM) {
		vpf_err("Wrong slot_id =%d, range [0,7], check pls.\n", pym_cfg->slot_id);
		err_count++;
	}

	layer_num = pym_cfg->layer_num_trans_next;
	if (layer_num >= (int32_t)MAX_DS_NUM) {
		vpf_err("Wrong layer_num_trans_next =%d, range [0,5], check pls.\n", layer_num);
		err_count++;
	} else {
		if (layer_num >= 0 && (pym_cfg->chn_ctrl.ds_roi_en & (1u << (uint32_t)layer_num)) == 0u) {
			vpf_err("Wrong layer_num_trans_next =%d, DS[%d] not enable, check pls.e\n", layer_num, layer_num);
			err_count++;
		}
	}

	layer_num = pym_cfg->layer_num_share_prev;
	if (layer_num >= (int32_t)MAX_DS_NUM) {
		vpf_err("Wrong layer_num_share_prev =%d, range [0,5], check pls.\n", layer_num);
		err_count++;
	} else {
		if (layer_num >= 0) {
			if ((pym_cfg->chn_ctrl.ds_roi_en & (1u << (uint32_t)layer_num)) == 0u) {
				vpf_err("Wrong layer_num_share_prev =%d, DS[%d] not enable, check pls.\n", layer_num, layer_num);
				err_count++;
			}
			if (pym_cfg->chn_ctrl.ds_roi_info[layer_num].out_width != pym_cfg->chn_ctrl.src_in_width) {
				vpf_err("Wrong layer_num_share_prev =%d, DS[%d].out_width != src_in_width, check pls.\n",
					layer_num, layer_num);
				err_count++;
			}
			if (pym_cfg->chn_ctrl.ds_roi_info[layer_num].out_height != pym_cfg->chn_ctrl.src_in_height) {
				vpf_err("Wrong layer_num_share_prev =%d, DS[%d].out_height != src_in_height, check pls.\n",
					layer_num, layer_num);
				err_count++;
			}
		}
	}

	if (err_count > 0u) {
		vpf_err("PYM common parameters have some error(%d)\n", err_count);
		ret = -HBN_STATUS_PYM_INVALID_PARAMETER;
	}

	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Check whether the configuration parameters are valid or not;
 *
 * @param[in] *attr: point to attribute parameters;
 * @param[in] attr_type: attribute type;
 * @param[out] None
 *
 * @retval "= 0": Success
 * @retval "< 0": Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t pym_attr_check(void *attr, vpf_attr_type attr_type)
{
	int32_t ret = 0;
	pym_cfg_t *pym_cfg;
	//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4.01
	switch (attr_type) {
		case SET_ATTR:
		case SET_ATTR_EX:
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
			pym_cfg = (pym_cfg_t *)attr;
			ret = pym_common_config_check(pym_cfg);
			if (ret < 0) {
				vpf_err("pym_common_config_check failed, ret = %d", ret);
				return ret;
			}

			ret = pym_chn_ctrl_check(&pym_cfg->chn_ctrl);
			if (ret < 0) {
				vpf_err("pym_chn_ctrl_check failed, ret = %d", ret);
				return ret;
			}
			pym_cfg->magicNumber = MAGIC_NUMBER;
			break;
		case SET_ICHN_ATTR:
		case SET_ICHN_ATTR_EX:
		case SET_OCHN_ATTR:
		case SET_OCHN_ATTR_EX:
			break;
	}

	vpf_dbg("attr type %d check done", attr_type);
	return ret;
}

/**
 * @NO{S09E02C02}
 * @ASIL{B}
 * @brief Parse all configuration parameters of pym from root node;
 *
 * @param[in] *root: json root node;
 * @param[in] chn_ctrl_t: point to pym_cfg_t instance;
 * @param[out] None
 *
 * @retval "= 0": Success
 * @retval "< 0": Fail, return error code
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t pym_node_parser_config(const void *root, pym_cfg_t *pym_cfg)
{
	int32_t ret;
	cJSON *json;

	if ((NULL == root) || (NULL == pym_cfg)) {
		vpf_err("root %p, pym_cfg %p.\n", root, pym_cfg);
		return -HBN_STATUS_PYM_INVALID_NULL_PTR;
	}

	vpf_dbg("pym_entity_parser_config in.\n");
	memset(pym_cfg, 0, sizeof(pym_cfg_t));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	json = cJSON_GetObjectItem((const cJSON *)root, "common");
	ret = pym_json_parse_cfg(json, pym_cfg);
	if (ret < 0) {
		vpf_err("pym_config no json node. ret =%d\n", ret);
		return -HBN_STATUS_PYM_INVALID_PARAMETER;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	json = cJSON_GetObjectItem((const cJSON *)root, "chn");
	ret = pym_json_parse_ctrl_cfg(json, &pym_cfg->chn_ctrl);
	if (ret < 0) {
		vpf_err("chn_ctrl no json node.\n");
		return -HBN_STATUS_PYM_INVALID_PARAMETER;
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pym_cfg->hw_id == 0u) {
		if (pym_cfg->chn_ctrl.bl_max_layer_en > SIGIB_PYM0_BL_MAX_LAYER){
			pym_cfg->chn_ctrl.bl_max_layer_en = SIGIB_PYM0_BL_MAX_LAYER;
			vpf_warn("sigib: bl_max_layer_en should not exceed (0, %d] , change to %d\n",
					SIGIB_PYM0_BL_MAX_LAYER, pym_cfg->chn_ctrl.bl_max_layer_en);
		}
		if (pym_cfg->chn_ctrl.ds_roi_en > SIGIB_PYM0_DS_MAX_LAYER_MASK) {
			pym_cfg->chn_ctrl.ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en & SIGIB_PYM0_DS_MAX_LAYER_MASK;
			vpf_warn("sigib: ds_roi_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM0_DS_MAX_LAYER_MASK, pym_cfg->chn_ctrl.ds_roi_en);
		}
	} else if(pym_cfg->hw_id == 4u) {
		if (pym_cfg->chn_ctrl.bl_max_layer_en > SIGIB_PYM4_BL_MAX_LAYER) {
			pym_cfg->chn_ctrl.bl_max_layer_en = SIGIB_PYM4_BL_MAX_LAYER;
			vpf_warn("sigib: bl_max_layer_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM4_BL_MAX_LAYER, pym_cfg->chn_ctrl.bl_max_layer_en);
		}
		if (pym_cfg->chn_ctrl.ds_roi_en > SIGIB_PYM4_DS_MAX_LAYER_MASK) {
			pym_cfg->chn_ctrl.ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en & SIGIB_PYM4_DS_MAX_LAYER_MASK;
			vpf_warn("sigib: ds_roi_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM4_DS_MAX_LAYER_MASK, pym_cfg->chn_ctrl.ds_roi_en);
		}
	} else {
		vpf_err("sigib: hw_id %d wrong\n", pym_cfg->hw_id);
		return -HBN_STATUS_PYM_INVALID_PARAMETER;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	pym_cfg->indata_type = (uint8_t)vpf_get_json_value_default(json, "format", PYM_SIGIB_IN_TYPE_DEFAULT_VAL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	pym_cfg->outdata_type = (uint8_t)vpf_get_json_value_default(json, 
														"output_force_8bit", PYM_SIGIB_OUT_TYPE_DEFAULT_VAL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	pym_cfg->expand_layer_en = (uint8_t)vpf_get_json_value_default(json, "expand_layer_en", 0);
#endif
	pym_cfg->magicNumber = MAGIC_NUMBER;
	pym_cfg_info_print(pym_cfg);

	ret = pym_common_config_check(pym_cfg);
	if (ret < 0) {
		return ret;
	}

	ret = pym_chn_ctrl_check(&pym_cfg->chn_ctrl);
	if (ret < 0) {
		vpf_err("Pym cfg wrong, check pls.\n");
		return ret;
	}
	vpf_dbg("pym_entity_parser_config done. pym_cfg size(%ld)\n", sizeof(pym_cfg_t));

	return ret;
}
