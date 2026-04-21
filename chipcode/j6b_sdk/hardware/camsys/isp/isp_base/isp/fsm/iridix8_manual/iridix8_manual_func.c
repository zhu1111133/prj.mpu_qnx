/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "system_stdlib.h"
#include "acamera_command_api.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "sbuf.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_IRIDIX8_MANUAL
#else
#define CUR_MOD_NAME LOG_MODULE_IRIDIX8_MANUAL
#endif

////////////////////////////////////////////////////
// FSM event handlers

void iridix_config(iridix_fsm_t *p_fsm)
{
	//get record param
	int32_t ret = 0;
	algo_register_param_t ptr;
	uint16_t i;

	ret = isp_algo_param_acquire(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id,
			p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id, &ptr);
	if ((!ret) && (ptr.iridix_p.dark_enh) &&
			(ptr.iridix_p.strength) &&
			(ptr.iridix_p.contrast)) {
		p_fsm->dark_enh = ptr.iridix_p.dark_enh;
		p_fsm->strength_target = ptr.iridix_p.strength;
		p_fsm->iridix_contrast = ptr.iridix_p.contrast;
	}

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);

	// Initialize parameters
	set_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_STRENGTH_TARGET_PARAM, (p_fsm->strength_target >> 8));
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_STRENGTH_MAXIMUM)) {
		set_context_param(acamera_isp_ctx_ptr, SYSTEM_MAXIMUM_IRIDIX_STRENGTH_PARAM, calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_STRENGTH_MAXIMUM)[0]);
	}
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_MIN_MAX_STR)) {
		set_context_param(acamera_isp_ctx_ptr, SYSTEM_MINIMUM_IRIDIX_STRENGTH_PARAM,
				  calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_MIN_MAX_STR)[0]);
	}

	// TODO: to be deleted.
	p_fsm->repeat_irq_mask = 0;
	iridix_request_interrupt(p_fsm, p_fsm->repeat_irq_mask);

	// init iridix param
	set_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_DIGITAL_GAIN_PARAM, 256);
	acamera_isp_digital_gain_iridix_gain_write(acamera_isp_ctx_ptr->settings.isp_base, 256);
	acamera_isp_iridix_dark_enh_write(acamera_isp_ctx_ptr->settings.isp_base, p_fsm->dark_enh);
	acamera_isp_iridix_collection_correction_write(acamera_isp_ctx_ptr->settings.isp_base, 256);

	const uint32_t lut_element_size = calib_mgr_lut_width(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);

	// 32 bit tables
	if (lut_element_size == 4) {
		const uint32_t *lut_data = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);
		for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY); i++) {
			acamera_isp_iridix_lut_asymmetry_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_data[i]);
		}
		// 16 bit tables
	} else if (lut_element_size == 2) {
		const uint16_t *lut_data = calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);
		for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY); i++) {
			acamera_isp_iridix_lut_asymmetry_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_data[i]);
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Unsupported CALIBRATION_IRIDIX_ASYMMETRY LUT element size: expected 4 or 2 bytes, got %d bytes", p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id, p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id, lut_element_size);
	}
}

void iridix_reload_calibration(iridix_fsm_t *p_fsm)
{
	uint16_t i;
	int32_t ret = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	algo_register_param_t algo_data;

	/* Configure the IRIDIX*/
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX8_EXTENDED_CONTROL)
			&& (!isp_calib_flag_check_clear(hw_id, slot_id, CALIBRATION_IRIDIX8_EXTENDED_CONTROL))) {
		const uint32_t *config = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX8_EXTENDED_CONTROL);
		uint32_t len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX8_EXTENDED_CONTROL);

		/* Do not change the order of this init sequence. */
		acamera_isp_iridix_filter_mux_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[0]);
		acamera_isp_iridix_svariance_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[1]);
		if ((!p_fsm->init_flag) && (config[1])) {
			p_fsm->svariance = config[1];
		}
		acamera_isp_iridix_bright_pr_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[2]);
		if ((!p_fsm->init_flag) && (config[2])) {
			p_fsm->bright_pr = config[2];
		}
		acamera_isp_iridix_contrast_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[3]);
		if (config[4] == 0) {
			acamera_isp_iridix_strength_inroi_write(acamera_isp_ctx_ptr->settings.isp_base, 258);
			acamera_isp_iridix_strength_outroi_write(acamera_isp_ctx_ptr->settings.isp_base, config[5]);
		} else {
			acamera_isp_iridix_strength_inroi_write(acamera_isp_ctx_ptr->settings.isp_base, config[4]);
			acamera_isp_iridix_strength_outroi_write(acamera_isp_ctx_ptr->settings.isp_base, config[5]);
		}

		acamera_isp_iridix_variance_intensity_write(acamera_isp_ctx_ptr->settings.isp_base, config[6]);
		acamera_isp_iridix_variance_space_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[7]);
		acamera_isp_iridix_fwd_percept_control_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[8]);
		acamera_isp_iridix_rev_percept_control_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[9]);
		acamera_isp_iridix_slope_min_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[10]);
		acamera_isp_iridix_slope_max_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[11]);
		if (len >= 13) {
			acamera_isp_iridix_ivariance_write(acamera_isp_ctx_ptr->settings.isp_base, (uint8_t)config[12]);
		}
		if (len >= 14) {
			acamera_isp_iridix_luma_th_write(acamera_isp_ctx_ptr->settings.isp_base, config[13]);
		}
		if (len >= 15) {
			acamera_isp_iridix_luma_slope_write(acamera_isp_ctx_ptr->settings.isp_base, (uint16_t)config[14]);
		}
		if (len >= 16) {
			if ((!p_fsm->init_flag) && (config[15])) {
				p_fsm->dark_enh = config[15];
			}
			acamera_isp_iridix_dark_enh_write(acamera_isp_ctx_ptr->settings.isp_base, (uint16_t)p_fsm->dark_enh);
		}
	}

	ret = isp_algo_param_acquire(hw_id, slot_id, &algo_data);
	if ((!p_fsm->init_flag) && (!ret)) {
		p_fsm->init_flag++;
		if (algo_data.iridix_p.strength) {
			acamera_isp_iridix_strength_inroi_write(acamera_isp_ctx_ptr->settings.isp_base, algo_data.iridix_p.strength >> 6);
		}
		if (algo_data.iridix_p.dark_enh) {
			acamera_isp_iridix_dark_enh_write(acamera_isp_ctx_ptr->settings.isp_base, algo_data.iridix_p.dark_enh);
		}
	}

	uint32_t dynamic_enable = 0;
	const uint32_t iridix_threshold_num = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD);

	if (iridix_threshold_num >= 3u) {
		dynamic_enable = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_THRESHOLD)[2];
	}

	if (0 == calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV1)
	    || 0 == calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY_EV2)
	    || 0 == dynamic_enable) {
		const uint32_t lut_element_size = calib_mgr_lut_width(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);

		// 32 bit tables
		if (lut_element_size == 4) {
			const uint32_t *lut_data = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);
			for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY); i++) {
				acamera_isp_iridix_lut_asymmetry_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_data[i]);
			}
		// 16 bit tables
		} else if (lut_element_size == 2) {
			const uint16_t *lut_data = calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY);
			for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_ASYMMETRY); i++) {
				acamera_isp_iridix_lut_asymmetry_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_data[i]);
			}
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]Unsupported CALIBRATION_IRIDIX_ASYMMETRY LUT element size: expected 4 or 2 bytes, got %d bytes", hw_id, slot_id, lut_element_size);
		}
	}

	// Update gtm tables
	const uint32_t *gtm_enable = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_ENABLE);
	if (!isp_calib_flag_check_clear(hw_id, slot_id, CALIBRATION_IRIDIX_GTM_ENABLE)) {
		if (calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_ENABLE) != 0u) {
			acamera_isp_iridix_gtm_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *gtm_enable);
		}
	}

	uint32_t gtm_dynamic_sw = 0;
	const uint32_t gtm_threshold_num  = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD);
	if (gtm_threshold_num >= 3u) {
		gtm_dynamic_sw = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_THRESHOLD)[2];
	}

	if (0 == calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV1)
	    || 0 == calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y_EV2)
	    || 0 == gtm_dynamic_sw) {
		const uint32_t *lut_gtm_x = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_X);
		const uint32_t *lut_gtm_y = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y);
		if (!isp_calib_flag_check_clear(hw_id, slot_id, CALIBRATION_IRIDIX_GTM_LUT_X)) {
			for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_X); i++) {
				acamera_isp_iridix_lut_globaltm_x_lut_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_gtm_x[i]);
			}
		}

		if (!isp_calib_flag_check_clear(hw_id, slot_id, CALIBRATION_IRIDIX_GTM_LUT_Y)) {
			for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_GTM_LUT_Y); i++) {
				acamera_isp_iridix_lut_globaltm_y_lut_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_gtm_y[i]);
			}
		}
	}

	// Get Iridix global digital gain mode
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AE_CONTROL)) {
		p_fsm->iridix_gdg_mode = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AE_CONTROL)[7];
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]CALIBRATION_AE_CONTROL is missing, module will not be configured correctly", hw_id, slot_id);
	}

	// update min/max
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_STRENGTH_MAXIMUM)) {
		set_context_param(acamera_isp_ctx_ptr, SYSTEM_MAXIMUM_IRIDIX_STRENGTH_PARAM,
				  calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_STRENGTH_MAXIMUM)[0]);
	}
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_MIN_MAX_STR)) {
		set_context_param(acamera_isp_ctx_ptr, SYSTEM_MINIMUM_IRIDIX_STRENGTH_PARAM,
				  calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_MIN_MAX_STR)[0]);
	}
}

/* This function just gets an empty sbuf and sets its status to done,
 * so that it keeps the sbuf status to loop correctly.
 */
void iridix_update_algo(iridix_fsm_t *p_fsm)
{
	struct sbuf_item sbuf;

	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_type = SBUF_TYPE_IRIDIX;
	sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;

	if (sbuf_get_item(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id, slot_id, &sbuf)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to get iridix sbuf, return.", hw_id, slot_id);
		return;
	}

	sbuf_iridix_t *p_sbuf_iridix = (sbuf_iridix_t *)sbuf.buf_base;
	(void)p_sbuf_iridix->digital_gain; //Ignore digital gain, currently unused.

	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	if (sbuf_set_item(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id, slot_id, &sbuf)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to set sbuf, return.", hw_id, slot_id);
	}
}

void iridix_update_hw(iridix_fsm_t *p_fsm)
{
	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	const uint16_t iridix_digital_gain = get_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_DIGITAL_GAIN_PARAM);
	const int32_t iridix_digital_gain_diff = (int32_t)((iridix_digital_gain << 8) / p_fsm->iridix_digital_gain_prev);
	const uint16_t str_min = (uint16_t)get_context_param(acamera_isp_ctx_ptr, SYSTEM_MINIMUM_IRIDIX_STRENGTH_PARAM) << 8;
	const uint16_t str_max = (uint16_t)get_context_param(acamera_isp_ctx_ptr, SYSTEM_MAXIMUM_IRIDIX_STRENGTH_PARAM) << 8;

	// Manual mode operation.
	iridix_update_algo(p_fsm);

	if (get_context_param(acamera_isp_ctx_ptr, ISP_MODULES_MANUAL_IRIDIX_PARAM)) {
		/* In manual mode we overwrite the values passed via sbuf with values from the API*/
		p_fsm->strength_target = get_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_STRENGTH_TARGET_PARAM) << 8;
	}

	/* Limit the value */
	p_fsm->strength_target = MAX(p_fsm->strength_target, str_min);
	p_fsm->strength_target = MIN(p_fsm->strength_target, str_max);

	/* We write back the value to the API to reflect our changes. */
	set_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_STRENGTH_TARGET_PARAM, p_fsm->strength_target >> 8);
	override_context_param(acamera_isp_ctx_ptr, STATUS_INFO_AWB_MIX_LIGHT_CONTRAST_PARAM, p_fsm->iridix_contrast);

	{
		// Update Iridix digital gain only if it is not controlled by AE
        if ( ( p_fsm->iridix_gdg_mode != 2U ) && ( p_fsm->iridix_gdg_mode != 3U ) ) {
			acamera_isp_digital_gain_iridix_gain_write(acamera_isp_ctx_ptr->settings.isp_base, iridix_digital_gain);
		}

		exposure_set_t exp_set_fr_next;
		exposure_set_t exp_set_fr_prev;
		int32_t frame_next = 0, frame_prev = 1;

		WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_FRAME_EXPOSURE_SET, CMD_DIRECTION_GET, (const uint32_t *)&frame_next, (uint32_t *)&exp_set_fr_next);
		WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_FRAME_EXPOSURE_SET, CMD_DIRECTION_GET, (const uint32_t *)&frame_prev, (uint32_t *)&exp_set_fr_prev);

		uint8_t diff_status = 0;
		int32_t diff = 0;
		if (calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_AVG_COEF) >= 2) {
			diff_status = calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_IRIDIX_AVG_COEF)[1];
		}

		if (!diff_status) {
			diff = math_exp2(exp_set_fr_prev.info.exposure_log2 - exp_set_fr_next.info.exposure_log2, LOG2_GAIN_SHIFT, 8);
		} else {
			diff = math_exp2(exp_set_fr_next.info.exposure_log2 - exp_set_fr_prev.info.exposure_log2, LOG2_GAIN_SHIFT, 8);
		}

		LOG(LOG_DEBUG, "[hw%d][slot%d]prev exposure_log2 %d, next exposure_log2 %d, diff1 %d.", hw_id, slot_id, exp_set_fr_prev.info.exposure_log2,
		    exp_set_fr_next.info.exposure_log2, diff);
		diff = (diff * iridix_digital_gain_diff) >> 8;
		LOG(LOG_DEBUG, "[hw%d][slot%d]now iridix gain %d, prev iridix gain %d, diff2 %d.", hw_id, slot_id, iridix_digital_gain,
		    p_fsm->iridix_digital_gain_prev, diff);

		if (diff < 0)
			diff = 256;
		if (diff >= (1 << ACAMERA_ISP_IRIDIX_COLLECTION_CORRECTION_DATASIZE))
			diff = (1 << ACAMERA_ISP_IRIDIX_COLLECTION_CORRECTION_DATASIZE);

		if (!get_context_param(acamera_isp_ctx_ptr, ISP_MODULES_MANUAL_IRIDIX_PARAM)) {
			acamera_isp_iridix_collection_correction_write(acamera_isp_ctx_ptr->settings.isp_base, diff);
		}

		uint16_t iridix_strength = p_fsm->strength_target;

		if (!get_context_param(acamera_isp_ctx_ptr, ISP_MODULES_MANUAL_IRIDIX_PARAM)) {
			acamera_isp_iridix_strength_inroi_write(acamera_isp_ctx_ptr->settings.isp_base, iridix_strength >> 6);
			acamera_isp_iridix_dark_enh_write(acamera_isp_ctx_ptr->settings.isp_base, p_fsm->dark_enh);
			acamera_isp_iridix_slope_max_write(acamera_isp_ctx_ptr->settings.isp_base, MIN(p_fsm->dark_enh, 255));
		}

		// bright_pr & svariance
		if (!get_context_param(acamera_isp_ctx_ptr, ISP_MODULES_MANUAL_IRIDIX_PARAM)) {
			if (p_fsm->iridix_ctrl_flag & (1 << BRIGHT_PR_FLAG)) {
				acamera_isp_iridix_bright_pr_write(acamera_isp_ctx_ptr->settings.isp_base, p_fsm->bright_pr);
			}

			if (p_fsm->iridix_ctrl_flag & (1 << SVARIANCE_FLAG)) {
				acamera_isp_iridix_svariance_write(acamera_isp_ctx_ptr->settings.isp_base, p_fsm->svariance);
			}
			// update iridix white level
			if (p_fsm->iridix_ctrl_flag & (1 << IRIDIX_WHITE_LEVEL_FLAG)) {
				acamera_isp_iridix_white_level_write(acamera_isp_ctx_ptr->settings.isp_base, p_fsm->iridix_reserved[0]);
			}
			// ivariance/lum-slope/luma-offset
			isp_module_iridix_param_calib(p_fsm);
		}
		p_fsm->iridix_digital_gain_prev = iridix_digital_gain;
		LOG(LOG_INFO, "[hw%d][slot%d]iridix strength %d, dark_enh %d, bright_pr %d, svariance %d.",
				hw_id, slot_id, iridix_strength >> 6, p_fsm->dark_enh, p_fsm->bright_pr, p_fsm->svariance);
	}
}

////////////////////////////////////////////////////
// FSM interrupt handler

// TODO: To be deleted
void iridix_fsm_process_interrupt(iridix_fsm_const_ptr_t p_fsm, uint8_t irq_event)
{
}
