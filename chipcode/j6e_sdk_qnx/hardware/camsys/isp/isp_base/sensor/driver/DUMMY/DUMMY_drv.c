/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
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

//-------------------------------------------------------------------------------------
// STRUCTURE:
//  VARIABLE SECTION:
//      CONTROLS - Dependence from preprocessor
//      DATA     - Modulation
//      RESET    - Reset function
//      MIPI     - MIPI settings
//      FLASH    - Flash support
//  CONSTANT SECTION
//      DRIVER
//-------------------------------------------------------------------------------------
#include "system_stdlib.h"
#include "system_types.h"
#include "acamera_command_api.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "sensor_api.h"
#include "DUMMY_config.h"
#include "module_ctrl.h"

// Formatting tool makes below declaration less readable and structured
#include "isp_drv.h"
#include "acamera.h"
// clang-format off
#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_SOC_SENSOR
#else
#define CUR_MOD_NAME LOG_MODULE_SOC_SENSOR
#endif

#define COMBINE_STATUS_SUCCESS  (0)

sensor_mode_t supported_modes[ISP_SOC_SLOTS_MAX] ={ 0 };
// clang-format on
static sensor_private_t priv_array[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];

//--------------------FLASH------------------------------------------------------------

static int32_t sensor_alloc_analog_gain(void *sensor_priv, int32_t gain)
{
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	gain = gain >> (LOG2_GAIN_SHIFT - 5);

	if ((param->isp_sensor_ops) && (param->param_enable)) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_alloc_analog_gain(flow_id, &gain);
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] alog again %d", hw_id, slot_id, flow_id, gain);

	priv->updata.gain_buf[0] = gain;
	gain = gain << (LOG2_GAIN_SHIFT - 5);

	return gain;
}

static int32_t sensor_alloc_digital_gain(void *sensor_priv, int32_t gain)
{
	sensor_private_t *priv = sensor_priv;
	struct _setting_param_t sensor_param;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] alog dgain %d", hw_id, slot_id, flow_id, gain);

	if (param->isp_sensor_ops != NULL) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_get_para(flow_id, &sensor_param);
		if (sensor_param.lines_per_second && sensor_param.exposure_time_max) {
			param->param_enable = 1;
			param->lines_per_second = sensor_param.lines_per_second;
			param->integration_time_min = sensor_param.exposure_time_min;
			param->integration_time_max = sensor_param.exposure_time_max;
			param->integration_time_limit = sensor_param.exposure_time_max;
			param->integration_time_long_max = sensor_param.exposure_time_long_max;
			param->dgain_log2_max = sensor_param.digital_gain_max;
			param->again_log2_max = sensor_param.analog_gain_max;
			if (sensor_param.fps) {
				param->modes_table[param->preset_mode].fps = sensor_param.fps;
			} else {
				param->modes_table[param->preset_mode].fps = 30;
			}

			if (sensor_param.exposure_max_bit_width) {
				param->modes_table[param->preset_mode].channel_info.exposure_max_bit_width =
					sensor_param.exposure_max_bit_width;
			} else {
				param->modes_table[param->preset_mode].channel_info.exposure_max_bit_width = 24;
			}

			if (sensor_param.data_width) {
				param->modes_table[param->preset_mode].channel_info.channel_desc[0].exposure_bit_width =
					sensor_param.data_width;
			} else {
				param->modes_table[param->preset_mode].channel_info.channel_desc[0].exposure_bit_width =
					12;
			}
		}
	}

	gain = gain >> (LOG2_GAIN_SHIFT - 5);

	if ((param->isp_sensor_ops) && (param->param_enable)) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_alloc_digital_gain(flow_id, &gain);
	}

	priv->updata.dgain_buf[0] = gain;
	gain = gain << (LOG2_GAIN_SHIFT - 5);

	return gain;
}

static void sensor_alloc_integration_time(void *sensor_priv, integration_times_t *int_times)
{
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;
	uint32_t line[4] = {0};

	line[0] = int_times->int_time;
	line[1] = int_times->int_time_M;
	line[2] = int_times->int_time_M2;
	line[3] = int_times->int_time_L;

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] init s_t %d, M_t %d, L_t %d", hw_id, slot_id, flow_id,
	    int_times->int_time, int_times->int_time_M, int_times->int_time_L);

	if ((param->isp_sensor_ops) && (param->param_enable)) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_alloc_integration_time(flow_id, line);
	}

	priv->updata.line_buf[0] = int_times->int_time;
	priv->updata.line_buf[1] = int_times->int_time_M;
	priv->updata.line_buf[2] = int_times->int_time_M2;
	priv->updata.line_buf[3] = int_times->int_time_L;
}

static void sensor_alloc_white_balance_gains(void *sensor_priv, int32_t gain[5])
{
	int32_t ret = 0;
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	// gain[5] awb gain & temper
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] awb-gain[%d, %d, %d, %d], temper %d", hw_id, slot_id, flow_id,
	    gain[0], gain[1], gain[2], gain[3], gain[4]);
	ret = isp_combine_sensor_awb_ctrl(hw_id, slot_id, flow_id, gain);
	if (ret == COMBINE_STATUS_SUCCESS) {
		return;
	}

	ret = isp_algo_sensor_awb_param_record_update(hw_id, slot_id, gain);
	if (ret) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d] sensor awb record failed.", hw_id, slot_id, flow_id);
	}

	if ((param->isp_sensor_ops) && (param->param_enable)) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_awb_para(flow_id, gain[0], gain[3], gain[1], gain[2], gain[4]);
	}
}

static void sensor_update(void *sensor_priv)
{
	int32_t ret = 0;
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	ret = isp_combine_sensor_ae_ctrl(hw_id, slot_id, flow_id, &priv->updata, 1);
	if (ret == COMBINE_STATUS_SUCCESS) {
		return;
	}

	ret = isp_algo_sensor_ae_param_record_update(hw_id, slot_id, &priv->updata);
	if (ret) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d] sensor ae record failed.", hw_id, slot_id, flow_id);
	}

	if ((param->isp_sensor_ops) && (param->param_enable)) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_update(flow_id, &priv->updata, 0);
	}
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] analog_gain %d, digital_gain %d, int_time %d.", hw_id, slot_id,
	    flow_id, priv->updata.gain_buf[0], priv->updata.dgain_buf[0], priv->updata.line_buf[0]);
}

static void sensor_set_mode(void *sensor_priv, uint8_t mode)
{
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *cfg = &priv->param;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;
	//system_memset( cfg, 0, sizeof( sensor_param_t ) );

	cfg->active.width = supported_modes[mode].resolution.width;
	cfg->active.height = supported_modes[mode].resolution.height;
	cfg->total.width = supported_modes[mode].resolution.width + 160;
	cfg->total.height = supported_modes[mode].resolution.height + 60;
	cfg->preset_mode = mode;

	cfg->sensor_exp_number = supported_modes[mode].exposures;
	cfg->num_channel = supported_modes[mode].num_channels;

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] mode=%d, w*h=%d*%d", hw_id, slot_id, cfg->flow_id,
	    mode, cfg->active.width, cfg->active.height);
}

static uint16_t sensor_get_id(void *sensor_priv)
{
	return 0xFFFF;
}

static const sensor_param_t *sensor_get_parameters(void *sensor_priv)
{
	struct _setting_param_t sensor_param = {0};
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	if (param->isp_sensor_ops != NULL) {
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->sensor_get_para(flow_id, &sensor_param);
		if (sensor_param.lines_per_second && sensor_param.exposure_time_max) {
			param->param_enable = 1;
			param->lines_per_second = sensor_param.lines_per_second;
			param->integration_time_min = sensor_param.exposure_time_min;
			param->integration_time_max = sensor_param.exposure_time_max;
			param->integration_time_limit = sensor_param.exposure_time_max;
			param->integration_time_long_max = sensor_param.exposure_time_long_max;
			param->dgain_log2_max = sensor_param.digital_gain_max;
			param->again_log2_max = sensor_param.analog_gain_max;

			if (sensor_param.bayer_pattern == BAYER_PATTERN_GRBIR_4X4) {
				param->cfa_pattern = BAYER_PATTERN_RGGB;
				param->rggb_start = rgbir_4x4_to_rggb[sensor_param.bayer_start.rgbir_4x4];
			} else if (sensor_param.bayer_pattern == BAYER_PATTERN_RCCG) {
				param->cfa_pattern = BAYER_PATTERN_RGGB;
				param->rggb_start = sensor_param.bayer_start.rggb;
			} else if (sensor_param.bayer_pattern == BAYER_PATTERN_RCCB) {
				param->cfa_pattern = BAYER_PATTERN_RGGB;
				param->rggb_start = sensor_param.bayer_start.rggb;
			} else {
				param->cfa_pattern = sensor_param.bayer_pattern;
				param->rggb_start = sensor_param.bayer_start.rggb;
			}

			if (sensor_param.data_width)
				param->data_width = sensor_param.data_width;
			else
				param->data_width = DEFAULT_RAW_WIDTH;

			if (sensor_param.exposure_max_bit_width) {
				param->exposure_max_bit_width = sensor_param.exposure_max_bit_width;
			} else {
				param->exposure_max_bit_width = 24;
			}

			if (sensor_param.fps) {
				param->modes_table[param->preset_mode].fps = sensor_param.fps;
			} else {
				param->modes_table[param->preset_mode].fps = 30;
			}
		}
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] CFA=%d, data_width=%d, rggb_start=%d, w*h=%d*%d ", hw_id, slot_id, flow_id,
	    param->cfa_pattern, param->data_width, param->rggb_start, param->active.width, param->active.height);
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] lines_per_second %d, max_dgain %d, max_again %d", hw_id, slot_id, flow_id,
	    param->lines_per_second, param->dgain_log2_max, param->again_log2_max);
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] integration_time_min %d, integration_time_max %d", hw_id, slot_id, flow_id,
	    param->integration_time_min, param->integration_time_max);

	return (const sensor_param_t *)&priv->param;
}

static uint8_t sensor_fps_control(void *sensor_priv, uint8_t fps)
{
	// This sensor does not support FPS switching.
	return 0;
}

static uint32_t read_register(void *sensor_priv, uint32_t address)
{
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;
	uint32_t data = 0;

	if (param->isp_sensor_ops)
		data = ((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->read_register(flow_id, address);
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] read addr:%d data:%d", hw_id, slot_id, flow_id, address, data);

	return data;
}

static void write_register(void *sensor_priv, uint32_t address, uint32_t data)
{
	sensor_private_t *priv = sensor_priv;
	sensor_param_t *param = &priv->param;
	uint32_t flow_id = priv->param.flow_id;
	uint32_t hw_id = priv->param.hw_id;
	uint32_t slot_id = priv->param.slot_id;

	if (param->isp_sensor_ops)
		((struct sensor_isp_ops_s *)param->isp_sensor_ops->cops)->write_register(flow_id, address, data);
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] write addr:%d data:%d", hw_id, slot_id, flow_id, address, data);
}

static void stop_streaming(void *sensor_priv)
{
}

static void start_streaming(void *sensor_priv)
{
}

static void sensor_deinit_dummy(void *sensor_priv)
{
}

//--------------------Initialization------------------------------------------------------------
void sensor_init_dummy(void **priv_ptr, uint8_t hw_id, uint8_t slot_id, sensor_control_t *ctrl,
		       const sensor_options_t *const options)
{
	sensor_private_t *priv = *priv_ptr = &priv_array[hw_id][slot_id];
	sensor_param_t *cfg = &priv->param;
	system_memset(cfg, 0, sizeof(*cfg));
	system_memset(&priv->updata, 0, sizeof(struct sensor_priv_old));

	cfg->sensor_exp_number = SENSOR_EXP_NUMBER;
	cfg->again_log2_max = LOG2_SENSOR_AGAIN_MAXIMUM << (LOG2_GAIN_SHIFT - 5);
	cfg->dgain_log2_max = LOG2_SENSOR_DGAIN_MAXIMUM << (LOG2_GAIN_SHIFT - 5);
	cfg->integration_time_apply_delay = SENSOR_INTEGRATION_TIME_APPLY_DELAY;
	cfg->isp_exposure_channel_delay = 0;
	cfg->modes_table = supported_modes;
	cfg->modes_num = ARRAY_SIZE(supported_modes);
	cfg->again_accuracy = (1 << (LOG2_GAIN_SHIFT - 2));
	cfg->h_start = 0;
	cfg->v_start = 0;
	cfg->video_port_id = slot_id;
	cfg->slot_id = slot_id;
	cfg->hw_id = hw_id;
	cfg->num_channel = 1;
	if (slot_id >= ISP_MCFE_MAX_INPUT) {
		cfg->is_remote = 1;
	} else {
		cfg->is_remote = 0;
	}
	cfg->data_width = DEFAULT_RAW_WIDTH;
	cfg->rggb_start = 0;
	cfg->cfa_pattern = 0;
	cfg->shared_vc_clk = 0;
	cfg->exposure_max_bit_width = 24;

	ctrl->alloc_analog_gain = sensor_alloc_analog_gain;
	ctrl->alloc_digital_gain = sensor_alloc_digital_gain;
	ctrl->alloc_integration_time = sensor_alloc_integration_time;
	ctrl->alloc_white_balance_gains = sensor_alloc_white_balance_gains;
	ctrl->sensor_update = sensor_update;
	ctrl->set_mode = sensor_set_mode;
	ctrl->fps_control = sensor_fps_control;
	ctrl->get_parameters = sensor_get_parameters;
	ctrl->read_sensor_register = read_register;
	ctrl->write_sensor_register = write_register;
	ctrl->start_streaming = start_streaming;
	ctrl->stop_streaming = stop_streaming;
	ctrl->deinit = sensor_deinit_dummy;

	// add sensor ops
	cfg->isp_sensor_ops = isp_module_sensor_func_ops();

	LOG(LOG_INFO, "[hw%d][slot%d]Sensor DPattern (id 0x%04x) initialized.", hw_id, slot_id, sensor_get_id(priv));
}
