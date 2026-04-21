//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[imx623std]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <arpa/inet.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "inc/imx623std_setting.h"
#include "sensor_effect_common.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"

#define SENSOR_REG_WIDTH REG16_VAL16
#define SERDES_REG_WIDTH REG16_VAL8
#define POC_REG_WIDTH REG8_VAL8

#define DEFAULT_SENSOR_ADDR		(0x10)
#define DEFAULT_SERIAL_ADDR		(0x40)
#define DEFAULT_DESERIAL_ADDR	(0x29)

#define EN_DRIVER_CONTROL 0U
#define EEPROM_I2C_ADDR_ALIAS_ID        (0x51)

#ifndef I2C_SMBUS_BLOCK_MAX
#define I2C_SMBUS_BLOCK_MAX 32
#endif

#define MODULE_SERIAL_ADDR_623      (0x13)
#define INTRIN_DATA_SIZE    256
#define ALIGN_4(num)	(((uint32_t)(num) + 0x03U) & (0xFFFFFFFcU))

typedef int32_t (*SENSOR_CONFIG_FUNC)(sensor_info_t *sensor_info);

#define CONFIG_INDEX_ALL ( \
	AE_DISABLE | \
	AWB_DISABLE | \
	TEST_PATTERN | \
	EMBEDDED_MODE | \
	EMBEDDED_DATA | \
	FLIP | \
	MIRROR | \
	TRIG_SHUTTER_SYNC | \
	TRIG_EXTERNAL | \
	PWL_24BIT \
)

typedef union _flashtrans
{
	double dEeepromDouble;
	unsigned char lEeepromLong[8];
} flashtrans_u;

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[LCE_GM24F100D12_S2R7T8E4] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24F60D12_S2R7T8E4] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24F100D12_S2T8E6R0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24F60D12_S2T8E6R0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[HORN_GM24F200D12_S2T8E6R0] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24F100D12_S1T8E6R0X23] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24F60D12_S1T8E6R0X23] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(LCE_GM24F100D12_S2R7T8E4, "0.0.1", "lib_CL-S23GB-L103+067-L.so", "0.23.11.23", &emode_data[LCE_GM24F100D12_S2R7T8E4]),
	SENSOR_EMADD(LCE_GM24F60D12_S2R7T8E4, "0.0.1", "lib_CL-S23GB-L060+039-L.so", "0.23.11.06", &emode_data[LCE_GM24F60D12_S2R7T8E4]),
	SENSOR_EMADD(LCE_GM24F100D12_S2T8E6R0, "0.0.1", "lib_CL_S62GB_L103_080_L_S.so", "0.23.11.23", &emode_data[LCE_GM24F100D12_S2T8E6R0]),
	SENSOR_EMADD(LCE_GM24F60D12_S2T8E6R0, "0.0.1", "lib_CL_S62GB_L060_047_L_S.so", "0.23.11.06", &emode_data[LCE_GM24F60D12_S2T8E6R0]),
	SENSOR_EMADD(HORN_GM24F200D12_S2T8E6R0, "0.0.1", "lib_CN_S62GB_A200_171_L_S.so", "0.24.09.18", &emode_data[HORN_GM24F200D12_S2T8E6R0]),
	SENSOR_EMADD(LCE_GM24F100D12_S1T8E6R0X23, "0.0.1", "lib_CL_S62GB_L103_080_L_S.so", "0.23.11.23", &emode_data[LCE_GM24F100D12_S1T8E6R0X23]),
	SENSOR_EMADD(LCE_GM24F60D12_S1T8E6R0X23, "0.0.1", "lib_CL_S62GB_L060_047_L_S.so", "0.23.11.06", &emode_data[LCE_GM24F60D12_S1T8E6R0X23]),
	SENSOR_EMEND()
};

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_internal_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_embed_mode_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_embed_data_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
	[B_EMBEDDED_MODE] = sensor_config_index_embed_mode_setting,
	[B_EMBEDDED_DATA] = sensor_config_index_embed_data_setting,
	// [B_FLIP] = sensor_config_index_filp_setting,
	// [B_MIRROR] = sensor_config_index_mirror_setting,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,  // Sync Exposure
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,  // Sync Readout
	[B_PWL_24BIT] = sensor_config_index_bit_valid,
};

static int32_t sensor_stream_off(sensor_info_t *sensor_info);
static int32_t sensor_stream_on(sensor_info_t *sensor_info);
static uint32_t ae_enable[CAM_MAX_NUM];
static uint32_t awb_enable[CAM_MAX_NUM];
sensor_turning_data_t tuning_data[CAM_MAX_NUM];
static uint32_t ae_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_ae_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t awb_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_awb_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t again_tmp_buf[CAM_MAX_NUM];
static uint32_t dgain_tmp_buf[CAM_MAX_NUM];
static uint32_t line_tmp_buf[CAM_MAX_NUM];
static uint32_t rgain_tmp_buf[CAM_MAX_NUM];
static uint32_t bgain_tmp_buf[CAM_MAX_NUM];
static uint32_t grgain_tmp_buf[CAM_MAX_NUM];
static uint32_t gbgain_tmp_buf[CAM_MAX_NUM];
static uint32_t ae_reg_state[CAM_MAX_NUM] = {0};
static uint32_t awb_reg_state[CAM_MAX_NUM] = {0};

static int32_t imx623_vin_write_array(uint32_t bus, uint32_t i2c_addr,
		int reg_width, int setting_size, uint32_t *cam_setting)
{
	x2_camera_i2c_t i2c_cfg;
	int32_t ret = RET_OK, i, k;

	i2c_cfg.i2c_addr = i2c_addr;
	i2c_cfg.reg_size = (uint32_t)reg_width;

	for(i = 0; i < setting_size; i++) {
		i2c_cfg.reg = cam_setting[2 * i];
		i2c_cfg.data = cam_setting[2 * i + 1];
		if (IMX623_DELAY_FLAG == i2c_cfg.reg) {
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
				vin_dbg("imx623 write reg 0x%2x, val 0x%x\n", i2c_cfg.reg, i2c_cfg.data);
				break;
			} else {
				vin_warn("imx623 write reg 0x%2x, val 0x%x ret %d for the %d time\n",
					i2c_cfg.reg, i2c_cfg.data, ret, CAM_I2C_RETRY_MAX + 1 - k);
			}

			usleep(20 * 1000);
		} while (k--); /* bad case: write 10 time in case of fail */

		if (ret < 0) {
			vin_err("imx623 write 0x%2x fail \n", i2c_cfg.reg);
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
	int32_t i, ret = RET_OK;
	int32_t setting_size = 0;

	vin_info("port:%d imx623 set test pattern\n", sensor_info->port);
	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set pattern stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(imx623_pattern_mode_setting) / sizeof(uint32_t) / 2;
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_pattern_mode_setting);
	if (ret < 0) {
		vin_err("sensor %s write imx623_pattern_mode_setting\n",
				sensor_info->sensor_name);
		return ret;
	}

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

static int32_t sensor_config_index_embed_mode_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	int32_t mirror;
	int32_t ret = 0, setting_size = 0;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set emb config stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(emb_data_front_setting) /
			sizeof(uint32_t) / 2;
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, emb_data_front_setting);
	if (ret < 0) {
		vin_err("sensor %s write embedded data mode 0 setting error\n",
			sensor_info->sensor_name);
		return ret;
	}

	return ret;
}

static int32_t sensor_config_index_embed_data_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	int32_t mirror;
	int32_t ret = 0;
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

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set trig shutter stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(imx623_trigger_shutter_mode_setting) /sizeof(uint32_t) / 2;
	vin_info("port:%d imx623 trigger shutter mode is Sync Exposure\n", sensor_info->port);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, imx623_trigger_shutter_mode_setting);
	if (ret < 0) {
		vin_err("sensor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
		return ret;
	}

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

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set trig external stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(imx623_trigger_external_mode_setting)/sizeof(uint32_t)/2;
	vin_info("port:%d imx623 trigger external mode is Sync Readout\n", sensor_info->port);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, imx623_trigger_external_mode_setting);
	if (ret < 0) {
		vin_err("sensor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
		return ret;
	}

	return ret;
}

static int32_t sensor_config_index_trig_internal_mode(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set trig internal stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(imx623_trigger_internal_mode_setting)/sizeof(uint32_t)/2;
	vin_info("port:%d imx623 trigger internal mode\n", sensor_info->port);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, imx623_trigger_internal_mode_setting);
	if (ret < 0) {
		vin_err("sensor %s write trigger internal mode setting error\n",
			sensor_info->sensor_name);
	}

	return ret;
}

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info)
{
        return 0;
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
	turning_data->sensor_data.fps = sensor_info->fps;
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

	turning_data->sensor_data.VMAX = IMX623_30FPS_VMAX;
	turning_data->sensor_data.HMAX = IMX623_30FPS_HTS;

    turning_data->sensor_data.active_width = ACTIVE_WIDTH;
    turning_data->sensor_data.active_height = ACTIVE_HEIGHT;

    if (PWL_M == sensor_info->sensor_mode) {
        turning_data->sensor_data.analog_gain_max =
            (sizeof(imx623_again_lut) / sizeof(uint32_t) - 1) * 8192;
        turning_data->sensor_data.exposure_time_min = 1;
        turning_data->sensor_data.exposure_time_max = turning_data->sensor_data.VMAX - 8U;
        turning_data->sensor_data.exposure_time_long_max = 0;
        turning_data->sensor_data.lines_per_second = sensor_info->fps * (sensor_info->reserved[0] + IMX623_30FPS_VMAX);
    } else {
        vin_err("Invalid sensor mode: %d\n", sensor_info->sensor_mode);
        return -RET_ERROR;
    }

    turning_data->sensor_data.digital_gain_max =
        (sizeof(imx623_dgain_lut) / sizeof(uint32_t) - 1) * 8192;
    turning_data->sensor_data.turning_type = 6;       // use tunning lut
    turning_data->sensor_data.fps = sensor_info->fps;  // fps
    turning_data->sensor_data.conversion = 1;

	sensor_data_bayer_fill(&turning_data->sensor_data, 12, BAYER_START_R, BAYER_PATTERN_RGGB);
	if (sensor_info->config_index & PWL_24BIT) {
		sensor_data_bits_fill(&turning_data->sensor_data, 24);
		vin_info("sensor data bits fill pwl 24bit\n");
	} else {
		sensor_data_bits_fill(&turning_data->sensor_data, 20);
		vin_info("sensor data bits fill pwl 20bit\n");
	}
	vin_info("sensor_name %s VMAX %d HMAX %d gain_max %d analog_gain_max %d digital_gain_max %d "
		"exposure_time_min %d exposure_time_max %d exposure_time_long_max %d lines_per_second %d "
		"turning_type %d conversion %d data_width %d bayer_start %d bayer_pattern %d exposure_max_bit_width %d\n",
		sensor_info->sensor_name,
		turning_data->sensor_data.VMAX,
		turning_data->sensor_data.HMAX,
		turning_data->sensor_data.gain_max,
		turning_data->sensor_data.analog_gain_max,
		turning_data->sensor_data.digital_gain_max,
		turning_data->sensor_data.exposure_time_min,
		turning_data->sensor_data.exposure_time_max,
		turning_data->sensor_data.exposure_time_long_max,
		turning_data->sensor_data.lines_per_second,
		turning_data->sensor_data.turning_type,
		turning_data->sensor_data.conversion,
		turning_data->sensor_data.data_width,
		turning_data->sensor_data.bayer_start,
		turning_data->sensor_data.bayer_pattern,
		turning_data->sensor_data.exposure_max_bit_width);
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
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(imx623_stream_on_setting)) {
		memcpy(stream_on, imx623_stream_on_setting, sizeof(imx623_stream_on_setting));
	} else {
		vin_err("Number of registers on stream over 10\n");
		return -RET_ERROR;
	}
	if(sizeof(turning_data->stream_ctrl.stream_on) >= sizeof(imx623_stream_off_setting)) {
		memcpy(stream_off, imx623_stream_off_setting, sizeof(imx623_stream_off_setting));
	} else {
		vin_err("Number of registers off stream over 10\n");
		return -RET_ERROR;
	}
	return ret;
}

static int32_t imx623_size_crop_config(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, setting_size = 0;
	uint32_t width, height, start;
	int32_t crop_offset_x = 0, crop_offset_y = 0;
	width = !sensor_info->width ? 1936u : sensor_info->width;
	height = !sensor_info->height ? 1552u : sensor_info->height;

	if (width == 1936u && height == 1552u)
		return ret;

	width = ALIGN_4(width);
	height = ALIGN_4(height);
	ret = sensor_param_parse(sensor_info, "sensor_debug/crop_offset_x", ISINT,
			&crop_offset_x);
	if (ret < 0) {
		crop_offset_x = -1;
		vin_info("no crop_offset_x prase\n");
	}

	ret = sensor_param_parse(sensor_info, "sensor_debug/crop_offset_y", ISINT,
			&crop_offset_y);
	if (ret < 0) {
		crop_offset_y = -1;
		vin_info("no crop_offset_y prase\n");
	}

	if (crop_offset_x < 0 && crop_offset_y < 0) {
		// no offset, center crop
		if (width > 1936u) {
			vin_err("under total:%d width:%d, not support x_offset:%d \n",
					1936, width, crop_offset_x);
			return -1;
		}
		if (height > 1552u) {
			vin_err("under total:%d height:%d, not support y_offset:%d \n",
					1552, height, crop_offset_y);
			return -1;
		}

		start = (1936u / 2u) - (width / 2u);
		imx623_crop_setting[7] = width >> 8u;  // width_h;
		imx623_crop_setting[5] = width & 0xffu;  // width_l;
		imx623_crop_setting[11] = width >> 8u;  // width_h apl;
		imx623_crop_setting[9] = width & 0xffu;  // width_l apl;

		imx623_crop_setting[15] = start >> 8u;
		imx623_crop_setting[13] = start & 0xffu;
		imx623_crop_setting[19] = start >> 8u;
		imx623_crop_setting[17] = start & 0xffu;


		start = (1552u / 2u) - (height / 2u);
		imx623_crop_setting[23] = height >> 8u;  // height_h;
		imx623_crop_setting[21] = height & 0xffu;  // height_l;
		imx623_crop_setting[27] = height >> 8u;  // height_h apl;
		imx623_crop_setting[25] = height & 0xffu;  // height_l apl;

		imx623_crop_setting[31] = start >> 8u;
		imx623_crop_setting[29] = start & 0xffu;
		imx623_crop_setting[35] = start >> 8u;
		imx623_crop_setting[33] = start & 0xffu;

	} else if (crop_offset_x > 0 && crop_offset_y > 0) {
		if (ALIGN_4(crop_offset_x) + width > 1936u - 8u) {
			// (0x3810~1) <= (0x3804~5) - (0x3800~1) + 1 - 24 - (0x3808~9)
			vin_err("under total:%d width:%d, not support x_offset:%d \n",
					1928, width, ALIGN_4(crop_offset_x));
			return -1;
		}
		if (ALIGN_4(crop_offset_y) + height > 1552u - 12u) {
			// (0x3812~3) <= (0x3806~7) - (0x3802~3) + 1 - 4 - (0x380a~b)
			vin_err("under total:%d height:%d, not support y_offset:%d \n",
					1284, height, ALIGN_4(crop_offset_y));
			return -1;
		}

		imx623_crop_setting[7] = width >> 8u;  // width_h;
		imx623_crop_setting[5] = width & 0xffu;  // width_l;
		imx623_crop_setting[11] = width >> 8u;  // width_h apl;
		imx623_crop_setting[9] = width & 0xffu;  // width_l apl;

		imx623_crop_setting[15] = ALIGN_4(crop_offset_x) >> 8u;
		imx623_crop_setting[13] = ALIGN_4(crop_offset_x) & 0xffu;
		imx623_crop_setting[19] = ALIGN_4(crop_offset_x) >> 8u;
		imx623_crop_setting[17] = ALIGN_4(crop_offset_x) & 0xffu;

		imx623_crop_setting[23] = height >> 8u;  // height_h;
		imx623_crop_setting[21] = height & 0xffu;  // height_l;
		imx623_crop_setting[27] = height >> 8u;  // height_h apl;
		imx623_crop_setting[25] = height & 0xffu;  // height_l apl;

		imx623_crop_setting[31] = ALIGN_4(crop_offset_y) >> 8u;
		imx623_crop_setting[29] = ALIGN_4(crop_offset_y) & 0xffu;
		imx623_crop_setting[35] = ALIGN_4(crop_offset_y) >> 8u;
		imx623_crop_setting[33] = ALIGN_4(crop_offset_y) & 0xffu;
	} else {
		vin_err("not support this crop  offset config\n");
		return -1;
	}
	vin_info("imx623 config crop output width: 0x%02x%02x, x_start: 0x%02x%02x\n",
			imx623_crop_setting[7], imx623_crop_setting[5],
			imx623_crop_setting[15], imx623_crop_setting[13]);
	vin_info("imx623 config crop output height: 0x%02x%02x, y_start: 0x%02x%02x\n",
			imx623_crop_setting[23], imx623_crop_setting[21],
			imx623_crop_setting[35], imx623_crop_setting[33]);

	setting_size = sizeof(imx623_crop_setting)/sizeof(uint32_t)/2UL;
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, imx623_crop_setting);
	if (ret < 0) {
		vin_err("config rectangle error\n");
		return ret;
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
    turning_data.pwl.line = IMX623_SP1;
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
        memcpy(turning_data.pwl.again_lut, imx623_again_lut,
               sizeof(imx623_again_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx623_again_lut) / sizeof(uint32_t);
             open_cnt++) {
			VIN_DOFFSET(&turning_data.pwl.again_lut[open_cnt], 2);
		}
    } else {
        vin_err("Invalid malloc\n");
        return -RET_ERROR;
    }

    if (turning_data.pwl.dgain_lut != NULL) {
        memset(turning_data.pwl.dgain_lut, 0xff, 256 * sizeof(uint32_t));
        memcpy(turning_data.pwl.dgain_lut, imx623_dgain_lut,
               sizeof(imx623_dgain_lut));
        for (open_cnt = 0; open_cnt < sizeof(imx623_dgain_lut) / sizeof(uint32_t);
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

	memcpy(&tuning_data[sensor_info->dev_port], &turning_data,
		sizeof(sensor_turning_data_t));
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

static int32_t flash_i2c_read_retry(int32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, uint8_t *buf, uint8_t buf_len)
{
	int32_t ret, k;

	k = 20;
	do {
		ret = hb_i2c_read(bus, i2c_addr, reg_addr, reg_addr_len, buf, buf_len);
		if (ret < 0) {
			vin_warn("flash R %d@0x%02x: 0x%02x[%d] 0x%02x[%d] %d retry %d\n",
				bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len, ret, 20 + 1 - k);
		} else {
			vin_dbg("flash R %d@0x%02x: 0x%02x[%d] 0x%02x[%d]\n",
				bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
			break;
		}
		if (k > 0)
			usleep(5 * 1000);
	} while (k--); /* bad case: write 20 time in case of fail */

	return ret;
}

static int32_t flash_i2c_write_retry(int32_t bus, uint8_t i2c_addr, const uint8_t *reg_addr,
		int32_t reg_addr_len, const uint8_t *buf, uint8_t buf_len)
{
	int32_t ret, k;

	k = 20;
	do {
		ret = hb_i2c_write(bus, i2c_addr, reg_addr, reg_addr_len, buf, buf_len);
		if (ret < 0) {
			vin_warn("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d] %d retry %d\n",
				bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len, ret, 20 + 1 - k);
		} else {
			vin_dbg("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d]\n",
				bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
			break;
		}
		if (k > 0)
			usleep(5 * 1000);
	} while (k--); /* bad case: write 20 time in case of fail */

	if (ret < 0) {
		vin_err("flash W %d@0x%02x: 0x%02x[%d] 0x%02x[%d] failed\n",
			bus, i2c_addr, *reg_addr, reg_addr_len, *buf, buf_len);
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
static int32_t rom_set_fw_version(sensor_info_t *si)
{
	int ret = RET_OK;
	int32_t setting_size = 0;
	uint8_t reg_addr[2] = {};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t buf_size = 0;
	uint8_t val[8];

	if (!si) {
		vin_err("si is null!\n");
		return -RET_ERROR;
	}

	memset(buf, 0, I2C_SMBUS_BLOCK_MAX);

	// Flash access unlock
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0xF4);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access unlock request failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(3000);

	// Flash access
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access set failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(3000);

	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_size = 2;

	buf[0] = 0x01;
	buf[1] = 0x00;
	buf[2] = (IMX623_FIRMWARE_VERSION_ADDR >> 16) & 0xFF;
	buf[3] = (IMX623_FIRMWARE_VERSION_ADDR >> 8) & 0xFF;
	buf[4] = IMX623_FIRMWARE_VERSION_ADDR & 0xFF;
	buf[5] = 0x5a;
	buf_size = 6;

	ret = flash_i2c_write_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Flash read command set failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(3000);

	reg_size = 2;
	memset(reg_addr, 0, reg_size);
	reg_addr[0] = 0x00;
	reg_addr[1] = 0x00;

	ret = flash_i2c_read_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, val, 8);
	if (ret < 0) {
		vin_err("%s : read reg_addr 0x%x for %d bytes failed\n",
				si->sensor_name, reg_addr[1], buf_size);
		return ret;
	}
	usleep(3000);

	// Flash access lock
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0xF5);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access lock request failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(3000);

	vin_info("%s%d: sensor_read_flash 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x",
			si->sensor_name, si->port,
			val[0], val[1], val[2], val[3], val[4], val[5], val[6], val[7]);

	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_err("%s : remap_id set failed!\n",
				si->sensor_name);
		return ret;
	}

	reg_addr[0] = IMX623_FIRMWARE_CUSTOM_VERSION >> 8;
	reg_addr[1] = IMX623_FIRMWARE_CUSTOM_VERSION & 0xFF;
	reg_size = 2;
	ret = flash_i2c_write_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, val, 8);
	if (ret < 0) {
		vin_err("%s : set sensor flash custom version failed!\n",
				si->sensor_name);
		return ret;
	}

	return ret;
}

int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, vc;
	int32_t setting_size = 0;
	int32_t flash_use;
	int32_t ser_trig_mfp = 0;
	int32_t ser_xwrn_mfp = 0;
	int32_t ser_rst_mfp = 0;
	int32_t xwrn_poll = 0;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t imx623_vc_data[ARRAY_SIZE(imx623_vc_setting)];
	uint32_t val = 0;

	flash_use = vin_sensor_emode_parse(sensor_info, 'X');
	if (flash_use >= 0) {
		ser_xwrn_mfp = flash_use & 0x0F;
		xwrn_poll = (flash_use >> 4) & 0x01;

		ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
		if (ser_trig_mfp < 0) {
			vin_err("sensor_mode_parse trig pin fail\n");
			return ser_trig_mfp;
		}

		ser_rst_mfp = vin_sensor_emode_parse(sensor_info, 'R');
		if (ser_rst_mfp < 0) {
			vin_err("sensor_mode_parse rst pin fail\n");
			return ser_rst_mfp;
		}

		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_rst_mfp, 0, 0);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}

		vin_info("%s%d load %s.\n", sensor_info->sensor_name, sensor_info->port, xwrn_poll ? "flash" : "rom");
		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_xwrn_mfp, xwrn_poll << 4, 0);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}

		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, 0, 0);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
		usleep(1000);

		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_rst_mfp, GPIO_OUT_HIGH, 0);
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
		usleep(100000);

		if(xwrn_poll == 0){
			ret = rom_set_fw_version(sensor_info);
			if (ret < 0) {
				vin_err("sensor %s rom_set_fw_version error\n",
					sensor_info->sensor_name);
				return ret;
			}
			setting_size = sizeof(unlock_flash_write_setting)/sizeof(uint32_t)/2;
			ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, unlock_flash_write_setting);
			if (ret < 0) {
				vin_err("sensor %s write unlock_flash_write_setting error\n",
					sensor_info->sensor_name);
			}
			return ret;
		}
	}

	// modify imx623 shutter unit in line
	vin_info("port:%d modify shutter unit in line\n", sensor_info->port);
	setting_size = sizeof(imx623_fme_shtval_unit) / sizeof(uint32_t) / 2;
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_fme_shtval_unit);
	if (ret < 0) {
		vin_err("%s set shutter unit failed\n", sensor_info->sensor_name);
		return ret;
	}

	if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
		ret = sensor_config_index_trig_internal_mode(sensor_info);
		if (ret) {
			vin_err("%s set internal trigger failed\n", sensor_info->sensor_name);
			return ret;
		}
	}

	ret = imx623_size_crop_config(sensor_info);
	if (ret < 0) {
		vin_err("%s set dcrop failed, ret = %d\n", sensor_info->sensor_name, ret);
		return ret;
	}

	if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		vc = DES_LINK_MAP_VC(deserial_if->link_map, sensor_info->deserial_port);
		val = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, imx623_vc_setting[2]);
		if (vc != -1 && val != vc) {
			memcpy(imx623_vc_data, imx623_vc_setting, sizeof(imx623_vc_data));
			imx623_vc_data[3] = vc;
			setting_size = sizeof(imx623_vc_data) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
					SERDES_REG_WIDTH, setting_size, imx623_vc_data);
			if (ret < 0) {
				vin_err("sensor %s write imx623_vc_setting\n",
						sensor_info->sensor_name);
				return ret;
			}
			vin_info("sensor%d %s link%d set vc %d\n", sensor_info->port, sensor_info->sensor_name, sensor_info->deserial_port, vc);
		}
		//fix the frame number to zero for tunnel report seq fatal
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_info->sensor_addr,
			IMX623_MIPI_FRMNUM_MAX, 0x0);
	}

	// sensor fps set
	uint16_t fps = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, IMX623_CUSTOM_FPS_REG);
	uint16_t vmax = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num, \
			sensor_info->sensor_addr, IMX623_VMAX);
	vmax = ((vmax >> 8) & 0xff) | ((vmax << 8) & 0xff00);
	sensor_info->reserved[1] = vmax;
	vin_info("fw_fps = %d, json_fps = %d, vmax = %d!\n", fps, sensor_info->fps, vmax);
	fps = (fps == 0 ? 30 : fps);
	if (xwrn_poll == 1) {
		if (sensor_info->fps != fps && sensor_info->fps < fps && sensor_info->fps > 1) {
			uint16_t vmax_offset = (vmax * fps / sensor_info->fps) - vmax;
			sensor_info->reserved[0] = vmax_offset;
			vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
			vin_info("port:%d set vmax_offset:0x%x fps:%d\n", sensor_info->port,
					vmax_offset, sensor_info->fps);
			ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
					sensor_info->sensor_addr, IMX623_VMAX_OFFSET, vmax_offset);
			if (ret < 0) {
				vin_err("sensor set imx623_vmax_offset err!\r\n");
				return ret;
			}
		}
	}

	vin_info("port:%d config sensor mode: %d\n", sensor_info->port, sensor_info->sensor_mode);
	switch(sensor_info->sensor_mode) {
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

	return ret;
}


static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	int32_t entry_num = sensor_info->entry_num;

	ae_enable[sensor_info->dev_port] = HAL_AE_LINE_GAIN_CONTROL;
	awb_enable[sensor_info->dev_port] = HAL_AWB_CCT_CONTROL;
	/* 1.power on*/
	ret = sensor_poweron(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}

	/* 2. sensor mode config */
	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init error\n");
		return ret;
	}
	vin_info("imx623 serializer init done\n");

	/* 3. sensor mode config */
	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}
	/* 4. config_index_init */
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do init fail!!!\n");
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
	setting_size = sizeof(fault_notification_mode_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			REG16_VAL8, setting_size, fault_notification_mode_setting);
	if (ret < 0) {
		vin_err("sen_errb %d %s fault_notification_mode_setting write error\n",
			sensor_info->port, sensor_info->sensor_name);
	}
#endif

	return ret;
}

static int32_t sensor_imx623_serdes_stream_on(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t value;
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);

	ret = ((deserial_module_t *)(deserial_if->deserial_ops))->stream_on(
		deserial_if, sensor_info->deserial_port);
	if (ret < 0) {
		vin_err("deserdial %s stream on fail\n", deserial_if->deserial_name);
	}
	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t setting_size = 0, i, req;
	uint8_t *pdata = NULL;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	int32_t ret = RET_OK, tmp = 0;
	int32_t entry_num = sensor_info->entry_num;
	memcpy(ae_reg_array[sensor_info->dev_port], ae_reg_array_base,
		sizeof(ae_reg_array_base));
	memset(bak_ae_reg_array[sensor_info->port], 0, sizeof(ae_reg_array_base));
	memcpy(awb_reg_array[sensor_info->dev_port], awb_reg_array_base,
		sizeof(awb_reg_array_base));
	memset(bak_awb_reg_array[sensor_info->port], 0, sizeof(awb_reg_array_base));
	ae_reg_state[sensor_info->port] = 0;
	awb_reg_state[sensor_info->port] = 0;
	again_tmp_buf[sensor_info->port] = 0;
	dgain_tmp_buf[sensor_info->port] = 0;
	line_tmp_buf[sensor_info->port] = 0;
	rgain_tmp_buf[sensor_info->port] = 0;
	bgain_tmp_buf[sensor_info->port] = 0;
	grgain_tmp_buf[sensor_info->port] = 0;
	gbgain_tmp_buf[sensor_info->port] = 0;
	if (sensor_info->extra_mode == LCE_GM24F100D12_S1T8E6R0X23 ||
		sensor_info->extra_mode == LCE_GM24F60D12_S1T8E6R0X23) {
		ret = hb_vin_i2c_write_reg16_data8(bus, sensor_addr, IMX623_MODE_SEL, IMX623_DEFAULT_MODE);
		if (ret < 0) {
			vin_err("%s set default drive mode fail\n", sensor_info->sensor_name);
			return ret;
		}
		camera_sys_msleep(1);
	}
	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set sensor start failed\n", sensor_info->sensor_name);
	}

	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, i;
	uint8_t value;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set sensor stop failed\n", sensor_info->sensor_name);
	}

	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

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

	setting_size = sizeof(imx623_stream_off_setting) / sizeof(uint32_t) / 2;
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr, 0xFFFF, 0x05);
	if (ret < 0) {
		return ret;
	}
	usleep(1*1000);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_stream_off_setting);
	if (ret < 0) {
		vin_err("sensor %s write imx623_stream_off_setting failed\n",
				sensor_info->sensor_name);
		return ret;
	}
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		return ret;
	}
	usleep(1*1000);

	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	setting_size = sizeof(imx623_stream_on_setting) / sizeof(uint32_t) / 2;

	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		return ret;
	}
	usleep(1*1000);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_stream_on_setting);
	if (ret < 0) {
		vin_err("sensor %s write imx623_stream_on_setting failed\n",
				sensor_info->sensor_name);
		return ret;
	}
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_addr, 0xFFFF, 0x05);
	if (ret < 0) {
		return ret;
	}
	usleep(1*1000);

	return ret;
}

static int32_t write_awb_ae_block_with_valid(hal_control_info_t *info,
						uint32_t *valid_reg_array,
						uint32_t *psetting, int32_t s_size)
{
	int32_t reg_addr[BUF_LEN], dst_reg;
	int32_t begin_idx, blk_size;
	int32_t i, ret = 0, j = 0, o = 0, b = 0;
	int8_t data[BUF_LEN] = {0};

	begin_idx = 0;
	for (i = 0; i < s_size; i++) {
		if (valid_reg_array[i] == 0) {
			continue;
		}
		reg_addr[j] = psetting[i * 2] & 0xFFFF;
		data[j] = psetting[i * 2 + 1] & 0xFF;
		blk_size = j - begin_idx;
		/* not continuous reg iic write */
		if (((j > 0) && (reg_addr[j] - reg_addr[j-1] != 1)) || (blk_size == I2C_SMBUS_BLOCK_MAX - 2)) {
			dst_reg = reg_addr[begin_idx];
			ret = vin_i2c_write_block(info->bus_num, REG_WIDTH_16bit, info->sensor_addr,
						  dst_reg, &data[begin_idx], blk_size);
			if (ret < 0)
				return ret;
			begin_idx += blk_size;
			o += blk_size;
			b++;
		}
		j++;
	}

	blk_size = j - begin_idx;
	if (blk_size > 0) {
		dst_reg = reg_addr[begin_idx];
		ret = vin_i2c_write_block(info->bus_num, REG_WIDTH_16bit,
					  info->sensor_addr, dst_reg,
					  &data[begin_idx], blk_size);
		if (ret < 0)
			return ret;
		o += blk_size;
		b++;
	}

	if (b > 0)
		vin_dbg("sensor%d write %d@%02x: %d block as %d\n", info->port,
			info->bus_num, info->sensor_addr, o, b);

	return ret;
}

static int write_ae_reg(hal_control_info_t *info, uint16_t setting_size)
{
	int ret = 0, len;
	uint32_t port = info->port;
	int32_t i;
	uint32_t valid_reg_array[BUF_LEN] = {0};

	/* write ae reg */
	if (ae_reg_state[info->port] == 0) {
		memset(valid_reg_array, -1, sizeof(valid_reg_array));
	} else {
		for (i = 0; i < setting_size; i++) {
			valid_reg_array[i] =
				!!(bak_ae_reg_array[info->port][2 * i + 1] - \
				ae_reg_array[info->port][2 * i + 1]);
			if (valid_reg_array[i] != 0)
				vin_dbg("sensor%d ae %d: %d - %d delta %d", info->port, i,
					bak_ae_reg_array[info->port][2 * i + 1],
					ae_reg_array[info->port][2 * i + 1], valid_reg_array[i]);
		}
	}
	ret = write_awb_ae_block_with_valid(info, valid_reg_array,
			ae_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_warn("%s info->port [%d] ae reg array write, ret%d\n",
			__func__, info->port, ret);
		return ret;
	}
	memcpy(bak_ae_reg_array[info->port], ae_reg_array[info->port],
			sizeof(ae_reg_array[info->port]));
	ae_reg_state[info->port] = 1;
	return 0;
}

static int32_t set_ae_reg(hal_control_info_t *info, uint16_t *ae_index, const line_gain_control_t *ae)
{
	int32_t ret = 0;
	if (*ae_index == 0)
		ae_reg_array[info->port][++(*ae_index)] = ae->sp1_high >> 8;
	else
		ae_reg_array[info->port][(*ae_index)+=2] = ae->sp1_high >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp1_high & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp1_low >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp1_low & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp2_high >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp2_high & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp2_low >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->sp2_low & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->again >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->again & 0xff;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->dgain >> 8;
	ae_reg_array[info->port][(*ae_index)+=2] = ae->dgain & 0xff;
	if (*ae_index > sizeof(ae_reg_array) / sizeof(uint32_t) - 1) {
		vin_err("%s port %d ae_index out of range\n", __func__, info->port);
		ret = -RET_ERROR;
	}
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
	uint16_t setting_size = 0;
	uint16_t ae_index = 0;
	line_gain_control_t normal;
	// uint32_t norma_gain;
	if((again[0] == again_tmp_buf[info->port]) &&
		(dgain[0] == dgain_tmp_buf[info->port]) &&
		(line[0] == line_tmp_buf[info->port]))
		return 0;
	again_tmp_buf[info->port] = again[0];
	dgain_tmp_buf[info->port] = dgain[0];
	line_tmp_buf[info->port] = line[0];
	vin_dbg("port:%d, aexp mode %d, line:%d -> 0x%x, again:%d -> 0x%x, dgain:%d -> 0x%x\n",
			info->port, mode, line[0], ntohl(line[0]),
			again[0], imx623_again_lut[again[0]], dgain[0], imx623_dgain_lut[dgain[0]]);

	if (PWL_M == info->sensor_mode) {
		// again
		curse_index = sizeof(imx623_again_lut) / sizeof(uint32_t) - 1;
		if (again[0] > curse_index)
			again[0] = curse_index;
		else
			curse_index = again[0];
		gain_val = ntohs((uint16_t)imx623_again_lut[curse_index]);
		normal.again = gain_val;

		// dgain
		curse_index = sizeof(imx623_dgain_lut) / sizeof(uint32_t) - 1;
		if (dgain[0] > curse_index)
			dgain[0] = curse_index;
		else
			curse_index = dgain[0];
		gain_val = ntohs((uint16_t)imx623_dgain_lut[curse_index]);
		normal.dgain = gain_val;

		// line
		line_val = ntohl(line[0]);
		line_v[0] = (line_val >> 16) & 0xffff;
		line_v[1] = line_val & 0xffff;
		normal.sp1_high = line_v[0];
		normal.sp2_high = line_v[0];
		normal.sp1_low = line_v[1];
		normal.sp2_low = line_v[1];
	} else {
		vin_err("Invid sensor mode: %d\n", info->sensor_mode);
		return -RET_ERROR;
	}
	ret = set_ae_reg(info, &ae_index, &normal);
	if (ret < 0) {
		vin_err("port [%d] set_ae_reg normal fail\n", info->port);
		return -RET_ERROR;
	}
	setting_size = sizeof(ae_reg_array_base) / sizeof(uint32_t) / 2;
	ret = write_ae_reg(info, setting_size);
	if (ret < 0) {
		vin_warn("port [%d] write_ae_reg ae_reg_array, ret%d\n", info->port, ret);
		return -RET_ERROR;
	}

	return ret;
}

static int write_awb_reg(hal_control_info_t *info)
{
	int ret = 0, len, setting_size;
	uint8_t crc_array[MAX_NUM_LENGTH];
	static int crc_last_check[CAM_MAX_NUM];
	uint32_t port = info->port;
	uint32_t valid_reg_array[BUF_LEN] = {0};
	int32_t i;

	/* write awb reg */
	setting_size = sizeof(awb_reg_array_base) / sizeof(uint32_t) / 2;
	if (awb_reg_state[info->port] == 0) {
		memset(valid_reg_array, -1, sizeof(valid_reg_array));
	} else {
		for (i = 0; i < setting_size; i++) {
			valid_reg_array[i] =
				!!(awb_reg_array[info->port][i * 2 + 1] -
				bak_awb_reg_array[info->port][i * 2 + 1]);
			if (valid_reg_array[i] != 0)
				vin_dbg("sensor%d awb %d: %d - %d delta %d", info->port, i,
				awb_reg_array[info->port][i * 2 + 1],
				bak_awb_reg_array[info->port][i * 2 + 1],
				valid_reg_array[i]);
		}
	}

	ret = write_awb_ae_block_with_valid(info, valid_reg_array,
			awb_reg_array[info->port], setting_size);
	if (ret < 0) {
		vin_warn("%s info->port [%d] awb reg array write, ret%d\n",
			__func__, info->port, ret);
		return -RET_ERROR;
	}
	memcpy(bak_awb_reg_array[info->port], awb_reg_array[info->port],
		sizeof(awb_reg_array[info->port]));
	awb_reg_state[info->port] = 1;

	return 0;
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
	int ret = RET_OK;
	uint16_t val = 0;
	int bus = info->bus_num;
	uint8_t sensor_addr = info->sensor_addr;
	uint32_t awb_index = 0;
	if((rgain == rgain_tmp_buf[info->port]) &&
		(bgain == bgain_tmp_buf[info->port]) &&
		(grgain == grgain_tmp_buf[info->port]) &&
		(gbgain == gbgain_tmp_buf[info->port]))
		return 0;
	rgain_tmp_buf[info->port] = rgain;
	bgain_tmp_buf[info->port] = bgain;
	grgain_tmp_buf[info->port] = grgain;
	gbgain_tmp_buf[info->port] = gbgain;
	vin_dbg("port:%d, awb rgain: %d, bgain: %d, grgain: %d, gbgain: %d, color_temp: %d\n",
				info->port, rgain, bgain, grgain, gbgain, color_temper);
	// rgain
	val = ntohs((uint16_t)rgain);
	awb_reg_array[info->port][++(awb_index)] = val >> 8;
	awb_reg_array[info->port][(awb_index)+=2] = val & 0xff;

	// grgain
	val = ntohs((uint16_t)grgain);
	awb_reg_array[info->port][(awb_index)+=2] = val >> 8;
	awb_reg_array[info->port][(awb_index)+=2] = val & 0xff;

	// gbgain
	val = ntohs((uint16_t)gbgain);
	awb_reg_array[info->port][(awb_index)+=2] = val >> 8;
	awb_reg_array[info->port][(awb_index)+=2] = val & 0xff;

	// bgain
	val = ntohs((uint16_t)bgain);
	awb_reg_array[info->port][(awb_index)+=2] = val >> 8;
	awb_reg_array[info->port][(awb_index)+=2] = val & 0xff;

	ret = write_awb_reg(info);
	if (ret < 0) {
		vin_warn("port [%d] write_awb_reg, ret%d\n", info->port, ret);
		return -RET_ERROR;
	}

	return 0;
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

static int32_t get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
	int32_t ret = RET_OK;
	int32_t i2c_num;
	int32_t i2c_addr;

	if (!sp || !si) {
		vin_err("input sp|si is null!\n");
		return -RET_ERROR;
	}
	i2c_num = si->bus_num;
	i2c_addr = si->sensor_addr;

	sp->frame_length = tuning_data[si->dev_port].sensor_data.VMAX;
	sp->line_length = tuning_data[si->dev_port].sensor_data.HMAX;

	sp->width = tuning_data[si->dev_port].sensor_data.active_width;
	sp->height = tuning_data[si->dev_port].sensor_data.active_height;

	// TODO: sensor pll、fps、exp_num init
	// sp->pclk = sensor_pll_data.sclk;
	// sp->fps = sensor_pll_data.fps;
	// sp->exp_num = HDR4;

	sp->lines_per_second = tuning_data[si->dev_port].sensor_data.lines_per_second;

	return ret;
}

static float double_trans_from_char(uint8_t *raw_data, uint8_t base)
{
	flashtrans_u temp;

	memset(temp.lEeepromLong, 0, sizeof(double));
	memcpy(temp.lEeepromLong, raw_data + base, sizeof(double));

	return temp.dEeepromDouble;
}

static int flash_size_set(sensor_info_t *sensor_info)
{
	int ret = 0;
	uint8_t reg_addr[4] = {};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0,};
	uint8_t buf_size = 0;

	// FLASH_SIZE
	reg_addr[0] = 0x8A;
	reg_addr[1] = 0x58;
	reg_size = 2;

	/*
	   4 Mbits: 0x080000
	   8 Mbits: 0x100000
	   16 Mbits: 0x200000
	   32 Mbits: 0x400000
	   */
	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x00;
	buf[1] = 0x00;
	buf[2] = 0x10;
	buf_size = 3;

	// Serial NOR Flash size set (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash size  set  to 0x%x failed\n",
				sensor_info->sensor_name, buf[2] << 16 | buf[1] << 8 | buf[0]);
	}
	return ret;
}

static int flash_read(sensor_info_t *sensor_info, uint8_t addr,
		uint8_t* data, uint32_t bytes)
{
	int ret = 0;
	uint8_t reg_addr[4] = {0,};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0,};
	uint8_t buf_size = 0;
	uint8_t offset = 0;

	ret = flash_size_set(sensor_info);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash size set failed\n",
				sensor_info->sensor_name);
	}

	// Serial NOR Flash access unlock request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
			sensor_info->sensor_addr, 0xFFFF, 0xF4);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access unlock request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(2 * 1000);

	// Serial NOR Flash all read request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
			sensor_info->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(2 * 1000);

	// Serial NOR Flash Read Subcommand
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x01;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x00;
	buf[1] = 0x0C;
	buf[2] = 0x00;
	buf[3] = 0x00;
	// Execution of a subcommand
	buf[4] = 0x5a;
	buf_size = 5;

	// Serial NOR Flash read request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Read request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(10 * 1000);

	// Buffer read request (Host -> Sensor)
	while (bytes > 0) {
		memset(buf, 0, I2C_SMBUS_BLOCK_MAX);
		reg_size = 2;
		memset(reg_addr, 0, reg_size);
		reg_addr[0] = 0x00;
		reg_addr[1] = addr + offset;

		if (bytes > I2C_SMBUS_BLOCK_MAX - reg_size) {
			buf_size = I2C_SMBUS_BLOCK_MAX - reg_size;
			ret = flash_i2c_read_retry(sensor_info->bus_num, sensor_info->sensor_addr,
					reg_addr, reg_size, buf, buf_size);
			if (ret < 0) {
				vin_err("%s : read reg_addr 0x%x for %d bytes failed\n",
						sensor_info->sensor_name, reg_addr[1], buf_size);
			}
		} else {
			buf_size = bytes;
			ret = flash_i2c_read_retry(sensor_info->bus_num, sensor_info->sensor_addr,
					reg_addr, reg_size, buf, buf_size);
			if (ret < 0) {
				vin_err("%s : read reg_addr 0x%x for %d bytes failed\n",
						sensor_info->sensor_name, reg_addr[1], buf_size);
			}
		}
		memcpy(data + offset, buf, buf_size);
		bytes -= buf_size;
		offset += buf_size;
	}
	(void)usleep(10 * 1000);

	// Serial NOR Flash access lock request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
			sensor_info->sensor_addr, 0xFFFF, 0xF5);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access lock request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(2 * 1000);


	return ret;
}

static int get_intrinsic_params(sensor_info_t *si,
		sensor_intrinsic_parameter_t *sip)
{
	uint64_t data;
	int ret = RET_OK;
	uint8_t intrin_raw_data[INTRIN_DATA_SIZE] = {0};

	if (!sip || !si) {
		vin_err("input sip|si is null!\n");
		return -RET_ERROR;
	}

	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));

	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));

	ret = flash_read(si, 0x00, intrin_raw_data,
			sizeof(intrin_raw_data));
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
	}

	sip->vendor_id = (intrin_raw_data[VENDOR_ID_ADDR] << 8) | (intrin_raw_data[VENDOR_ID_ADDR + 1]);
	sip->cam_type = intrin_raw_data[CAM_TYPE_ADDR];
	sip->module_serial = intrin_raw_data[MODULE_SERIAL_ADDR_623];
	sip->hfov = double_trans_from_char(intrin_raw_data, FOV_ADDR);
	sip->image_width = intrin_raw_data[IMG_WIDTH_ADDR] * 100
		+ intrin_raw_data[IMG_WIDTH_ADDR + 1];
	sip->image_height = intrin_raw_data[IMG_HEIGHT_ADDR] * 100
		+ intrin_raw_data[IMG_HEIGHT_ADDR + 1];
	sip->focal_u = double_trans_from_char(intrin_raw_data, EFL_X_ADDR);
	sip->focal_v = double_trans_from_char(intrin_raw_data, EFL_Y_ADDR);
	sip->center_u = double_trans_from_char(intrin_raw_data, COD_X_ADDR);
	sip->center_v = double_trans_from_char(intrin_raw_data, COD_Y_ADDR);
	sip->k1 = double_trans_from_char(intrin_raw_data, K1_ADDR);
	sip->k2 = double_trans_from_char(intrin_raw_data, K2_ADDR);
	sip->k3 = double_trans_from_char(intrin_raw_data, K3_ADDR);
	sip->k4 = double_trans_from_char(intrin_raw_data, K4_ADDR);
	sip->k5 = double_trans_from_char(intrin_raw_data, K5_ADDR);
	sip->k6 = double_trans_from_char(intrin_raw_data, K6_ADDR);

	vin_info("img_h:%d img_w:%d type:0x%x vendor:0x%x module_serial:0x%x\n",
			sip->image_height, sip->image_width, sip->cam_type, sip->vendor_id, sip->module_serial);
	vin_info("focal_u:%0.12lf focal_v:%0.12lf center_u:%0.12lf center_v:%0.12lf\n",
			sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
	vin_info("fov:%0.12lf k1:%0.12lf k2:%0.12lf p1:%0.12lf p2:%0.12lf\n",
			sip->hfov, sip->k1, sip->k2, sip->p1, sip->p2);
	vin_info("k3:%0.12lf k4:%0.12lf k5:%0.12lf k6:%0.12lf, crc_group1:%d\n",
			sip->k3, sip->k4, sip->k5, sip->k6, sip->crc_group1);

	// Register Access request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_err("%s : Register Access request failed\n",
				si->sensor_name);
	}

	return RET_OK;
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

#ifdef CAM_DIAG
static int32_t camera_sony_diag_temperature(diag_node_info_t *node)
{
	int32_t ret = 0;
	int32_t fault = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint16_t reg_addr = node->diag_info.t.reg.reg_addr;
	uint32_t port = DIAG_SNR_PORT(node->diag_id);
	char value[4] = {0};
	float avg_temp = 0.0;

	ret = vin_i2c_read_block_retry(bus, dev_addr, REG16_VAL16, reg_addr, value, 4);
	if (ret < 0) {
		vin_err("sony sensor port:%d read temperature reg error\n", port);
		return ret;
	}
	avg_temp = (((value[1] << 8 | value[0]) + (value[3] << 8 | value[2])) / 16.0 - 100) / 2.0;
	vin_dbg("Temp monitor port[%d] temp = %f \n", port, avg_temp);
	if (avg_temp > node->diag_info.t.reg.reg_max ||
		avg_temp < node->diag_info.t.reg.reg_min) {
		fault = 1;
		vin_warn("sony sensor port: 0x%x temp: %f out of range(%d,%d)\n",
			port, avg_temp, node->diag_info.t.reg.reg_min, node->diag_info.t.reg.reg_max);
	} else {
		fault = 0;
	}

	return fault;
}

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
	case CAMERA_SONY_ERRB_ERROR:
	case CAMERA_SONY_ROW_COLUMN_ID_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG3 : SONY_FAULT_CLEAR_REG3;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(2);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("row column id fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_PLL_CLOCK_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG0 : SONY_FAULT_CLEAR_REG0;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(0);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("pll clock fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_RAM_CRC_1BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG0 : SONY_FAULT_CLEAR_REG0;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(7);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_RAM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG1 : SONY_FAULT_CLEAR_REG1;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(0);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_RAM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG1 : SONY_FAULT_CLEAR_REG1;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(1);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_1BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(1);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(2);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(3);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_FCNT_ERROR:
		val = inject ? SONY_SHT_UNIT_FRAME : SONY_SHT_UNIT_USEC;
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, SONY_FCNT_FAULT_REG, val);
		vin_info("fcnt fault inject:%d, reg_addr:0xAC4C, val:0x%02x\n",
				inject, val);
		break;
	case CAMERA_SONY_AVDD_ERROR:
	case CAMERA_SONY_DOVDD_ERROR:
	case CAMERA_SONY_DVDD_ERROR:
	case CAMERA_SONY_TEMP_ERROR:
		node->diag_info.t.reg.reg_max = inject ? 0 : node->diag_info.t.reg.reg_test;
		vin_info("i2c polling fault inject:%d, reg_max:0x%04x\n",
				inject, node->diag_info.t.reg.reg_max);
		break;
	default:
		vin_err("fault inject diag type is not mismatch\n");
		return -1;
	}
	ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, SONY_ECM_UPDATE_REG, 0x01);
	if (ret < 0) {
		vin_err("bus:%d dev_addr:0x%02x fault inject: %d fail\n",
				bus, dev_addr, inject);
		return ret;
	}

	return 0;
}

static int32_t sensor_diag_nodes_init(sensor_info_t *sensor_info)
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
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ERRB_CHECK, CAMERA_SONY_ERRB_ERROR);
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

	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROW_COLUMN_ID, CAMERA_SONY_ROW_COLUMN_ID_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_3_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x04;
	sub_node->diag_info.t.reg.reg_active = 0x04;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_PLL_CLOCK, CAMERA_SONY_PLL_CLOCK_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_0_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x01;
	sub_node->diag_info.t.reg.reg_active = 0x01;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_SONY_RAM_CRC_1BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_0_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x80;
	sub_node->diag_info.t.reg.reg_active = 0x80;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_SONY_RAM_CRC_2BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_1_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x01;
	sub_node->diag_info.t.reg.reg_active = 0x01;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_RAM_CRC, CAMERA_SONY_RAM_CRC_1BIT_ADDRE_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_1_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_SONY_ROM_CRC_1BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_2_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_SONY_ROM_CRC_2BIT_DATA_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_2_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x04;
	sub_node->diag_info.t.reg.reg_active = 0x04;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_SONY_ROM_CRC_1BIT_ADDRE_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_2_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x08;
	sub_node->diag_info.t.reg.reg_active = 0x08;
	sub_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_add_subnode(diag_node, sub_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_SONY_AVDD_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = SONY_AVDD_VOLTAGE_REG;
	diag_node->diag_info.t.reg.reg_test = SONY_AVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_max = SONY_AVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_min = SONY_AVDD_MIN_VOL;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_SONY_DOVDD_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = SONY_DOVDD_VOLTAGE_REG;
	diag_node->diag_info.t.reg.reg_test = SONY_DOVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_max = SONY_DOVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_min = SONY_DOVDD_MIN_VOL;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_VOLTAGE, CAMERA_SONY_DVDD_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = SONY_DVDD_VOLTAGE_REG;
	diag_node->diag_info.t.reg.reg_test = SONY_DVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_max = SONY_DVDD_MAX_VOL;
	diag_node->diag_info.t.reg.reg_min = SONY_DVDD_MIN_VOL;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_FCNT_TEST, CAMERA_SONY_FCNT_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = SONY_FCNT_REG_ADDR;
	diag_node->diag_info.t.reg.reg_test = sensor_info->fps;
	diag_node->fault_judging = cam_fps_check;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	diag_node = diag_node + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_SONY_TEMP_ERROR);
	diag_node->diag_type = CAM_DIAG_REG;
	diag_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
	diag_node->diag_status = 0;
	diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	diag_node->diag_info.t.reg.reg_addr = SONY_TEMP_SEN0_REG;
	diag_node->diag_info.t.reg.reg_test = SONY_MAX_TEMP_VALUE;
	diag_node->diag_info.t.reg.reg_max = SONY_MAX_TEMP_VALUE;
	diag_node->diag_info.t.reg.reg_min = SONY_MIN_TEMP_VALUE;
	diag_node->fault_judging = camera_sony_diag_temperature;
	diag_node->test_fault_inject = sony_sensor_diag_fault_inject;
	cam_diag_node_register(diag_node);

	//add camera serial diag
	max_serial_diag_nodes_init(sensor_info);

	return 0;
}
#endif  // #ifdef CAM_DIAG

SENSOR_MODULE_ECF(imx623std, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t imx623std = {
	.module = SENSOR_MNAME(imx623std),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.aexp_line_gain_control = sensor_aexp_line_gain_control,
	.awb_cct_control = sensor_awb_cct_control,
	.userspace_control = sensor_userspace_control,
	.get_sns_params = get_sns_info,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
#ifdef CAM_DIAG
	.diag_nodes_init = sensor_diag_nodes_init,
#endif
};
