//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "vin_cfg.h"
#include <stdio.h>
#include <stdint.h>
#include <sys/stat.h>
#include "vpf_log.h"
#include "hbn_error.h"
#include "vpf_cfg_parse.h"
#include "cJSON.h"

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Print cim parameters;
 *
 * @param[in] *cfg: point to cim_cfg_t instance;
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
osal_static void vin_cfg_info_print(vin_attr_t *vin_attr)
{
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	cim_attr_t *cim_attr;
	vin_ichn_attr_t *vin_ichn_attr;
	cim_input_rdma_t *cim_rdma_attr;
	vin_ochn_attr_t *vin_ochn0_attr;
	vin_ochn_attr_t *vin_ochn3_attr;
	vin_ochn_attr_t *vin_ochn4_attr;
	vin_attr_ex_t *vin_attr_ex;
	vin_ochn_buff_attr_t *vin_ochn0_buff_attr;

	cim_attr = &vin_attr->vin_node_attr.cim_attr;
	vin_attr_ex = &vin_attr->vin_attr_ex;
	vin_ichn_attr = &vin_attr->vin_ichn_attr;
	cim_rdma_attr = &cim_attr->rdma_input;
	vin_ochn0_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
	vin_ochn3_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
	vin_ochn4_attr = &vin_attr->vin_ochn_attr[VIN_ROI];
	vin_ochn0_buff_attr = &vin_attr->vin_ochn_buff_attr[VIN_MAIN_FRAME];

	vpf_dbg("===vin rdma input info====\n");
	vpf_dbg("rdma.rdma_en(%u)\n", cim_rdma_attr->rdma_en);
	vpf_dbg("rdma.stride(%u)\n", cim_rdma_attr->stride);
	vpf_dbg("rdma.pack_mode(%u)\n", cim_rdma_attr->pack_mode);
	vpf_dbg("rdma.buff_num(%u)\n", cim_rdma_attr->buff_num);

	vpf_dbg("===vin mipi input info====\n");
	vpf_dbg("mipi.enable(%u)\n", cim_attr->mipi_en);
	vpf_dbg("mipi.vc_index (%u) \n", cim_attr->vc_index);
	vpf_dbg("mipi.ipi_channels (%u) \n", cim_attr->ipi_channels);
	vpf_dbg("mipi.mipi_rx_index (%u) \n", cim_attr->mipi_rx);
	vpf_dbg("mipi.format (%u) \n", vin_ichn_attr->format);
	vpf_dbg("mipi.height (%u) \n", vin_ichn_attr->height);
	vpf_dbg("mipi.width (%u) \n", vin_ichn_attr->width);
	vpf_dbg("mipi.cim_isp_flyby (%u) \n", cim_attr->cim_isp_flyby);
	vpf_dbg("mipi.cim_pym_flyby (%u) \n", cim_attr->cim_pym_flyby);
	vpf_dbg("mipi.y_uv_swap (%u) \n", cim_attr->y_uv_swap);

	vpf_dbg("func.enable_frame_id (%u) \n", cim_attr->func.enable_frame_id);
	vpf_dbg("func.set_init_frame_id (%u) \n", cim_attr->func.set_init_frame_id);
	vpf_dbg("func.enable_pattern (%u) \n", cim_attr->func.enable_pattern);
	if (cim_attr->func.skip_frame != 0u) {
		vpf_dbg("func.skip_frame (%u) \n", cim_attr->func.skip_frame);
		vpf_dbg("func.input_fps (%u) \n", cim_attr->func.input_fps);
		vpf_dbg("func.output_fps (%u) \n", cim_attr->func.output_fps);
		vpf_dbg("func.skip_nums (%u) \n", cim_attr->func.skip_nums);
		vpf_dbg("func.hw_extract_m (%u) \n", cim_attr->func.hw_extract_m);
		vpf_dbg("func.hw_extract_n (%u) \n", cim_attr->func.hw_extract_n);
		vpf_dbg("func.skip_period_us (%u) \n", cim_attr->func.skip_period_us);
		vpf_dbg("func.frame_duration_us (%u) \n", cim_attr->func.frame_duration_us);
		vpf_dbg("func.time_phase_us (%u) \n", cim_attr->func.time_phase_us);
	}

	vpf_dbg("===cim_isp output info====\n");
	vpf_dbg("vin_attr_ex water_level_mark(%u)\n", vin_attr_ex->cim_static_attr.water_level_mark);
	if (vin_ochn0_attr->ddr_en) {
		vpf_dbg("chn0.ddr_en (%u) \n", vin_ochn0_attr->ddr_en);
		vpf_dbg("chn0.format (%u) \n", vin_ochn0_attr->vin_basic_attr.format);
		vpf_dbg("chn0.pack_mode (%u) \n", vin_ochn0_attr->vin_basic_attr.pack_mode);
		vpf_dbg("chn0.wstride (%u) \n", vin_ochn0_attr->vin_basic_attr.wstride);
		vpf_dbg("chn0.vstride (%u) \n", vin_ochn0_attr->vin_basic_attr.vstride);
		vpf_dbg("cim_isp.buffers_num (%u) \n", vin_ochn0_buff_attr->buffers_num);
		vpf_dbg("cim_isp.pingpong_ring (%u) \n", vin_ochn0_attr->pingpong_ring);
	}
	if (vin_ochn0_attr->roi_en) {
		vpf_dbg("chn0.roi_en (%u) \n", vin_ochn0_attr->roi_en);
		vpf_dbg("chn0.roi.roi_x (%u) \n", vin_ochn0_attr->roi_attr.roi_x);
		vpf_dbg("chn0.roi.roi_y (%u) \n", vin_ochn0_attr->roi_attr.roi_y);
		vpf_dbg("chn0.roi.roi_width (%u) \n", vin_ochn0_attr->roi_attr.roi_width);
		vpf_dbg("chn0.roi.roi_height (%u) \n", vin_ochn0_attr->roi_attr.roi_height);
	}
	if (vin_ochn0_attr->rawds_en) {
		vpf_dbg("chn0.rawds_en (%u) \n", vin_ochn0_attr->rawds_en);
		vpf_dbg("chn0.rawds.rawds_mode (%u) \n", vin_ochn0_attr->rawds_attr.rawds_mode);
	}
	if (vin_ochn3_attr->emb_en) {
		vpf_dbg("ochn3 emb_en(%u)\n", vin_ochn3_attr->emb_en);
		vpf_dbg("ochn3 embeded_dependence(%u)\n", vin_ochn3_attr->emb_attr.embeded_dependence);
		vpf_dbg("ochn3 embeded_width(%u)\n", vin_ochn3_attr->emb_attr.embeded_width);
		vpf_dbg("ochn3 embeded_height(%u)\n", vin_ochn3_attr->emb_attr.embeded_height);
		vpf_dbg("ochn3.format (%u) \n", vin_ochn3_attr->vin_basic_attr.format);
		vpf_dbg("ochn3.pack_mode (%u) \n", vin_ochn3_attr->vin_basic_attr.pack_mode);
		vpf_dbg("ochn3.wstride (%u) \n", vin_ochn3_attr->vin_basic_attr.wstride);
		vpf_dbg("ochn3.vstride (%u) \n", vin_ochn3_attr->vin_basic_attr.vstride);
		vpf_dbg("ochn3.pingpong_ring (%u) \n", vin_ochn3_attr->pingpong_ring);
	}
	if (vin_ochn3_attr->roi_en) {
		vpf_dbg("ochn3 roi_en(%u)\n", vin_ochn3_attr->roi_en);
		vpf_dbg("ochn3.roi.roi_x (%u) \n", vin_ochn3_attr->roi_attr.roi_x);
		vpf_dbg("ochn3.roi.roi_y (%u) \n", vin_ochn3_attr->roi_attr.roi_y);
		vpf_dbg("ochn3.roi.roi_width (%u) \n", vin_ochn3_attr->roi_attr.roi_width);
		vpf_dbg("ochn3.roi.roi_height (%u) \n", vin_ochn3_attr->roi_attr.roi_height);
	}
	if (vin_ochn4_attr->roi_en) {
		vpf_dbg("ochn4 roi_en(%u)\n", vin_ochn4_attr->roi_en);
		vpf_dbg("ochn4.format (%u) \n", vin_ochn4_attr->vin_basic_attr.format);
		vpf_dbg("ochn4.pack_mode (%u) \n", vin_ochn4_attr->vin_basic_attr.pack_mode);
		vpf_dbg("ochn4.wstride (%u) \n", vin_ochn4_attr->vin_basic_attr.wstride);
		vpf_dbg("ochn4.vstride (%u) \n", vin_ochn4_attr->vin_basic_attr.vstride);
		vpf_dbg("ochn4.roi.roi_x (%u) \n", vin_ochn4_attr->roi_attr.roi_x);
		vpf_dbg("ochn4.roi.roi_y (%u) \n", vin_ochn4_attr->roi_attr.roi_y);
		vpf_dbg("ochn4.roi.roi_width (%u) \n", vin_ochn4_attr->roi_attr.roi_width);
		vpf_dbg("ochn4.roi.roi_height (%u) \n", vin_ochn4_attr->roi_attr.roi_height);
		vpf_dbg("ochn4.pingpong_ring (%u) \n", vin_ochn4_attr->pingpong_ring);
	}
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse mipi parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *p_mipi: point to cim_mipi_cfg instance;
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
#if 0
osal_static void vin_json_parse_debug_cfg(const cJSON * json, vin_attr_t *vin_attr)
{
	cJSON* p_node_debug;
	cim_input_tpg_t *tpg_input;

	tpg_input = &vin_attr->vin_node_attr.cim_attr.tpg_input;
	p_node_debug = cJSON_GetObjectItem(json, "debug");
	if(p_node_debug) {

	}
}
#endif

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse mipi parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *p_mipi: point to cim_mipi_cfg instance;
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
osal_static void vin_json_parse_input_cfg(const cJSON *json, vin_attr_t *vin_attr)
{
	cJSON *p_node_mipi;
	cJSON *p_node_ddrin;
	cJSON *p_node_func;
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	cim_attr_t *cim_attr;
	cim_input_rdma_t *cim_rdma_attr;
	cim_func_desc_t *p_func;
	vin_ichn_attr_t *vin_ichn_attr;
	cim_attr = &vin_attr->vin_node_attr.cim_attr;
	p_func = &cim_attr->func;
	cim_rdma_attr = &cim_attr->rdma_input;
	vin_ichn_attr = &vin_attr->vin_ichn_attr;

	p_node_mipi = cJSON_GetObjectItem(json, "mipi");
	cim_attr->mipi_en = (uint32_t)vpf_get_json_value(p_node_mipi, "enable");
	cim_attr->mipi_rx = (uint32_t)vpf_get_json_value(p_node_mipi, "rx_index");
	cim_attr->vc_index = (uint32_t)vpf_get_json_value(p_node_mipi, "vc_index");
	cim_attr->ipi_channels = (uint32_t)vpf_get_json_value(p_node_mipi, "channels");
	cim_attr->y_uv_swap = (uint32_t)vpf_get_json_value(p_node_mipi, "y_uv_swap");
	vin_ichn_attr->width = (uint32_t)vpf_get_json_value(p_node_mipi, "width");
	vin_ichn_attr->height = (uint32_t)vpf_get_json_value(p_node_mipi, "height");
	vin_ichn_attr->format = (uint32_t)vpf_get_json_value(p_node_mipi, "format");

	p_node_func = cJSON_GetObjectItem(p_node_mipi, "function");
	p_func->enable_frame_id = (uint32_t)vpf_get_json_value(p_node_func, "enable_frame_id");
	p_func->set_init_frame_id = (uint32_t)vpf_get_json_value(p_node_func, "set_init_frame_id");
	p_func->enable_pattern = (uint32_t)vpf_get_json_value(p_node_func, "enable_pattern");
	p_func->skip_frame = (uint32_t)vpf_get_json_value(p_node_func, "skip_frame");
	p_func->input_fps = (uint32_t)vpf_get_json_value(p_node_func, "input_fps");
	p_func->output_fps = (uint32_t)vpf_get_json_value(p_node_func, "output_fps");
	p_func->skip_nums = (uint32_t)vpf_get_json_value(p_node_func, "skip_nums");
	p_func->hw_extract_m = (uint32_t)vpf_get_json_value(p_node_func, "hw_extract_m");
	p_func->hw_extract_n = (uint32_t)vpf_get_json_value(p_node_func, "hw_extract_n");
	p_func->skip_period_us = (uint32_t)vpf_get_json_value(p_node_func, "skip_period_us");
	p_func->frame_duration_us = (uint32_t)vpf_get_json_value(p_node_func, "frame_duration_us");
	p_func->time_phase_us = (uint32_t)vpf_get_json_value(p_node_func, "time_phase_us");
	p_func->sparate_frames_mode = (uint32_t)vpf_get_json_value_default(p_node_func, "sparate_frames_mode", 0);
	p_func->endian_mode = (uint32_t)vpf_get_json_value_default(p_node_func, "endian_mode", 0);
	p_func->lpwm_trig_sel = (uint32_t)vpf_get_json_value_default(p_node_func, "lpwm_trig_sel", (int32_t)LPWM_CHN_INVALID);

	p_node_ddrin = cJSON_GetObjectItem(json, "ddr_in");
	cim_rdma_attr->rdma_en = (uint32_t)vpf_get_json_value(p_node_ddrin, "rdma_en");
	cim_rdma_attr->stride = (uint32_t)vpf_get_json_value(p_node_ddrin, "wstride");
	cim_rdma_attr->pack_mode = (uint32_t)vpf_get_json_value_default(p_node_ddrin, "pack_mode", 1);
	cim_rdma_attr->buff_num = (uint32_t)vpf_get_json_value(p_node_ddrin, "buf_num");
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse ddr parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *cfg: point to cim_ddr_cfg instance;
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
osal_static void vin_json_parse_output_cfg(const cJSON *json, vin_attr_t *vin_attr)
{
	cJSON *p_cim_isp;
	cJSON *p_cim_pym;
	cJSON *p_roi;
	cJSON *p_rawds;
	cJSON *p_emb;
	vin_ochn_attr_t *vin_ochn0_attr;
	vin_ochn_attr_t *vin_ochn3_attr;
	vin_ochn_attr_t *vin_ochn4_attr;
	vin_ochn_buff_attr_t *vin_ochn0_buff_attr;
	vin_ochn_buff_attr_t *vin_ochn3_buff_attr;
	vin_ochn_buff_attr_t *vin_ochn4_buff_attr;
	vin_attr_ex_t *vin_attr_ex;
	// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	cim_attr_t *cim_attr;

	vin_attr_ex = &vin_attr->vin_attr_ex;
	cim_attr = &vin_attr->vin_node_attr.cim_attr;

	vin_ochn0_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
	vin_ochn3_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
	vin_ochn4_attr = &vin_attr->vin_ochn_attr[VIN_ROI];
	vin_ochn0_buff_attr = &vin_attr->vin_ochn_buff_attr[VIN_MAIN_FRAME];
	vin_ochn3_buff_attr = &vin_attr->vin_ochn_buff_attr[VIN_EMB];
	vin_ochn4_buff_attr = &vin_attr->vin_ochn_buff_attr[VIN_ROI];
	p_cim_isp = cJSON_GetObjectItem(json, "cim_isp");
	if (p_cim_isp != NULL) {
		vin_ochn0_attr->ddr_en = (uint32_t)vpf_get_json_value(p_cim_isp, "ddr_enable");
		cim_attr->cim_isp_flyby = (uint32_t)vpf_get_json_value(p_cim_isp, "cim_isp_flyby");
		vin_ochn0_attr->vin_basic_attr.format = (uint32_t)vpf_get_json_value(p_cim_isp, "format");
		vin_ochn0_attr->vin_basic_attr.wstride = (uint32_t)vpf_get_json_value(p_cim_isp, "wstride");
		vin_ochn0_attr->vin_basic_attr.vstride = (uint32_t)vpf_get_json_value(p_cim_isp, "vstride");
		vin_ochn0_attr->vin_basic_attr.pack_mode = (uint32_t)vpf_get_json_value_default(p_cim_isp, "pack_mode", 1);
		vin_ochn0_buff_attr->buffers_num = (uint32_t)vpf_get_json_value(p_cim_isp, "buf_num");
		vin_ochn0_attr->pingpong_ring = (uint32_t)vpf_get_json_value_default(p_cim_isp, "pingpong_ring", 1);
		vpf_dbg("vin_ochn0_buff_attr->buffers_num %d -----------\n", vin_ochn0_buff_attr->buffers_num);
		vin_attr_ex->cim_static_attr.water_level_mark =
			(uint32_t)vpf_get_json_value(p_cim_isp, "water_level_mark");
		p_roi = cJSON_GetObjectItem(p_cim_isp, "roi");
		if (p_roi != NULL) {
			vin_ochn0_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
			vin_ochn0_attr->roi_en = (uint32_t)vpf_get_json_value(p_roi, "roi_en");
			vin_ochn0_attr->roi_attr.roi_x = (uint32_t)vpf_get_json_value(p_roi, "roi_x");
			vin_ochn0_attr->roi_attr.roi_y = (uint32_t)vpf_get_json_value(p_roi, "roi_y");
			vin_ochn0_attr->roi_attr.roi_width = (uint32_t)vpf_get_json_value(p_roi, "roi_width");
			vin_ochn0_attr->roi_attr.roi_height = (uint32_t)vpf_get_json_value(p_roi, "roi_height");
		}
		p_rawds = cJSON_GetObjectItem(p_cim_isp, "rawds");
		if (p_rawds != NULL) {
			vin_ochn0_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
			vin_ochn0_attr->rawds_en = (uint32_t)vpf_get_json_value(p_rawds, "rawds_en");
			vin_ochn0_attr->rawds_attr.rawds_mode = (uint32_t)vpf_get_json_value(p_rawds, "rawds_mode");
		}
	}

	p_cim_pym = cJSON_GetObjectItem(json, "cim_pym");
	if (p_cim_pym != NULL) {
		cim_attr->cim_pym_flyby = (uint32_t)vpf_get_json_value(p_cim_pym, "cim_pym_flyby");
	}

	p_emb = cJSON_GetObjectItem(json, "emb");
	if (p_emb != NULL) {
		vin_ochn3_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
		vin_ochn3_attr->emb_en = (uint32_t)vpf_get_json_value(p_emb, "embeded_data_en");
		if (vin_ochn3_attr->emb_en == 0u)
			vin_ochn3_attr->emb_en = (uint32_t)vpf_get_json_value(p_emb, "emb_en");
		vin_ochn3_attr->emb_attr.embeded_dependence = (uint32_t)vpf_get_json_value(p_emb, "embeded_dependence");
		vin_ochn3_attr->emb_attr.embeded_width = (uint32_t)vpf_get_json_value(p_emb, "embeded_width");
		vin_ochn3_attr->emb_attr.embeded_height = (uint32_t)vpf_get_json_value(p_emb, "embeded_height");
		vin_ochn3_attr->vin_basic_attr.format = (uint32_t)vpf_get_json_value(p_emb, "format");
		vin_ochn3_attr->vin_basic_attr.wstride = (uint32_t)vpf_get_json_value(p_emb, "wstride");
		vin_ochn3_attr->vin_basic_attr.vstride = (uint32_t)vpf_get_json_value(p_emb, "vstride");
		vin_ochn3_attr->vin_basic_attr.pack_mode = (uint32_t)vpf_get_json_value_default(p_emb, "pack_mode", 1);
		vin_ochn3_buff_attr->buffers_num = (uint32_t)vpf_get_json_value(p_cim_isp, "buf_num");
		vin_ochn3_attr->pingpong_ring = (uint32_t)vpf_get_json_value_default(p_emb, "pingpong_ring", 1);

		p_roi = cJSON_GetObjectItem(p_emb, "roi");
		if (p_roi != NULL) {
			vin_ochn3_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
			vin_ochn3_attr->roi_en = (uint32_t)vpf_get_json_value(p_roi, "roi_en");
			vin_ochn3_attr->roi_attr.roi_x = (uint32_t)vpf_get_json_value(p_roi, "roi_x");
			vin_ochn3_attr->roi_attr.roi_y = (uint32_t)vpf_get_json_value(p_roi, "roi_y");
			vin_ochn3_attr->roi_attr.roi_width = (uint32_t)vpf_get_json_value(p_roi, "roi_width");
			vin_ochn3_attr->roi_attr.roi_height = (uint32_t)vpf_get_json_value(p_roi, "roi_height");
		}
	}
	p_roi = cJSON_GetObjectItem(json, "roi");
	if (p_roi != NULL) {
		vin_ochn4_attr = &vin_attr->vin_ochn_attr[VIN_ROI];
		vin_ochn4_attr->roi_en = (uint32_t)vpf_get_json_value(p_roi, "roi_en");
		vin_ochn4_attr->roi_attr.roi_x = (uint32_t)vpf_get_json_value(p_roi, "roi_x");
		vin_ochn4_attr->roi_attr.roi_y = (uint32_t)vpf_get_json_value(p_roi, "roi_y");
		vin_ochn4_attr->roi_attr.roi_width = (uint32_t)vpf_get_json_value(p_roi, "roi_width");
		vin_ochn4_attr->roi_attr.roi_height = (uint32_t)vpf_get_json_value(p_roi, "roi_height");
		vin_ochn4_attr->vin_basic_attr.format = (uint32_t)vpf_get_json_value(p_roi, "format");
		vin_ochn4_attr->vin_basic_attr.wstride = (uint32_t)vpf_get_json_value(p_roi, "wstride");
		vin_ochn4_attr->vin_basic_attr.vstride = (uint32_t)vpf_get_json_value(p_roi, "vstride");
		vin_ochn4_attr->vin_basic_attr.pack_mode = (uint32_t)vpf_get_json_value_default(p_roi, "pack_mode", 1);
		vin_ochn4_attr->pingpong_ring = (uint32_t)vpf_get_json_value_default(p_roi, "pingpong_ring", 1);
		vin_ochn4_buff_attr->buffers_num = (uint32_t)vpf_get_json_value(p_cim_isp, "buf_num");
	}
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse cim parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *vin_cfg: point to vin_attr instance;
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
osal_static int32_t vin_cim_json_parse_cfg(const cJSON *json, vin_attr_t *vin_attr)
{
	int32_t ret = 0;

	if ((json == NULL) || (vin_attr == NULL)) {
		vpf_err("input json or vin_attr is null.\n");
		if (NULL == json)
			return -HBN_STATUS_VIN_INVALID_NULL_PTR;
		else
			return -HBN_STATUS_VIN_ILLEGAL_ATTR;
	}

	cJSON *input = NULL;
	cJSON *output = NULL;
	/* cJSON *debug = NULL; */

	input = cJSON_GetObjectItem(json, "input");
	if (input == NULL) {
		vpf_err("no input node found"); /*PRQA S 1036,4423,1035*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	vin_json_parse_input_cfg(input, vin_attr);

	output = cJSON_GetObjectItem(json, "output");
	if (NULL == output) {
		vpf_err("no vin output node found"); /*PRQA S 1036,4423,1035*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	vin_json_parse_output_cfg(output, vin_attr);

#if 0
	debug = cJSON_GetObjectItem(json, "debug");
	if (NULL == debug) {
		vpf_err("no vin debug node found");/*PRQA S 1036,4423,1035*/
		return -1;
	}
	vin_json_parse_debug_cfg(debug, vin_attr);
#endif
	vin_attr->magicNumber = MAGIC_NUMBER;
	vin_cfg_info_print(vin_attr);

	vpf_dbg("--vin_entity_parser_config out--\n"); /*PRQA S 1036,4423,1035*/
	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse lpwm parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *vin_cfg: point to vin_attr instance;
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
osal_static int32_t vin_lpwm_json_parse_cfg(const char *cfg_file, vin_attr_t *vin_attr)
{
	cJSON *json = NULL, *lpwm_node = NULL;
	FILE *vio_fp;
	struct stat statbuf;
	char *filebuf;
	lpwm_attr_t *lpwm_attr = &vin_attr->vin_node_attr.lpwm_attr;
	char name[20];
	uint8_t lpwm_chn;
	int32_t ret;

	vio_fp = fopen(cfg_file, "r"); /*PRQA S 2702*/
	if (vio_fp == NULL) {
		vpf_err("vio open %s fail.", cfg_file); /*PRQA S 1036,4423,1035*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	(void)stat(cfg_file, &statbuf);
	if (statbuf.st_size == 0) {
		vpf_err("cfg_file size is zero.\n"); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	filebuf = (char *)osal_malloc((size_t)(statbuf.st_size) + 1u); /*PRQA S 2707,5118*/
	if (filebuf == NULL) {
		vpf_err("malloc buff fail."); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		return -HBN_STATUS_VIN_NOMEM;
	}
	(void)memset((void *)filebuf, 0, ((size_t)statbuf.st_size + 1u)); /*PRQA S 4434*/

	ret = (int32_t)fread(filebuf, (size_t)statbuf.st_size, 1, vio_fp); /*PRQA S 0315,4434,4446*/
	if (ret < 1) {
		vpf_err("fread json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)filebuf); /*PRQA S 5118*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	lpwm_node = cJSON_Parse((const char *)filebuf);
	vpf_dbg("%s file size: %d\n", cfg_file, (uint32_t)statbuf.st_size);
	if (lpwm_node == NULL) {
		vpf_err("Parse rootinfo json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)filebuf); /*PRQA S 5118*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	for (lpwm_chn = 0; lpwm_chn < (uint8_t)LPWM_CHN_NUM; lpwm_chn++) {
		(void)snprintf(name, sizeof(name), "lpwm_chn%d", lpwm_chn);
		json = cJSON_GetObjectItem(lpwm_node, name);
		if (json != NULL)
			lpwm_attr->lpwm_chn_attr[lpwm_chn].enable = 1;
		else
			continue;
		vpf_log("%s attr:\n", name);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].trigger_source =
			(uint32_t)vpf_get_json_value(json, "trigger_source");
		vpf_log("lpwm_chn_attr[%d]->trigger_source %d\n", lpwm_chn,
			lpwm_attr->lpwm_chn_attr[lpwm_chn].trigger_source);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].trigger_mode = (uint32_t)vpf_get_json_value(json, "trigger_mode");
		vpf_log("lpwm_chn_attr[%d]->trigger_mode %d\n", lpwm_chn,
			lpwm_attr->lpwm_chn_attr[lpwm_chn].trigger_mode);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].period = (uint32_t)vpf_get_json_value(json, "period");
		vpf_log("lpwm_chn_attr[%d]->period %d\n", lpwm_chn, lpwm_attr->lpwm_chn_attr[lpwm_chn].period);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].offset = (uint32_t)vpf_get_json_value(json, "offset");
		vpf_log("lpwm_chn_attr[%d]->offset %d\n", lpwm_chn, lpwm_attr->lpwm_chn_attr[lpwm_chn].offset);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].duty_time = (uint32_t)vpf_get_json_value(json, "duty_time");
		vpf_log("lpwm_chn_attr[%d]->duty_time %d\n", lpwm_chn, lpwm_attr->lpwm_chn_attr[lpwm_chn].duty_time);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].threshold = (uint32_t)vpf_get_json_value(json, "threshold");
		vpf_log("lpwm_chn_attr[%d]->threshold %d\n", lpwm_chn, lpwm_attr->lpwm_chn_attr[lpwm_chn].threshold);
		lpwm_attr->lpwm_chn_attr[lpwm_chn].adjust_step = (uint32_t)vpf_get_json_value(json, "adjust_step");
		vpf_log("lpwm_chn_attr[%d]->adjust_step %d\n", lpwm_chn,
			lpwm_attr->lpwm_chn_attr[lpwm_chn].adjust_step);
	}

	cJSON_Delete(lpwm_node);
	(void)fclose(vio_fp);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)filebuf); /*PRQA S 5118*/

	return 0;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse lpwm parameters;
 *
 * @param[in] *json: point to json node;
 * @param[in] *vin_cfg: point to vin_attr instance;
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
osal_static int32_t vin_vcon_json_parse_cfg(const char *cfg_file, vin_attr_t *vin_attr)
{
	cJSON *node = NULL, *json = NULL, *vcon_node = NULL;
	cJSON *arrayitem = NULL;
	int32_t array_size, ret;
	FILE *vio_fp;
	struct stat statbuf;
	char *filebuf;
	vcon_attr_t *vcon_attr = &vin_attr->vin_node_attr.vcon_attr;

	vio_fp = fopen(cfg_file, "r"); /*PRQA S 2702*/
	if (vio_fp == NULL) {
		vpf_err("vio open %s fail.", cfg_file); /*PRQA S 1036,4423,1035*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	(void)stat(cfg_file, &statbuf);
	if (statbuf.st_size == 0) {
		vpf_err("cfg_file size is zero.\n"); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	filebuf = (char *)osal_malloc((size_t)(statbuf.st_size) + 1u); /*PRQA S 2707,5118*/
	if (filebuf == NULL) {
		vpf_err("malloc buff fail."); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		return -HBN_STATUS_VIN_NOMEM;
	}
	(void)memset((void *)filebuf, 0, ((size_t)statbuf.st_size + 1u)); /*PRQA S 4434*/

	ret = (int32_t)fread(filebuf, (size_t)statbuf.st_size, 1, vio_fp); /*PRQA S 0315,4434,4446*/
	if (ret < 1) {
		vpf_err("fread json failed.\n");
		(void)fclose(vio_fp);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)filebuf); /*PRQA S 5118*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}

	vcon_node = cJSON_Parse((const char *)filebuf);
	vpf_log("%s file size: %d\n", cfg_file, (uint32_t)statbuf.st_size);
	if (vcon_node == NULL) {
		vpf_err("Parse rootinfo json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(vio_fp);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)filebuf); /*PRQA S 5118*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	json = cJSON_GetObjectItem(vcon_node, "vcon");

	vcon_attr->attr_valid = vpf_get_json_value(json, "attr_valid");
	vpf_log("vcon_attr->attr_valid = %d\n", vcon_attr->attr_valid);
	vcon_attr->bus_main = vpf_get_json_value(json, "bus_main");
	vpf_log("vcon_attr->bus_main = %d\n", vcon_attr->bus_main);
	vcon_attr->bus_second = vpf_get_json_value(json, "bus_second");
	vpf_log("vcon_attr->bus_second = %d\n", vcon_attr->bus_second);
	node = cJSON_GetObjectItem(json, "gpios");
	if (NULL != node) {
		array_size = cJSON_GetArraySize(node);
		array_size = (array_size < (int32_t)VGPIO_NUM) ? array_size : (int32_t)VGPIO_NUM;
		for (int array_index = 0; array_index < array_size; array_index++) {
			arrayitem = cJSON_GetArrayItem(node, array_index);
			if (arrayitem == NULL)
				continue;
			vcon_attr->gpios[array_index] = arrayitem->valueint;
			vpf_log("vcon_attr->gpios[%d] = %d\n", array_index, vcon_attr->gpios[array_index]);
		}
	}
	node = cJSON_GetObjectItem(json, "sensor_err");
	if (NULL != node) {
		array_size = cJSON_GetArraySize(node);
		array_size = (array_size < (int32_t)SENSOR_ERR_PIN_NUM) ? array_size : (int32_t)SENSOR_ERR_PIN_NUM;
		for (int array_index = 0; array_index < array_size; array_index++) {
			arrayitem = cJSON_GetArrayItem(node, array_index);
			if (arrayitem == NULL)
				continue;
			vcon_attr->sensor_err[array_index] = arrayitem->valueint;
			vpf_log("vcon_attr->sensor_err[%d] = %d\n", array_index, vcon_attr->sensor_err[array_index]);
		}
	}
	node = cJSON_GetObjectItem(json, "lpwm_chn");
	if (NULL != node) {
		array_size = cJSON_GetArraySize(node);
		array_size = (array_size < (int32_t)LPWM_CHN_NUM) ? array_size : (int32_t)LPWM_CHN_NUM;
		for (int array_index = 0; array_index < array_size; array_index++) {
			arrayitem = cJSON_GetArrayItem(node, array_index);
			if (arrayitem == NULL)
				continue;
			vcon_attr->lpwm_chn[array_index] = arrayitem->valueint;
			vpf_log("vcon_attr->lpwm_chn[%d] = %d\n", array_index, vcon_attr->lpwm_chn[array_index]);
		}
	}
	vcon_attr->rx_phy_mode = vpf_get_json_value(json, "rx_phy_mode");
	vpf_log("vcon_attr->rx_phy_mode = %d\n", vcon_attr->rx_phy_mode);
	vcon_attr->rx_phy_index = vpf_get_json_value(json, "rx_phy_index");
	vpf_log("vcon_attr->rx_phy_index = %d\n", vcon_attr->rx_phy_index);
	vcon_attr->rx_phy_link = vpf_get_json_value(json, "rx_phy_link");
	vpf_log("vcon_attr->rx_phy_link = %d\n", vcon_attr->rx_phy_link);
	vcon_attr->tx_phy_index = vpf_get_json_value(json, "tx_phy_index");
	vpf_log("vcon_attr->tx_phy_index = %d\n", vcon_attr->tx_phy_index);
	vcon_attr->tx_phy_link = vpf_get_json_value(json, "tx_phy_link");
	vpf_log("vcon_attr->tx_phy_link = %d\n", vcon_attr->tx_phy_link);
	vcon_attr->vcon_type = vpf_get_json_value(json, "vcon_type");
	vpf_log("vcon_attr->vcon_type = %d\n", vcon_attr->vcon_type);
	vcon_attr->vcon_link = vpf_get_json_value(json, "vcon_link");
	vpf_log("vcon_attr->vcon_link = %d\n", vcon_attr->vcon_link);

	(void)fclose(vio_fp);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)filebuf); /*PRQA S 5118*/

	return 0;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Parse vin parameters;
 *
 * @param[in] *json: point to root node;
 * @param[in] *vin_cfg: point to vin_attr instance;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t vin_node_parser_config(const void *root, void *vin_attr)
{
	int32_t ret = 0;
	cJSON *json;
	char cfg_path[JSON_DIR_SIZE] = { 0 };
	char *cfg_name;

	if ((NULL == root) || (NULL == vin_attr)) {
		vpf_err("Null vin_attr set in vin_entity_parser_config.\n");
		if (NULL == root)
			return -HBN_STATUS_VIN_INVALID_NULL_PTR;
		else
			return -HBN_STATUS_VIN_ILLEGAL_ATTR;
	}

	memset(vin_attr, 0, sizeof(vin_attr_t));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	json = cJSON_GetObjectItem((const cJSON *)root, "cim");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	ret = vin_cim_json_parse_cfg(json, vin_attr);
	if (ret < 0) {
		vpf_err("cim no json node.\n");
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	json = cJSON_GetObjectItem((const cJSON *)root, "vcon");
	if (json != NULL) {
		cfg_name = vpf_combine_json_name(cfg_path, json->valuestring);
		vpf_log("vcon_cfg_path:%s\n", cfg_name);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
		ret = vin_vcon_json_parse_cfg(cfg_name, vin_attr);
		if (ret < 0) {
			vpf_err("vcon no json node.\n");
			return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
		}
	} else {
		vpf_dbg("no vcon json node find\n");
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	json = cJSON_GetObjectItem((const cJSON *)root, "lpwm");
	if (json != NULL) {
		cfg_name = vpf_combine_json_name(cfg_path, json->valuestring);
		vpf_log("lpwm_cfg_path:%s\n", cfg_name);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
		ret = vin_lpwm_json_parse_cfg(cfg_name, vin_attr);
		if (ret < 0) {
			vpf_err("lpwm no json node.\n");
			return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
		}
	}

#if 0
	ret = vin_entity_cim_parser_config_check(vin_cfg);
	if (ret < 0) {
		vpf_err("cim cfg coeff wrong, check pls.\n");
		return ret;
	}

	ret = vin_entity_lpwm_parser_config_check(vin_cfg);
	if (ret < 0) {
		vpf_err("lpwm cfg coeff wrong, check pls.\n");
		return ret;
	}

	ret = vin_entity_vcon_parser_config_check(&vin_cfg);
	if (ret < 0) {
		vpf_err("vcon cfg wrong, check pls.\n");
		return ret;
	}
#endif
	return ret;
}
