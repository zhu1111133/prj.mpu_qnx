/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[bosch_imx728]:" fmt

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>

#include "inc/hb_vin.h"
#include "./hb_cam_utility.h"
#include "./hb_i2c.h"
#include "inc/imx728std_setting.h"
#include "inc/sensor_effect_common.h"
#include "inc/sensorstd_common.h"
#include "../serial/max_serial.h"
#include "./serial/max96717_bosch_diag.h"
#include "./imx728std_bosch_diag.h"

#define SENSOR_REG_WIDTH REG16_VAL16
#define SERDES_REG_WIDTH REG16_VAL8
#define POC_REG_WIDTH REG8_VAL8

#define DEFAULT_SENSOR_ADDR		(0x10)
#define DEFAULT_SERIAL_ADDR		(0x40)
#define DEFAULT_DESERIAL_ADDR	(0x29)

#define EN_DRIVER_CONTROL 0U

#define CAM_I2C_RETRY_MAX 10
#define SP2LFM_minexpl    (792)
#define EEPROM_I2C_ADDR_ALIAS_ID        (0x51)

#define MAX_BLOCK_READ_SIZE  (0x100)
#define FLASH_SIZE_8MBITS       0x100000

typedef int32_t (*SENSOR_CONFIG_FUNC)(sensor_info_t *sensor_info);

#define CONFIG_INDEX_ALL ( \
	AE_DISABLE | \
	AWB_DISABLE | \
	TEST_PATTERN | \
	FLIP | \
	MIRROR | \
	TRIG_SHUTTER_SYNC | \
	TRIG_EXTERNAL \
)

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[LCE_M24B0F120D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_M24B0F30D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SENSING_M24B3F120D12_S0R0T4E5] = {  // RCCG
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_M24B3F120D12_S1R0T4E5] = {  // RCCG
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[STARFISH_M24B0F121D12_S1R0T2E3] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[STARFISH_M24B0F100D12_S1R0T2E3] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_M24B0F121D12_S1R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SUNNY_M24B0F30D12_S1R7T8E3] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SUNNY_M24B0F120D12_S1R7T8E3] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[DESAY_M24B0F120D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0, //0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 3,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[DESAY_M24B0F30D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0, //0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 3,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(LCE_M24B0F120D12_S1R0T4E5, "0.0.1", "lib_CL-S28GB-L121+067-L.so", "0.23.07.19", &emode_data[LCE_M24B0F120D12_S1R0T4E5]),
	SENSOR_EMADD(LCE_M24B0F30D12_S1R0T4E5, "0.0.1", "lib_CL-S28GB-L030+017-L.so", "0.23.07.19", &emode_data[LCE_M24B0F30D12_S1R0T4E5]),
	SENSOR_EMADD(SENSING_M24B3F120D12_S0R0T4E5, "0.0.1", "lib_CL_S28CG_L121_067_L.so", "0.24.7.18", &emode_data[SENSING_M24B3F120D12_S0R0T4E5]),
	SENSOR_EMADD(LCE_M24B3F120D12_S1R0T4E5, "0.0.1", "lib_CL_S72CG_L121_055_L.so", "0.24.7.18", &emode_data[LCE_M24B3F120D12_S1R0T4E5]),
	SENSOR_EMADD(STARFISH_M24B0F121D12_S1R0T2E3, "0.0.1", "lib_CL_S28GB_L121_067_L.so", "0.23.07.19", &emode_data[STARFISH_M24B0F121D12_S1R0T2E3]),
	SENSOR_EMADD(STARFISH_M24B0F100D12_S1R0T2E3, "0.0.1", "lib_CL_S28GB_L121_067_L.so", "0.23.07.19", &emode_data[STARFISH_M24B0F100D12_S1R0T2E3]),
	SENSOR_EMADD(LCE_M24B0F121D12_S1R0T8E6, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.24.10.11", &emode_data[LCE_M24B0F121D12_S1R0T8E6]),
	SENSOR_EMADD(SUNNY_M24B0F30D12_S1R7T8E3, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.24.10.11", &emode_data[SUNNY_M24B0F30D12_S1R7T8E3]),
	SENSOR_EMADD(SUNNY_M24B0F120D12_S1R7T8E3, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.24.10.11", &emode_data[SUNNY_M24B0F120D12_S1R7T8E3]),
	SENSOR_EMADD(DESAY_M24B0F120D12_S1R0T4E5, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.23.07.19", &emode_data[DESAY_M24B0F120D12_S1R0T4E5]),
	SENSOR_EMADD(DESAY_M24B0F30D12_S1R0T4E5, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.23.07.19", &emode_data[DESAY_M24B0F30D12_S1R0T4E5]),
	SENSOR_EMEND()
};

static uint32_t awb_scene_flag[CAM_MAX_NUM] = {0};

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	// [B_TEST_PATTERN] = sensor_config_index_test_pattern,
	// [B_FLIP] = sensor_config_index_filp_setting,
	// [B_MIRROR] = sensor_config_index_mirror_setting,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,  // Sync Exposure
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,  // Sync Readout
	[B_PWL_24BIT] = sensor_config_index_bit_valid,
	[B_EMBEDDED_MODE] = sensor_config_index_bit_valid,
	[B_EMBEDDED_DATA] = sensor_config_index_bit_valid,
	[B_CAMERA_FUSA_EN] = sensor_config_index_bit_valid
};

static uint32_t ae_enable[CAM_MAX_NUM];
static uint32_t awb_enable[CAM_MAX_NUM];

static int32_t imx728_vin_write_array(uint32_t bus, uint32_t i2c_addr,
		int reg_width, int setting_size, uint32_t *cam_setting)
{
	x2_camera_i2c_t i2c_cfg;
	int32_t ret = RET_OK, i, k;

	i2c_cfg.i2c_addr = i2c_addr;
	i2c_cfg.reg_size = (uint32_t)reg_width;

	for(i = 0; i < setting_size; i++) {
		i2c_cfg.reg = cam_setting[2 * i];
		i2c_cfg.data = cam_setting[2 * i + 1];
		if (IMX728_DELAY_FLAG == i2c_cfg.reg) {
            usleep((uint32_t)i2c_cfg.data * 1000U);
            continue;
        }

		k = CAM_I2C_RETRY_MAX;
		do {
			if (i2c_cfg.reg_size == REG16_VAL16) {
				ret = hb_vin_i2c_write_reg16_data16(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint16_t)i2c_cfg.data);
			} else if (i2c_cfg.reg_size == REG16_VAL8) {
				ret = hb_vin_i2c_write_reg16_data8(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			} else {
				ret = hb_vin_i2c_write_reg8_data8(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			}

			if (ret == RET_OK) {
				vin_dbg("imx728 write reg 0x%2x, val 0x%x\n", i2c_cfg.reg, i2c_cfg.data);
				break;
			} else {
				vin_warn("imx728 write reg 0x%2x, val 0x%x ret %d for the %d time\n",
					i2c_cfg.reg, i2c_cfg.data, ret, CAM_I2C_RETRY_MAX + 1 - k);
			}

			usleep(20 * 1000);
		} while (k--); /* bad case: write 10 time in case of fail */

		if (ret < 0) {
			vin_err("imx728 write 0x%2x fail \n", i2c_cfg.reg);
			break;
		}
	}
	return ret;
}

static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info)
{
	awb_enable[sensor_info->dev_port] = ~HAL_AWB_CCT_CONTROL;
	vin_info("awb is disabled\n");
	return 0;
}

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info)
{
	ae_enable[sensor_info->dev_port] = ~HAL_AE_LINE_GAIN_CONTROL;
	vin_info("ae is disabled\n");
	return 0;
}

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = -1;

	return ret;
}

static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	int32_t mirror;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info)
{
	/* flip enable */
	int32_t flip;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops = NULL;
	int32_t trigger_gpio;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}

	maxops = DESERIAL_MAXOPS(deserial_if);
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}
	for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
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

	setting_size = sizeof(imx728_trigger_shutter_mode_setting) /sizeof(uint32_t) / 2;
	vin_info("port:%d imx728 trigger shutter mode is Sync Exposure\n", sensor_info->port);
	ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, imx728_trigger_shutter_mode_setting);
	if (ret < 0) {
		vin_err("senor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
		return ret;
	}

    return ret;
}

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info)
{
	return 0;
}

static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops = NULL;
	int32_t trigger_gpio;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

	if (deserial_if == NULL) {
		vin_err("deserial_if is NULL\n");
		return -1;
	}

	maxops = DESERIAL_MAXOPS(deserial_if);
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}
	for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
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

	setting_size = sizeof(imx728_trigger_external_mode_setting)/sizeof(uint32_t)/2;
	vin_info("port:%d imx728 trigger external mode is Sync Readout\n", sensor_info->port);
	ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, imx728_trigger_external_mode_setting);
	if (ret < 0) {
		vin_err("senor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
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
	turning_data->port = sensor_info->port;
	turning_data->reg_width = sensor_info->reg_width;
	turning_data->mode = sensor_info->sensor_mode;
	turning_data->sensor_addr = sensor_info->sensor_addr;
	strncpy(turning_data->sensor_name, sensor_info->sensor_name,
		sizeof(turning_data->sensor_name) - 1);
	return;
}

/**
 * @brief sensor_param_init : set sensor VTS, HTS, X/Y_START/END reg
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 * @param [in] turning_data : store sensor reg
 *
 * @return ret
 */
static int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
    int ret = RET_OK;
	int32_t bayer_pattern = 0;

	turning_data->sensor_data.VMAX = IMX728_30FPS_VMAX;
	turning_data->sensor_data.HMAX = IMX728_30FPS_HTS;

    turning_data->sensor_data.active_width = ACTIVE_WIDTH;
    turning_data->sensor_data.active_height = ACTIVE_HEIGHT;

    if (PWL_M == sensor_info->sensor_mode) {
        turning_data->sensor_data.analog_gain_max =
            (sizeof(imx728_again_lut) / sizeof(uint32_t) - 1) * 8192;
        turning_data->sensor_data.exposure_time_min = 1;
        turning_data->sensor_data.exposure_time_max = turning_data->sensor_data.VMAX - 8U;
        turning_data->sensor_data.exposure_time_long_max = turning_data->sensor_data.VMAX - 8U;
        turning_data->sensor_data.lines_per_second = 30 * IMX728_30FPS_VMAX;
    } else {
        vin_err("Invalid sensor mode: %d\n", sensor_info->sensor_mode);
        return -RET_ERROR;
    }

	turning_data->sensor_data.digital_gain_max =
			(sizeof(imx728_dgain_lut) / sizeof(uint32_t) - 1) * 8192;
    turning_data->sensor_data.turning_type = 6;       // use tunning lut
    turning_data->sensor_data.fps = sensor_info->fps;  // fps
    turning_data->sensor_data.conversion = 1;

	bayer_pattern = vin_sensor_emode_parse(sensor_info, 'B');
	if (bayer_pattern < 0) {
		vin_err("get sensor_emode_parse bayer_pattern fail\n");
		return bayer_pattern;
	}
	vin_info("port:%d imx728std bayer_pattern = %d\n", sensor_info->port, bayer_pattern);
	sensor_data_bayer_fill(&turning_data->sensor_data, 12, BAYER_START_R, bayer_pattern);
	if (sensor_info->config_index & PWL_24BIT) {
		sensor_data_bits_fill(&turning_data->sensor_data, 24);
		vin_info("sensor data bits fill pwl 24bit\n");
	} else {
		sensor_data_bits_fill(&turning_data->sensor_data, 20);
		vin_info("sensor data bits fill pwl 20bit\n");
	}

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

	turning_data->stream_ctrl.data_length = 2;
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(imx728_stream_on_setting)) {
		memcpy(stream_on, imx728_stream_on_setting, sizeof(imx728_stream_on_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(imx728_stream_off_setting)) {
		memcpy(stream_off, imx728_stream_off_setting, sizeof(imx728_stream_off_setting));
	} else {
		vin_err("Number of registers off stream over 10\n");
		return -RET_ERROR;
	}
	return ret;
}

/**
 * @brief sensor_pwl_data_init : sensor linear mode
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 *
 * @return ret
 */
static int32_t sensor_pwl_data_init(sensor_info_t *sensor_info)
{
    int ret = RET_OK;
    uint32_t open_cnt = 0;
    sensor_turning_data_t turning_data;

	memset(&turning_data, 0, sizeof(sensor_turning_data_t));
    sensor_common_data_init(sensor_info, &turning_data);

    if (sensor_info->bus_type == I2C_BUS) {
		ret = sensor_param_init(sensor_info, &turning_data);
		if (ret < 0) {
			vin_err("sensor_param_init fail %d\n", ret);
			return -RET_ERROR;
		}
	}

#if EN_DRIVER_CONTROL
    turning_data.pwl.line = IMX728_SP1;
    turning_data.pwl.line_length = 4;
#endif

    ret = sensor_stream_control_set(&turning_data);
	if (ret < 0) {
		vin_err("sensor_stream_control_set fail %d\n", ret);
		return -RET_ERROR;
	}

#if EN_DRIVER_CONTROL
    turning_data.pwl.line_p.ratio = 1 << 8;
    turning_data.pwl.line_p.offset = 0;
    turning_data.pwl.line_p.max = turning_data.sensor_data.VMAX - 8U;

    turning_data.pwl.again_control_num = 1;
    turning_data.pwl.again_control[0] = FME_SENSAGAIN;
    turning_data.pwl.again_control_length[0] = 2;
    turning_data.pwl.dgain_control_num = 1;
    turning_data.pwl.dgain_control[0] = FME_SENSDGAIN;
    turning_data.pwl.dgain_control_length[0] = 2;

    turning_data.pwl.again_lut = malloc(256 * sizeof(uint32_t));
    turning_data.pwl.dgain_lut = malloc(256 * sizeof(uint32_t));

    if (turning_data.pwl.again_lut != NULL) {
        memset(turning_data.pwl.again_lut, 0xff, 256 * sizeof(uint32_t));
        memcpy(turning_data.pwl.again_lut, imx728_again_lut,
               sizeof(imx728_again_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx728_again_lut) / sizeof(uint32_t);
             open_cnt++) {
			VIN_DOFFSET(&turning_data.pwl.again_lut[open_cnt], 2);
		}
    } else {
        vin_err("Invalid malloc\n");
        return -RET_ERROR;
    }

    if (turning_data.pwl.dgain_lut != NULL) {
        memset(turning_data.pwl.dgain_lut, 0xff, 256 * sizeof(uint32_t));
        memcpy(turning_data.pwl.dgain_lut, imx728_dgain_lut,
               sizeof(imx728_dgain_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx728_dgain_lut) / sizeof(uint32_t);
             open_cnt++) {
			VIN_DOFFSET(&turning_data.pwl.dgain_lut[open_cnt], 2);
		}
    } else {
        vin_err("Invalid malloc\n");
        return -RET_ERROR;
    }

    /* Setting the awb gain param. */
    turning_data.sensor_awb.bgain_addr[0] = FULLMWBGAIN_B;
    turning_data.sensor_awb.bgain_length[0] = 2;
    turning_data.sensor_awb.rgain_addr[0] = FULLMWBGAIN_R;
    turning_data.sensor_awb.rgain_length[0] = 2;
    turning_data.sensor_awb.grgain_addr[0] = FULLMWBGAIN_GR;
    turning_data.sensor_awb.grgain_length[0] = 2;
    turning_data.sensor_awb.gbgain_addr[0] = FULLMWBGAIN_GB;
    turning_data.sensor_awb.gbgain_length[0] = 2;
#endif
    /* isp gain result directly write to 16 bit sensor. */
    turning_data.sensor_awb.rb_prec = 8;

	ret = vin_sensor_tuning_init(sensor_info, &turning_data); /* PRQA S 4513 */
    if (ret < 0) {
        vin_err("sensor_%d ioctl turning param fail %d\n",
				sensor_info->port, ret);
#if EN_DRIVER_CONTROL
        goto err_exit;
#else
        return -RET_ERROR;
#endif
    }

#if EN_DRIVER_CONTROL
err_exit:
    if (turning_data.pwl.again_lut) {
        free(turning_data.pwl.again_lut);
        turning_data.pwl.again_lut = NULL;
    }
    if (turning_data.pwl.dgain_lut) {
        free(turning_data.pwl.dgain_lut);
        turning_data.pwl.dgain_lut = NULL;
    }
#endif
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
	int32_t setting_size = 0, i;
	int32_t fov = 0;
	int32_t bayer_pattern = 0;
	int8_t snr_mode_en = 0;

	bayer_pattern = vin_sensor_emode_parse(sensor_info, 'B');
	if (bayer_pattern < 0) {
		vin_err("get sensor_emode_parse bayer_pattern fail\n");
		return bayer_pattern;
	}

	if (bayer_pattern == BAYER_PATTERN_RCCG) {
		setting_size = sizeof(imx728_rccg_es3_hdr_4exp_30fps_init_setting) / sizeof(uint32_t)/2;
		vin_info("port: %d imx728_rccg_es3_hdr_4exp_30fps_init_setting = %d\n",
				sensor_info->port, setting_size);
		ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_rccg_es3_hdr_4exp_30fps_init_setting);
		if (ret < 0) {
			vin_err("write imx728_rccg_es3_hdr_4exp_30fps_init_setting error\n");
			return ret;
		}
		if (sensor_info->extra_mode == SENSING_M24B3F120D12_S0R0T4E5) {
			setting_size = sizeof(imx728_sy_single_colortemp_2a_setting) / sizeof(uint32_t)/2;
			vin_info("port: %d imx728_sy_single_colortemp_2a_setting = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, imx728_sy_single_colortemp_2a_setting);
			if (ret < 0) {
				vin_err("write imx728_sy_single_colortemp_2a_setting error\n");
				return ret;
			}
		} else {
			setting_size = sizeof(imx728_dual_colortemp_control_setting) / sizeof(uint32_t)/2;
			vin_info("port: %d imx728_dual_colortemp_control_setting = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, imx728_dual_colortemp_control_setting);
			if (ret < 0) {
				vin_err("write imx728_dual_colortemp_control_setting error\n");
				return ret;
			}
		}
	} else {
		if(sensor_info->extra_mode == STARFISH_M24B0F100D12_S1R0T2E3) {
			setting_size = sizeof(imx728_SF_div6_init_Add_Parameter) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_SF_div6_init_Add_Parameter = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_SF_div6_init_Add_Parameter);
			if (ret < 0) {
				vin_err("write iimx728_div6_init_Add_Parameter error\n");
				return ret;
			}
		} else if(sensor_info->extra_mode == LCE_M24B0F121D12_S1R0T8E6) {
			if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
				setting_size = sizeof(imx728_trigger_internal_mode_setting) / sizeof(uint32_t)/2;
				vin_info("port:%d imx728_trigger_internal_mode_setting = %d\n",
						sensor_info->port, setting_size);
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, imx728_trigger_internal_mode_setting);
				if (ret < 0) {
					vin_err("write imx728_trigger_internal_mode_setting error\n");
					return ret;
				}
				setting_size = sizeof(imx728_lce_mono_2a_setting) / sizeof(uint32_t)/2;
				vin_info("port:%d imx728_lce_mono_2a_setting = %d\n",
						sensor_info->port, setting_size);
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, imx728_lce_mono_2a_setting);
				if (ret < 0) {
					vin_err("write imx728_lce_mono_2a_setting error\n");
					return ret;
				}
			}
		} else if((sensor_info->extra_mode == SUNNY_M24B0F30D12_S1R7T8E3) ||
					(sensor_info->extra_mode == SUNNY_M24B0F120D12_S1R7T8E3)) {
			setting_size = sizeof(imx728_crop) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_crop = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_crop);
			if (ret < 0) {
				vin_err("write imx728_crop error\n");
				return ret;
			}
			setting_size = sizeof(imx728_2a_setting) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_2a_setting = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_2a_setting);
			if (ret < 0) {
				vin_err("write imx728_2a_setting error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == LCE_M24B0F120D12_S1R0T4E5) ||
					(sensor_info->extra_mode == LCE_M24B0F30D12_S1R0T4E5)) {
			setting_size = sizeof(imx728_zeekr_lce_front_30fps_init_setting) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_zeekr_lce_front_30fps_init_setting = %d\n",
					sensor_info->port, setting_size);
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_zeekr_lce_front_30fps_init_setting);
			if (ret < 0) {
				vin_err("write imx728_zeekr_lce_front_30fps_init_setting error\n");
				return ret;
			}
		} else if ((sensor_info->extra_mode == DESAY_M24B0F120D12_S1R0T4E5) ||
					(sensor_info->extra_mode == DESAY_M24B0F30D12_S1R0T4E5)) {
			//part 1 is to standby mode
			setting_size = sizeof(imx728_zeekr_desay_front_30fps_init_setting_part_1) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_zeekr_desay_front_30fps_init_setting_part_1 = %d\n",
					sensor_info->port, setting_size);
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_zeekr_desay_front_30fps_init_setting_part_1);
			if (ret < 0) {
				vin_err("write imx728_zeekr_desay_front_30fps_init_setting_part_1 error\n");
				return ret;
			}

			setting_size = sizeof(imx728_zeekr_desay_front_30fps_init_setting_part_2) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_zeekr_desay_front_30fps_init_setting_part_2 = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_zeekr_desay_front_30fps_init_setting_part_2);
			if (ret < 0) {
				vin_err("write imx728_zeekr_desay_front_30fps_init_setting_part_2 error\n");
				return ret;
			}

			setting_size = sizeof(imx728_2a_setting) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_2a_setting = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_2a_setting);
			if (ret < 0) {
				vin_err("write imx728_2a_setting error\n");
				return ret;
			}
		} else {
			setting_size = sizeof(imx728_hdr_4exp_30fps_init_setting) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_hdr_4exp_30fps_init_setting = %d\n",
					sensor_info->port, setting_size);
			ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_hdr_4exp_30fps_init_setting);
			if (ret < 0) {
				vin_err("write imx728_hdr_4exp_30fps_init_setting error\n");
				return ret;
			}
		}
		fov = vin_sensor_emode_parse(sensor_info, 'F');
		if (fov < 0) {
			vin_err("sensor_mode_parse fov param fail\n");
			return fov;
		}
		if (fov == 120) {
			if(sensor_info->extra_mode == DESAY_M24B0F120D12_S1R0T4E5)
			{
				setting_size = sizeof(zeekr_imx728_fov120_lens_calibration_setting) / sizeof(uint32_t)/2;
				vin_info("now write zeekr_imx728_fov120_lens_calibration_setting\n");
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, zeekr_imx728_fov120_lens_calibration_setting);
				if (ret < 0) {
					vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
					return ret;
				}
			}else {
				setting_size = sizeof(imx728_fov120_lens_calibration_setting) / sizeof(uint32_t)/2;
				vin_info("now write imx728_fov120_lens_calibration_setting\n");
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, imx728_fov120_lens_calibration_setting);
				if (ret < 0) {
					vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
					return ret;
				}
			}
		} else if (fov == 30) {
			if(sensor_info->extra_mode == DESAY_M24B0F30D12_S1R0T4E5) {
				setting_size = sizeof(zeekr_imx728_fov30_lens_calibration_setting) / sizeof(uint32_t)/2;
				vin_info("now write zeekr_imx728_fov30_lens_calibration_setting\n");
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, zeekr_imx728_fov30_lens_calibration_setting);
				if (ret < 0) {
					vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
					return ret;
				}
			}else {
				setting_size = sizeof(imx728_fov30_lens_calibration_setting) / sizeof(uint32_t)/2;
				vin_info("now write imx728_fov30_lens_calibration_setting\n");
				ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, imx728_fov30_lens_calibration_setting);
				if (ret < 0) {
					vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
					return ret;
				}
			}
		} else {
			vin_dbg("not need write lens_calibration_setting\n");
		}
	}

	vin_info("port:%d config sensor_mode: %d\n", sensor_info->port, sensor_info->sensor_mode);
	switch(sensor_info->sensor_mode) {
		case NORMAL_M:  //  normal
			/* ret = sensor_linear_data_init(sensor_info);
			if(ret < 0) {
				vin_err("sensor_linear_data_init %s fail\n", sensor_info->sensor_name);
				return ret;
			} */
			break;
		case PWL_M:
			ret = sensor_pwl_data_init(sensor_info);
			if (ret < 0) {
				vin_err("sensor_pwl_data_init %s fail\n", sensor_info->sensor_name);
				return ret;
			}
			break;
		default:
		    vin_err("not support mode %d\n", sensor_info->sensor_mode);
			ret = -RET_ERROR;
			break;
	}

	/* Sony sensor SNR Priority mode check config parse */
	ret = sensor_param_parse(sensor_info, "sensor_debug/snr_mode_en", ISINT,
			&snr_mode_en);
	if (ret < 0) {
		vin_info("sensor snr mode defaulut as 0\n");
		ret = 0;
	}
	if (snr_mode_en) {
		setting_size = sizeof(imx728_snr_mode_priority_setting) / sizeof(uint32_t)/2;
		vin_info("port: %d imx728_snr_mode_priority_setting = %d\n",
				sensor_info->port, setting_size);
		ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_snr_mode_priority_setting);
		if (ret < 0) {
			vin_err("write imx728_snr_mode_priority_setting error\n");
			return ret;
		}
	}

	// sensor fps set
	if (sensor_info->fps != 30 && sensor_info->fps > 1) {
		usleep(10 * 1000);
		uint16_t vmax_offset = 0;
		if (sensor_info->fps == 12) {
			vmax_offset = (IMX728_30FPS_VMAX * 30 / 12.5) - IMX728_30FPS_VMAX;  // 12.5fps
		} else {
			vmax_offset = (IMX728_30FPS_VMAX * 30 / sensor_info->fps) - IMX728_30FPS_VMAX;
		}
		vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
		vin_info("port:%d set vamx_offset:0x%x fps:%d\n", sensor_info->port,
				vmax_offset, sensor_info->fps);
		ret = bosch_sensor_write16(sensor_info->bus_num, \
					sensor_info->sensor_addr, IMX728_VMAX_OFFSET, vmax_offset);
		if (ret < 0) {
			vin_err("sensor set imx728_vmax_offset err!\r\n");
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_emb_disable(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;

	if (sensor_info->extra_mode == STARFISH_M24B0F121D12_S1R0T2E3 ||
				(sensor_info->extra_mode == DESAY_M24B0F120D12_S1R0T4E5) ||
				(sensor_info->extra_mode == DESAY_M24B0F30D12_S1R0T4E5)) {
		setting_size = sizeof(imx728_emb_disable) / sizeof(uint32_t)/2;
		vin_info("port:%d imx728_emb_disable = %d\n",
				sensor_info->port, setting_size);
		ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, REG16_VAL8,
							setting_size, imx728_emb_disable);
		if (ret < 0) {
			vin_err("write imx728_emb_disable error\n");
			return ret;
		}
		vin_info("sensor_mode_config_init() write imx728 emb disable setting success...\n");
	} else if ((sensor_info->extra_mode == LCE_M24B0F121D12_S1R0T8E6) ||
				(sensor_info->extra_mode == SUNNY_M24B0F30D12_S1R7T8E3) ||
				(sensor_info->extra_mode == SUNNY_M24B0F120D12_S1R7T8E3) ||
				(sensor_info->extra_mode == LCE_M24B0F120D12_S1R0T4E5) ||
				(sensor_info->extra_mode == LCE_M24B0F30D12_S1R0T4E5)) {
		setting_size = sizeof(imx728_emb_only_disable) / sizeof(uint32_t)/2;
		vin_info("port:%d imx728_emb_only_disable = %d\n",
				sensor_info->port, setting_size);
		ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, REG16_VAL8,
							setting_size, imx728_emb_only_disable);
		if (ret < 0) {
			vin_err("write imx728_emb_only_disable error\n");
			return ret;
		}
		vin_info("sensor_mode_config_init() write imx728 emb disable only setting success...\n");
	}

	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;

	ae_enable[sensor_info->dev_port] = HAL_AE_LINE_GAIN_CONTROL;
	awb_enable[sensor_info->dev_port] = HAL_AWB_CCT_CONTROL;
	/* 1.power on*/
	ret = sensor_poweron(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
		goto error;
	}

	if (sensor_info->config_index & CAMERA_FUSA_EN) {
		bosch_set_i2c_crc_enable_flag(sensor_info);
	}

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init error\n");
		goto error;
	}

	if (sensor_info->config_index & CAMERA_FUSA_EN) {
		ret = sensor_i2c_crc_verify_enable(sensor_info);
		if (ret < 0) {
			vin_err("imx728 sccb with crc enable failed\n");
			goto error;
		}
	}

	/* 3. sensor mode config */
	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		goto error;
	}
	/* 4. sensor emb disable */
	ret = sensor_emb_disable(sensor_info);
	if (ret < 0) {
		vin_err("%d : disable sensor emb disable %s fail\n", __LINE__, sensor_info->sensor_name);
		goto error;
	}
	/* 5. config_index_init */
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor do config funcs %s fail\n", sensor_info->sensor_name);
		goto error;
	}
	/* 6. emb enable*/
	if (((sensor_info->config_index & EMBEDDED_MODE) &&
		(sensor_info->config_index & EMBEDDED_DATA))) {
		vin_info("sensor%d enable embeddata\n", sensor_info->port);
		setting_size = sizeof(imx728_embeddata_ctrl) / sizeof(uint32_t) / 2;
		ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				REG16_VAL8, setting_size, imx728_embeddata_ctrl);
		if (ret < 0) {
			vin_err("sensor %s write embedded data mode %d setting error\n",
					sensor_info->sensor_name, EMBEDDED_MODE);
			return ret;
		}
	}
 #if 0//def CAM_DIAG
	/* sensor errb serial -> desrial mfp map */
	ret = max_serial_errb_mfp_map(sensor_info);
	if (ret < 0) {
		if (ret == -FLAG_NOT_FIND) {
			vin_warn("port:%d sensor errb not set mfp\n", sensor_info->port);
			ret = 0;
		} else {
			vin_err("port:%d sensor errb map fail\n", sensor_info->port);
			goto error;
		}
	}
#endif
    read_poc_current_voltage(sensor_info);
	return ret;

error:
	vin_info("sensor%d init failed, poc off\n", sensor_info->port);
	read_poc_current_voltage(sensor_info);
	sensor_poc_off(sensor_info);
	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, sensor_addr, deserial_addr;
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t *pdata = NULL;
	int32_t bayer_pattern = 0;

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -HB_CAM_SERDES_CONFIG_FAIL;
	}
	bus = deserial_if->bus_num;
	sensor_addr = sensor_info->sensor_addr;
	deserial_addr = deserial_if->deserial_addr;

	bayer_pattern = vin_sensor_emode_parse(sensor_info, 'B');
	if (bayer_pattern < 0) {
		vin_err("get sensor_emode_parse bayer_pattern fail\n");
		return bayer_pattern;
	}

	if (bayer_pattern == BAYER_PATTERN_RCCG) {
		pdata = imx728_rccg_es3_Stream_on;
		setting_size = sizeof(imx728_rccg_es3_Stream_on) / sizeof(uint32_t) / 2;
		vin_info("port:%d imx728_rccg_es3_Stream_on = %d\n",
				sensor_info->port, setting_size);
	} else {
	vin_info("port:%d config sensor_mode: %d\n", sensor_info->port, sensor_info->sensor_mode);
		if (sensor_info->extra_mode == STARFISH_M24B0F121D12_S1R0T2E3 ||
			sensor_info->extra_mode == STARFISH_M24B0F100D12_S1R0T2E3) {
			pdata = imx728_SF_Stream_on_Add_Parameter;
			setting_size = sizeof(imx728_SF_Stream_on_Add_Parameter) / sizeof(uint32_t) / 2;
			vin_info("port:%d imx728_SF_Stream_on_Add_Parameter = %d\n",
					sensor_info->port, setting_size);
		} else {
			pdata = imx728_Stream_on_Add_Parameter;
			setting_size = sizeof(imx728_Stream_on_Add_Parameter) / sizeof(uint32_t) / 2;
			vin_info("port:%d imx728_Stream_on_Add_Parameter = %d\n",
					sensor_info->port, setting_size);
		}
	}
	ret = bosch_sensor_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, pdata);
	if (ret < 0) {
		vin_err("write imx728_Stream_on error\n");
		return ret;
	}

	vin_info("port:%d is streaming on\n", sensor_info->port);

	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, i;
	uint8_t value;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	setting_size = sizeof(imx728_stream_off_setting)/sizeof(uint32_t)/2;
	vin_info("%s sensor_stop setting_size %d\n",
			sensor_info->sensor_name, setting_size);
	for(i = 0; i < setting_size; i++) {
		ret = hb_vin_i2c_write_reg16_data8(bus, sensor_addr,
							imx728_stream_off_setting[i*2],
							imx728_stream_off_setting[i*2 + 1]);
		if (ret < 0) {
			vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		}
	}
	usleep(40*1000);
	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	vin_info("sensor%d deinit\n", sensor_info->port);
	sensor_poc_off(sensor_info);

	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl(sensor_info->gpio_pin[gpio],
						     sensor_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -1;
				}
			}
		}
	}

	return ret;
}

static int32_t sensor_poweroff(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	ret = sensor_deinit(sensor_info);
	return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	setting_size = sizeof(imx728_stream_off_setting) / sizeof(uint32_t) / 2;
	vin_info("%s sensor_stream_off setting_size %d\n",
			sensor_info->sensor_name, setting_size);
	for (i = 0; i < setting_size; i++) {
		ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
						   sensor_addr, imx728_stream_off_setting[i * 2],
						   imx728_stream_off_setting[i * 2 + 1]);
		if (ret < 0) {
			vin_err("%s stream off failed\n", sensor_info->sensor_name);
			return ret;
		}
	}
	usleep(40*1000);
	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	setting_size = sizeof(imx728_stream_on_setting) / sizeof(uint32_t) / 2;
	for (i = 0; i < setting_size; i++) {
		ret = bosch_sensor_write(sensor_info->bus_num,
						   sensor_addr, imx728_stream_on_setting[i * 2],
						   imx728_stream_on_setting[i * 2 + 1]);
		if (ret < 0) {
			vin_err("%s : stream on failed\n", sensor_info->sensor_name);
		}
	}
	usleep(35*1000);
	return ret;
}

static int32_t sensor_start_control(hal_control_info_t *info)
{
	int32_t ret = RET_OK;
	uint32_t port = info->port;

	vin_dbg("sensor_start_control port%d\n", port);
	return ret;
}

static int32_t sensor_end_control(hal_control_info_t *info)
{
	int32_t ret = RET_OK;
	uint32_t port = info->port;

	vin_dbg("sensor_end_control port%d\n", port);
	return ret;
}

/**
 * @brief sensor_aexp_line_gain_control : calculate line & gain via isp param
 *
 * @param [in] info : sensor info
 * @param [in] mode : mode
 * @param [in] line : isp line
 * @param [in] line_num : isp line_num
 * @param [in] again : isp again
 * @param [in] dgain : isp dgain
 * @param [in] gain_num : isp gain_num
 *
 * @return ret
 */
static int32_t sensor_aexp_line_gain_control(hal_control_info_t *info, uint32_t mode,
		uint32_t *line, uint32_t line_num, uint32_t *again, uint32_t *dgain, uint32_t gain_num)
{
	int i, ret = RET_OK;
	uint16_t curse_index;
	int bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	uint16_t gain_val = 0;
	uint32_t line_val = 0;
	uint16_t line_v[2] = {0};
	uint32_t line_sp2=0;
	vin_dbg("port:%d, aexp mode %d, line:%d -> 0x%x, again:%d -> 0x%x, dgain:%d -> 0x%x\n",
			info->port, mode, line[0], ntohl(line[0]),
			again[0], imx728_again_lut[again[0]], dgain[0], imx728_dgain_lut[dgain[0]]);

	if (PWL_M == info->sensor_mode) {
		// again
        curse_index = sizeof(imx728_again_lut) / sizeof(uint32_t) - 1;
        if (again[0] > curse_index)
            again[0] = curse_index;
        else
            curse_index = again[0];

		gain_val = ntohs((uint16_t)imx728_again_lut[curse_index]);
		ret = bosch_sensor_write16(bus, sensor_addr, FME_SENSAGAIN, gain_val);
		if (ret < 0) {
			vin_err("port:%d write AGAIN value: 0x%x fail !!!\n", info->port, gain_val);
			return -RET_ERROR;
		}

		// dgain
		curse_index = sizeof(imx728_dgain_lut) / sizeof(uint32_t) - 1;
		if (dgain[0] > curse_index)
			dgain[0] = curse_index;
		else
			curse_index = dgain[0];

		gain_val = ntohs((uint16_t)imx728_dgain_lut[curse_index]);
		ret = bosch_sensor_write16(bus, sensor_addr, FME_SENSDGAIN, gain_val);
		if (ret < 0) {
			vin_err("port:%d write DGAIN value: 0x%x fail !!!\n", info->port, gain_val);
			return -RET_ERROR;
		}

		// line
		line_val = ntohl(line[0]);
		line_v[0] = (line_val >> 16) & 0xffff;
		line_v[1] = line_val & 0xffff;
		for(int i = 0; i < 2; i++) {
			ret = bosch_sensor_write16(bus, sensor_addr, IMX728_SP1 + 2 * i, line_v[i]);
			if (ret < 0) {
				vin_err("port:%d write SP1 value: 0x%x fail !!!\n", info->port, line_v[i]);
				return -RET_ERROR;
			}
		}
		//sp2 fixed >= 11ms
		line_sp2=(line[0]>SP2LFM_minexpl)?line[0]:SP2LFM_minexpl;
		line_val = ntohl(line_sp2);
		line_v[0] = (line_val >> 16) & 0xffff;
		line_v[1] = line_val & 0xffff;
		for(int i = 0; i < 2; i++) {
			ret = bosch_sensor_write16(bus, sensor_addr, IMX728_SP2 + 2*i, line_v[i]);
			if (ret < 0) {
				vin_err("port:%d write SP2 value: 0x%x fail !!!\n", info->port, line_v[i]);
				return -RET_ERROR;
			}
		}
	} else {
		vin_err("Invid sensor mode: %d\n", info->sensor_mode);
		return -RET_ERROR;
	}

	return ret;
}

static void set_hdr_with_gain_and_temp(int32_t bus, uint8_t sensor_addr, uint32_t color_temper)
{
	float ratio;
	uint16_t set_color_val;

	if (color_temper <= 3200) {
		ratio = 0;
	} else if (color_temper >= 6500) {
		ratio = 1;
	} else {
		ratio = ((float)color_temper - 3200) / 3300;
	}
	vin_dbg("color temp is %d, ratio is %1f\n", color_temper, ratio);
//SP1L
	set_color_val = (uint16_t)(SP1L_CF0_3200_val + (SP1L_CF0_6500_val - SP1L_CF0_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF0_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF0_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1L_CF1_3200_val + (SP1L_CF1_6500_val - SP1L_CF1_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF1_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF1_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1L_CF2_3200_val + (SP1L_CF2_6500_val - SP1L_CF2_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF2_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF2_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1L_CF3_3200_val + (SP1L_CF3_6500_val - SP1L_CF3_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF3_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1L_CF3_Y1, set_color_val);
//SP1EC
	set_color_val = (uint16_t)(SP1EC_CF0_3200_val + (SP1EC_CF0_6500_val - SP1EC_CF0_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF0_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF0_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1EC_CF1_3200_val + (SP1EC_CF1_6500_val - SP1EC_CF1_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF1_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF1_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1EC_CF2_3200_val + (SP1EC_CF2_6500_val - SP1EC_CF2_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF2_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF2_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1EC_CF3_3200_val + (SP1EC_CF3_6500_val - SP1EC_CF3_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF3_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1EC_CF3_Y1, set_color_val);
//SP2
	set_color_val = (uint16_t)(SP2_CF0_3200_val + (SP2_CF0_6500_val - SP2_CF0_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF0_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF0_Y1, set_color_val);

	set_color_val = (uint16_t)(SP2_CF1_3200_val + (SP2_CF1_6500_val - SP2_CF1_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF1_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF1_Y1, set_color_val);

	set_color_val = (uint16_t)(SP2_CF2_3200_val + (SP2_CF2_6500_val - SP2_CF2_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF2_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF2_Y1, set_color_val);

	set_color_val = (uint16_t)(SP2_CF3_3200_val + (SP2_CF3_6500_val - SP2_CF3_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF3_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP2_CF3_Y1, set_color_val);
//SP1VS
	set_color_val = (uint16_t)(SP1VS_CF0_3200_val + (SP1VS_CF0_6500_val - SP1VS_CF0_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF0_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF0_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1VS_CF1_3200_val + (SP1VS_CF1_6500_val - SP1VS_CF1_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF1_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF1_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1VS_CF2_3200_val + (SP1VS_CF2_6500_val - SP1VS_CF2_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF2_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF2_Y1, set_color_val);

	set_color_val = (uint16_t)(SP1VS_CF3_3200_val + (SP1VS_CF3_6500_val - SP1VS_CF3_3200_val) * ratio);
	set_color_val = ntohs(set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF3_Y0, set_color_val);
	bosch_sensor_write16(bus, sensor_addr, SP1VS_CF3_Y1, set_color_val);

	return;
}

/**
 * @brief sensor_awb_cct_control : awb control
 *
 * @param [in] info : sensor info
 * @param [in] mode : mode
 * @param [in] rgain : isp rgain
 * @param [in] bgain : isp bgain
 * @param [in] grgain : isp grgain
 * @param [in] gbgain : isp gbgain
 * @param [in] color_temper : isp color temperature
 *
 * @return ret
 */
static int32_t sensor_awb_cct_control(hal_control_info_t *info, uint32_t mode, uint32_t rgain,
			uint32_t bgain, uint32_t grgain, uint32_t gbgain, uint32_t color_temper)
{
	int32_t ret = RET_OK;
	uint16_t val = 0;
	uint16_t get_val = 0;
	int32_t bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	vin_dbg("port:%d, awb rgain: 0x%x, bgain: 0x%x, grgain: %d, gbgain: %d, color_temp: %d\n",
			info->port, rgain, bgain, grgain, gbgain, color_temper);

	if (info->extra_mode == LCE_M24B3F120D12_S1R0T4E5) {
		// dual colortemp scene interlock control
		if(color_temper > 5000 && awb_scene_flag[info->port] == 1) {
			ret = bosch_sensor_write(bus, sensor_addr, SCENE_SWITCH, 0x00);
			if (ret == RET_OK)
				awb_scene_flag[info->port] = 0;
			vin_dbg("awb ctrl color_temp:%d is hightemper color, set 0x9754 0x00 \n", color_temper);
		} else if (color_temper < 4500 && awb_scene_flag[info->port] == 0) {
			ret = bosch_sensor_write(bus, sensor_addr, SCENE_SWITCH, 0x01);
			if (ret == RET_OK)
				awb_scene_flag[info->port] = 1;
			vin_dbg("awb ctrl color_temp:%d is lowtemper color, set 0x9754 0x01 \n", color_temper);
		} else {
			// colortemp scene no change, not need to switch
			;
		}
		if (ret < 0) {
			vin_err("port:%d write SceneFunction Switch_ID value: 0x%x fail !!!\n", info->port, val);
			return -RET_ERROR;
		}
	} else {
		//set gain for hdr with temp
		set_hdr_with_gain_and_temp(bus, sensor_addr, color_temper);
	}
	// rgain
	val = ntohs((uint16_t)rgain);
	ret = bosch_sensor_write16(bus, sensor_addr, FULLMWBGAIN_R, val);
	if (ret < 0) {
		vin_err("port:%d write RGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// bgain
	val = ntohs((uint16_t)bgain);
	ret = bosch_sensor_write16(bus, sensor_addr, FULLMWBGAIN_B, val);
	if (ret < 0) {
		vin_err("port:%d write BGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// grgain
	val = ntohs((uint16_t)grgain);
	ret = bosch_sensor_write16(bus, sensor_addr, FULLMWBGAIN_GR, val);
	if (ret < 0) {
		vin_err("port:%d write GRGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// gbgain
	val = ntohs((uint16_t)gbgain);
	ret = bosch_sensor_write16(bus, sensor_addr, FULLMWBGAIN_GB, val);
	if (ret < 0) {
		vin_err("port:%d write GBGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	return 0;
}

#if 0 //def CAM_DIAG
#if 0
static int32_t camera_ov_diag_temperature(diag_node_info_t *node)
{
	int32_t ret = 0;
	int32_t fault = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint16_t reg_addr = node->diag_info.t.reg.reg_addr;
	uint32_t port = DIAG_SNR_PORT(node->diag_id);
	int32_t value = 0;
	float temp = 0.0;

	ret = hb_vin_i2c_read_reg16_data16(bus, dev_addr, reg_addr);
	if (ret < 0) {
		vin_err("ov senor read temperature reg error\n");
		return ret;
	}
	value = (ret <= 0xC000) ? ret : (-1) * (ret - 0xC000);
	value = (value * OV_TEMP_RATIO) >> 8;
	temp = value / 1000.0;
	vin_dbg("Temp monitor port:%d temp = %f \n", port, temp);
	if (temp > node->diag_info.t.reg.reg_max ||
		temp < node->diag_info.t.reg.reg_min) {
		fault = 1;
		vin_warn("ov sensor port: %d temp: %f out of range(%d,%d)\n",
			port, temp, node->diag_info.t.reg.reg_min, node->diag_info.t.reg.reg_max);
	} else {
		fault = 0;
	}

	return fault;
}
#endif
static int32_t sony_sensor_diag_fault_inject(diag_node_info_t *node, int32_t inject)
{
	int32_t ret = 0;
	uint8_t val = 0;
	uint16_t reg_addr = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint32_t port = DIAG_SNR_PORT(node->diag_id);
	uint16_t diag_type = DIAG_SUB_ID(node->diag_id);

	vin_info("bus:%d dev_addr:0x%02x port:%d diag_type:0x%02x fault inject:%d\n",
			bus, dev_addr, port, diag_type, inject);

	switch (diag_type) {
	case CAMERA_IMX728_ERRB_ERROR:
	case CAMERA_IMX728_ROW_COLUMN_ID_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG1 : IMX728_FAULT_CLEAR_REG1;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(4);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("row column id fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_PLL_CLOCK_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG2 : IMX728_FAULT_CLEAR_REG2;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(0);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("pll clock fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_RAM_CRC_1BIT_DATA_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_RAM_CRC_REG : IMX728_FAULT_CLEAR_RAM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(1);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_RAM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_RAM_CRC_REG : IMX728_FAULT_CLEAR_RAM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(2);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_RAM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_RAM_CRC_REG : IMX728_FAULT_CLEAR_RAM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(3);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_ROM_CRC_1BIT_DATA_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_ROM_CRC_REG : IMX728_FAULT_CLEAR_ROM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(3);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_ROM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_ROM_CRC_REG : IMX728_FAULT_CLEAR_ROM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(4);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_ROM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_ROM_CRC_REG : IMX728_FAULT_CLEAR_ROM_CRC_REG;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(5);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_IMX728_AVDD_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG1 : IMX728_FAULT_CLEAR_REG1;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(5);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("AVDD fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
	case CAMERA_IMX728_DOVDD_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG1 : IMX728_FAULT_CLEAR_REG1;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(6);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("DOVDD fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
	case CAMERA_IMX728_DVDD_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG1 : IMX728_FAULT_CLEAR_REG1;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(7);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("DVDD fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
	case CAMERA_IMX728_TEMP1_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG2 : IMX728_FAULT_CLEAR_REG2;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(4);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("temp1 fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
	break;
	case CAMERA_IMX728_TEMP2_ERROR:
		reg_addr = inject ? IMX728_FAULT_INJECT_REG2 : IMX728_FAULT_CLEAR_REG2;
		val = bosch_sensor_read(bus, dev_addr, reg_addr);
		val = val | BIT(5);
		ret = bosch_sensor_write(bus, dev_addr, reg_addr, val);
		vin_info("temp2 fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
		break;
	default:
		vin_err("fault inject diag type is not mismatch\n");
		return -1;
	}
	ret = bosch_sensor_write(bus, dev_addr, IMX728_FAULT_INJECT_CLERA, 0x01);
	if (ret < 0) {
		vin_err("bus:%d dev_addr:0x%02x fault inject: %d fail\n",
				bus, dev_addr, inject);
		return ret;
	}

	return 0;
}

int32_t sensor_diag_nodes_init(sensor_info_t *sensor_info)
{
	int32_t ret = 0;
	uint32_t port_id = 0;
	diag_node_info_t *diag_node = NULL;
	diag_node_info_t *sub_node = NULL;
	diag_node = cam_diag_get_nodes(6);
	sub_node = cam_diag_get_nodes(8);

	if (diag_node == NULL || sub_node == NULL) {
		vin_err("cam_diag_get_nodes failed\n");
		return -RET_ERROR;
	}
	vin_info("diag_nodes info port: %d, name: %s, bus: %d, addr: 0x%x, errb: %d, gpio_type: %d\n",
			 sensor_info->dev_port, sensor_info->sensor_name, sensor_info->bus_num,
			 sensor_info->sensor_addr, sensor_info->sensor_errb, CAM_GPIO_TYPE(sensor_info->sensor_errb));

	port_id = sensor_info->dev_port + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ERRB_CHECK, CAMERA_IMX728_ERRB_ERROR);
	diag_node->diag_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(sensor_info->sensor_errb);
	diag_node->diag_info.t.gpio.gpio_index = sensor_info->sensor_errb;
	diag_node->diag_info.t.gpio.gpio_active = CAM_DIAG_GPIO_LOW;
	diag_node->diag_info.t.gpio.gpio_count = 2;
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROW_COLUMN_ID, CAMERA_IMX728_ROW_COLUMN_ID_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG1;
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_PLL_CLOCK, CAMERA_IMX728_PLL_CLOCK_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG2;
	sub_node->diag_info.t.reg.reg_mask = 0x01;
	sub_node->diag_info.t.reg.reg_active = 0x01;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_IMX728_RAM_CRC_1BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_RAM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_IMX728_RAM_CRC_2BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_RAM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x04;
	sub_node->diag_info.t.reg.reg_active = 0x04;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_IMX728_RAM_CRC_1BIT_ADDRE_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_RAM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x08;
	sub_node->diag_info.t.reg.reg_active = 0x08;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_IMX728_ROM_CRC_1BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_ROM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x08;
	sub_node->diag_info.t.reg.reg_active = 0x08;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_IMX728_ROM_CRC_2BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_ROM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_IMX728_ROM_CRC_1BIT_ADDRE_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_ROM_CRC_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x20;
	sub_node->diag_info.t.reg.reg_active = 0x20;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_IMX728_AVDD_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG1;
	sub_node->diag_info.t.reg.reg_mask = 0x20;
	sub_node->diag_info.t.reg.reg_active = 0x20;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_IMX728_DOVDD_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG1;
	sub_node->diag_info.t.reg.reg_mask = 0x40;
	sub_node->diag_info.t.reg.reg_active = 0x40;

	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_IMX728_DVDD_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG1;
	sub_node->diag_info.t.reg.reg_mask = 0x80;
	sub_node->diag_info.t.reg.reg_active = 0x80;

	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_IMX728_TEMP1_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG2;
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;;
	//diag_node->fault_judging = camera_sony_diag_temperature;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_IMX728_TEMP2_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = IMX728_FAULT_REG2;
	sub_node->diag_info.t.reg.reg_mask = 0x20;
	sub_node->diag_info.t.reg.reg_active = 0x20;
	//diag_node->fault_judging = camera_sony_diag_temperature;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	return 0;
}
#endif  // #ifdef CAM_DIAG

static int32_t sensor_read_eeprom_data(sensor_info_t *const sensor_info, uint32_t const address, uint32_t const length, uint8_t *const buffer)
{
    vin_info("%s: %d read_eeprom_data[Addr: 0x%06x, Len: 0x%06x]\n", sensor_info->sensor_name, sensor_info->port, address, length);

    int32_t ret = RET_OK;
    uint8_t pCmdBuf[7] = {0};
    uint16_t read_length = 0;
    uint8_t val[4] = {0};

    if (buffer == NULL) {
        vin_err("buffer NULL\n");
        return RET_ERROR;
    }

    /* set flash write after 8Mbits */
    val[3] = 0x0;
    val[2] = 0x10;
    val[1] = 0x0;
    val[0] = 0x0;
    hb_vin_i2c_write_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, 0x9618, val, sizeof(val) / sizeof(uint8_t));
    /* check set flash write after 8Mbits valid*/
    hb_vin_i2c_read_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, 0x9618, val, 4);
    unsigned int flash_size = (val[3] << 24) + (val[2] << 16) + (val[1] << 8) + val[0];
    if (flash_size != FLASH_SIZE_8MBITS) {
        vin_err("set flash write after 8Mbits fail, FlASH_SIZE=0x%08x\n",flash_size);
        return RET_ERROR;
    }

    /* Serial NOR Flash Device Access */
    ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, 0xFFFFu, 0xF7);
    if (ret < 0) {
        vin_err("%s : Serial NOR FLash Device Access failed %d \n", sensor_info->sensor_name, ret);
        return ret;
    }

    /* Serial NOR Flash Access Unlock */
    pCmdBuf[0] = 0x05;
    pCmdBuf[1] = 0x01;
    pCmdBuf[2] = 0x00;
    pCmdBuf[3] = 0x00;
    pCmdBuf[4] = 0x00;
    pCmdBuf[5] = 0x5A;
    pCmdBuf[6] = 0x01;
    ret = hb_vin_i2c_write_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, 0x8000u, pCmdBuf, sizeof(pCmdBuf) / sizeof(uint8_t));
    if (ret < 0) {
        vin_err("%s : Serial NOR FLash Access Unlock failed %d \n", sensor_info->sensor_name, ret);
        return ret;
    }

    /* Send read CMD and Read data */
    for (uint32_t i = 0u; i < length; i += MAX_BLOCK_READ_SIZE) {
        read_length = (length - i) >= MAX_BLOCK_READ_SIZE ? MAX_BLOCK_READ_SIZE : (length - i);
        memset(pCmdBuf, 0, sizeof(pCmdBuf));
        pCmdBuf[0] = 0x01;
        pCmdBuf[1] = ((address + i) >> 24u) & 0xffu;
        pCmdBuf[2] = ((address + i) >> 16u) & 0xffu;
        pCmdBuf[3] = ((address + i) >> 8u) & 0xffu;
        pCmdBuf[4] = (address + i) & 0xffu;
        pCmdBuf[5] = 0x5A;
        pCmdBuf[6] = 0x01;
        ret = hb_vin_i2c_write_block_reg16(sensor_info->bus_num,sensor_info->sensor_addr,0x8000u,pCmdBuf,sizeof(pCmdBuf) / sizeof(uint8_t));
        if (ret < 0) {
            vin_err("%s : Serial NOR Flash Write command buffer failed %d \n", sensor_info->sensor_name, ret);
            return ret;
        }

        (void)usleep(5 * 1000);
        (void)memset(buffer + i, 0, read_length);
        ret = camera_i2c_read_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, 0x0000, buffer + i, read_length);
        if (ret < 0) {
            vin_err("%s : Serial NOR Flash Read data failed %d \n", sensor_info->sensor_name, ret);
            return ret;
        }
    }

    /*Serial NOR Flash Access lock*/
    memset(pCmdBuf, 0, sizeof(pCmdBuf));
    pCmdBuf[0] = 0x05;
    pCmdBuf[1] = 0x00;
    pCmdBuf[2] = 0x00;
    pCmdBuf[3] = 0x00;
    pCmdBuf[4] = 0x00;
    pCmdBuf[5] = 0x5A;
    pCmdBuf[6] = 0x01;
    ret = hb_vin_i2c_write_block_reg16(sensor_info->bus_num, sensor_info->sensor_addr, 0x8000u, pCmdBuf, sizeof(pCmdBuf) / sizeof(uint8_t));
    if (ret < 0) {
        vin_err("%s : Serial NOR Flash Access lock failed %d \n", sensor_info->sensor_name, ret);
        return ret;
    }
    return RET_OK;
}

/**
 * @brief sensor_userspace_control : ae, awb enable or disable
 *
 * @param [in] port : port
 * @param [in] enable : set different value to enable different func
 *
 * @return ret
 */
static int32_t sensor_userspace_control(uint32_t port, uint32_t *enable)
{
#if (!EN_DRIVER_CONTROL)
	/* enable awb_cct_control and aexp_line_gain_control */
	*enable = (HAL_AWB_CCT_CONTROL & awb_enable[port]) +
			  (HAL_AE_LINE_GAIN_CONTROL & ae_enable[port]);
	vin_info("port:%d enter userspace_control enable = %d\n", port, *enable);
#endif
	return 0;
}

int32_t sensor_parse_embed_data(sensor_info_t *sensor_info, char* raw_data,
	struct embed_data_info_s* embed_data)
{
	uint32_t frame_length = 0;
	uint32_t addtion_line = 0;

	if (sensor_info == NULL || raw_data == NULL || embed_data == NULL) {
		vin_err("%s input para is null\n", __func__);
		return -1;
	}

	if(sensor_info->config_index & CAMERA_FUSA_EN) {
		if(verify_and_parse_emb_error_info(sensor_info, raw_data, embed_data) != 0)
		{
			vin_err("emb data verify failed\n");
			return -1;
		}
	}

	/* sensor frame counter information */
	embed_data->frame_count = ((raw_data[80] >> 4u) | ((raw_data[81] & 0x0F) << 4u))
			| (((raw_data[82] >> 4u) | ((raw_data[83] & 0x0F) << 4u)) << 8u)
			| (((raw_data[84] >> 4u) | ((raw_data[85] & 0x0F) << 4u)) << 16u)
			| (((raw_data[86] >> 4u) | ((raw_data[87] & 0x0F) << 4u)) << 24u);

	embed_data->temperatures[0] = ((raw_data[136] >> 4u) | ((raw_data[137] & 0x0F) << 4u)
			| (((raw_data[138] >> 4u) | ((raw_data[139] & 0x0F) << 4u)) << 8u)) & 0x0FFF;
	embed_data->temperatures[0] = (embed_data->temperatures[0] / 16) - 50u;
	embed_data->temperatures[1] = (((raw_data[140] >> 4u) | ((raw_data[141] & 0x0F) << 4u))
			| (((raw_data[142] >> 4u) | ((raw_data[143] & 0x0F) << 4u)) << 8u)) & 0x0FFF;
	embed_data->temperatures[1] = (embed_data->temperatures[1] / 16) - 50u;
	embed_data->num_temp = 2u;

	vin_dbg("[Frame] Counter: %d, Celsius[0]: %d, Celsius[1]: %d\n",
			embed_data->frame_count,
			embed_data->temperatures[0],
			embed_data->temperatures[1]);


	frame_length = ((raw_data[40] >> 4u) | ((raw_data[41] & 0x0F) << 4u))
			| (((raw_data[42] >> 4u) | ((raw_data[43] & 0x0F) << 4u)) << 8u)
			| (((raw_data[44] >> 4u) | ((raw_data[45] & 0x0F) << 4u)) << 16u);

	addtion_line = ((raw_data[46] >> 4u) | ((raw_data[47] & 0x0F) << 4u))
				| (((raw_data[48] >> 4u) | ((raw_data[49] & 0x0F) << 4u)) << 8u)
				| (((raw_data[50] >> 4u) | ((raw_data[51] & 0x0F) << 4u)) << 16u);
	/*
	 * exposures[0] -> SP1H
	 * exposures[1] -> SP1L
	 * exposures[2] -> SP2
	 * exposures[3] -> SP1VS
	*/
	embed_data->exposures[0] = ((raw_data[264] >> 4u) | ((raw_data[265] & 0x0F) << 4u))
									| (((raw_data[266] >> 4u) | ((raw_data[267] & 0x0F) << 4u)) << 8u)
									| ((((raw_data[268] >> 4u) | ((raw_data[269] & 0x0F) << 4u)) & 0x03) << 16u);
	embed_data->exposures[1] = ((raw_data[264] >> 4u) | ((raw_data[265] & 0x0F) << 4u))
									| (((raw_data[266] >> 4u) | ((raw_data[267] & 0x0F) << 4u)) << 8u)
									| ((((raw_data[268] >> 4u) | ((raw_data[269] & 0x0F) << 4u)) & 0x03) << 16u);
	embed_data->exposures[2] = ((raw_data[272] >> 4u) | ((raw_data[273] & 0x0F) << 4u))
									| (((raw_data[274] >> 4u) | ((raw_data[275] & 0x0F) << 4u)) << 8u)
									| ((((raw_data[276] >> 4u) | ((raw_data[277] & 0x0F) << 4u)) & 0x03) << 16u);
	embed_data->exposures[3] = ((raw_data[280] >> 4u) | ((raw_data[281] & 0x0F) << 4u));

	vin_dbg("[Exposure] SP1H/SP1L 0x%x 0x%x, SP1VS 0x%x, SP2 0x%x\n",
		embed_data->exposures[0],
		embed_data->exposures[1],
		embed_data->exposures[2],
		embed_data->exposures[3]);


	embed_data->exposures[0] = (uint32_t)((float)embed_data->exposures[0]*((1/30.f)/(float)(frame_length + addtion_line)) * 1e6);
	embed_data->exposures[1] = (uint32_t)((float)embed_data->exposures[1]*((1/30.f)/(float)(frame_length + addtion_line)) * 1e6);
	embed_data->exposures[2] = (uint32_t)((float)embed_data->exposures[2]*((1/30.f)/(float)(frame_length + addtion_line)) * 1e6);
	embed_data->exposures[3] = (uint32_t)((float)embed_data->exposures[3]*((1/30.f)/(float)(frame_length + addtion_line)) * 1e6);
	embed_data->exposure = embed_data->exposures[0];

	vin_dbg("[Exposure] frame_length 0x%x 0x%x\n",frame_length, addtion_line);
	vin_dbg("[Exposure] SP1H/SP1L %d %d, SP1VS %d, SP2 %d us\n",
			embed_data->exposures[0],
			embed_data->exposures[1],
			embed_data->exposures[2],
			embed_data->exposures[3]);

	return 0;
}

static int32_t sensor_get_errb_status(sensor_info_t *const info, void *const CamErrbStatus)
{
	int32_t val = RET_OK;
	CameraModuleErrbStatus *status = (CameraModuleErrbStatus*)CamErrbStatus;
	memset(status, 0, sizeof(CameraModuleErrbStatus));
	//Sensor Errb Status
	val = serial_get_mfp_status(info, 5);
	if (val < 0) {
		vin_err("%s info->port [%d] read sensor errb status faild\n",
			__func__, info->port);
		return val;
	}
	status->isSnrErrbAsserted = !((val & 0x08)?1:0);
	//POC Errb Status
	val = serial_get_mfp_status(info, 6);
	if (val < 0) {
		vin_err("%s info->port [%d] read sensor errb status faild\n",
			__func__, info->port);
		return val;
	}
	status->isPoCErrbAsserted = !((val & 0x08)?1:0);
	//Serial Errb Status
	val = serial_get_errb_status(info, status);
	if (val < 0) {
		vin_err("%s info->port [%d] read serial errb status faild\n",
			__func__, info->port);
		return val;
	}
	return 0;
}

static int32_t
ReadRegisters(sensor_info_t *const sensorInfo,
              uint16_t const componentId,
              uint16_t const registerAddr,
              uint16_t const dataLength,
              uint8_t *const dataBuffer)
{
	int32_t status = HBN_STATUS_SUCESS;

	if (NULL == sensorInfo || NULL == dataBuffer) {
		return -HBN_STATUS_INVALID_NULL_PTR;
	}

	if (componentId == 0) {
		status = bosch_sensor_read_block(sensorInfo->bus_num,
		                                     sensorInfo->sensor_addr, 2,
		                                     registerAddr,
		                                     dataBuffer,
		                                     dataLength);
	} else if (componentId == 1) {
		for(int i = 0; i < dataLength; i++)
		{
			status = bosch_serial_read_with_crc(sensorInfo->bus_num,
												sensorInfo->serial_addr,
												REG16_VAL8,
												registerAddr+i);
			if (status < 0) {
				vin_info("%s: %d ReadRegisters failed %d\n",
						sensorInfo->sensor_name, sensorInfo->port, status);
				return status;
			}

			dataBuffer[i] = status & 0xFF;
		}
	} else {
		status = -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	if (status < 0) {
		vin_info("%s: %d ReadRegisters failed %d\n",
				sensorInfo->sensor_name, sensorInfo->port, status);
		return status;
	}

	return HBN_STATUS_SUCESS;
}

static int32_t
WriteRegisters(sensor_info_t *const sensorInfo,
               uint16_t const componentId,
               uint16_t const registerAddr,
               uint16_t const dataLength,
               uint8_t *const dataBuffer)
{
	int32_t status = HBN_STATUS_SUCESS;

	if (NULL == sensorInfo || NULL == dataBuffer) {
		return -HBN_STATUS_INVALID_NULL_PTR;
	}

	if (componentId == 0) { // MODULE_COMPONENT_SENSOR
		status = bosch_sensor_write_block(sensorInfo->bus_num,
		                                      sensorInfo->sensor_addr, 2,
		                                      registerAddr,
		                                      dataBuffer,
		                                      dataLength);
	} else if (componentId == 1) { // MODULE_COMPONENT_SERIALIZER
		for(int i = 0; i < dataLength; i++)
		{
			status = bosch_serial_write_with_crc(sensorInfo->bus_num,
												sensorInfo->serial_addr,
												REG16_VAL8,
												registerAddr+i,
												dataBuffer[i]);
		}
	} else {
		status = -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	if (status < 0) {
		vin_info("%s: %d WriteRegisters failed %d\n",
				sensorInfo->sensor_name, sensorInfo->port, status);
		return status;
	}

	return HBN_STATUS_SUCESS;
}
SENSOR_MODULE_ECF(boschimx728, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t boschimx728 = {
	.module = SENSOR_MNAME(boschimx728),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.start_control = sensor_start_control,
	.end_control = sensor_end_control,
	.aexp_line_gain_control = sensor_aexp_line_gain_control,
	.awb_cct_control = sensor_awb_cct_control,
	.userspace_control = sensor_userspace_control,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
#ifdef CAM_DIAG
	//.diag_nodes_init = sensor_diag_nodes_init,
#endif
	.read_eeprom_data = sensor_read_eeprom_data,
	.parse_embed_data = sensor_parse_embed_data,
	.cam_get_errb_status = sensor_get_errb_status,
	.cam_get_sensor_error_info = sensor_get_error_info,
	.cam_get_serial_error_info = serial_get_error_info,
	.read_register = ReadRegisters,
	.write_register = WriteRegisters,
};
