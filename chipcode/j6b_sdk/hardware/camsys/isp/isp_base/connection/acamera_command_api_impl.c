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

#include "acamera_command_api_impl.h"
#include "system_types.h"
#include "acamera.h"
#include "acamera_calib_mgr.h"
#include "acamera_command_api.h"
#include "acamera_fsmgr_general_router.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "module_ctrl.h"
#include "isp_drv.h"

#if FW_HAS_CONTROL_CHANNEL
#include "acamera_ctrl_channel.h"
#endif

#define D1E6 1000000
extern void *get_ctx_ptr_by_id(uint32_t hw_id, uint32_t slot_id);

// ------------------------------------------------------------------------------ //
//		TSYSTEM
// ------------------------------------------------------------------------------ //
#ifdef SYSTEM_LOGGER_LEVEL
uint8_t system_logger_level(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	/** @bug       calling LOG a lot from here will cause kernel panic. Unsure
     *             why. */

	switch (direction) {
	case COMMAND_SET:
		*ret_value = value;
		alog_set_level((alog_level_t)(value));
		return SUCCESS;
	case COMMAND_GET:
		*ret_value = (uint32_t)alog_get_level();
		return SUCCESS;
	default:
		return NOT_IMPLEMENTED;
	}
}
#endif

#ifdef SYSTEM_LOGGER_MASK
uint8_t system_logger_mask(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	switch (direction) {
	case COMMAND_SET:
		*ret_value = value;
		alog_set_mask((alog_mask_t)value);
		return SUCCESS;
	case COMMAND_GET:
		*ret_value = (uint32_t)alog_get_mask();
		return SUCCESS;
	default:
		return NOT_IMPLEMENTED;
	}
}
#endif

#ifdef CONTEXT_STATE
uint8_t system_context_state(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		uint32_t current_state = get_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM);

		uint8_t is_transition_allowed = 0;

		// If current and target state are different then
		// check if state transition is allowed. This should be aligned with actual FSM transition scheme
		if (current_state != value) {
			switch (current_state) {
			case CTX_STATE_INIT:
				if (value == CTX_STATE_CONFIG) {
					acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_config);
					is_transition_allowed = 1;
				}
				break;

			case CTX_STATE_CONFIG:
				if (value == CTX_STATE_START) {
					acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_start);
					is_transition_allowed = 1;
				}
				break;

			case CTX_STATE_START:
				if (value == CTX_STATE_STOP) {
					acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_stop);
					is_transition_allowed = 1;
				}
				break;

			case CTX_STATE_STOP:
				if (value == CTX_STATE_CONFIG) {
					acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_config);
					is_transition_allowed = 1;
				} else if (value == CTX_STATE_DEINIT) {
					acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_deinit);
					is_transition_allowed = 1;
				}
				break;

			default:
				break;
			}
		} else {
			is_transition_allowed = 1;
		}

		if (!is_transition_allowed) {
			return FAIL;
		}

		// No ret_value update is required here
		// as actual context state will be updated
		// upon handling an event
	}

	return SUCCESS;
}
#endif

#ifdef V4L2_INTERFACE_MODE
uint8_t v4l2_interface_mode(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	switch (direction) {
	case COMMAND_SET:
#if V4L2_INTERFACE_BUILD
		// V4L2 interface enabled, allow parameter value change
		*ret_value = value;
		return SUCCESS;
#else
		// V4L2 interface is not enabled, keep original parameter value and report error
		return NOT_PERMITTED;
#endif
	case COMMAND_GET:
		// No special actions are needed on parameter value
		return SUCCESS;
	default:
		return NOT_IMPLEMENTED;
	}
}
#endif

#ifdef M2M_PROCESS_REQUEST
uint8_t m2m_process_request(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	switch (direction) {
	case COMMAND_SET:
		if ((value != 0) && (get_context_param(acamera_isp_ctx_ptr, MCFE_USECASE_PARAM) == M2M)) {
#if defined(ISP_HAS_MCFE_FSM)
			acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_isphw_frame_end_fe);
#endif
			*ret_value = value;
		} else {
			*ret_value = 0;
		}

		return SUCCESS;

	case COMMAND_GET:
		// No special actions are needed on parameter value
		return SUCCESS;
	default:
		return NOT_IMPLEMENTED;
	}
}
#endif

// ------------------------------------------------------------------------------ //
//		TSENSOR
// ------------------------------------------------------------------------------ //
#ifdef SENSOR_INFO_PRESET
uint8_t sensor_info_preset(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		acamera_cmd_sensor_preset_info_t p_sensor_preset_info;

		if (general_handle_cmd(acamera_isp_ctx_ptr, CMD_ID_SENSOR_PRESET_INFO, CMD_DIRECTION_GET, &value,
				       &p_sensor_preset_info)) {
			return FAIL;
		}

		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_WDR_MODE_PARAM, p_sensor_preset_info.wdr_mode);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_EXPOSURES_PARAM,
				       p_sensor_preset_info.exposures);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_WIDTH_PARAM, p_sensor_preset_info.width);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_HEIGHT_PARAM, p_sensor_preset_info.height);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_FPS_PARAM, p_sensor_preset_info.fps);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_CHANNELS_PARAM,
				       p_sensor_preset_info.num_channels);
		override_context_param(acamera_isp_ctx_ptr, SENSOR_INFO_DATA_WIDTH_PARAM,
				       p_sensor_preset_info.data_width);

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MINIMUM_IRIDIX_STRENGTH_PARAM
uint8_t system_minimum_iridix_strength_param(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		uint8_t *param = (uint8_t *)calib_mgr_u8_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								 CALIBRATION_IRIDIX_MIN_MAX_STR);

		if (param) {
			param[0] = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MAXIMUM_IRIDIX_STRENGTH_PARAM
uint8_t system_maximum_iridix_strength_param(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		uint8_t *param = (uint8_t *)calib_mgr_u8_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								 CALIBRATION_IRIDIX_STRENGTH_MAXIMUM);

		if (param) {
			param[0] = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

// ------------------------------------------------------------------------------ //
//		TSYSTEM
// ------------------------------------------------------------------------------ //
#ifdef SYSTEM_ANTIFLICKER_ENABLE_PARAM
uint8_t system_antificker_enable_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->antiflicker_enable = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_ANTI_FLICKER_FREQUENCY_PARAM
uint8_t system_anti_flicker_frequency_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->anti_flicker_frequency = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_INTEGRATION_TIME_PARAM
uint8_t system_manual_integration_time_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_integration_time = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_SENSOR_ANALOG_GAIN_PARAM
uint8_t system_manual_sensor_analog_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_sensor_analog_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_SENSOR_DIGITAL_GAIN_PARAM
uint8_t system_manual_sensor_digital_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_sensor_digital_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_ISP_DIGITAL_GAIN_PARAM
uint8_t system_manual_isp_digital_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_isp_digital_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_MAX_INTEGRATION_TIME_PARAM
uint8_t system_manual_max_integration_time(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_max_integration_time = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MANUAL_EXPOSURE_RATIO_PARAM
uint8_t system_manual_exposure_ratio(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->manual_exposure_ratio = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MAX_INTEGRATION_TIME_PARAM
uint8_t system_max_integration_time(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->max_integration_time = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_ISP_DIGITAL_GAIN_PARAM
uint8_t system_isp_digital_gain_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t p_ictx = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param =
			(cmos_control_param_t *)calib_mgr_u32_lut_get(p_ictx->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->isp_digital_gain = value;
		} else {
			return FAIL;
		}
		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_INTEGRATION_TIME_PARAM
uint8_t system_integration_time_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t p_ictx = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param =
			(cmos_control_param_t *)calib_mgr_u32_lut_get(p_ictx->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->integration_time = value;
		} else {
			return FAIL;
		}
		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_FREEZE_FIRMWARE_PARAM
uint8_t system_fireware_status_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	int32_t ret = 0;
	acamera_isp_ctx_ptr_t p_ictx = instance;
	uint32_t flow_id = 0;
	struct sensor_iq_ops_s *iq_ops = (isp_module_iq_func_ops())->cops;

	ret = isp_get_isp_flow_id(p_ictx->hw_id, p_ictx->slot_id, &flow_id);
	if ((direction == COMMAND_SET) && (iq_ops != NULL) && (ret == 0)) {
		ret = iq_ops->p_sensor_iq_set_fireware_status(flow_id, value);
		if (ret) {
			return FAIL;
		}
		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_SENSOR_ANALOG_GAIN_PARAM
uint8_t system_sensor_analog_gain_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t p_ictx = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param =
			(cmos_control_param_t *)calib_mgr_u32_lut_get(p_ictx->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->sensor_analog_gain = value;
		} else {
			return FAIL;
		}
		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_SENSOR_DIGITAL_GAIN_PARAM
uint8_t system_sensor_digital_gain_control(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t p_ictx = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param =
			(cmos_control_param_t *)calib_mgr_u32_lut_get(p_ictx->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->sensor_digital_gain = value;
		} else {
			return FAIL;
		}
		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MIN_INTEGRATION_TIME_PARAM
uint8_t system_min_integration_time(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;
	uint32_t lut_len = 0;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);
		lut_len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);
		if (lut_len >= SENSOR_MIN_LINE_CTRL_NUM) {
			if (param) {
				param->min_integration_time = value;
			} else {
				return FAIL;
			}
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_AWB_RED_GAIN_ACTUAL_PARAM
uint8_t system_awb_red_gain_actual(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;
	int32_t sensor_wb_log2 = 0;
	uint32_t rgain = 0;
	uint8_t u8ret = SUCCESS;
	int32_t wb[4];

	if (!calib_mgr_lut_exists(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_STATIC_WB)) {
		LOG(LOG_ERR, "CALIBRATION_STATIC_WB is missing, module will not be configured correctly");
		return FAIL;
	}
	if (direction == COMMAND_SET) {
		uint32_t temp_t = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_STATIC_WB)[0];
		uint32_t round_up_t =
			(((temp_t % 256) == 0) || (temp_t < 129)) ? 0 : ((temp_t / 256) > 0 ? (temp_t / 256) : 1);

		wb[0] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[0],
					    8, LOG2_GAIN_SHIFT);
		wb[1] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[1],
					    8, LOG2_GAIN_SHIFT);

		sensor_wb_log2 = log2_fixed_to_fixed((value + round_up_t), 8, LOG2_GAIN_SHIFT);
		sensor_wb_log2 = sensor_wb_log2 - wb[0] + wb[1];

		const uint32_t gain = math_exp2(sensor_wb_log2, LOG2_GAIN_SHIFT, 8);
		rgain = gain > 0xFFF ? 0xFFF : gain;

		u8ret = acamera_command(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, TSYSTEM,
					SYSTEM_AWB_RED_GAIN, rgain, COMMAND_SET, ret_value);
	} else {
		u8ret = acamera_command(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, TSYSTEM,
					SYSTEM_AWB_RED_GAIN, value, COMMAND_GET, &rgain);

		wb[0] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[0],
					    8, LOG2_GAIN_SHIFT);
		wb[1] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[1],
					    8, LOG2_GAIN_SHIFT);

		sensor_wb_log2 = log2_fixed_to_fixed(rgain, 8, LOG2_GAIN_SHIFT);
		sensor_wb_log2 = sensor_wb_log2 + wb[0] - wb[1];

		const uint32_t gain = math_exp2(sensor_wb_log2, LOG2_GAIN_SHIFT, 8);
		rgain = gain > 0xFFF ? 0xFFF : gain;

		*ret_value = rgain;
	}

	return u8ret;
}
#endif

#ifdef SYSTEM_AWB_BLUE_GAIN_ACTUAL_PARAM
uint8_t system_awb_blue_gain_actual(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;
	int32_t sensor_wb_log2 = 0;
	uint32_t bgain = 0;
	uint8_t u8ret = SUCCESS;
	int32_t wb[4];

	if (!calib_mgr_lut_exists(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_STATIC_WB)) {
		LOG(LOG_ERR, "CALIBRATION_STATIC_WB is missing, module will not be configured correctly");
		return FAIL;
	}
	if (direction == COMMAND_SET) {
		uint32_t temp_t = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_STATIC_WB)[3];
		uint32_t round_up_t =
			(((temp_t % 256) == 0) || (temp_t < 129)) ? 0 : ((temp_t / 256) > 0 ? (temp_t / 256) : 1);

		wb[2] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[2],
					    8, LOG2_GAIN_SHIFT);
		wb[3] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[3],
					    8, LOG2_GAIN_SHIFT);

		sensor_wb_log2 = log2_fixed_to_fixed((value + round_up_t), 8, LOG2_GAIN_SHIFT);
		sensor_wb_log2 = sensor_wb_log2 - wb[3] + wb[2];

		const uint32_t gain = math_exp2(sensor_wb_log2, LOG2_GAIN_SHIFT, 8);
		bgain = gain > 0xFFF ? 0xFFF : gain;

		u8ret = acamera_command(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, TSYSTEM,
					SYSTEM_AWB_BLUE_GAIN, bgain, COMMAND_SET, ret_value);
	} else {
		u8ret = acamera_command(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, TSYSTEM,
					SYSTEM_AWB_BLUE_GAIN, value, COMMAND_GET, &bgain);

		wb[2] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[2],
					    8, LOG2_GAIN_SHIFT);
		wb[3] = log2_fixed_to_fixed(calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
								  CALIBRATION_STATIC_WB)[3],
					    8, LOG2_GAIN_SHIFT);

		sensor_wb_log2 = log2_fixed_to_fixed(bgain, 8, LOG2_GAIN_SHIFT);
		sensor_wb_log2 = sensor_wb_log2 + wb[3] - wb[2];

		const uint32_t gain = math_exp2(sensor_wb_log2, LOG2_GAIN_SHIFT, 8);
		bgain = gain > 0xFFF ? 0xFFF : gain;

		*ret_value = bgain;
	}

	return u8ret;
}
#endif

#ifdef SYSTEM_MAX_SENSOR_ANALOG_GAIN_PARAM
uint8_t system_max_sensor_analog_gain(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->max_sensor_analog_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MAX_SENSOR_DIGITAL_GAIN_PARAM
uint8_t system_max_sensor_digital_gain(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->max_sensor_digital_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MAX_ISP_DIGITAL_GAIN_PARAM
uint8_t system_max_isp_digital_gain(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->max_isp_digital_gain = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef SYSTEM_MAX_EXPOSURE_RATIO_PARAM
uint8_t system_max_exposure_ratio(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(
			acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);

		if (param) {
			param->max_exposure_ratio = value;
		} else {
			return FAIL;
		}

		*ret_value = value;
	}

	return SUCCESS;
}
#endif

#ifdef AE_EXPOSURE_PARAM
uint8_t system_ae_exposure(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
#ifdef ISP_HAS_CMOS_FSM
	uint64_t large_store;
	uint32_t store;
	uint32_t lines_per_second = 1;
	uint32_t integration_time;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	lines_per_second = get_context_param(acamera_isp_ctx_ptr, MSENSOR_LINES_PER_SECOND_PARAM);
	if (lines_per_second == 0u) {
		lines_per_second = 1;
	}
	//cmos_control_param_t *param = (cmos_control_param_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CMOS_CONTROL);
	integration_time = get_context_param(acamera_isp_ctx_ptr, SYSTEM_INTEGRATION_TIME_PARAM);

	if (direction == COMMAND_SET) {
		large_store = value;
		large_store *= lines_per_second;
		store = (uint32_t)div64_u64(large_store, D1E6);

		if (large_store > ((uint64_t)D1E6) * 0xFFFFFFFF) {
			return NOT_SUPPORTED;
		} else {
			integration_time = store;
			set_context_param(acamera_isp_ctx_ptr, SYSTEM_INTEGRATION_TIME_PARAM, integration_time);
			return SUCCESS;
		}

	} else if (direction == COMMAND_GET) {
		large_store = ((uint64_t)D1E6) * integration_time;
		*ret_value = div64_u64(large_store, lines_per_second); // division by zero is checked
		return SUCCESS;
	} else {
		return NOT_SUPPORTED;
	}
#else
	return NOT_SUPPORTED;
#endif
}
#endif

#ifdef SYSTEM_LUX_ID
uint8_t system_lux_info(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	uint32_t cur_exposure_log2 = 0;
	uint32_t lux = 0;
	uint32_t _i = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	uint32_t *evtolux_ev_lut =
		(uint32_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_EVTOLUX_EV_LUT);
	uint32_t evtolux_ev_lut_len =
		calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_EVTOLUX_EV_LUT);
	uint32_t *evtolux_lux_lut =
		(uint32_t *)calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_EVTOLUX_LUX_LUT);
	uint32_t evtolux_lux_lut_len =
		calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_EVTOLUX_LUX_LUT);

	cur_exposure_log2 = get_context_param(acamera_isp_ctx_ptr, STATUS_INFO_EXPOSURE_LOG2_ID_PARAM);

	if ((evtolux_ev_lut_len < 1) || (evtolux_lux_lut_len < 1) || (evtolux_ev_lut_len != evtolux_lux_lut_len)) {
		*ret_value = 0;
		return NOT_SUPPORTED;
	}

	if (direction == COMMAND_GET) {
		if (cur_exposure_log2 < evtolux_ev_lut[0]) {
			lux = evtolux_lux_lut[0];
		} else if (cur_exposure_log2 >= evtolux_ev_lut[evtolux_ev_lut_len - 1]) {
			lux = evtolux_lux_lut[evtolux_lux_lut_len - 1];
		} else {
			for (_i = 1; _i < evtolux_ev_lut_len; _i++) {
				if (cur_exposure_log2 < evtolux_ev_lut[_i])
					break;
			}
			//return y0-(-y1+y0)*(U16_MAX-x*x0)/(x*(x1-x0));
			if (evtolux_ev_lut[_i] == evtolux_ev_lut[_i - 1]) {
				lux = evtolux_lux_lut[_i - 1];
			} else {
				lux = evtolux_lux_lut[_i - 1] - (((evtolux_lux_lut[_i - 1] - evtolux_lux_lut[_i]) *
								  (cur_exposure_log2 - evtolux_ev_lut[_i - 1])) /
								 (evtolux_ev_lut[_i] - evtolux_ev_lut[_i - 1]));
			}
		}
		*ret_value = lux;
		return SUCCESS;
	} else {
		return NOT_SUPPORTED;
	}
	return NOT_SUPPORTED;
}
#endif

// ------------------------------------------------------------------------------ //
//		CALIBRATION API
// ------------------------------------------------------------------------------ //
#ifdef BUFFER_DATA_TYPE
static uint8_t acamera_calibration_update(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t id, uint8_t direction,
					  void *data, uint32_t data_size, uint32_t *ret_value)
{
	*ret_value = 0;

	if (direction == COMMAND_GET) {
		if (data_size == calib_mgr_lut_read(acamera_isp_ctx_ptr->calib_mgr_data, data, data_size, id)) {
			return SUCCESS;
		} else {
			*ret_value = ERR_BAD_ARGUMENT;
			return FAIL;
		}
	} else if (direction == COMMAND_SET) {
		if (data_size == calib_mgr_lut_write(acamera_isp_ctx_ptr->calib_mgr_data, data, data_size, id)) {
			return SUCCESS;
		} else {
			*ret_value = ERR_BAD_ARGUMENT;
			return FAIL;
		}
	} else {
		return NOT_SUPPORTED;
	}
}

static uint8_t acamera_calibration_hal_update(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t id, uint8_t direction,
					  void *data, uint32_t data_size, uint32_t *ret_value)
{
	*ret_value = 0;

	if (direction == COMMAND_GET) {
		return FAIL;
	} else if (direction == COMMAND_SET) {
		if (data_size == calib_mgr_write_hal_lut(acamera_isp_ctx_ptr->calib_mgr_data, data, data_size, id)) {
			return SUCCESS;
		} else {
			*ret_value = ERR_BAD_ARGUMENT;
			return FAIL;
		}
	} else {
		return NOT_SUPPORTED;
	}
}

uint8_t system_isp_algo_param_record_clear(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	int32_t ret = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = instance;

	if (direction == COMMAND_SET) {
		ret = isp_algo_param_record_clear(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	}

	return ret;
}

static uint32_t acamera_get_iq_calibration_info(uint32_t hw_id, uint32_t slot_id, uint32_t id)
{
	int32_t ret = -1;
	uint32_t flow_id = 0;
	uint32_t width = 0;
	uint32_t ret_value = 0;
	struct vio_callback_ops *vio_ops = (struct vio_callback_ops *)isp_module_iq_func_ops();

	ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
	if (ret != 0) {
		return FAIL;
	}

	if ((NULL != vio_ops) && (vio_ops->cops != NULL)) {
		calib_table lut;
		ret = ((struct sensor_iq_ops_s *)(vio_ops->cops))->p_sensor_iq_get_calib_data(flow_id, id, &lut);
		if (lut.width > 0) {
			width = lut.width - 1;
		}
		if (ret == 0) {
			ret_value = ((width << 30) | ((uint32_t)lut.rows << 15) | (uint32_t)lut.cols);
		}
	} else {
		LOG(LOG_ERR, "[S%d]isp_ops is null", flow_id);
	}

	return ret_value;
}

static uint32_t get_calibration_description(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t id)
{
	uint32_t result = 0;

	if (id < CALIBRATION_TOTAL_SIZE) {
		// support only 1, 2 and 4 bytes format now.
		// it's enough 2 bits only for this data
		uint32_t width = (calib_mgr_lut_width(acamera_isp_ctx_ptr->calib_mgr_data, id) > 0) ?
					       (calib_mgr_lut_width(acamera_isp_ctx_ptr->calib_mgr_data, id) - 1) :
					       0;
		uint32_t rows = calib_mgr_lut_rows(acamera_isp_ctx_ptr->calib_mgr_data, id);
		uint32_t cols = calib_mgr_lut_cols(acamera_isp_ctx_ptr->calib_mgr_data, id);
		// the description format is 2 bits for width
		// 15 bits for rows number and 15 bits for cols number
		result = (width << 30 | (rows << 15) | cols);
	} else {
		result = acamera_get_iq_calibration_info(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, id);
	}
	return result;
}

uint8_t buffer_data_type(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value)
{
	*ret_value = 0;

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)instance;

	switch (direction) {
	case COMMAND_GET:
		*ret_value = get_calibration_description(acamera_isp_ctx_ptr, value);
		return SUCCESS;
	default:
		return NOT_IMPLEMENTED;
	}
}
#endif // BUFFER_DATA_TYPE


uint8_t acamera_api_get_iq_calibration(uint32_t hw_id, uint32_t slot_id, uint32_t type, uint32_t id, uint32_t direction,
		void *data, uint32_t data_size)
{
	int32_t ret = -EINVAL;
	uint32_t flow_id = 0;
	struct vio_callback_ops *vio_ops = (struct vio_callback_ops *)isp_module_iq_func_ops();

	ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
	if (ret != 0) {
		return FAIL;
	}

	if ((NULL != vio_ops) && (vio_ops->cops != NULL)) {
		ret = ((struct sensor_iq_ops_s *)(vio_ops->cops))->p_sensor_iq_api_calib(flow_id, id, direction, data, data_size);
		if (ret) {
			return FAIL;
		}
	} else {
		LOG(LOG_ERR, "[S%d]isp_ops is null", flow_id);
	}

	return SUCCESS;
}

uint8_t acamera_api_calibration(uint32_t hw_id, uint32_t slot_id, uint32_t type, uint32_t id, uint32_t direction,
				void *data, uint32_t data_size, uint32_t *ret_value)
{
#ifdef BUFFER_DATA_TYPE
	uint8_t result = SUCCESS;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr_by_id(hw_id, slot_id);
	*ret_value = 0;

	if (!acamera_isp_ctx_ptr || ((direction != COMMAND_SET) && (direction != COMMAND_GET))) {
		*ret_value = ERR_BAD_ARGUMENT;
		return FAIL;
	}

	if (id >= CALIBRATION_TOTAL_SIZE) {
		return acamera_api_get_iq_calibration(hw_id, slot_id, type, id, direction, data, data_size);
	}

    int16_t internal_lut_idx = id;
    if ( internal_lut_idx == -1 ) {
        LOG( LOG_ERR, "Trying to get an access with an invalid LUT index %d", internal_lut_idx );
        return FAIL;
    }

#if FW_HAS_CONTROL_CHANNEL
	if (acamera_calibration_hal_update(acamera_isp_ctx_ptr, id, direction, data, data_size, ret_value) == SUCCESS) {
		ctrl_channel_handle_api_calibration(hw_id, slot_id, type, id, direction, data, data_size);
	}
#endif

	// update an internal look-up table
	result = acamera_calibration_update(acamera_isp_ctx_ptr, id, direction, data, data_size, ret_value);

	if ((direction == COMMAND_SET) && (result == SUCCESS)) {
		isp_calib_flag_set(hw_id, slot_id, id);
		acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_reload_calibration);
	}

	return result;
#else
	return FAIL;
#endif // BUFFER_DATA_TYPE
}

// ------------------------------------------------------------------------------ //
//		EVENTS
// ------------------------------------------------------------------------------ //
uint8_t acamera_api_event_ext(uint32_t hw_id, uint32_t slot_id, uint32_t cmd_if_mode, uint32_t event_id)
{
	uint32_t fsmgr_event_id;

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr_by_id(hw_id, slot_id);

	if (acamera_isp_ctx_ptr == NULL) {
		return FAIL;
	}

	// Event triggering is only allowed when Command APi is in passive mode
	if (cmd_if_mode != CMD_IF_MODE_PASSIVE) {
		return NOT_IMPLEMENTED;
	}

	switch (event_id) {
	case API_EVENT_ID_STOP:
		fsmgr_event_id = event_id_fsm_stop;
		break;
	case API_EVENT_ID_CONFIG:
		fsmgr_event_id = event_id_fsm_config;
		break;
	case API_EVENT_ID_START:
		fsmgr_event_id = event_id_fsm_start;
		break;
	default:
		return FAIL;
	}

#if FW_HAS_CONTROL_CHANNEL
	ctrl_channel_handle_api_event(hw_id, slot_id, cmd_if_mode, event_id);
#endif

	acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, fsmgr_event_id);

	return SUCCESS;
}

uint8_t acamera_api_event(uint32_t hw_id, uint32_t slot_id, uint32_t event_id)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr_by_id(hw_id, slot_id);

	if (acamera_isp_ctx_ptr == NULL) {
		return FAIL;
	}

	return acamera_api_event_ext(hw_id, slot_id, get_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM),
				     event_id);
}

uint8_t acamera_command_ext(uint32_t hw_id, uint32_t slot_id, uint32_t cmd_if_mode, uint32_t command_type,
			    uint32_t command, uint32_t value, uint32_t direction, uint32_t *ret_value)
{
// User module inherits Command Interface mode from kernel module via control channel
#if USER_MODULE
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr_by_id(hw_id, slot_id);

	if (acamera_isp_ctx_ptr == NULL) {
		return FAIL;
	}

	if (get_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM) != cmd_if_mode) {
		override_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM, cmd_if_mode);
	}
#endif

	return acamera_command(hw_id, slot_id, command_type, command, value, direction, ret_value);
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief Set/get command param with ARM firmware
 *
 * @param[in] hw_id: isp hw id num
 * @param[in] slot_id: isp slot id num
 * @param[in] command_type: command type
 * @param[in] command: command array index
 * @param[in] value: command value, valid when direction is set
 * @param[in] direction: direction set/get
 * @param[out] *ret_value: pointer to return value, valid when direction is get
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
uint8_t application_command_impl_with_id(const uint32_t hw_id, const uint32_t slot_id, uint32_t command_type,
					 uint32_t command, uint32_t value, uint32_t direction, uint32_t *ret_value)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr_by_id(hw_id, slot_id);

	if (acamera_isp_ctx_ptr == NULL) {
		return FAIL;
	}

	const uint32_t cmd_if_mode = get_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM);

	// If command interface is in passive mode, ignore all set commands (read-only mode)
	if ((cmd_if_mode != CMD_IF_MODE_ACTIVE) && (direction == COMMAND_SET)) {
		return NOT_PERMITTED;
	}

	return acamera_command(hw_id, slot_id, command_type, command, value, direction, ret_value);
}
