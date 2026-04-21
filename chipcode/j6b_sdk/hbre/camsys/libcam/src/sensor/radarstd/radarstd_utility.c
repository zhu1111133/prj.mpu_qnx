/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[radarstd][%s:%d]:" fmt, __func__, __LINE__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "inc/radarstd_setting.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"
#include "sensor_effect_common.h"
#include "hb_i2c.h"

#define SENSOR_REG_WIDTH    REG16_VAL16
#define SERDES_REG_WIDTH    REG16_VAL8
#define POC_REG_WIDTH       REG8_VAL8

#define CONFIG_INDEX_ALL ( \
		TEST_PATTERN | \
		TRIG_EXTERNAL \
		)

#define CONFIG_INDEX_INIT ( \
		TEST_PATTERN \
		)

#define CONFIG_INDEX_START ( \
		TRIG_EXTERNAL \
		)

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[LIROBOSENSE_D8_S1T0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x50,		// sensor i2c addr
		.eeprom_addr = 0xff,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 60,			// 0: ignore, !0: hw default fps config
		.trigger_stream = 1,		// 0: normal trigger, 1-trigger stream with level1, 2-with level0
	},
	[RASINPRO_D12_S2T0C1O1] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x32,		// sensor i2c addr
		.eeprom_addr = 0xff,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,			// 0: ignore, !0: hw default fps config
		.trigger_stream = 0,		// 0: normal trigger, 1-trigger stream with level1, 2-with level0
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(LIROBOSENSE_D8_S1T0, "0.0.1", "NULL", "NULL", &emode_data[LIROBOSENSE_D8_S1T0]),
	SENSOR_EMADD(RASINPRO_D12_S2T0C1O1, "0.0.1", "NULL", "NULL", &emode_data[RASINPRO_D12_S2T0C1O1]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	return ret;
}

static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops;
	uint8_t trigger_stream = SENSOR_EMODE_DATA_PARAM(sensor_info, trigger_stream);
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_module_t *deserial_ops_s = NULL;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}
	deserial_ops_s = (deserial_module_t *)(deserial_if->deserial_ops);
	if (deserial_ops_s == NULL) {
	    vin_err("deserial_if is NULL\n");
		return -1;
	}
	maxops = DESERIAL_MAXOPS(deserial_if);
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}
	for (i = 0; i < DES_LINK_NUM_MAX; i++)
		if (TRIG_PIN(deserial_if, i) >= 0)
			trig_pin_num++;

	if (trig_pin_num == 1)
		gpio_id = 1;
	else
		gpio_id = sensor_info->deserial_port;

	ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
	if (ser_trig_mfp < 0) {
		vin_err("sensor_mode_parse trig pin fail\n");
		return ser_trig_mfp;
	}
	if (trigger_stream) {
		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, (trigger_stream == 1) ? GPIO_OUT_HIGH : 0, 0);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	} else {
		ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		if (ret < 0) {
			vin_err("%s mfp trig config fail!!!\n", deserial_if->deserial_name);
			return ret;
		}
		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	}
	usleep(10 * 1000);

	return ret;
}

static int32_t sensor_config_index_trig_none_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	maxdes_ops_t *maxops;
	uint8_t trigger_stream = SENSOR_EMODE_DATA_PARAM(sensor_info, trigger_stream);
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_module_t *deserial_ops_s = NULL;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}
	deserial_ops_s = (deserial_module_t *)(deserial_if->deserial_ops);
	if (deserial_ops_s == NULL) {
	    vin_err("deserial_if is NULL\n");
		return -1;
	}
	maxops = DESERIAL_MAXOPS(deserial_if);
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}

	ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
	if (ser_trig_mfp < 0) {
		vin_dbg("sensor_mode_parse trig pin none ignore\n");
		return RET_OK;
	}

	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
			ser_trig_mfp, (trigger_stream < 2) ? GPIO_OUT_HIGH : 0, 0);
	if (ret < 0) {
		vin_err("serial mfp config fail\n");
		return ret;
	}
	usleep(10 * 1000);

	return ret;
}

static int32_t sensor_extern_trig_stop(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	maxdes_ops_t *maxops;
	uint8_t trigger_stream = SENSOR_EMODE_DATA_PARAM(sensor_info, trigger_stream);
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_module_t *deserial_ops_s = NULL;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}

	ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
	if (ser_trig_mfp < 0) {
		vin_dbg("sensor_mode_parse trig pin none ignore\n");
		return RET_OK;
	}

	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
			ser_trig_mfp, (trigger_stream < 2) ? 0 : GPIO_OUT_HIGH, 0);
	if (ret < 0) {
		vin_err("serial mfp config fail\n");
		return ret;
	}

	return ret;
}

static int32_t sensor_poweron(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl(sensor_info->gpio_pin[gpio],
						     sensor_info->gpio_level[gpio]);
				usleep(sensor_info->power_delay *1000);
				ret |= vin_power_ctrl(sensor_info->gpio_pin[gpio],
						      1-sensor_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -HB_CAM_SENSOR_POWERON_FAIL;
				}
				usleep(100*1000);
			}
		}
	}
	return ret;
}

static void sensor_common_data_init(sensor_info_t *sensor_info,
		sensor_turning_data_t *turning_data)
{
	turning_data->bus_num = sensor_info->bus_num;
	turning_data->bus_type = sensor_info->bus_type;
	turning_data->port = sensor_info->dev_port;
	turning_data->reg_width = sensor_info->reg_width;
	turning_data->mode = sensor_info->sensor_mode;
	turning_data->sensor_addr = sensor_info->sensor_addr;
	turning_data->sensor_data.fps = sensor_info->fps;
	// turning_data->tuning_type = TYPE_USER;
	strncpy(turning_data->sensor_name, sensor_info->sensor_name,
		sizeof(turning_data->sensor_name) - 1);
	return;
}

/**
 * @brief sensor_param_init : read sensor VTS, HTS, X/Y_START/END reg
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 * @param [in] turning_data : store sensor reg
 *
 * @return ret
 */
static int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	uint16_t width = sensor_info->width, height = sensor_info->height;
	int32_t datatype;

	turning_data->sensor_data.VMAX = height;
	turning_data->sensor_data.HMAX = width;
	turning_data->sensor_data.active_width = width;
	turning_data->sensor_data.active_height = height;
	turning_data->sensor_data.exposure_time_min = 0;
	turning_data->sensor_data.exposure_time_max = height;
	turning_data->sensor_data.exposure_time_long_max = height;

	datatype = vin_sensor_emode_parse(sensor_info, 'D');
	datatype = (datatype < 0) ? 12 : datatype;

	sensor_data_bayer_fill(&turning_data->sensor_data, datatype, BAYER_START_GR, BAYER_PATTERN_RGGB);
	if (sensor_info->config_index & PWL_24BIT)
		sensor_data_bits_fill(&turning_data->sensor_data, 24);
	else
		sensor_data_bits_fill(&turning_data->sensor_data, 20);
	return ret;
}

/**
 * @brief sensor_stream_control_set : store stream on setting
 *
 * @param [in] turning_data : store sensor reg
 *
 * @return ret
 */
static int32_t sensor_stream_control_set(sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;
	uint32_t *stream_on = turning_data->stream_ctrl.stream_on;
	uint32_t *stream_off = turning_data->stream_ctrl.stream_off;

	turning_data->stream_ctrl.data_length = 0;
	return ret;
}

static int32_t sensor_linear_data_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	sensor_turning_data_t turning_data;
	uint32_t open_cnt;

	memset(&turning_data, 0, sizeof(sensor_turning_data_t));
	sensor_common_data_init(sensor_info, &turning_data);
	if(sensor_info->bus_type == I2C_BUS) {
		sensor_param_init(sensor_info, &turning_data);
	}

	ret = sensor_stream_control_set(&turning_data);
	if (ret < 0) {
		vin_err("sensor_stream_control_set fail %d\n", ret);
		return -RET_ERROR;
	}

	ret = vin_sensor_tuning_init(sensor_info, &turning_data); /* PRQA S 4513 */
	if (ret < 0) {
		vin_err("sensor_%d ioctl fail %d\n", sensor_info->port, ret);
		return -RET_ERROR;
	}

	return ret;
}

/**
 * @brief sensor_mode_config_init : use pwl mode by default
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 *
 * @return ret
 */
static int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t hw_fps = SENSOR_EMODE_DATA_PARAM(sensor_info, hw_fps);

	if (deserial_if == NULL) {
		vin_err("deserial info is null!\n");
		return -1;
	}

	// sensor fps set
	if ((hw_fps != 0) && (sensor_info->fps != hw_fps)) {
		vin_warn("sensor %dfps != default %dfps\n", sensor_info->fps, hw_fps);
	}
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_INIT, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do init fail!!!\n");
		return ret;
	}

	switch(sensor_info->sensor_mode) {
		case NORMAL_M:  //  normal
			ret = sensor_linear_data_init(sensor_info);
			if(ret < 0) {
				vin_err("sensor_radar_linear_init %s fail\n", sensor_info->sensor_name);
				return ret;
			}
			break;
		default:
			vin_err("not support mode %d\n", sensor_info->sensor_mode);
			ret = -RET_ERROR;
			break;
	}

	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	deserial_info_t *deserial_if = NULL;
	deserial_if = (deserial_info_t *)sensor_info->deserial_info;

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init fail!\n");
		return ret;
	}
	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}
#ifdef CAM_DIAG
	/* sensor errb serial -> desrial mfp map */
	ret = max_serial_errb_mfp_map(sensor_info);
	if (ret < 0) {
		if (ret == -FLAG_NOT_FIND) {
			vin_warn("port:%d sensor errb not set mfp\n", sensor_info->port);
			ret = 0;
		} else {
			vin_err("port:%d sensor errb map fail\n", sensor_info->port);
			return ret;
		}
	}
#endif
	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	int32_t ret = RET_OK, fcnt;
	int32_t entry_num = sensor_info->entry_num;

	ret = sensor_config_do(sensor_info, CONFIG_INDEX_START, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do start fail!!!\n");
		return ret;
	}
	if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
		ret = sensor_config_index_trig_none_mode(sensor_info);
		if (ret < 0) {
			vin_err("sensor trig none mode fail!\n");
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	ret = sensor_extern_trig_stop(sensor_info);
	if (ret < 0) {
		vin_err("sensor%s extern trig stop error\n", sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	return ret;
}

static int get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
	int32_t ret = RET_OK;

	if ((sp == NULL) || (si == NULL)) {
		vin_err("input sp|si is null!\n");
		return -RET_ERROR;
	}

	sp->width = si->width;
	sp->height = si->height;
	sp->fps = si->fps;

#ifdef VERSION
	strncpy(sp->version, VERSION, sizeof(sp->version));
#endif
	return ret;

}

static int32_t get_intrinsic_params(sensor_info_t *si,
	sensor_intrinsic_parameter_t *sip)
{
	int32_t ret = RET_OK;
	int32_t params_use;
	if (!sip || !si) {
		vin_err("input intrinsic or sensor info is null!\n");
		return -RET_ERROR;
	}

	vin_warn("%s: get_intrinsic_params not support, ignore\n",
		si->sensor_name);
	return ret;
}

static int get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
{
	int ret = RET_OK;

	switch (type) {
	case 0:
		ret = get_sensor_info(si, &csp->sns_param);
		break;
	case 1:
		ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	case 3:
		ret = get_sensor_info(si, &csp->sns_param);
		if (ret == RET_OK)
			ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	default:
		vin_err("%s: get_sns_info param error: type %d !!\n",
			si->sensor_name, type);
		ret = -RET_ERROR;
	}
	return ret;
}

SENSOR_MODULE_ECF(radarstd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t radarstd = {
	.module = SENSOR_MNAME(radarstd),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.get_sns_params = get_sns_info,
};
