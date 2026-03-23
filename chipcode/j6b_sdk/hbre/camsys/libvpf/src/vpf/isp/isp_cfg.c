//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "vpf_log.h"
#include "isp_cfg.h"
/**
 * @file isp_vnode.c
 *
 * @NO{S08E06C03}
 * @ASIL{B}
 */
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief isp pub attr data info print function
 *
 * @param[in] const isp_attr_t *cfg: pub attr data point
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
osal_static void isp_pub_attr_info_print(const isp_attr_t *cfg)
{
	if (cfg != NULL) {
		vpf_dbg("hw id = %u\n"
			"slot_id = %u\n"
			"test_pattern = %d\n"
			"hdr_mode = %d\n"
			"size width = %u\n"
			"size height = %u\n"
			"frame_rate = %d\n",
			cfg->channel.hw_id, cfg->channel.slot_id, (int32_t)cfg->work_mode, (int32_t)cfg->hdr_mode,
			cfg->size.width, cfg->size.height, cfg->frame_rate);
	}
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief crc16 byte check
 *
 * @param[in] const isp_attr_t *cfg: pub attr data point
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
osal_static void isp_cfg_info_print(const isp_cfg_t *cfg)
{
	if (cfg != NULL) {
		isp_pub_attr_info_print(&cfg->isp_attr);
		vpf_dbg("sched_mode = %d\n"
			"stream_output_mode = %d\n"
			"axi_output_mode = %d\n",
			(int32_t)cfg->isp_attr.sched_mode, (int32_t)cfg->ochn_attr.stream_output_mode,
			(int32_t)cfg->ochn_attr.axi_output_mode);
		vpf_dbg("isp_algo_state(%d)\n", cfg->isp_attr.algo_state);
	}
}
#if 0
osal_static int32_t check_isp_pub_attr(const isp_attr_t *set,
                                                                                const isp_attr_t *result)
{
        if((set == NULL) || (result == NULL)) {
                vpf_err("null isp check param.\n");
                hb_utils_send_sfmu_msg(EventIdIspCheckAttrErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
                return -1;
        }
        if((set->work_mode != result->work_mode)||
                (set->channel.hw_id != result->channel.hw_id) ||
                (set->channel.ctx_id != result->channel.ctx_id) ||
                (set->frame_rate != result->frame_rate)||
                (set->hdr_mode != result->hdr_mode) ||
                (set->size.width != result->size.width) ||
                (set->size.height != result->size.height) ||
                (set->input_crop_cfg.enable != result->input_crop_cfg.enable) ||
                (set->input_crop_cfg.rect.width != result->input_crop_cfg.rect.width) ||
                (set->input_crop_cfg.rect.height != result->input_crop_cfg.rect.height) ||
                (set->input_crop_cfg.rect.x != result->input_crop_cfg.rect.x) ||
                (set->input_crop_cfg.rect.y != result->input_crop_cfg.rect.y)||
                (set->output_crop_cfg.enable != result->output_crop_cfg.enable) ||
                (set->output_crop_cfg.rect.width != result->output_crop_cfg.rect.width) ||
                (set->output_crop_cfg.rect.height != result->output_crop_cfg.rect.height) ||
                (set->output_crop_cfg.rect.x != result->output_crop_cfg.rect.x) ||
                (set->output_crop_cfg.rect.y != result->output_crop_cfg.rect.y)) {
                    vpf_err("ISP isp_attr set value was not vaild !\n");
                        hb_utils_send_sfmu_msg(EventIdIspCheckAttrErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
                        return -1;
                } else {
                        return 0;
                }
}
#endif
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp sched mode
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval sched_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static sched_mode_e convert_isp_sched_mode(int32_t value)
{
	sched_mode_e sched_mode;
	switch (value) {
	case CONVERT_ISP_SCHED_MODE_TDMF:
		sched_mode = SCHED_MODE_TDMF;
		break;
	case CONVERT_ISP_SCHED_MODE_MANUAL:
		sched_mode = SCHED_MODE_MANUAL;
		break;
	case CONVERT_ISP_SCHED_MODE_PASS_THRU:
		sched_mode = SCHED_MODE_PASS_THRU;
		break;
	default:
		sched_mode = SCHED_MODE_TDMF;
		vpf_warn("invaild cfg set in isp_sched_mode.default tdmf.\n");
		break;
	}
	return sched_mode;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp work mode
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval isp_work_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static isp_work_mode_e convert_isp_work_mode(int32_t value)
{
	isp_work_mode_e work_mode;
	switch (value) {
	case 0:
		work_mode = ISP_WORK_MODE_NOMAL;
		break;
	case 1:
		work_mode = ISP_WORK_MODE_TPG;
		break;
	case 2:
		work_mode = ISP_WORK_MODE_CIM_TPG;
		break;
	default:
		work_mode = ISP_WORK_MODE_BUTT;
		break;
	}
	return work_mode;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp hdr mode
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval hdr_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static hdr_mode_e convert_isp_hdr_mode(int32_t value)
{
	hdr_mode_e hdr_mode;
	switch (value) {
	case CONVERT_HDR_MODE_LINEAR:
		hdr_mode = HDR_MODE_LINEAR;
		break;
	case CONVERT_HDR_MODE_NATIVE:
		hdr_mode = HDR_MODE_NATIVE;
		break;
	case CONVERT_HDR_MODE_2To1_LINE:
		hdr_mode = HDR_MODE_2To1_LINE;
		break;
	case CONVERT_HDR_MODE_2To1_FRAME:
		hdr_mode = HDR_MODE_2To1_FRAME;
		break;
	case CONVERT_HDR_MODE_3To1_LINE:
		hdr_mode = HDR_MODE_3To1_LINE;
		break;
	case CONVERT_HDR_MODE_3To1_FRAME:
		hdr_mode = HDR_MODE_3To1_FRAME;
		break;
	case CONVERT_HDR_MODE_4To1_LINE:
		hdr_mode = HDR_MODE_4To1_LINE;
		break;
	case CONVERT_HDR_MODE_4To1_FRAME:
		hdr_mode = HDR_MODE_4To1_FRAME;
		break;
	default:
		hdr_mode = HDR_MODE_BUTT;
		vpf_err("invaild cfg set in isp_hdr_mode %d.\n", value);
		break;
	}
	return hdr_mode;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert bool value
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval HB_TRUE
 * @retval HB_FALSE
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static HB_BOOL convert_isp_bool(uint32_t value)
{
	HB_BOOL bool_value;
	switch (value) {
	case 0:
		bool_value = HB_FALSE;
		break;
	case 1:
		bool_value = HB_TRUE;
		break;
	default:
		bool_value = HB_FALSE;
		vpf_err("invaild cfg set in isp bool %d.\n", value);
		break;
	}
	return bool_value;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp stream out put value
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval isp_stream_output_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static isp_stream_output_mode_e convert_isp_stream_output(int32_t value)
{
	isp_stream_output_mode_e mode_value;
	switch (value) {
	case 0:
		mode_value = STREAM_OUTPUT_MODE_DISABLE;
		break;
	case 1:
		mode_value = STREAM_OUTPUT_MODE_ENABLE;
		break;
	default:
		mode_value = STREAM_OUTPUT_MODE_BUTT;
		vpf_err("invaild cfg set in isp output mode %d.\n", value);
		break;
	}
	return mode_value;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp axi out put value
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval isp_axi_output_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static isp_axi_output_mode_e convert_isp_axi_output(int32_t value)
{
	isp_axi_output_mode_e mode_value;
	switch (value) {
	case COVERT_AXI_OUTPUT_MODE_DISABLE:
		mode_value = AXI_OUTPUT_MODE_DISABLE;
		break;
	case COVERT_AXI_OUTPUT_MODE_RGB888:
		mode_value = AXI_OUTPUT_MODE_RGB888;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW8:
		mode_value = AXI_OUTPUT_MODE_RAW8;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW10:
		mode_value = AXI_OUTPUT_MODE_RAW10;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW12:
		mode_value = AXI_OUTPUT_MODE_RAW12;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW16:
		mode_value = AXI_OUTPUT_MODE_RAW16;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW16_LSB:
		mode_value = AXI_OUTPUT_MODE_RAW16_LSB;
		break;
	case COVERT_AXI_OUTPUT_MODE_RAW24:
		mode_value = AXI_OUTPUT_MODE_RAW24;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV444:
		mode_value = AXI_OUTPUT_MODE_YUV444;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422:
		mode_value = AXI_OUTPUT_MODE_YUV422;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV420:
		mode_value = AXI_OUTPUT_MODE_YUV420;
		break;
	case COVERT_AXI_OUTPUT_MODE_IR8:
		mode_value = AXI_OUTPUT_MODE_IR8;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV420_RAW12:
		mode_value = AXI_OUTPUT_MODE_YUV420_RAW12;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422_RAW12:
		mode_value = AXI_OUTPUT_MODE_YUV422_RAW12;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV420_RAW16:
		mode_value = AXI_OUTPUT_MODE_YUV420_RAW16;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
		mode_value = AXI_OUTPUT_MODE_YUV420_RAW16_LSB;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422_RAW16:
		mode_value = AXI_OUTPUT_MODE_YUV422_RAW16;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
		mode_value = AXI_OUTPUT_MODE_YUV422_RAW16_LSB;
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case COVERT_AXI_OUTPUT_MODE_YUV420_10_8_8:
		mode_value = AXI_OUTPUT_MODE_YUV420_10_8_8;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV420_12_8_8:
		mode_value = AXI_OUTPUT_MODE_YUV420_12_8_8;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422_10_8_8:
		mode_value = AXI_OUTPUT_MODE_YUV422_10_8_8;
		break;
	case COVERT_AXI_OUTPUT_MODE_YUV422_12_8_8:
		mode_value = AXI_OUTPUT_MODE_YUV422_12_8_8;
		break;
#endif
	default:
		mode_value = AXI_OUTPUT_MODE_BUTT;
		vpf_err("invaild cfg set in isp axi mode %d.\n", value);
		break;
	}
	return mode_value;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief int convert isp axi out put value
 *
 * @param[in] int32_t value: value data
 * @param[out] None
 *
 * @retval isp_axi_output_mode_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static void convert_isp_stat_buf_en(isp_sw_ctrl_t *stat_buf_ctrl, uint32_t value)
{
	if (stat_buf_ctrl == HB_NULL) {
		return;
	}
	if (value <= 0xFu) {
		stat_buf_ctrl->ae_stat_buf_en = (value & 0x0001u);
		stat_buf_ctrl->awb_stat_buf_en = ((value >> 0x1u) & 0x0001u);
		stat_buf_ctrl->ae5bin_stat_buf_en = ((value >> 0x2u) & 0x0001u);
		stat_buf_ctrl->ctx_buf_en = ((value >> 0x3u) & 0x0001u);
		stat_buf_ctrl->pixel_consistency_en = ((value >> 0x4u) & 0x0001u);
	} else {
		stat_buf_ctrl->ae_stat_buf_en = 1;
		stat_buf_ctrl->awb_stat_buf_en = 1;
		stat_buf_ctrl->ae5bin_stat_buf_en = 1;
		stat_buf_ctrl->ctx_buf_en = 0;
		stat_buf_ctrl->pixel_consistency_en = 0;
	}
	vpf_log("isp_stat_buf_en value=%d\n", value);
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief check isp config data valid
 *
 * @param[in] const isp_cfg_t * cfg:isp cfg data
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t isp_info_check(const isp_cfg_t *cfg)
{
	int32_t ret = 0;
	uint32_t err_count = 0;
	uint32_t buf_num;
	uint32_t buf_en;
	if (cfg->ichn_attr.input_crop_cfg.enable != HB_FALSE && cfg->ichn_attr.input_crop_cfg.rect.width < 32u) {
		vpf_err("[hw%d][slot%d]error,isp input crop width less then 32, is %d ", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id, cfg->ichn_attr.input_crop_cfg.rect.width);
		err_count++;
	}
	if (cfg->ichn_attr.input_crop_cfg.enable != HB_FALSE && cfg->ichn_attr.input_crop_cfg.rect.height < 32u) {
		vpf_err("[hw%d][slot%d]error,isp input crop height less then 32, is %d ", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id, cfg->ichn_attr.input_crop_cfg.rect.height);
		err_count++;
	}
	if (cfg->ichn_attr.input_crop_cfg.enable != HB_FALSE &&
	    cfg->ichn_attr.input_crop_cfg.rect.width > cfg->isp_attr.size.width) {
		vpf_err("[hw%d][slot%d]error,isp input crop width greater than input, is %d ",
			cfg->isp_attr.channel.hw_id, cfg->isp_attr.channel.slot_id,
			cfg->ichn_attr.input_crop_cfg.rect.width);
		err_count++;
	}
	if (cfg->ichn_attr.input_crop_cfg.enable != HB_FALSE &&
	    cfg->ichn_attr.input_crop_cfg.rect.height > cfg->isp_attr.size.height) {
		vpf_err("[hw%d][slot%d]error,isp input crop height greater than input, is %d ",
			cfg->isp_attr.channel.hw_id, cfg->isp_attr.channel.slot_id,
			cfg->ichn_attr.input_crop_cfg.rect.height);
		err_count++;
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE && cfg->ochn_attr.output_crop_cfg.rect.width < 32u) {
		vpf_err("error,isp out crop width less then 32, is %d ", cfg->ochn_attr.output_crop_cfg.rect.width);
		err_count++;
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE && cfg->ochn_attr.output_crop_cfg.rect.height < 32u) {
		vpf_err("error,isp output_crop_cfg crop height less then 32, is %d ",
			cfg->ochn_attr.output_crop_cfg.rect.height);
		err_count++;
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE &&
	    cfg->ochn_attr.output_crop_cfg.rect.width > cfg->isp_attr.size.width) {
		vpf_err("error,isp output_crop_cfg crop width greater than input, is %d ",
			cfg->ochn_attr.output_crop_cfg.rect.width);
		err_count++;
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE &&
	    cfg->ochn_attr.output_crop_cfg.rect.height > cfg->isp_attr.size.height) {
		vpf_err("error,isp output_crop_cfg crop height greater than input, is %d ",
			cfg->ochn_attr.output_crop_cfg.rect.height);
		err_count++;
	}
	if (cfg->ichn_attr.input_crop_cfg.enable != HB_FALSE) {
		if (((cfg->ichn_attr.input_crop_cfg.rect.width + (uint32_t)cfg->ichn_attr.input_crop_cfg.rect.x) >
		     cfg->isp_attr.size.width) ||
		    ((cfg->ichn_attr.input_crop_cfg.rect.height + (uint32_t)cfg->ichn_attr.input_crop_cfg.rect.y) >
		     cfg->isp_attr.size.height)) {
			vpf_err("[hw%d][slot%d]inout crop coordinate (x, y) = (%d, %d), (width, height) = (%d, %d), with size is not match\n",
				cfg->isp_attr.channel.hw_id, cfg->isp_attr.channel.slot_id,
				cfg->ichn_attr.input_crop_cfg.rect.x, cfg->ichn_attr.input_crop_cfg.rect.y,
				cfg->ichn_attr.input_crop_cfg.rect.width, cfg->ichn_attr.input_crop_cfg.rect.height);
			err_count++;
		}
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE) {
		if (HB_FALSE == cfg->ichn_attr.input_crop_cfg.enable) {
			if (((cfg->ochn_attr.output_crop_cfg.rect.width +
			      (uint32_t)cfg->ochn_attr.output_crop_cfg.rect.x) > cfg->isp_attr.size.width) ||
			    ((cfg->ochn_attr.output_crop_cfg.rect.height +
			      (uint32_t)cfg->ochn_attr.output_crop_cfg.rect.y) > cfg->isp_attr.size.height) ||
			    ((uint32_t)cfg->ochn_attr.output_crop_cfg.rect.x > cfg->isp_attr.size.width) ||
			    ((uint32_t)cfg->ochn_attr.output_crop_cfg.rect.y > cfg->isp_attr.size.height)) {
				vpf_err("output crop coordinate(x,y)=(%d,%d), (w,h)=(%d, %d),not match the original size",
					cfg->ochn_attr.output_crop_cfg.rect.x, cfg->ochn_attr.output_crop_cfg.rect.y,
					cfg->ochn_attr.output_crop_cfg.rect.width,
					cfg->ochn_attr.output_crop_cfg.rect.height);
				err_count++;
			}
		} else {
			if (((cfg->ochn_attr.output_crop_cfg.rect.width +
			      (uint32_t)cfg->ochn_attr.output_crop_cfg.rect.x) >
			     cfg->ichn_attr.input_crop_cfg.rect.width) ||
			    ((cfg->ochn_attr.output_crop_cfg.rect.height +
			      (uint32_t)cfg->ochn_attr.output_crop_cfg.rect.y) >
			     cfg->ichn_attr.input_crop_cfg.rect.height) ||
			    ((uint32_t)cfg->ochn_attr.output_crop_cfg.rect.x >
			     cfg->ichn_attr.input_crop_cfg.rect.width) ||
			    ((uint32_t)cfg->ochn_attr.output_crop_cfg.rect.y >
			     cfg->ichn_attr.input_crop_cfg.rect.height)) {
				vpf_err("output crop(x,y,w,h)=(%d,%d,%d,%d),no match input crop(x,y,w,h)=(%d,%d,%d,%d)",
					cfg->ochn_attr.output_crop_cfg.rect.x, cfg->ochn_attr.output_crop_cfg.rect.y,
					cfg->ochn_attr.output_crop_cfg.rect.width,
					cfg->ochn_attr.output_crop_cfg.rect.height,
					cfg->ichn_attr.input_crop_cfg.rect.x, cfg->ichn_attr.input_crop_cfg.rect.y,
					cfg->ichn_attr.input_crop_cfg.rect.width,
					cfg->ichn_attr.input_crop_cfg.rect.height);
				err_count++;
			}
		}
	}
	if (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_IR8) {
		vpf_err("[hw%d][slot%d]error,isp not support AXI_OUTPUT_MODE_IR8", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		err_count++;
	}
	if (err_count > 0u) {
		ret = -1;
		vpf_err("[hw%d][slot%d]isp config parameters have some error(%d)\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id, err_count);
	}
	if (cfg->ochn_attr.output_crop_cfg.enable != HB_FALSE) {
		if ((cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW8) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW10) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW12) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW16) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW16_LSB) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW24) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW12) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW12) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW16) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW16_LSB) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW16_LSB) ||
		    (cfg->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW16)) {
			ret = -1;
			vpf_err("isp not support both raw output and out crop,axi_mode = %d\n",
				cfg->ochn_attr.axi_output_mode);
		}
	}
	if (cfg->fb_buf_num > 6u) {
		ret = -1;
		vpf_err("isp fb buf = %d, max than 6\n", cfg->fb_buf_num);
	}
	buf_num = cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en >> 16u;
	buf_en = cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en & 0xffffu;
	if (buf_en != 0u) {
		if ((buf_num > MAX_ISP_STAT_BUF_NUM) || (buf_num < MIN_ISP_STAT_BUF_NUM)) {
			ret = -1;
			vpf_err("ae buffer should be [%d, %d], current %d\n",
				MIN_ISP_STAT_BUF_NUM, MAX_ISP_STAT_BUF_NUM, buf_num);
		}
	}
	vpf_dbg("ae_buf_en %d, buf_num %d", buf_en, buf_num);
	buf_num = cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en >> 16u;
	buf_en = cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en & 0xffffu;
	if (buf_en != 0u) {
		if ((buf_num > MAX_ISP_STAT_BUF_NUM) || (buf_num < MIN_ISP_STAT_BUF_NUM)) {
			ret = -1;
			vpf_err("awb buffer should be [%d, %d], current %d\n",
				MIN_ISP_STAT_BUF_NUM, MAX_ISP_STAT_BUF_NUM, buf_num);
		}
	}
	vpf_dbg("awb_buf_en %d, buf_num %d", buf_en, buf_num);
	buf_num = cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en >> 16u;
	buf_en = cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en & 0xffffu;
	if (buf_en != 0u) {
		if ((buf_num > MAX_ISP_STAT_BUF_NUM) || (buf_num < MIN_ISP_STAT_BUF_NUM)) {
			ret = -1;
			vpf_err("ae5bin buffer should be [%d, %d], current %d\n",
				MIN_ISP_STAT_BUF_NUM, MAX_ISP_STAT_BUF_NUM, buf_num);
		}
	}
	vpf_dbg("ae5bin_buf_en %d, buf_num %d 0x%x", buf_en, buf_num, cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en);
	buf_num = cfg->isp_attr.isp_sw_ctrl.ctx_buf_en >> 16u;
	buf_en = cfg->isp_attr.isp_sw_ctrl.ctx_buf_en & 0xffffu;
	if (buf_en != 0u) {
		if ((buf_num > MAX_ISP_STAT_BUF_NUM) || (buf_num < MIN_ISP_STAT_BUF_NUM)) {
			ret = -1;
			vpf_err("ctx buffer should be [%d, %d], current %d\n",
				MIN_ISP_STAT_BUF_NUM, MAX_ISP_STAT_BUF_NUM, buf_num);
		}
	}
	vpf_dbg("ctx_buf_en %d, buf_num %d 0x%x", buf_en, buf_num, cfg->isp_attr.isp_sw_ctrl.ctx_buf_en);
	return ret;
}
/**
 * @NO{S08E06C03I}
 * @ASIL{B}
 * @brief parser isp node config data
 *
 * @param[in] const cJSON *root: isp json file
 * @param[out] isp_cfg_t *cfg: isp cfg data
 *
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t isp_node_parser_config(const cJSON *root, isp_cfg_t *cfg)
{
	int32_t ret = 0;
	cJSON *node;
	vpf_dbg("--- isp_entity_parser_config  --- \n");
	node = cJSON_GetObjectItem(root, "hw_id");
	if (NULL != node) {
		cfg->isp_attr.channel.hw_id = (uint32_t)node->valueint;
	} else {
		vpf_err("err : isp hw_id null.\n");
		return -1;
	}
	node = cJSON_GetObjectItem(root, "slot_id");
	if (NULL != node) {
		cfg->isp_attr.channel.slot_id = (uint32_t)node->valueint;
	} else {
		vpf_err("err : isp slot_id null.\n");
		return -1;
	}
	node = cJSON_GetObjectItem(root, "ctx_id");
	if (NULL != node) {
		cfg->isp_attr.channel.ctx_id = (int32_t)node->valueint;
	} else {
		vpf_dbg("info : isp ctx_id null.\n");
		cfg->isp_attr.channel.ctx_id = AUTO_ALLOC_ID;
	}
	node = cJSON_GetObjectItem(root, "work_mode");
	if (NULL != node) {
		cfg->isp_attr.work_mode = convert_isp_work_mode(node->valueint);
	} else {
		cfg->isp_attr.work_mode = ISP_WORK_MODE_NOMAL;
		vpf_dbg("isp pattern control null. set as normal.\n");
	}
	node = cJSON_GetObjectItem(root, "hdr_mode");
	if (NULL != node) {
		cfg->isp_attr.hdr_mode = convert_isp_hdr_mode(node->valueint);
	} else {
		vpf_warn("[hw%d][slot%d]isp hdr_mode null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "width");
	if (NULL != node) {
		cfg->isp_attr.size.width = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp size width null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "height");
	if (NULL != node) {
		cfg->isp_attr.size.height = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp size height null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "frame_rate");
	if (NULL != node) {
		cfg->isp_attr.frame_rate = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp frame_rate null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "input_crop_enable");
	if (NULL != node) {
		cfg->ichn_attr.input_crop_cfg.enable = convert_isp_bool((uint32_t)node->valueint);
	} else {
		vpf_warn("[hw%d][slot%d]isp input_crop_enable null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "input_crop_x");
	if (NULL != node) {
		cfg->ichn_attr.input_crop_cfg.rect.x = (int32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp input_crop_x null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "input_crop_y");
	if (NULL != node) {
		cfg->ichn_attr.input_crop_cfg.rect.y = (int32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp input_crop_y null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "input_crop_width");
	if (NULL != node) {
		cfg->ichn_attr.input_crop_cfg.rect.width = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp input_corp_width null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "input_crop_height");
	if (NULL != node) {
		cfg->ichn_attr.input_crop_cfg.rect.height = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp input_crop_height null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "output_crop_enable");
	if (NULL != node) {
		cfg->ochn_attr.output_crop_cfg.enable = convert_isp_bool((uint32_t)node->valueint);
	} else {
		vpf_warn("[hw%d][slot%d]isp output_crop_enable null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "output_crop_x");
	if (NULL != node) {
		cfg->ochn_attr.output_crop_cfg.rect.x = (int32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp output_crop_x null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "output_crop_y");
	if (NULL != node) {
		cfg->ochn_attr.output_crop_cfg.rect.y = (int32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp output_crop_y null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "output_crop_width");
	if (NULL != node) {
		cfg->ochn_attr.output_crop_cfg.rect.width = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp output_crop_width null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "output_crop_height");
	if (NULL != node) {
		cfg->ochn_attr.output_crop_cfg.rect.height = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]isp output_crop_height null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "sched_mode");
	if (NULL != node) {
		cfg->isp_attr.sched_mode = convert_isp_sched_mode(node->valueint);
	} else {
		vpf_warn("[hw%d][slot%d]err : isp sched_mode null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
		return -1;
	}
	node = cJSON_GetObjectItem(root, "in_buf_noclean");
	if (NULL != node) {
		cfg->ichn_attr.in_buf_noclean = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp in_buf_noclean null.set default 0\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->ichn_attr.in_buf_noclean = 1u;
	}
	node = cJSON_GetObjectItem(root, "in_buf_noncached");
	if (NULL != node) {
		cfg->ichn_attr.in_buf_noncached = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp in_buf_noncached null.set default 0\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->ichn_attr.in_buf_noncached = 0u;
	}
	node = cJSON_GetObjectItem(root, "out_buf_noinvalid");
	if (NULL != node) {
		cfg->ochn_attr.out_buf_noinvalid = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp out_buf_noinvalid null.set default 0\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->ochn_attr.out_buf_noinvalid = 1u;
	}
	node = cJSON_GetObjectItem(root, "out_buf_noncached");
	if (NULL != node) {
		cfg->ochn_attr.out_buf_noncached = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp out_buf_noncached null.set default 0\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->ochn_attr.out_buf_noncached = 0u;
	}
	node = cJSON_GetObjectItem(root, "output_raw_level");
	if (NULL != node) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_04
		cfg->ochn_attr.output_raw_level = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp output_raw_level null.set default 0\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->ochn_attr.output_raw_level = ISP_OUTPUT_RAW_LEVEL_SENSOR_DATA;
	}
	// node = cJSON_GetObjectItem(root, "isp_inner_module_bypass");
	// if (NULL != node) {
	//      cfg->module_ctrl.u32Key = (uint32_t)node->valueint;
	// } else {
	//      vpf_dbg("[hw%d][slot%d]isp_inner_module_bypass null.\n", cfg->isp_attr.channel.hw_id,
	//              cfg->isp_attr.channel.slot_id);
	// }
	node = cJSON_GetObjectItem(root, "isp_stream_output");
	if (NULL != node) {
		cfg->ochn_attr.stream_output_mode = convert_isp_stream_output(node->valueint);
	} else {
		vpf_warn("[hw%d][slot%d]isp_stream_output null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "isp_dma_output_format");
	if (NULL != node) {
		cfg->ochn_attr.axi_output_mode = convert_isp_axi_output(node->valueint);
		vpf_dbg("[hw%d][slot%d]isp_dma_output_format=%d.\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id, cfg->ochn_attr.axi_output_mode);
	} else {
		vpf_warn("[hw%d][slot%d]isp_dma_output_format null.\n", cfg->isp_attr.channel.hw_id,
			 cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "isp_algo_state");
	if (NULL != node) {
		cfg->isp_attr.algo_state = (uint32_t)node->valueint;
	} else {
		vpf_warn("[hw%d][slot%d]algo_state is NULL\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "isp_combine_mode");
	if (NULL != node) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_04
		cfg->isp_attr.isp_combine.isp_channel_mode = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp_combine_mode is NULL error\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->isp_attr.isp_combine.isp_channel_mode = ISP_CHANNEL_MODE_NORMAL;
	}
	node = cJSON_GetObjectItem(root, "isp_bind_hw_id");
	if (NULL != node) {
		cfg->isp_attr.isp_combine.bind_channel.bind_hw_id = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp_combine_hw_id is NULL error\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->isp_attr.isp_combine.bind_channel.bind_hw_id = 0u;
	}
	node = cJSON_GetObjectItem(root, "isp_bind_slot_id");
	if (NULL != node) {
		cfg->isp_attr.isp_combine.bind_channel.bind_slot_id = (uint32_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]isp_combine_slot_id is NULL error\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->isp_attr.isp_combine.bind_channel.bind_slot_id = 0u;
	}
	node = cJSON_GetObjectItem(root, "buf_num");
	if (NULL != node) {
		cfg->ochn_attr.buf_num = (uint16_t)node->valueint;
	} else {
		vpf_err("[hw%d][slot%d]buf_num is NULL error\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
	}
	if (AXI_OUTPUT_MODE_DISABLE != cfg->ochn_attr.axi_output_mode && 0u == cfg->ochn_attr.buf_num) {
		vpf_err("[hw%d][slot%d]isp cfg wrong, axi_output_mode = %d,but buf_num %d is zero.\n",
			cfg->isp_attr.channel.hw_id, cfg->isp_attr.channel.slot_id, cfg->ochn_attr.axi_output_mode,
			cfg->ochn_attr.buf_num);
		return HB_FAILURE;
	}
	if (AXI_OUTPUT_MODE_DISABLE == cfg->ochn_attr.axi_output_mode && 0u != cfg->ochn_attr.buf_num) {
		vpf_warn("[hw%d][slot%d]axi_output_mode = %d is disable,but buf_num %d is not zero change to zeor.\n",
			 cfg->isp_attr.channel.hw_id, cfg->isp_attr.channel.slot_id, cfg->ochn_attr.axi_output_mode,
			 cfg->ochn_attr.buf_num);
		cfg->ochn_attr.buf_num = 0u;
	}
	node = cJSON_GetObjectItem(root, "clear_record");
	if (NULL != node) {
		cfg->isp_attr.clear_record = (uint16_t)node->valueint;
	} else {
		vpf_dbg("[hw%d][slot%d]clear_record is NULL\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
	}
	node = cJSON_GetObjectItem(root, "fb_buf_num");
	if (NULL != node) {
		cfg->fb_buf_num = (uint32_t)node->valueint;
		vpf_dbg("[hw%d][slot%d]fb_buf_num=%d.\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id, cfg->fb_buf_num);
	} else {
		cfg->fb_buf_num = 3u;
	}
	node = cJSON_GetObjectItem(root, "isp_sw_ctrl");
	if (NULL != node) {
		convert_isp_stat_buf_en(&(cfg->isp_attr.isp_sw_ctrl), (uint32_t)node->valueint);
	} else {
		vpf_dbg("[hw%d][slot%d]stat_buf_en is NULL, user default value\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en = 1u;
		cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en = 1u;
		cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en = 1u;
		cfg->isp_attr.isp_sw_ctrl.ctx_buf_en = 0u;
		cfg->isp_attr.isp_sw_ctrl.pixel_consistency_en = 0u;
	}
	node = cJSON_GetObjectItem(root, "ae_buf_num");
	if (NULL != node) {
		cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en |= ((uint32_t)node->valueint << 16u);
		vpf_log("[hw%d][slot%d]ae_buf_num=%d.\n", cfg->isp_attr.channel.hw_id,
				cfg->isp_attr.channel.slot_id, cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en >> 16u);
	} else {
		cfg->isp_attr.isp_sw_ctrl.ae_stat_buf_en |= 4u << 16u;
	}
	node = cJSON_GetObjectItem(root, "awb_buf_num");
	if (NULL != node) {
		cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en |= ((uint32_t)node->valueint << 16u);
		vpf_log("[hw%d][slot%d]awb_buf_num=%d.\n", cfg->isp_attr.channel.hw_id,
				cfg->isp_attr.channel.slot_id, cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en >> 16u);
	} else {
		cfg->isp_attr.isp_sw_ctrl.awb_stat_buf_en |= 4u << 16u;
	}
	node = cJSON_GetObjectItem(root, "ae5bin_buf_num");
	if (NULL != node) {
		cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en |= ((uint32_t)node->valueint << 16u);
		vpf_log("[hw%d][slot%d]ae5bin_buf_num=%d.\n", cfg->isp_attr.channel.hw_id,
				cfg->isp_attr.channel.slot_id, cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en >> 16u);
	} else {
		cfg->isp_attr.isp_sw_ctrl.ae5bin_stat_buf_en |= 4u << 16u;
	}
	node = cJSON_GetObjectItem(root, "ctx_buf_num");
	if (NULL != node) {
		cfg->isp_attr.isp_sw_ctrl.ctx_buf_en |= ((uint32_t)node->valueint << 16u);
		vpf_log("[hw%d][slot%d]ctx_buf_num=%d.\n", cfg->isp_attr.channel.hw_id,
				cfg->isp_attr.channel.slot_id, cfg->isp_attr.isp_sw_ctrl.ctx_buf_en >> 16u);
	} else {
		cfg->isp_attr.isp_sw_ctrl.ctx_buf_en |= 12u << 16u;
	}
	isp_cfg_info_print(cfg);
	ret = isp_info_check(cfg);
	if (ret < 0) {
		vpf_err("[hw%d][slot%d]isp cfg wrong, check pls.\n", cfg->isp_attr.channel.hw_id,
			cfg->isp_attr.channel.slot_id);
		return ret;
	}
	vpf_dbg("[hw%d][slot%d]--- isp_entity_parser_config done --- \n", cfg->isp_attr.channel.hw_id,
		cfg->isp_attr.channel.slot_id);
	return 0;
}
