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

#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_scaler_rgb_hmem_config.h"
#include "acamera_scaler_rgb_vmem_config.h"

#define RGB_SCALER_FILT_ARR_SIZE 64
typedef const uint32_t rgb_scaler_filt_lut_t[][RGB_SCALER_FILT_ARR_SIZE];

/* In order to keep accuracy as much as possible this calculation use 64 bits arithmetic.
   Finally the return value writtent to 24 bits in HW register.
   The format of register is 4.20 fixed point, consists of two parts
    1: 4-bit - integer part
    2: 20-bit - fractional part
   Floating point value is calculated by following formula:
   value = ( integer part * 2^20 + fractional part ) / 2^20
*/
#if J6_ISP_RGB_SCALER_ENABLE
static uint32_t rgb_scaler_get_ratio(uint32_t input_size, uint32_t input_start_phase, uint32_t output_size)
{
	uint64_t calc;

	calc = (output_size == 1) ? 0 : (((uint64_t)(input_size) << 20) - input_start_phase - 1) / ((uint64_t)output_size - 1);
	return (uint32_t)(calc & 0xFFFFFFFF);
}

/* The function return bank of CALIBRATION_RGB_SCALER_H/V_FILTER tables
   according to the next rules:
   1    >= scaling ratio >= 0.75  ---> bank 0
   0.75 >  scaling ratio >= 0.5   ---> bank 1
   0.5  >  scaling ratio >= 0.25  ---> bank 2
   0.25 >  scaling ratio > 0      ---> bank 3

   Invalid cases: (unexpected result)
   scaling ratio = 0
   scaling ratio > 1

    Assamption: input_size <= 1920, otherwise please use 64 bit arithmetic
*/

static uint32_t rgb_scaler_get_calibration_index(uint32_t input_size, unsigned int output_size)
{
	uint32_t ratio = ((3 * input_size) << 19) / output_size;

	if (ratio > (12 << 19)) {
		return 3;
	}
	if (ratio > (6 << 19)) {
		return 2;
	}
	if (ratio > (4 << 19)) {
		return 1;
	}
	return 0;
}
#endif

static void rgb_scaler_hw_en(rgb_scaler_fsm_ptr_t p_fsm, uint8_t enable)
{
	acamera_isp_scaler_rgb_hfilt_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, enable);
	acamera_isp_scaler_rgb_vfilt_enable_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, enable);
	acamera_isp_pipeline_bypass_scaler_rgb_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, enable ? 0 : 1);
}

/**
 *   @brief     Initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Initialise corresponding HW/SW modules to initial status.
 */
void rgb_scaler_init(rgb_scaler_fsm_ptr_t p_fsm)
{
}

/**
 *   @brief     Configure FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Configure corresponding HW/SW modules to given mode of operation with given parameters.
 */

void rgb_scaler_config(rgb_scaler_fsm_ptr_t p_fsm)
{
#if J6_ISP_RGB_SCALER_ENABLE
	uint32_t max_width, max_height, width_start_phase, height_start_phase;
	uint32_t i, h_filt_row, v_filt_row, hfilt_tincr, vfilt_tincr;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t rgb_scaler_enable = get_context_param(acamera_isp_ctx_ptr, IMAGE_RGB_SCALER_ENABLE_ID_PARAM);
	uint32_t rgb_scaler_width = get_context_param(acamera_isp_ctx_ptr, IMAGE_RGB_SCALER_WIDTH_ID_PARAM);
	uint32_t rgb_scaler_height = get_context_param(acamera_isp_ctx_ptr, IMAGE_RGB_SCALER_HEIGHT_ID_PARAM);
#if defined(ISP_HAS_RAW_SCALER_FSM)
	const uint32_t raw_scaler_en = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_ENABLE_ID_PARAM);
#endif
	rgb_scaler_filt_lut_t *p_calibration_hfilt = (rgb_scaler_filt_lut_t *)calib_mgr_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RGB_SCALER_H_FILTER);
	rgb_scaler_filt_lut_t *p_calibration_vfilt = (rgb_scaler_filt_lut_t *)calib_mgr_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RGB_SCALER_V_FILTER);

	/* In case that calibration tables size changed, RGB_SCALER_FILT_ARR_SIZE should changed accordingly */
	if (((calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RGB_SCALER_H_FILTER)) != RGB_SCALER_FILT_ARR_SIZE) ||
	    ((calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RGB_SCALER_V_FILTER)) != RGB_SCALER_FILT_ARR_SIZE)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Internal Error, wrong calibration tables size", hw_id, slot_id);
		/* Disable RGB scaler anyway */
		rgb_scaler_enable = 0;
		set_context_param(acamera_isp_ctx_ptr, IMAGE_RGB_SCALER_ENABLE_ID_PARAM, 0);
	}

	if (rgb_scaler_enable) {
		acamera_cmd_sensor_info sensor_info = { 0 };
		WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_SENSOR_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)&sensor_info);

		max_width = sensor_info.active_width;
		max_height = sensor_info.active_height;

		width_start_phase = acamera_isp_scaler_rgb_hfilt_start_phase_read(acamera_isp_ctx_ptr->settings.isp_base);
		height_start_phase = acamera_isp_scaler_rgb_vfilt_start_phase_read(acamera_isp_ctx_ptr->settings.isp_base);

#if defined(ISP_HAS_RAW_SCALER_FSM)
		if (raw_scaler_en) {
			max_width = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_WIDTH_ID_PARAM);
			max_height = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_HEIGHT_ID_PARAM);
		}
#endif
		hfilt_tincr = rgb_scaler_get_ratio(max_width, width_start_phase, rgb_scaler_width);
		vfilt_tincr = rgb_scaler_get_ratio(max_height, height_start_phase, rgb_scaler_height);

		/* Invalid configuration flag */
		if ((max_width == 0) || (max_height == 0) || /* Top values validation */
		    (rgb_scaler_height == 0) || (rgb_scaler_height > max_height) || /* Up scaling is not supported */
		    (rgb_scaler_width == 0) || (rgb_scaler_width > max_width) || /* Up scaling is not supported */
		    ((vfilt_tincr >> 20) >= 0x10) || ((hfilt_tincr >> 20) >= 0x10)) /*  Only 4 bits for scale ratio mantisa in HW */
		{
			/* Invalid configuration */
			LOG(LOG_ERR, "[hw%d][slot%d]Invalid RGB scaler configuration, rgb_scaler_height: %d, rgb_scaler_width: %d, max_height: %d, max_width: %d", hw_id, slot_id,
			    rgb_scaler_height,
			    rgb_scaler_width,
			    max_height,
			    max_width);
			rgb_scaler_enable = 0;
			set_context_param(acamera_isp_ctx_ptr, IMAGE_RGB_SCALER_ENABLE_ID_PARAM, 0);
		}
	}

	if (rgb_scaler_enable) {
		/* Select calibration bank. */
		h_filt_row = rgb_scaler_get_calibration_index(max_width, rgb_scaler_width);
		v_filt_row = rgb_scaler_get_calibration_index(max_height, rgb_scaler_height);

		/* Update HW */
		for (i = 0; i < RGB_SCALER_FILT_ARR_SIZE; i++) {
			acamera_scaler_rgb_hmem_array_data_write(acamera_isp_ctx_ptr->settings.isp_base, i, (*p_calibration_hfilt)[h_filt_row][i]);
			acamera_scaler_rgb_vmem_array_data_write(acamera_isp_ctx_ptr->settings.isp_base, i, (*p_calibration_vfilt)[v_filt_row][i]);
		}

		acamera_isp_scaler_rgb_hfilt_tincr_write(acamera_isp_ctx_ptr->settings.isp_base, hfilt_tincr);
		acamera_isp_scaler_rgb_vfilt_tincr_write(acamera_isp_ctx_ptr->settings.isp_base, vfilt_tincr);
		rgb_scaler_hw_en(p_fsm, 1);
	} else {
		rgb_scaler_hw_en(p_fsm, 0);
	}
#else
	rgb_scaler_hw_en(p_fsm, 0);
#endif
}

/**
 *   @brief     Reload FSM calibration LUTs
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Reloads corresponding calibration LUTs and updates HW.
 */
void rgb_scaler_reload_calibration(rgb_scaler_fsm_ptr_t p_fsm)
{
}

/**
 *   @brief     De-initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   De-initialise corresponding HW/SW modules to reset status and release all allocated resources.
 */
void rgb_scaler_deinit(rgb_scaler_fsm_ptr_t p_fsm)
{
}
