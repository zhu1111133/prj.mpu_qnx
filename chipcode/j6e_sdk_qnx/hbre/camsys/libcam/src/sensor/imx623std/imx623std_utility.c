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
	[SUNNY_GM24F100D12_S2T8E3R7] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,	// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	}
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(LCE_GM24F100D12_S2R7T8E4, "0.0.1", "lib_CL-S23GB-L103+067-L.so", "0.23.11.23", &emode_data[LCE_GM24F100D12_S2R7T8E4]),
	SENSOR_EMADD(LCE_GM24F60D12_S2R7T8E4, "0.0.1", "lib_CL-S23GB-L060+039-L.so", "0.23.11.06", &emode_data[LCE_GM24F60D12_S2R7T8E4]),
	SENSOR_EMADD(LCE_GM24F100D12_S2T8E6R0, "0.0.1", "lib_CL_S62GB_L103_080_L_S.so", "0.23.11.23", &emode_data[LCE_GM24F100D12_S2T8E6R0]),
	SENSOR_EMADD(LCE_GM24F60D12_S2T8E6R0, "0.0.1", "lib_CL_S62GB_L060_047_L_S.so", "0.23.11.06", &emode_data[LCE_GM24F60D12_S2T8E6R0]),
	SENSOR_EMADD(HORN_GM24F200D12_S2T8E6R0, "0.0.1", "lib_CN_S62GB_A200_171_L_S.so", "0.24.09.18", &emode_data[HORN_GM24F200D12_S2T8E6R0]),
	SENSOR_EMADD(SUNNY_GM24F100D12_S2T8E3R7, "0.0.1", "lib_CL_S62GB_L103_080_L_S.so", "0.23.11.23", &emode_data[SUNNY_GM24F100D12_S2T8E3R7]),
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
	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set pattern stream on failed\n", sensor_info->sensor_name);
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

	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set emb config stream on failed\n", sensor_info->sensor_name);
	}

	usleep(50 * 1000);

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

	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set trig shutter stream on failed\n", sensor_info->sensor_name);
	}

	usleep(50 * 1000);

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

	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set trig external stream on failed\n", sensor_info->sensor_name);
	}

	usleep(50 * 1000);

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

	ret = sensor_stream_on(sensor_info);
	if (ret) {
		vin_err("%s set trig external stream on failed\n", sensor_info->sensor_name);
	}

	usleep(50 * 1000);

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

/**
 * @brief sensor_mode_config_init : use pwl mode by default
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 *
 * @return ret
 */
int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	int32_t flash_use;

	if (sensor_info->extra_mode == LCE_GM24F100D12_S2T8E6R0 ||
		sensor_info->extra_mode == LCE_GM24F60D12_S2T8E6R0 ||
		sensor_info->extra_mode == LCE_GM24F60D12_S2T8E6R0) {
		setting_size = sizeof(lce_imx623_load_flash) / sizeof(uint32_t) / 2;
		ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->serial_addr,
				SERDES_REG_WIDTH, setting_size, lce_imx623_load_flash);
		vin_info("sensor %s load lce_imx623 flash.\n", sensor_info->sensor_name);
		if (ret < 0) {
			vin_err("lce_imx623_load_flash write failed!\n");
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

	// sensor fps set
	if (sensor_info->fps != 30 && sensor_info->fps > 1) {
		usleep(10 * 1000);
		uint16_t vmax_offset = 0;
		if (sensor_info->fps == 12) {
			vmax_offset = (IMX623_DEF_VMAX * 30 / 12.5) - IMX623_DEF_VMAX;  // 12.5fps
		} else {
			vmax_offset = (IMX623_DEF_VMAX * 30 / sensor_info->fps) - IMX623_DEF_VMAX;
		}
		sensor_info->reserved[0] = vmax_offset;
		vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
		vin_info("port:%d set vamx_offset:0x%x fps:%d\n", sensor_info->port,
				vmax_offset, sensor_info->fps);
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
					sensor_info->sensor_addr, IMX623_VMAX_OFFSET, vmax_offset);
		if (ret < 0) {
			vin_err("sensor set imx623_vmax_offset err!\r\n");
			return ret;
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

static int32_t sensor_emb_disable(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;

	ret = sensor_stream_off(sensor_info);
	if (ret) {
		vin_err("%s set emb config stream off failed\n", sensor_info->sensor_name);
		return ret;
	}

	setting_size = sizeof(imx623_emb_disable) / sizeof(uint32_t)/2;
	vin_info("port:%d imx623_emb_disable = %d\n",
			sensor_info->port, setting_size);
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, REG16_VAL8,
						setting_size, imx623_emb_disable);
	if (ret < 0) {
		vin_err("write imx623_emb_disable error\n");
		return ret;
	}
	vin_info("sensor_mode_config_init() write imx623 emb disable setting success...\n");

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
	}

	/* 4. sensor emb disable */
	if (sensor_info->extra_mode == SUNNY_GM24F100D12_S2T8E3R7) {
		ret = sensor_emb_disable(sensor_info);
		if (ret < 0) {
			vin_err("%d : disable sensor emb %s fail\n", __LINE__, sensor_info->sensor_name);
		}
	}

	/* 5. config_index_init */
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);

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
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_stream_off_setting);
	if (ret < 0) {
		vin_err("sensor %s write imx623_stream_off_setting failed\n",
				sensor_info->sensor_name);
		return ret;
	}
	usleep(10*1000);

	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	setting_size = sizeof(imx623_stream_on_setting) / sizeof(uint32_t) / 2;
	ret = imx623_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, imx623_stream_on_setting);
	if (ret < 0) {
		vin_err("sensor %s write imx623_stream_on_setting failed\n",
				sensor_info->sensor_name);
		return ret;
	}
	usleep(10*1000);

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
	// uint32_t norma_gain;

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
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FME_SENSAGAIN, gain_val);
		if (ret < 0) {
			vin_err("port:%d write AGAIN value: 0x%x fail !!!\n", info->port, gain_val);
			return -RET_ERROR;
		}

		// dgain
		curse_index = sizeof(imx623_dgain_lut) / sizeof(uint32_t) - 1;
		if (dgain[0] > curse_index)
			dgain[0] = curse_index;
		else
			curse_index = dgain[0];
		gain_val = ntohs((uint16_t)imx623_dgain_lut[curse_index]);
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FME_SENSDGAIN, gain_val);
		if (ret < 0) {
			vin_err("port:%d write DGAIN value: 0x%x fail !!!\n", info->port, gain_val);
			return -RET_ERROR;
		}

		// line
		line_val = ntohl(line[0]);
		line_v[0] = (line_val >> 16) & 0xffff;
		line_v[1] = line_val & 0xffff;
		for(int i = 0; i < 2; i++) {
			ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, IMX623_SP1 + 2*i, line_v[i]);
			if (ret < 0) {
				vin_err("port:%d write SP1 value: 0x%x fail !!!\n", info->port, line_v[i]);
				return -RET_ERROR;
			}
			ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, IMX623_SP2 + 2*i, line_v[i]);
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
	vin_dbg("port:%d, awb rgain: %d, bgain: %d, grgain: %d, gbgain: %d, color_temp: %d\n",
				info->port, rgain, bgain, grgain, gbgain, color_temper);
	// rgain
	val = ntohs((uint16_t)rgain);
	ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FULLMWBGAIN_R, val);
	if (ret < 0) {
		vin_err("port:%d write RGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// bgain
	val = ntohs((uint16_t)bgain);
	ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FULLMWBGAIN_B, val);
	if (ret < 0) {
		vin_err("port:%d write BGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// grgain
	val = ntohs((uint16_t)grgain);
	ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FULLMWBGAIN_GR, val);
	if (ret < 0) {
		vin_err("port:%d write GRGAIN value: 0x%x fail !!!\n", info->port, val);
		return -RET_ERROR;
	}

	// gbgain
	val = ntohs((uint16_t)gbgain);
	ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, FULLMWBGAIN_GB, val);
	if (ret < 0) {
		vin_err("port:%d write GBGAIN value: 0x%x fail !!!\n", info->port, val);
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
	ret = hb_i2c_write(sensor_info->bus_num, sensor_info->sensor_addr,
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
	ret = hb_i2c_write(sensor_info->bus_num, sensor_info->sensor_addr,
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
			ret = hb_i2c_read(sensor_info->bus_num, sensor_info->sensor_addr,
					reg_addr, reg_size, buf, buf_size);
			if (ret < 0) {
				vin_err("%s : read reg_addr 0x%x for %d bytes failed\n",
						sensor_info->sensor_name, reg_addr[1], buf_size);
			}
		} else {
			buf_size = bytes;
			ret = hb_i2c_read(sensor_info->bus_num, sensor_info->sensor_addr,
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


SENSOR_MODULE_ECF(imx623std, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D16);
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
};
