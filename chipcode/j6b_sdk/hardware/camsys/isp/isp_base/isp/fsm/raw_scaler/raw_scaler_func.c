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

#include "acamera_command_api.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "acamera_scaler_raw_mem_config.h"

#define RAW_SCALER_ARR_SIZE 2048

/*
The diff between height and width ratio should be
less then 0.2% wich equal to 2000.
calculation: 2000 *100 / raw_scaler_get_ratio(1,1) ~ 0.2
*/
#define RAW_SCALER_MAX_VALID_GAP 2000

typedef const uint32_t raw_scaler_lut_t[][RAW_SCALER_ARR_SIZE];

/* This function called from general router via CMD_ID_RAW_SCALER_RATIO command */
void raw_scaler_get_general_invert_ratio(const raw_scaler_fsm_ptr_t p_fsm, uint32_t *invert_ratio)
{
	if (invert_ratio) {
		*invert_ratio = p_fsm->invert_ratio;
	}
}

/**
 *   @brief     Height/width scaling ratio calculation
 *
 *   @param     input   Sensor height or width
 *   @param     output  RAW scaler requested height or width value
 *   @return    scaling Ratio for height or for width (according to the inputs)
 *   @warning
 *   @details   The function calculate height/width scaling ratio.
 *              The registers that stores those values are 24 bits,
 *              4 bits integer and 20 bits fractional part.
 *              we use 64 bits arithmetic inorder to keep accuracy.
 */
#if J6_ISP_RAW_SCALER_ENABLE
static uint32_t raw_scaler_get_ratio(uint32_t input_size, uint32_t output_size)
{
	uint64_t calc;

	calc = output_size ? (((uint64_t)input_size) << 20) / (uint64_t)output_size : 0;
	return (uint32_t)(calc & 0xFFFFFFFF);
}

/* Calc invert scaling ratio in 4.20 format */
static uint32_t raw_scaler_get_invert_ratio(uint32_t input_size, uint32_t output_size)
{
	/* Switch between input and output to get invert value */
	return raw_scaler_get_ratio(output_size, input_size);
}
#endif

/**
 *   @brief     Initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Initialise corresponding HW/SW modules to initial status
 */
void raw_scaler_init(raw_scaler_fsm_ptr_t p_fsm)
{
#if J6_ISP_RAW_SCALER_ENABLE
#else
	acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
#endif
}

/**
 *   @brief     Configure FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Configure corresponding HW/SW modules to given mode of operation with given parameters.
 */

void raw_scaler_config(raw_scaler_fsm_ptr_t p_fsm)
{
#if J6_ISP_RAW_SCALER_ENABLE
	uint32_t i, gap;
	uint8_t invalid_config;
	uint32_t calibration_row = 0, inc_h = 0, inc_v = 0;
	acamera_cmd_sensor_info sensor_info;

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t raw_scaler_enable = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_ENABLE_ID_PARAM);
	uint32_t raw_scaler_width = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_WIDTH_ID_PARAM);
	uint32_t raw_scaler_height = get_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_HEIGHT_ID_PARAM);

	raw_scaler_lut_t *p_calibration_scaler = (raw_scaler_lut_t *)calib_mgr_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RAW_SCALER);

	/* In case that calibration size changed, RAW_SCALER_ARR_SIZE should canged accordingly */
	if ((calib_mgr_lut_cols(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_RAW_SCALER)) != RAW_SCALER_ARR_SIZE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Internal Error, wrong calibration tables size", hw_id, slot_id);
		raw_scaler_enable = 0;
		set_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_ENABLE_ID_PARAM, 0);
	}

	/* Invert ratio value will override in case that RAW scaler enabled and set to scaler mode */
	/* Invert_ratio set to 1.0 (in 4.20 format) if raw scaler is not enabled */
	p_fsm->invert_ratio = raw_scaler_get_invert_ratio(1, 1);

	if (raw_scaler_enable) {
		invalid_config = 1; /* Initial value */

		if (raw_scaler_width && raw_scaler_height) {
			WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_SENSOR_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)&sensor_info);
			invalid_config = (sensor_info.active_width < raw_scaler_width) || (sensor_info.active_height < raw_scaler_height);

			/* Scaler mode */
			inc_h = raw_scaler_get_ratio(sensor_info.active_width, raw_scaler_width);
			inc_v = raw_scaler_get_ratio(sensor_info.active_height, raw_scaler_height);
			gap = (inc_h > inc_v) ? (inc_h - inc_v) : (inc_v - inc_h);
			/*
                Validate parameters:
                    1. H and W scaling ratio must be the same
                    2. There are only 4 bits for scale ratio mantisa, so inc_v, inc_h  should be less then 16.
            */
			invalid_config |= (gap > RAW_SCALER_MAX_VALID_GAP) ||
					  ((inc_v >> 20) >= 0x10) ||
					  ((inc_h >> 20) >= 0x10);

			/* If scaling ratio > 0.85 select calibration table 0, otherwise select table 1 */
			calibration_row = inc_h > raw_scaler_get_ratio(100, 85) ? 0 : 1;
		}

		if (invalid_config) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d]Invalid raw scaler configuration:\
                \nraw_scaler_width =%d,\
                \nraw_scaler_height = %d,\
                \ninc_v = %d,\
                \ninc_h = %d,\
                \ncalibration_row = %d",
			    hw_id, slot_id,
			    raw_scaler_width,
			    raw_scaler_height,
			    inc_v,
			    inc_h,
			    calibration_row);
			raw_scaler_enable = 0;
			set_context_param(acamera_isp_ctx_ptr, IMAGE_RAW_SCALER_ENABLE_ID_PARAM, 0);
		} else {
			p_fsm->invert_ratio = raw_scaler_get_invert_ratio(sensor_info.active_width, raw_scaler_width);
		}
	}

	/* -----------------------------------------------------------------------------------*/
	/* ---------------------------------- Update HW  -------------------------------------*/
	/* -----------------------------------------------------------------------------------*/
	if (raw_scaler_enable) {
		for (i = 0; i < RAW_SCALER_ARR_SIZE; i++) {
			acamera_scaler_raw_mem_array_data_write(acamera_isp_ctx_ptr->settings.isp_base, i, (*p_calibration_scaler)[calibration_row][i]);
		}
		acamera_isp_scaler_raw_output_width_write(acamera_isp_ctx_ptr->settings.isp_base, raw_scaler_width);
		acamera_isp_scaler_raw_output_height_write(acamera_isp_ctx_ptr->settings.isp_base, raw_scaler_height);
		acamera_isp_scaler_raw_increment_h_write(acamera_isp_ctx_ptr->settings.isp_base, inc_h);
		acamera_isp_scaler_raw_increment_v_write(acamera_isp_ctx_ptr->settings.isp_base, inc_v);
		acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0);
	} else {
		acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
	}
#else
	acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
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
void raw_scaler_reload_calibration(raw_scaler_fsm_ptr_t p_fsm)
{
#if J6_ISP_RAW_SCALER_ENABLE
#else
	acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
#endif
}

/**
 *   @brief     De-initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   De-initialise corresponding HW/SW modules to reset status and release all allocated resources.
 */
void raw_scaler_deinit(raw_scaler_fsm_ptr_t p_fsm)
{
	acamera_isp_pipeline_bypass_scaler_raw_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
}
