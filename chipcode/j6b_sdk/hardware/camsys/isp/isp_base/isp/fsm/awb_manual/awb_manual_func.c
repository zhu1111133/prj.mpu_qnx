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
#include "acamera_isp_core_settings.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "acamera_metering_mem_config.h"
#include "bitop.h"
#include "sbuf.h"
#include "util_crc16.h"
#include "awb_statistics.h"
#include "acamera.h"
#include "isp_drv.h"
#include "acamera_frontend_config.h"
#include "acamera_aframe.h"
#include "isp_supply_driver.h"
#include "ae5bin_statistics.h"
#include "isp_frameid.h"

#ifdef ISP_STL
#include "aid_helper.h"
#endif

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_AWB_MANUAL
#else
#define CUR_MOD_NAME LOG_MODULE_AWB_MANUAL
#endif

////////////////////////////////////////////////////
// FSM function helpers

static void awb_coeffs_write(const AWB_fsm_t *p_fsm)
{
	acamera_isp_out_format_rgb2rgb_coef_b_1_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->awb_warming[0]);
	acamera_isp_out_format_rgb2rgb_coef_b_2_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->awb_warming[1]);
	acamera_isp_out_format_rgb2rgb_coef_b_3_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->awb_warming[2]);
}

static void awb_zone_weights_update(AWB_fsm_ptr_t p_fsm)
{
#ifdef ACAMERA_ISP_ZONES_AWB_WEIGHT_DEFAULT
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);

	const uint16_t horz_zones = acamera_isp_metering_awb_nodes_used_horiz_read(acamera_isp_ctx_ptr->settings.isp_base);
	const uint16_t vert_zones = acamera_isp_metering_awb_nodes_used_vert_read(acamera_isp_ctx_ptr->settings.isp_base);

	const uint16_t *ptr_awb_zone_wght_h = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AWB_ZONE_WGHT_HOR);
	const uint16_t *ptr_awb_zone_wght_v = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AWB_ZONE_WGHT_VER);

	const uint32_t awb_zone_wght_hor_len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AWB_ZONE_WGHT_HOR);
	const uint32_t awb_zone_wght_ver_len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AWB_ZONE_WGHT_VER);

	if ((horz_zones * vert_zones) > ISP_METERING_HISTOGRAM_ZONES_MAX) {
		LOG(LOG_CRIT, "[hw%d][slot%d]AWB zone weights update failed. Number of zones configured (%d * %d = %d) is out of range (%d)",
		    hw_id, slot_id, horz_zones, vert_zones, (horz_zones * vert_zones), ISP_METERING_HISTOGRAM_ZONES_MAX);
		return;
	}

	if (horz_zones > awb_zone_wght_hor_len) {
		LOG(LOG_CRIT, "[hw%d][slot%d]AWB zone weight update failed. AWB Nodes Used Horiz > awb_zone_wght_hor_len (%u > %u)",
		    hw_id, slot_id, horz_zones, awb_zone_wght_hor_len);
		return;
	}

	if (vert_zones > awb_zone_wght_ver_len) {
		LOG(LOG_CRIT, "[hw%d][slot%d]AWB zone weight update failed. AWB Nodes Used Vert > awb_zone_wght_ver_len (%u > %u)",
		    hw_id, slot_id, vert_zones, awb_zone_wght_ver_len);
		return;
	}

	// NOTE: histogram can be on CDMA or not depends on where it is located
	const uint32_t base_addr = (ISP_HISTOGRAM_POSITION_IS_BE) ? ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base : phy_addr_isp(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id);

	uint16_t x, y, hw_y = 0, hw_x = 0;
	for (y = 0; y < vert_zones; y++) {
		const uint16_t coeff_y = ptr_awb_zone_wght_v[y];

		for (x = 0; x < horz_zones; x++) {
			const uint16_t coeff_x = ptr_awb_zone_wght_h[x];

			uint8_t ae_coeff = (coeff_x * coeff_y) >> 4;

			if (ae_coeff > 1) {
				ae_coeff--;
			}

#if ACAMERA_ISP_ZONES_AWB_WEIGHT_ARRAY_DIM_1_SIZE == 1
			acamera_isp_zones_awb_weight_write(base_addr, (hw_y * vert_zones) + hw_x, ae_coeff);
#else
			acamera_isp_zones_awb_weight_write(base_addr, hw_y, hw_x, ae_coeff);
#endif
			// Convert current zone configuration to HW coordinates
			// HW array write function expects zone coordinates in 15x15 format
			if (++hw_x >= ACAMERA_ISP_ZONES_AWB_WEIGHT_ARRAY_DIM_0_SIZE) {
				hw_y++;
				hw_x = 0;
			}
		}
	}
#else
	LOG(LOG_WARNING, "[hw%][slot%d]AWB does not have zone weights", hw_id, slot_id);
#endif // ACAMERA_ISP_ZONES_AWB_WEIGHT_DEFAULT
}

////////////////////////////////////////////////////
// awb_update helper functions

// For CCM switching
static void awb_process_light_source(AWB_fsm_t *p_fsm)
{
	acamera_cmd_ccm_info ccm_info;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t low_light = 0;
	uint32_t medium_light = 0;
	uint32_t ldr_gain = 0;
	uint32_t len = 0;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_ONE_GAIN_THRESHOLD);
	ldr_gain = get_context_param(acamera_isp_ctx_ptr, STATUS_INFO_LDR_GAIN_LOG2_ID_PARAM);
	if (len > 1) {
		medium_light = (ldr_gain >= calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_ONE_GAIN_THRESHOLD)[1]) ? 1 : 0;
	}
	if (len > 0) {
		low_light = (ldr_gain >= calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CCM_ONE_GAIN_THRESHOLD)[0]) ? 1 : 0;
	}

	// update light source
	isp_ccm_light_source_update(p_fsm, medium_light);

	// Get the CCM info before use and update it
	WRAP_GENERAL_CMD(ACAMERA_FSM2ICTX_PTR(p_fsm), CMD_ID_CCM_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)&ccm_info);

	if (p_fsm->light_source_detected == p_fsm->light_source_candidate) {
		if ((p_fsm->light_source_candidate != ccm_info.light_source) ||
		    (low_light && ccm_info.light_source_ccm != AWB_LIGHT_SOURCE_UNKNOWN) ||
		    (!low_light && ccm_info.light_source_ccm == AWB_LIGHT_SOURCE_UNKNOWN)) {
			++p_fsm->detect_light_source_frames_count;
			if (p_fsm->detect_light_source_frames_count >= p_fsm->switch_light_source_detect_frames_quantity && !ccm_info.light_source_change_frames_left) {
				ccm_info.light_source_previous = ccm_info.light_source;
				ccm_info.light_source = p_fsm->light_source_candidate;
				ccm_info.light_source_ccm_previous = ccm_info.light_source_ccm;
				ccm_info.light_source_ccm = low_light ? AWB_LIGHT_SOURCE_UNKNOWN : p_fsm->light_source_candidate; // for low light set ccm = I
				ccm_info.light_source_change_frames = p_fsm->switch_light_source_change_frames_quantity;
				ccm_info.light_source_change_frames_left = p_fsm->switch_light_source_change_frames_quantity;
				WRAP_GENERAL_CMD(ACAMERA_FSM2ICTX_PTR(p_fsm), CMD_ID_CCM_INFO, CMD_DIRECTION_SET, (uint32_t *)&ccm_info, NULL);

				// These are rarer so can print wherever they are fired (i.e. not dependent on ittcount)
				LOG(LOG_DEBUG, "[hw%d][slot%d]Light source is changed", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_A)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_A", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_D40)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_D40", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_D50)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_D50", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_DARK_A)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_DARK_A", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_DARK_D40)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_DARK_D40", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				if (ccm_info.light_source == AWB_LIGHT_SOURCE_DARK_D50)
					LOG(LOG_DEBUG, "[hw%d][slot%d]AWB_LIGHT_SOURCE_DARK_D50", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
			}
		}
	} else {
		p_fsm->detect_light_source_frames_count = 0;
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]ldr gain %d, medium light %d, low_light: %d, light_source_candidate: %d, temperature_detected: %d.\n",
	    hw_id, slot_id, ldr_gain, medium_light, low_light, p_fsm->light_source_candidate, p_fsm->temperature_detected);

	p_fsm->light_source_detected = p_fsm->light_source_candidate;
}

static void awb_write_values(AWB_fsm_t *p_fsm)
{
	/* This function drives the cooling warming effect according to colour temperature.
See kruithof curve for a reference and background theory about this functionality
Tuning luts default
CALIBRATION_AWB_WARMING_LS_A = {256,256,256}; // u4.8
CALIBRATION_AWB_WARMING_LS_D50= {256,256,256};// u4.8
CALIBRATION_AWB_WARMING_LS_D75= {256,256,256};// u4.8
awb_warming_cct={7500,6000,4700,2800};// in Kelvin  // AWB_colour_preference

| blue gain
|   .                   .   .
|       .           .
|           . .  . .
|       .             .
|Red. gain                      .
|.                          .
-----|------|------|--------|-------
    70000  6000    4700     2800    CCT in kelvin
*/

	int32_t temperature = p_fsm->temperature_detected;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	// Calibration table: AWB Colour preference.
	//int16_t awb_warming_cct[4] = {7500,6000,4700,2800};
	acamera_calib_mgr_entry_t *p_calimgr = ACAMERA_FSM2CM_PTR(p_fsm);

	if (!calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_WARMING_CCT)) {
		LOG(LOG_ERR, "[hw%d][slot%d]CALIBRATION_AWB_WARMING_CCT is missing, module will not be configured correctly",
		    hw_id, slot_id);
		return;
	}
	const int16_t *awb_warming_cct = (const int16_t *)calib_mgr_u16_lut_get(p_calimgr, CALIBRATION_AWB_WARMING_CCT);

	const int16_t *awb_warming_A = (const int16_t *)calib_mgr_u16_lut_get(p_calimgr, CALIBRATION_AWB_WARMING_LS_A);
	const int16_t *awb_warming_D75 = (const int16_t *)calib_mgr_u16_lut_get(p_calimgr, CALIBRATION_AWB_WARMING_LS_D75);
	const int16_t *awb_warming_D50 = (const int16_t *)calib_mgr_u16_lut_get(p_calimgr, CALIBRATION_AWB_WARMING_LS_D50);

	int16_t m = 0;
	if (temperature >= awb_warming_cct[1]) {
		// High temp

		// RED
		m = (awb_warming_D50[0] - awb_warming_D75[0]) / ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[0] = awb_warming_D50[0] >> 8;
		} else {
			p_fsm->awb_warming[0] = (m * (temperature - awb_warming_cct[0]) + awb_warming_D75[0]) >> 8;
		}
		// GREEN
		m = (awb_warming_D50[1] - awb_warming_D75[1]) / ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[1] = awb_warming_D50[1] >> 8;
		} else {
			p_fsm->awb_warming[1] = (m * (temperature - awb_warming_cct[0]) + awb_warming_D75[1]) >> 8;
		}
		// BLUE
		m = (awb_warming_D50[2] - awb_warming_D75[2]) / ((awb_warming_cct[1] - awb_warming_cct[0]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[2] = awb_warming_D50[2] >> 8;
		} else {
			p_fsm->awb_warming[2] = (m * (temperature - awb_warming_cct[0]) + awb_warming_D75[2]) >> 8;
		}
		//        printf( "1 temp %d r %d g %d b %d\n",
		//                (int)temperature, (int)( p_fsm->awb_warming[0] ),
		//                (int)( p_fsm->awb_warming[1] ), (int)( p_fsm->awb_warming[2] ) );

	} else if (temperature <= awb_warming_cct[2]) {
		// Low temp

		// RED
		m = (awb_warming_A[0] - awb_warming_D50[0]) / ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[0] = awb_warming_D50[0] >> 8;
		} else {
			p_fsm->awb_warming[0] = (m * (temperature - awb_warming_cct[3]) + awb_warming_A[0]) >> 8;
		}
		// GREEN
		m = (awb_warming_A[1] - awb_warming_D50[1]) / ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[1] = awb_warming_D50[1] >> 8;
		} else {
			p_fsm->awb_warming[1] = (m * (temperature - awb_warming_cct[3]) + awb_warming_A[1]) >> 8;
		}
		// BLUE
		m = (awb_warming_A[2] - awb_warming_D50[2]) / ((awb_warming_cct[3] - awb_warming_cct[2]) ?: 1);
		if (m == 0) {
			p_fsm->awb_warming[2] = awb_warming_D50[2] >> 8;
		} else {
			p_fsm->awb_warming[2] = (m * (temperature - awb_warming_cct[3]) + awb_warming_A[2]) >> 8;
		}
	} else {
		// Mid temp
		p_fsm->awb_warming[0] = awb_warming_D50[0] >> 8;
		p_fsm->awb_warming[1] = awb_warming_D50[1] >> 8;
		p_fsm->awb_warming[2] = awb_warming_D50[2] >> 8;
	}
}

// Perform normalisation.
static void awb_normalise(AWB_fsm_t *p_fsm)
{
	int32_t wb[4];
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t idx = CALIBRATION_STATIC_WB;
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	const uint32_t low_temper_id = 0;
	const uint32_t med_temper_id = 1;
	const uint32_t high_temper_id = 2;

	if (p_fsm->ir_ratio_sw_flag) {
		if (p_fsm->ir_ratio_ctrl == 1u) {
			if (p_fsm->ir_ratio_out_id == low_temper_id) {
				idx = CALIBRATION_STATIC_WB_A;
			} else if (p_fsm->ir_ratio_out_id == med_temper_id) {
				idx = CALIBRATION_STATIC_WB_TL84;
			} else if (p_fsm->ir_ratio_out_id == high_temper_id) {
				idx = CALIBRATION_STATIC_WB_D50;
			}
			p_fsm->ir_ratio_in_id = p_fsm->ir_ratio_out_id;
		}
		isp_ir_remove_ratio_ctrl(p_fsm);
	}
#endif

	if (!calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), idx)) {
		LOG(LOG_ERR, "[hw%d][slot%d]CALIBRATION_STATIC_WB is missing, module will not be configured correctly",
		    hw_id, slot_id);
		return;
	}
	wb[0] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), idx)[0], 8, LOG2_GAIN_SHIFT);
	wb[1] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), idx)[1], 8, LOG2_GAIN_SHIFT);
	wb[2] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), idx)[2], 8, LOG2_GAIN_SHIFT);
	wb[3] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), idx)[3], 8, LOG2_GAIN_SHIFT);

	{
		wb[0] += log2_fixed_to_fixed(p_fsm->rg_coef, 8, LOG2_GAIN_SHIFT);
		wb[3] += log2_fixed_to_fixed(p_fsm->bg_coef, 8, LOG2_GAIN_SHIFT);
	}

	{
		int i;
		int32_t min_wb = wb[0];
		for (i = 1; i < 4; ++i) {
			int32_t _wb = wb[i];
			if (min_wb > _wb) {
				min_wb = _wb;
			}
		}

		acamera_cmd_sensor_info sensor_info;
		if (WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_SENSOR_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)&sensor_info)) {
			return;
		}

		uint8_t isp_input_bits = sensor_info.sensor_output_bits;
		int32_t diff = (isp_input_bits << LOG2_GAIN_SHIFT) - log2_fixed_to_fixed((1 << isp_input_bits) - sensor_info.black_level, 0, LOG2_GAIN_SHIFT) - min_wb;
		for (i = 0; i < 4; ++i) {
			int32_t _wb = wb[i] + diff;
			p_fsm->wb_log2[i] = _wb;
		}
	}

	LOG(LOG_INFO, "[hw%d][slot%d]awb rgain %d, bgain %d, wb[0] = %d, wb[1] = %d, wb[2] = %d, wb[3] = %d.",
	    hw_id, slot_id, p_fsm->rg_coef, p_fsm->bg_coef, wb[0], wb[1], wb[2], wb[3]);
	LOG(LOG_INFO, "[hw%d][slot%d]wb_log2[0] = %d, wb_log2[1] = %d, wb_log2[2] = %d, wb_log2[3] = %d.",
	    hw_id, slot_id, p_fsm->wb_log2[0], p_fsm->wb_log2[1], p_fsm->wb_log2[2], p_fsm->wb_log2[3]);
}

void awb_postprocess(AWB_fsm_t *p_fsm)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);

	/* For both auto mode and manual mode, we use the same variables to save the red/blue gains and CCT. */
	p_fsm->rg_coef = get_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_RED_GAIN_PARAM);
	p_fsm->bg_coef = get_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_BLUE_GAIN_PARAM);
	p_fsm->temperature_detected = get_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_CCT_PARAM);

	awb_process_light_source(p_fsm);
	awb_write_values(p_fsm);
	awb_normalise(p_fsm);
}

////////////////////////////////////////////////////
// FSM event handlers

void awb_init(AWB_fsm_t *p_fsm)
{
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	LOG(LOG_INFO, "[hw%d][slot%d]awb_init E", hw_id, slot_id);

	// Initial AWB (rg, bg) is the identity.
	p_fsm->rg_coef = 0x100;
	p_fsm->bg_coef = 0x100;

	p_fsm->wb_log2[0] = 15842;
	p_fsm->wb_log2[1] = 15842;
	p_fsm->wb_log2[2] = 15842;
	p_fsm->wb_log2[3] = 15842;

	p_fsm->light_source_threshold[0] = AWB_DLS_LIGHT_SOURCE_A_D40_BORDER;
	p_fsm->light_source_threshold[1] = AWB_DLS_LIGHT_SOURCE_D40_D50_BORDER;
	p_fsm->low_light_ccm_valid = 0;

	p_fsm->repeat_irq_mask = BIT(ACAMERA_IRQ_AWB_STATS);
	AWB_request_interrupt(p_fsm, p_fsm->repeat_irq_mask);

	// init iq ops
	p_fsm->isp_iq_ops = isp_module_iq_func_ops();

	LOG(LOG_INFO, "[hw%d][slot%d]awb_init X", hw_id, slot_id);
}

void awb_config(AWB_fsm_t *p_fsm)
{
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	// Set the default awb values
	if (MAX_AWB_ZONES < acamera_isp_metering_awb_nodes_used_horiz_read(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base) * acamera_isp_metering_awb_nodes_used_vert_read(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base)) {
		LOG(LOG_CRIT, "[hw%d][slot%d]MAX_AWB_ZONES is less than hardware reported zones", hw_id, slot_id);
	}

	// awb_warming will not be reloaded on reload_calibration because it takes calibration for D50 as a starting value.
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_WARMING_LS_D50)) {
		p_fsm->awb_warming[0] = (int32_t)calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_WARMING_LS_D50)[0];
		p_fsm->awb_warming[1] = (int32_t)calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_WARMING_LS_D50)[1];
		p_fsm->awb_warming[2] = (int32_t)calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_WARMING_LS_D50)[2];
		awb_coeffs_write(p_fsm);
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]CALIBRATION_AWB_WARMING_LS_D50 is missing, module will not be configured correctly", hw_id, slot_id);
	}
}

void awb_reload_calibration(AWB_fsm_t *p_fsm)
{
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	isp_ccm_temper_threshold_update(p_fsm);
	if ((calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP) == 0) ||
	    (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC) == 0) ||
	    (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC) == 0) ||
	    (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_ZONE_WGHT_HOR) == 0) ||
	    (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AWB_ZONE_WGHT_VER) == 0)) {
		LOG(LOG_ERR, "[hw%d][slot%d]awb calibration is not exists", hw_id, slot_id);
		return;
	}
	// Set the min/max temperatures and their gains:
	if ((calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP)[0] != 0) && (calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP) - 1] != 0) && (calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC)[0] != 0) && (calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC)[0] != 0) && (calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC) - 1] != 0) && (calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC) - 1] != 0)) {
		p_fsm->min_temp = 1000000 / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP) - 1]; // division by zero is checked
		p_fsm->max_temp = 1000000 / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_COLOR_TEMP)[0]; // division by zero is checked
		p_fsm->max_temp_rg = U16_MAX / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC)[0]; // division by zero is checked
		p_fsm->max_temp_bg = U16_MAX / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC)[0]; // division by zero is checked
		p_fsm->min_temp_rg = U16_MAX / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_RG_POS_CALC) - 1]; // division by zero is checked
		p_fsm->min_temp_bg = U16_MAX / calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC)[calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_CT_BG_POS_CALC) - 1]; // division by zero is checked
	} else {
		LOG(LOG_WARNING, "[hw%d][slot%d]AVOIDED DIVISION BY ZERO", hw_id, slot_id);
	}

	awb_zone_weights_update(p_fsm);
}

void awb_update_algo(AWB_fsm_t *p_fsm)
{
	awb_postprocess(p_fsm);
	/* There is yet no FSM waiting this event.
     * FSMs such as CCM can have algo_update state separately from hw_update.
     */
	//    fsm_raise_event( p_fsm, event_id_algo_awb_done );
}

void awb_update_hw(AWB_fsm_t *p_fsm)
{
	awb_coeffs_write(p_fsm);
}

void awb_deinit(AWB_fsm_ptr_t p_fsm)
{
	// deinit iq_isp_ops
	p_fsm->isp_iq_ops = NULL;
}

////////////////////////////////////////////////////
// Hardware Interrupt Handler
#define AWB_STATS_CRC_INDEX (AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1)

#if STATISTICS_BUFFER_DATA_LOCALLY
static uint32_t l_statistics_data[ISP_IP_MAX][AWB_STATS_SIZE + AWB_STATS_META_SIZE];
#endif /* STATISTICS_BUFFER_DATA_LOCALLY */

static uint32_t awb_get_data(const uint32_t hw_id, const uint32_t base_address, const size_t index)
{
#if STATISTICS_BUFFER_DATA_LOCALLY
	(void)base_address;
	return l_statistics_data[hw_id][index];
#else
	return system_isp_read_32(base_address +
				  ACAMERA_METERING_MEM_BASE_ADDR +
				  ISP_METERING_OFFSET_AWB +
				  (index << 2));
#endif /*STATISTICS_BUFFER_DATA_LOCALLY*/
}

static uint16_t awb_get_crc(const uint32_t hw_id, const uint32_t base_address)
{
	uint16_t crc16 = 0xffff;
	size_t i;
	for (i = 0; i < (AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1); ++i) {
		const uint32_t data = awb_get_data(hw_id, base_address, i);
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 0, 8));
	}

	return crc16;
}

static int awb_is_crc_valid(const uint32_t base_address, uint32_t hw_id, uint8_t slot_id)
{
	const uint32_t crc16 = awb_get_crc(hw_id, base_address);
	/* The last entry in in a histogram set is the crc. */
	const uint32_t crc_hw = awb_get_data(hw_id, base_address, AWB_STATS_CRC_INDEX);
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t flow_id = ISP_INVAILD_VALUE;
	int32_t ret = 0;

	if (crc16 != crc_hw) {
		p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
		if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null!\n", hw_id, slot_id, p_hw_ctx);
			return HB_FAILURE;
		}

		LOG(LOG_WARNING, "[hw%d][slot%d]sched = %d, No CRC match for awb 0x%x read, 0x%x calced, counter = %d\n",
		    hw_id, slot_id, p_hw_ctx->sched_mode, crc_hw, crc16, l_statistics_data[hw_id][AWB_STATS_CRC_INDEX - 1]);

		ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
		if ((ret != 0) || (ISP_SOC_SLOTS_MAX <= flow_id)) {
			LOG(LOG_ERR, "[hw%d][slot%d]pipeline_id = %d is invalid!\n", hw_id, slot_id, flow_id);

			return 0;
		}
#if 0
        LOG (LOG_WARNING, "(w, h)= (%d, %d), (mw, mh)= (%d, %d)\n",
            acamera_frontend_input_port_1_frame_width_read(phy_addr_isp),
            acamera_frontend_input_port_1_frame_height_read(phy_addr_isp),
            acamera_frontend_frame_stats_1_active_width_min_read(phy_addr_isp),
            acamera_frontend_frame_stats_1_active_height_min_read(phy_addr_isp));

        if((0 == crc_hw) && (0 == l_statistics_data[hw_id][AWB_STATS_CRC_INDEX-1])
            && (0 == slot_id) && (SCHED_MODE_PASS_THRU == p_isp_fw_ctx->sched_mode)
            && (1u == isp_get_cim_mipi_reset_handle(pipeline_id)))
        {
            acamera_frontend_mcfe_slot_mode_write(phy_addr_isp, slot_id, 0);
            acamera_frontend_pipeline_frontend_global_fsm_reset_write(phy_addr_isp, 1);
            wmb();

            acamera_frontend_pipeline_frontend_global_fsm_reset_write(phy_addr_isp, 0);
            acamera_frontend_mcfe_slot_mode_write(phy_addr_isp, slot_id, 6);
            wmb();

            acamera_frontend_mcfe_slot_mode_write(phy_addr_isp, slot_id, 1);
            wmb();

            LOG(LOG_WARNING, "passthru recovery\n");
        }
#endif

		return 0;
	}

	return 1;
}

static int awb_read_statistics(AWB_fsm_t *p_fsm)
{
	const uint32_t is_manual = get_context_param(p_fsm->p_fsmgr->acamera_isp_ctx_ptr, SYSTEM_MANUAL_AWB_PARAM);
	sbuf_awb_t *p_sbuf_awb_stats = NULL;
	struct sbuf_item sbuf;
	const uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_type = SBUF_TYPE_AWB;
	sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;

	if (sbuf_get_item(hw_id, slot_id, &sbuf)) {
		LOG(LOG_WARNING, "[hw%d][slot%d]Error: Failed to get sbuf, return.", hw_id, slot_id);
		return -2;
	}

	p_sbuf_awb_stats = (sbuf_awb_t *)sbuf.buf_base;
	LOG(LOG_DEBUG, "[hw%d][slot%d]Get sbuf ok, idx: %u, status: %u, addr: %pK.", hw_id, slot_id, sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base);

	// Auto white balance statistics starts at address 1856 and contains up to 225 records of 64 bits each followed
	// by five 32-bit fields:
	// - Global R/G average (fix point 4.8 format)
	// - Global B/G average (fix point 4.8 format)
	// - Total averaged pixel count
	// - Frame counter
	// - CRC16
	// Each 64 bit record contains 2 16 bit fields corresponding to average R/G, B/G (fix point 4.8 format) in the
	// zone followed by 32-bit field for averaged pixel count.
	const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;
	void *isp_virt_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.virt_isp_base;

#if STATISTICS_BUFFER_DATA_LOCALLY

	// This is a large IO operation which also blocks spinlocks accessing the
	// IO. We read all of the stats data to be able to checksum it but only some
	// of it will be used.
	system_isp_mem_read(l_statistics_data[hw_id],
			    isp_virt_base + ACAMERA_METERING_MEM_BASE_ADDR + ISP_METERING_OFFSET_AWB,
			    AWB_STATS_SIZE + AWB_STATS_META_SIZE,
			    sizeof(uint32_t));

	if (p_fsm->p_fsmgr->acamera_isp_ctx_ptr->mcbe_fusa_occured == HB_FALSE) {
		awb_put_stat(hw_id, slot_id, l_statistics_data[hw_id]);
		ae5bin_put_stat(hw_id, slot_id, isp_virt_base + ISP_AE_5BIN_ADDR_OFFSET);
	} else
		LOG(LOG_WARNING, "[hw%d][slot%d]awb statistics is drop for fusa error", hw_id, slot_id);

	if (!is_manual) {
#endif /* STATISTICS_BUFFER_DATA_LOCALLY */

		if (!awb_is_crc_valid(isp_base, hw_id, p_fsm->p_fsmgr->acamera_isp_ctx_ptr->slot_id) ||
		    (p_fsm->p_fsmgr->acamera_isp_ctx_ptr->mcbe_fusa_occured == HB_TRUE)) {
			/* No further processing. */
			/* Read done, set the buffer back for future using. */
			sbuf.buf_status = SBUF_STATUS_DATA_DONE;
			if (sbuf_set_item(hw_id, slot_id, &sbuf)) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to set sbuf, return.", hw_id, slot_id);
				return -2;
			}
			LOG(LOG_DEBUG, "[hw%d][slot%d]Error: No valid, return.", hw_id, slot_id);
			return -1;
		}

		// Process the awb hardware values.
		size_t awb_record;
		p_fsm->sum = 0;
		p_fsm->curr_AWB_ZONES = acamera_isp_metering_awb_nodes_used_horiz_read(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base) * acamera_isp_metering_awb_nodes_used_vert_read(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base);
		if (p_fsm->curr_AWB_ZONES > MAX_AWB_ZONES) {
			LOG(LOG_ERR, "[hw%d][slot%d]max awb zone is %d, but now is %d.", hw_id, slot_id, MAX_AWB_ZONES, p_fsm->curr_AWB_ZONES);
			p_fsm->curr_AWB_ZONES = MAX_AWB_ZONES;
		}
		p_sbuf_awb_stats->curr_AWB_ZONES = p_fsm->curr_AWB_ZONES;
		isp_get_stats_done_timestamps(hw_id, slot_id, &p_sbuf_awb_stats->timestamps, &p_sbuf_awb_stats->frameid);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		p_sbuf_awb_stats->ir_ratio_in_id = p_fsm->ir_ratio_in_id;
#endif

		for (awb_record = 0; awb_record < p_fsm->curr_AWB_ZONES; ++awb_record) {
			const uint32_t data = awb_get_data(hw_id, isp_base, awb_record << 1);
			// What we get from HW is G/R. It is also programmable in the latest
			// HW.AWB_STATS_MODE=0-->G/R and AWB_STATS_MODE=1-->R/G. rg_coef is
			// actually R_gain applied to R Pixels. Since we get (G * G_gain) / (R *
			// R_gain) from HW, we multiply by the gain rg_coef to negate its
			// effect.
			uint16_t irg = BF_GET(data, 0, 16);
			uint16_t ibg = BF_GET(data, 16, 16);

			irg = (irg * (p_fsm->rg_coef)) >> 8;
			ibg = (ibg * (p_fsm->bg_coef)) >> 8;

			irg = (irg == 0) ? 1 : irg;
			ibg = (ibg == 0) ? 1 : ibg;

			p_sbuf_awb_stats->stats_data[awb_record].rg = U16_MAX / irg;
			p_sbuf_awb_stats->stats_data[awb_record].bg = U16_MAX / ibg;
			p_sbuf_awb_stats->stats_data[awb_record].sum = awb_get_data(hw_id, isp_base, (awb_record << 1) + 1);
			p_fsm->sum += p_sbuf_awb_stats->stats_data[awb_record].sum;
		}
	}

	/* Read done, set the buffer back for future using. */
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;

	if (sbuf_set_item(hw_id, slot_id, &sbuf)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to set sbuf, return.", hw_id, slot_id);
		return -2;
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]Set sbuf ok, idx: %u, status: %u, addr: %pK.", hw_id, slot_id, sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base);
	return 0;
}

void AWB_fsm_process_interrupt(const AWB_fsm_t *p_fsm, uint8_t irq_event)
{
	acamera_isp_t *g_isp_ptr;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	g_isp_ptr = (acamera_isp_t *)get_g_isp_ptr(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id);
	if (HB_NULL == g_isp_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]g_isp_ptr = %pK is null pointer!\n", hw_id, slot_id, g_isp_ptr);
		return;
	}

	if (HB_TRUE != g_isp_ptr->isp_initialized) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp is not init, isp_initialized = %d!\n", hw_id, slot_id, g_isp_ptr->isp_initialized);
		return;
	}

	if (0 != osal_sema_down_interruptible(&g_isp_ptr->awb_sem)) {
		return;
	}

	switch (irq_event) {
	case ACAMERA_IRQ_AWB_STATS: {
		// Run update_algorithm in manual mode. The algorithm is still being skipped,
		// and so is the actual stats read in awb_read_statistics as well.
		// We need to avoid sbuf issues.
		const int rc = awb_read_statistics((AWB_fsm_t *)p_fsm);
		if (rc == 0) {
			fsm_raise_event(p_fsm, event_id_isphw_stats_ready_awb);
		} else {
			LOG(LOG_WARNING, "[hw%d][slot%d]read statistics is not match: %d", hw_id, slot_id, rc);
		}
	} break;
	}

	osal_sema_up(&g_isp_ptr->awb_sem);
}

////////////////////////////////////////////////////
// General router command handler

void awb_get_info(AWB_fsm_t *p_fsm, acamera_cmd_wb_info *p_info)
{
	system_memcpy(p_info->wb_log2, p_fsm->wb_log2, sizeof(p_info->wb_log2));
	p_info->temperature_detected = p_fsm->temperature_detected;
	p_info->p_high = p_fsm->p_high;
	p_info->light_source_candidate = p_fsm->light_source_candidate;
}
