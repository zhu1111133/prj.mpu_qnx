//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[imx728std]:" fmt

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

#define SENSOR_REG_WIDTH REG16_VAL16
#define SERDES_REG_WIDTH REG16_VAL8
#define POC_REG_WIDTH REG8_VAL8

#define DEFAULT_SENSOR_ADDR		(0x10)
#define DEFAULT_SERIAL_ADDR		(0x40)
#define DEFAULT_DESERIAL_ADDR	(0x29)

#define MODULE_SERIAL_ADDR_728      (0x13)
#define INTRIN_DATA_SIZE    256

#define EN_DRIVER_CONTROL 0U

#define EEPROM_I2C_ADDR_ALIAS_ID        (0x51)

typedef int32_t (*SENSOR_CONFIG_FUNC)(sensor_info_t *sensor_info);

#define CONFIG_INDEX_ALL ( \
	AE_DISABLE | \
	AWB_DISABLE | \
	TEST_PATTERN | \
	DUAL_ROI | \
	FLIP | \
	MIRROR | \
	TRIG_SHUTTER_SYNC | \
	TRIG_EXTERNAL \
)

typedef union _flashtrans
{
	double dEeepromDouble;
	unsigned char lEeepromLong[8];
} flashtrans_u;

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[LCE_M24B0F120D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[LCE_M24B0F30D12_S1R0T4E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[SENSING_M24B3F120D12_S0R0T4E5] = {  // RCCG
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[LCE_M24B3F120D12_S1R0T4E5] = {  // RCCG
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[STARFISH_M24B0F121D12_S1R0T2E3] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[STARFISH_M24B0F100D12_S1R0T2E3] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[LCE_M24B0F121D12_S1R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1b,		// sensor i2c addr
		.eeprom_addr = 0,//0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 30,           // hw fps
	},
	[LCE_M24B0F120D12_S1R0T8E6O1] = {
		.serial_addr = 0x40,            // serial i2c addr
		.sensor_addr = 0x1b,            // sensor i2c addr
		.eeprom_addr = 0,                  // eeprom i2c addr
		.serial_rclk_out = 0,           // 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 40,           // hw fps
	},
	[LCE_M24B0F30D12_S1R0T8E6O1] = {
		.serial_addr = 0x40,            // serial i2c addr
		.sensor_addr = 0x1b,            // sensor i2c addr
		.eeprom_addr = 0,                  // eeprom i2c addr
		.serial_rclk_out = 0,           // 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.hw_fps = 40,           // hw fps
	},
    	[LCE_GM24B3F120D12_S1R0T8E6X23O1] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_GM24B3F30D12_S1R0T8E6X23O1] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(LCE_M24B0F120D12_S1R0T4E5, "0.0.1", "lib_CL-S28GB-L121+067-L.so", "0.23.07.19", &emode_data[LCE_M24B0F120D12_S1R0T4E5]),
	SENSOR_EMADD(LCE_M24B0F30D12_S1R0T4E5, "0.0.1", "lib_CL-S28GB-L030+017-L.so", "0.23.07.19", &emode_data[LCE_M24B0F30D12_S1R0T4E5]),
	SENSOR_EMADD(SENSING_M24B3F120D12_S0R0T4E5, "0.0.1", "lib_CL_S28CG_L121_067_L.so", "0.24.7.18", &emode_data[SENSING_M24B3F120D12_S0R0T4E5]),
	SENSOR_EMADD(LCE_M24B3F120D12_S1R0T4E5, "0.0.1", "lib_CL_S72CG_L121_055_L.so", "0.24.7.18", &emode_data[LCE_M24B3F120D12_S1R0T4E5]),
	SENSOR_EMADD(STARFISH_M24B0F121D12_S1R0T2E3, "0.0.1", "lib_CL_S72GB_L121_067_L_S.so", "0.23.07.19", &emode_data[STARFISH_M24B0F121D12_S1R0T2E3]),
	SENSOR_EMADD(STARFISH_M24B0F100D12_S1R0T2E3, "0.0.1", "lib_CL_S72GB_L121_067_L_S.so", "0.23.07.19", &emode_data[STARFISH_M24B0F100D12_S1R0T2E3]),
	SENSOR_EMADD(LCE_M24B0F121D12_S1R0T8E6, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.24.10.11", &emode_data[LCE_M24B0F121D12_S1R0T8E6]),
	SENSOR_EMADD(LCE_M24B0F120D12_S1R0T8E6O1, "0.0.1", "lib_CL_S72GB_L121_055_L_01.so", "0.24.10.11", &emode_data[LCE_M24B0F120D12_S1R0T8E6O1]),
	SENSOR_EMADD(LCE_M24B0F30D12_S1R0T8E6O1, "0.0.1", "lib_CL_S72GB_L030_017_L_S.so", "0.23.07.19", &emode_data[LCE_M24B0F30D12_S1R0T8E6O1]),
	SENSOR_EMADD(LCE_GM24B3F120D12_S1R0T8E6X23O1, "0.0.1", "lib_CL_S72GB_L121_067_L_S.so", "0.23.07.19", &emode_data[LCE_GM24B3F120D12_S1R0T8E6X23O1]),
	SENSOR_EMADD(LCE_GM24B3F30D12_S1R0T8E6X23O1, "0.0.1", "lib_CL_S72GB_L030_017_L_S.so", "0.23.07.19", &emode_data[LCE_GM24B3F30D12_S1R0T8E6X23O1]),
	SENSOR_EMEND()
};

static uint32_t awb_scene_flag[CAM_MAX_NUM] = {0};
sensor_turning_data_t tuning_data[CAM_MAX_NUM];

static int32_t sensor_config_index_ae_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_awb_disable(sensor_info_t *sensor_info);
static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);
static int32_t sensor_config_index_dual_odd_even_frame(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_AE_DISABLE] = sensor_config_index_ae_disable,
	[B_AWB_DISABLE] = sensor_config_index_awb_disable,
	[B_DUAL_ROI] = sensor_config_index_dual_odd_even_frame,
	// [B_TEST_PATTERN] = sensor_config_index_test_pattern,
	// [B_FLIP] = sensor_config_index_filp_setting,
	// [B_MIRROR] = sensor_config_index_mirror_setting,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,  // Sync Exposure
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,  // Sync Readout
	[B_PWL_24BIT] = sensor_config_index_bit_valid
};

static uint32_t ae_enable[CAM_MAX_NUM];
static uint32_t awb_enable[CAM_MAX_NUM];
static int32_t config_index[CAM_MAX_NUM];
static uint32_t ae_reg_array[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_ae_reg_array[CAM_MAX_NUM][BUF_LEN] = {0};
static uint32_t ae_reg_array_nframe[CAM_MAX_NUM][BUF_LEN];
static uint32_t bak_ae_reg_array_nframe[CAM_MAX_NUM][BUF_LEN] = {0};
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
	ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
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

static int32_t sensor_config_index_dual_odd_even_frame(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus;

	vin_info("port:%02d nframe init\n", sensor_info->port);
	setting_size = sizeof(imx728_hdr_4exp_nframe_init_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, imx728_hdr_4exp_nframe_init_setting);
	if (ret < 0) {
		vin_err("sensor %s write nframe setting error\n", sensor_info->sensor_name);
		return ret;
	}
	return 1;        // Return 1 is nframe config done, to differentiate from dual_roi not set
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
	ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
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
	int32_t bayer_pattern = 0;
	uint8_t hw_fps = 0;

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
        hw_fps = SENSOR_EMODE_DATA_PARAM(sensor_info, hw_fps) ? SENSOR_EMODE_DATA_PARAM(sensor_info, hw_fps) : 30;
        turning_data->sensor_data.lines_per_second = hw_fps * IMX728_30FPS_VMAX;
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
static int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, i;
	int32_t fov = 0;
	int32_t bayer_pattern = 0;
	int8_t snr_mode_en = 0;
	uint8_t hw_fps = 0;

	bayer_pattern = vin_sensor_emode_parse(sensor_info, 'B');
	if (bayer_pattern < 0) {
		vin_err("get sensor_emode_parse bayer_pattern fail\n");
		return bayer_pattern;
	}

	if (bayer_pattern == BAYER_PATTERN_RCCG) {
		setting_size = sizeof(imx728_rccg_es3_hdr_4exp_30fps_init_setting) / sizeof(uint32_t)/2;
		vin_info("port: %d imx728_rccg_es3_hdr_4exp_30fps_init_setting = %d\n",
				sensor_info->port, setting_size);
		ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_rccg_es3_hdr_4exp_30fps_init_setting);
		if (ret < 0) {
			vin_err("write imx728_rccg_es3_hdr_4exp_30fps_init_setting error\n");
			return ret;
		}
		if (sensor_info->extra_mode == SENSING_M24B3F120D12_S0R0T4E5) {
			setting_size = sizeof(imx728_sy_single_colortemp_2a_setting) / sizeof(uint32_t)/2;
			vin_info("port: %d imx728_sy_single_colortemp_2a_setting = %d\n",
					sensor_info->port, setting_size);
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
								setting_size, imx728_sy_single_colortemp_2a_setting);
			if (ret < 0) {
				vin_err("write imx728_sy_single_colortemp_2a_setting error\n");
				return ret;
			}
		} else {
			setting_size = sizeof(imx728_dual_colortemp_control_setting) / sizeof(uint32_t)/2;
			vin_info("port: %d imx728_dual_colortemp_control_setting = %d\n",
					sensor_info->port, setting_size);
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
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
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
					setting_size, imx728_SF_div6_init_Add_Parameter);
			if (ret < 0) {
				vin_err("write iimx728_div6_init_Add_Parameter error\n");
				return ret;
			}
		} else if(sensor_info->extra_mode == LCE_M24B0F121D12_S1R0T8E6 ||
					sensor_info->extra_mode == LCE_M24B0F120D12_S1R0T8E6O1 ||
					sensor_info->extra_mode == LCE_M24B0F30D12_S1R0T8E6O1) {
			if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
				setting_size = sizeof(imx728_trigger_internal_mode_setting) / sizeof(uint32_t)/2;
				vin_info("port:%d imx728_trigger_internal_mode_setting = %d\n",
						sensor_info->port, setting_size);
				ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, imx728_trigger_internal_mode_setting);
				if (ret < 0) {
					vin_err("write imx728_trigger_internal_mode_setting error\n");
					return ret;
				}
				setting_size = sizeof(imx728_lce_mono_2a_setting) / sizeof(uint32_t)/2;
				vin_info("port:%d imx728_lce_mono_2a_setting = %d\n",
						sensor_info->port, setting_size);
				ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, imx728_lce_mono_2a_setting);
				if (ret < 0) {
					vin_err("write imx728_lce_mono_2a_setting error\n");
					return ret;
				}
			}
		} else {
			setting_size = sizeof(imx728_hdr_4exp_30fps_init_setting) / sizeof(uint32_t)/2;
			vin_info("port:%d imx728_hdr_4exp_30fps_init_setting = %d\n",
					sensor_info->port, setting_size);
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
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
			setting_size = sizeof(imx728_fov120_lens_calibration_setting) / sizeof(uint32_t)/2;
			vin_info("now write imx728_fov120_lens_calibration_setting\n");
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_fov120_lens_calibration_setting);
			if (ret < 0) {
				vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
				return ret;
			}
		} else if (fov == 30) {
			setting_size = sizeof(imx728_fov30_lens_calibration_setting) / sizeof(uint32_t)/2;
			vin_info("now write imx728_fov30_lens_calibration_setting\n");
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_fov30_lens_calibration_setting);
			if (ret < 0) {
				vin_err("write imx728_fov%d_lens_calibration_setting error\n", fov);
				return ret;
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
		ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
							setting_size, imx728_snr_mode_priority_setting);
		if (ret < 0) {
			vin_err("write imx728_snr_mode_priority_setting error\n");
			return ret;
		}
	}

	// sensor fps set
	hw_fps = SENSOR_EMODE_DATA_PARAM(sensor_info, hw_fps) ? SENSOR_EMODE_DATA_PARAM(sensor_info, hw_fps) : 30;
	if (sensor_info->fps != hw_fps && sensor_info->fps > 1) {
		usleep(10 * 1000);
		uint16_t vmax_offset = 0;
		if (sensor_info->fps == 12) {
			vmax_offset = (IMX728_30FPS_VMAX * hw_fps / 12.5) - IMX728_30FPS_VMAX;  // 12.5fps
		} else {
			vmax_offset = (IMX728_30FPS_VMAX * hw_fps / sensor_info->fps) - IMX728_30FPS_VMAX;
		}
		vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
		vin_info("port:%d set vamx_offset:0x%x fps:%d\n", sensor_info->port,
				vmax_offset, sensor_info->fps);
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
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

	if (sensor_info->extra_mode == STARFISH_M24B0F121D12_S1R0T2E3) {
		setting_size = sizeof(imx728_emb_disable) / sizeof(uint32_t)/2;
		vin_info("port:%d imx728_emb_disable = %d\n",
				sensor_info->port, setting_size);
		ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, REG16_VAL8,
							setting_size, imx728_emb_disable);
		if (ret < 0) {
			vin_err("write imx728_emb_disable error\n");
			return ret;
		}
		vin_info("sensor_mode_config_init() write imx728 emb disable setting success...\n");
	} else if (sensor_info->extra_mode == LCE_M24B0F121D12_S1R0T8E6) {
		setting_size = sizeof(imx728_emb_only_disable) / sizeof(uint32_t)/2;
		vin_info("port:%d imx728_emb_only_disable = %d\n",
				sensor_info->port, setting_size);
		ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, REG16_VAL8,
							setting_size, imx728_emb_only_disable);
		if (ret < 0) {
			vin_err("write imx728_emb_only_disable error\n");
			return ret;
		}
		vin_info("sensor_mode_config_init() write imx728 emb disable only setting success...\n");
	}

	return ret;
}

/**
 * @brief sensor_config_from_flash : use pwl mode by default
 *
 * @param [in] sensor_info : sensor_info parsed from cam json
 *
 * @return ret
 */
static int32_t sensor_config_from_flash(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint16_t fps = 0;

	setting_size = sizeof(imx728_2a_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
			setting_size, imx728_2a_setting);
	if (ret < 0) {
		vin_err("write imx728_2a_setting error!\n");
		return ret;
	}

	fps = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, IMX728_CUSTOM_FPS_REG);
	vin_info("fw_fps = %d, json_fps = %d!\n", fps, sensor_info->fps);

	// sensor fps set
	if (sensor_info->fps < fps && sensor_info->fps > 1) {
		usleep(10 * 1000);
		uint16_t vmax_offset = 0;
		if (sensor_info->fps == 12) {
			vmax_offset = (IMX728_30FPS_VMAX * fps / 12.5) - IMX728_30FPS_VMAX;  // 12.5fps
		} else {
			vmax_offset = (IMX728_30FPS_VMAX * fps / sensor_info->fps) - IMX728_30FPS_VMAX;
		}
		sensor_info->reserved[0] = vmax_offset;
		vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
		vin_info("port:%d set vamx_offset:0x%x fps:%d\n", sensor_info->port,
				vmax_offset, sensor_info->fps);
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
					sensor_info->sensor_addr, IMX728_VMAX_OFFSET, vmax_offset);
		if (ret < 0) {
			vin_err("sensor set imx728_vmax_offset err!\n");
			return ret;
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
		vin_err("input si is null!\n");
		return -RET_ERROR;
	}

	memset(buf, 0, I2C_SMBUS_BLOCK_MAX);

	// Serial NOR Flash access command (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
			si->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access unlock request failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(1000);

	// flash unlock
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_size = 2;

	buf[0] = 0x05;
	buf[1] = 0x01;
	buf[2] = 0x00;
	buf[3] = 0x00;
	buf[4] = 0x00;
	buf[5] = 0x5a;
	buf[6] = 0x01;
	buf_size = 7;

	ret = flash_i2c_write_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Flash unlock command set failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(1000);

	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_size = 2;

	buf[0] = 0x01;
	buf[1] = 0x00;
	buf[2] = (IMX728_FIRMWARE_VERSION_ADDR >> 16) & 0xFF;
	buf[3] = (IMX728_FIRMWARE_VERSION_ADDR >> 8) & 0xFF;
	buf[4] = IMX728_FIRMWARE_VERSION_ADDR & 0xFF;
	buf[5] = 0x5a;
	buf[6] = 0x01;
	buf_size = 7;

	ret = flash_i2c_write_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Flash read command set failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(1000);

	reg_size = 2;
	reg_addr[0] = 0x00;
	reg_addr[1] = 0x00;

	ret = flash_i2c_read_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, val, 8);
	if (ret < 0) {
		vin_err("%s : read reg_addr 0x%x for %d bytes failed!\n",
				si->sensor_name, reg_addr[1], buf_size);
		return ret;
	}

	// flash access lock
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_size = 2;

	buf[0] = 0x05;
	buf[1] = 0x00;
	buf[2] = 0x00;
	buf[3] = 0x00;
	buf[4] = 0x00;
	buf[5] = 0x5a;
	buf[6] = 0x01;
	buf_size = 7;

	ret = flash_i2c_write_retry(si->bus_num, si->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Flash lock command set failed!\n",
				si->sensor_name);
		return ret;
	}
	usleep(1000);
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

	reg_addr[0] = IMX728_FIRMWARE_CUSTOM_VERSION >> 8;
	reg_addr[1] = IMX728_FIRMWARE_CUSTOM_VERSION & 0xFF;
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

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	int32_t flash_use = 0;
	int32_t ser_trig_mfp = 0;
	int32_t ser_xwrn_mfp = 0;
	int32_t ser_rst_mfp = 0;
	int32_t xwrn_poll = 0;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;


	ae_enable[sensor_info->dev_port] = HAL_AE_LINE_GAIN_CONTROL;
	awb_enable[sensor_info->dev_port] = HAL_AWB_CCT_CONTROL;
	/* 1.power on*/
	ret = sensor_poweron(sensor_info);
	if (ret < 0) {
		vin_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init error\n");
		return ret;
	}
	/* 3. sensor mode config */
	flash_use = vin_sensor_emode_parse(sensor_info, 'X');
	if (flash_use < 0) {
		vin_err("sensor_mode_parse xwrn pin fail!\n");
		/* 3. sensor mode config */
		ret = sensor_mode_config_init(sensor_info);
		if (ret < 0) {
			vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
			return ret;
		}
	} else {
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

		vin_info("%s%d load %s.\n", sensor_info->sensor_name, sensor_info->port,  xwrn_poll ? "flash" : "rom");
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

		if(xwrn_poll == 1){
			ret = sensor_config_from_flash(sensor_info);
			if (ret < 0) {
				vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
				return ret;
			}
		} else {
			setting_size = sizeof(imx728_inck_setting) / sizeof(uint32_t) / 2;
			ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
					SERDES_REG_WIDTH, setting_size, imx728_inck_setting);
			if (ret < 0) {
				vin_err("%s set imx728_inck_setting failed\n", sensor_info->sensor_name);
			}

			ret = rom_set_fw_version(sensor_info);

			return ret;
		}

		if (sensor_info->extra_mode == LCE_GM24B3F120D12_S1R0T8E6X23O1 ||
			sensor_info->extra_mode == LCE_GM24B3F30D12_S1R0T8E6X23O1) {
			if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
				setting_size = sizeof(imx728_trigger_internal_mode_setting) / sizeof(uint32_t)/2;
				vin_info("port:%d imx728_trigger_internal_mode_setting = %d\n",
						sensor_info->port, setting_size);
				ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
						setting_size, imx728_trigger_internal_mode_setting);
				if (ret < 0) {
					vin_err("write imx728_trigger_internal_mode_setting error\n");
					return ret;
				}
			}
		}
	}

	/* 4. sensor emb disable */
	ret = sensor_emb_disable(sensor_info);
	if (ret < 0) {
		vin_err("%d : disable sensor emb disable %s fail\n", __LINE__, sensor_info->sensor_name);
	}
	/* 5. config_index_init */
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

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0, sensor_addr, deserial_addr;
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t *pdata = NULL;
	int32_t bayer_pattern = 0;
	memcpy(ae_reg_array_nframe[sensor_info->dev_port], ae_reg_array_base_nframe,
		sizeof(ae_reg_array_base_nframe));
	memset(bak_ae_reg_array_nframe[sensor_info->port], 0, sizeof(ae_reg_array_base_nframe));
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
	ret = imx728_vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr, 2,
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
		ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
						   sensor_addr, imx728_stream_on_setting[i * 2],
						   imx728_stream_on_setting[i * 2 + 1]);
		if (ret < 0) {
			vin_err("%s : stream on failed\n", sensor_info->sensor_name);
		}
	}
	usleep(35*1000);
	return ret;
}

static int32_t write_awb_ae_block_with_valid(hal_control_info_t *info,
		uint32_t *valid_reg_array, uint32_t *psetting, int32_t s_size)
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

static int write_ae_reg(hal_control_info_t *info, uint32_t (*array)[BUF_LEN],
		uint32_t (*bak_array)[BUF_LEN], uint16_t setting_size)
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
				!!(bak_array[info->port][2 * i + 1] - \
				array[info->port][2 * i + 1]);
			if (valid_reg_array[i] != 0)
				vin_dbg("sensor%d ae %d: %d - %d delta %d", info->port, i,
					bak_array[info->port][2 * i + 1],
					array[info->port][2 * i + 1], valid_reg_array[i]);
		}
	}
	ret = write_awb_ae_block_with_valid(info, valid_reg_array,
			array[info->port], setting_size);
	if (ret < 0) {
		vin_warn("%s info->port [%d] ae reg array write, ret%d\n",
			__func__, info->port, ret);
		return ret;
	}
	memcpy(bak_array[info->port], array[info->port],
		sizeof(array[info->port]));
	ae_reg_state[info->port] = 1;
	return 0;
}

static int32_t set_ae_reg(hal_control_info_t *info, uint32_t (*array)[BUF_LEN],
		uint16_t *ae_index, const line_gain_control_t *ae)
{
	int32_t ret = 0;
	if (*ae_index == 0)
		array[info->port][++(*ae_index)] = ae->sp1_high >> 8;
	else
		array[info->port][(*ae_index)+=2] = ae->sp1_high >> 8;
	array[info->port][(*ae_index)+=2] = ae->sp1_high & 0xff;
	array[info->port][(*ae_index)+=2] = ae->sp1_low >> 8;
	array[info->port][(*ae_index)+=2] = ae->sp1_low & 0xff;
	array[info->port][(*ae_index)+=2] = ae->sp2_high >> 8;
	array[info->port][(*ae_index)+=2] = ae->sp2_high & 0xff;
	array[info->port][(*ae_index)+=2] = ae->sp2_low >> 8;
	array[info->port][(*ae_index)+=2] = ae->sp2_low & 0xff;
	array[info->port][(*ae_index)+=2] = ae->again >> 8;
	array[info->port][(*ae_index)+=2] = ae->again & 0xff;
	array[info->port][(*ae_index)+=2] = ae->dgain >> 8;
	array[info->port][(*ae_index)+=2] = ae->dgain & 0xff;
	if (*ae_index > sizeof(*array) / sizeof(uint32_t) - 1) {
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
	uint16_t line_v[2] = {0}, line_v_id1[2] = {0};
	uint16_t reg_addr = 0;
	uint16_t setting_size = 0;
	uint16_t ae_index = 0;
	line_gain_control_t id0, id1, normal;

	if((again[0] == again_tmp_buf[info->port]) &&
		(dgain[0] == dgain_tmp_buf[info->port]) &&
		(line[0] == line_tmp_buf[info->port]))
		return 0;
	again_tmp_buf[info->port] = again[0];
	dgain_tmp_buf[info->port] = dgain[0];
	line_tmp_buf[info->port] = line[0];
	vin_dbg("port:%d, aexp mode %d, line:%d -> 0x%x, again:%d -> 0x%x, dgain:%d -> 0x%x\n",
			info->port, mode, line[0], ntohl(line[0]),
			again[0], imx728_again_lut[again[0]], dgain[0], imx728_dgain_lut[dgain[0]]);

	uint16_t flag_use_odd_even_frame = config_index[info->port] & BIT(B_DUAL_ROI);
	if (PWL_M == info->sensor_mode) {
		// again
		curse_index = sizeof(imx728_again_lut) / sizeof(uint32_t) - 1;
		if (again[0] > curse_index)
			again[0] = curse_index;
		else
			curse_index = again[0];

		gain_val = (uint16_t)imx728_again_lut[curse_index];
		gain_val = ntohs(gain_val);
		if (flag_use_odd_even_frame) {
			id0.again = gain_val;
			id1.again = gain_val;
		} else {
			normal.again = gain_val;
		}

		// dgain
		curse_index = sizeof(imx728_dgain_lut) / sizeof(uint32_t) - 1;
		if (dgain[0] > curse_index)
			dgain[0] = curse_index;
		else
			curse_index = dgain[0];

		gain_val = (uint16_t)imx728_dgain_lut[curse_index];
		gain_val = ntohs(gain_val);
		if (flag_use_odd_even_frame) {
			id0.dgain = gain_val;
			id1.dgain = gain_val;
		} else {
			normal.dgain = gain_val;
		}

		// line
		line_val = line[0];
		line_val = ntohl(line_val);
		line_v[0] = (line_val >> 16) & 0xffff;
		line_v[1] = line_val & 0xffff;

		if (flag_use_odd_even_frame) {
			line_val = line[0];
			COMPARE_AND_ASSIGN(line_val, ID1_IMX728_SP_10MS, line_val);
			line_val = ntohl(line_val);
			line_v_id1[0] = (line_val >> 16) & 0xffff;
			line_v_id1[1] = line_val & 0xffff;
			// id0
			id0.sp1_high = line_v[0];
			id0.sp2_high = line_v[0];
			id0.sp1_low = line_v[1];
			id0.sp2_low = line_v[1];
			// id1
			id1.sp1_high = line_v_id1[0];
			id1.sp2_high = line_v_id1[0];
			id1.sp1_low = line_v_id1[1];
			id1.sp2_low = line_v_id1[1];
		} else {
			normal.sp1_high = line_v[0];
			normal.sp2_high = line_v[0];
			normal.sp1_low = line_v[1];
			normal.sp2_low = line_v[1];
		}

		for(int i = 0; i < 2; i++) {
			ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, IMX728_SP1 + 2 * i, line_v[i]);
			if (ret < 0) {
				vin_err("port:%d write SP1 value: 0x%x fail !!!\n", info->port, line_v[i]);
				return -RET_ERROR;
			}
			ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, IMX728_SP2 + 2 * i, line_v[i]);
			if (ret < 0) {
				vin_err("port:%d write SP2 value: 0x%x fail !!!\n", info->port, line_v[i]);
				return -RET_ERROR;
			}
		}
	} else {
		vin_err("Invid sensor mode: %d\n", info->sensor_mode);
		return -RET_ERROR;
	}

	if(flag_use_odd_even_frame) {
		ret = set_ae_reg(info, ae_reg_array_nframe, &ae_index, &id0);
		if (ret < 0) {
			vin_err("port [%d] set_ae_reg id0 fail\n", info->port);
			return -RET_ERROR;
		}
		ret = set_ae_reg(info, ae_reg_array_nframe, &ae_index, &id1);
		if (ret < 0) {
			vin_err("port [%d] set_ae_reg id1 fail\n", info->port);
			return -RET_ERROR;
		}
		setting_size = sizeof(ae_reg_array_base_nframe) / sizeof(uint32_t) / 2;
		ret = write_ae_reg(info, ae_reg_array_nframe, bak_ae_reg_array_nframe, setting_size);
		if (ret < 0) {
			vin_warn("port [%d] write_ae_reg ae_reg_array_nframe, ret%d\n", info->port, ret);
			return -RET_ERROR;
		}
	} else {
		ret = set_ae_reg(info, ae_reg_array, &ae_index, &normal);
		if (ret < 0) {
			vin_err("port [%d] set_ae_reg normal fail\n", info->port);
			return -RET_ERROR;
		}
		setting_size = sizeof(ae_reg_array_base) / sizeof(uint32_t) / 2;
		ret = write_ae_reg(info, ae_reg_array, bak_ae_reg_array, setting_size);
		if (ret < 0) {
			vin_warn("port [%d] write_ae_reg ae_reg_array, ret%d\n", info->port, ret);
			return -RET_ERROR;
		}
	}
	return ret;
}

static int write_awb_reg(hal_control_info_t *info)
{
	int ret = 0, len, setting_size;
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
		return ret;
	}
	memcpy(bak_awb_reg_array[info->port], awb_reg_array[info->port],
		sizeof(awb_reg_array[info->port]));
	awb_reg_state[info->port] = 1;

	return 0;
}

static inline void set_cf_value(uint8_t port, uint32_t *awb_index, float ratio,
		uint16_t cf_val_3200, uint16_t cf_val_6500)
{
	uint16_t set_color_val = (uint16_t)(cf_val_3200 + (cf_val_6500 - cf_val_3200) * ratio);
	set_color_val = ntohs(set_color_val);
	if (*awb_index == 0) {
		awb_reg_array[port][++(*awb_index)] = set_color_val >> 8;
	} else {
		awb_reg_array[port][(*awb_index)+=2] = set_color_val >> 8;
	}
	awb_reg_array[port][(*awb_index)+=2] = set_color_val & 0xff;
	awb_reg_array[port][(*awb_index)+=2] = set_color_val >> 8;
	awb_reg_array[port][(*awb_index)+=2] = set_color_val & 0xff;
}

static void set_color_value(uint8_t port, uint32_t *awb_index, float ratio,
		color_temperature_values_t *cf_values)
{
	set_cf_value(port, awb_index, ratio, cf_values->cf0_3200_val, cf_values->cf0_6500_val);
	set_cf_value(port, awb_index, ratio, cf_values->cf1_3200_val, cf_values->cf1_6500_val);
	set_cf_value(port, awb_index, ratio, cf_values->cf2_3200_val, cf_values->cf2_6500_val);
	set_cf_value(port, awb_index, ratio, cf_values->cf3_3200_val, cf_values->cf3_6500_val);
}


// Main function
static void set_hdr_with_gain_and_temp(hal_control_info_t *info,  uint32_t color_temper, uint32_t *awb_index)
{
	float ratio;
	if (color_temper <= 3200) {
		ratio = 0;
	} else if (color_temper >= 6500) {
		ratio = 1;
	} else {
		ratio = ((float)color_temper - 3200) / 3300;
	}
	vin_dbg("color temp is %d, ratio is %1f\n", color_temper, ratio);

	color_temperature_values_t sp1l_values = {
		SP1L_CF0_3200_val, SP1L_CF0_6500_val, SP1L_CF1_3200_val, SP1L_CF1_6500_val,
		SP1L_CF2_3200_val, SP1L_CF2_6500_val, SP1L_CF3_3200_val, SP1L_CF3_6500_val};

	color_temperature_values_t sp1ec_values = {
		SP1EC_CF0_3200_val, SP1EC_CF0_6500_val, SP1EC_CF1_3200_val, SP1EC_CF1_6500_val,
		SP1EC_CF2_3200_val, SP1EC_CF2_6500_val, SP1EC_CF3_3200_val, SP1EC_CF3_6500_val};

	color_temperature_values_t sp2_values = {
		SP2_CF0_3200_val, SP2_CF0_6500_val, SP2_CF1_3200_val, SP2_CF1_6500_val,
		SP2_CF2_3200_val, SP2_CF2_6500_val, SP2_CF3_3200_val, SP2_CF3_6500_val};

	color_temperature_values_t sp1vs_values = {
		SP1VS_CF0_3200_val, SP1VS_CF0_6500_val, SP1VS_CF1_3200_val, SP1VS_CF1_6500_val,
		SP1VS_CF2_3200_val, SP1VS_CF2_6500_val, SP1VS_CF3_3200_val, SP1VS_CF3_6500_val};

	set_color_value(info->port, awb_index, ratio, &sp1l_values);
	set_color_value(info->port, awb_index, ratio, &sp1ec_values);
	set_color_value(info->port, awb_index, ratio, &sp2_values);
	set_color_value(info->port, awb_index, ratio, &sp1vs_values);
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
	uint32_t reg_addr = 0;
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
	vin_dbg("port:%d, awb rgain: 0x%x, bgain: 0x%x, grgain: %d, gbgain: %d, color_temp: %d\n",
			info->port, rgain, bgain, grgain, gbgain, color_temper);

	if (info->extra_mode == LCE_M24B3F120D12_S1R0T4E5) {
		// dual colortemp scene interlock control
		if(color_temper > 5000 && awb_scene_flag[info->port] == 1) {
			ret = hb_vin_i2c_write_reg16_data8(bus, sensor_addr, SCENE_SWITCH, 0x00);
			if (ret == RET_OK)
				awb_scene_flag[info->port] = 0;
			vin_dbg("awb ctrl color_temp:%d is hightemper color, set 0x9754 0x00 \n", color_temper);
		} else if (color_temper < 4500 && awb_scene_flag[info->port] == 0) {
			ret = hb_vin_i2c_write_reg16_data8(bus, sensor_addr, SCENE_SWITCH, 0x01);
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
		// rgain
		val = ntohs((uint16_t)rgain);
		reg_addr = FULLMWBGAIN_R;
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("port:%d write RGAIN value: 0x%x fail !!!\n", info->port, val);
			return -RET_ERROR;
		}

		// grgain
		val = ntohs((uint16_t)grgain);
		reg_addr = FULLMWBGAIN_GR;
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("port:%d write GRGAIN value: 0x%x fail !!!\n", info->port, val);
			return -RET_ERROR;
		}

		// gbgain
		val = ntohs((uint16_t)gbgain);
		reg_addr = FULLMWBGAIN_GB;
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("port:%d write GBGAIN value: 0x%x fail !!!\n", info->port, val);
			return -RET_ERROR;
		}

		// bgain
		val = ntohs((uint16_t)bgain);
		reg_addr = FULLMWBGAIN_B;
		ret = hb_vin_i2c_write_reg16_data16(bus, sensor_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("port:%d write BGAIN value: 0x%x fail !!!\n", info->port, val);
			return -RET_ERROR;
		}
	} else {
		//set gain for hdr with temp
		set_hdr_with_gain_and_temp(info, color_temper, &awb_index);
		// rgain
		val = ntohs((uint16_t)rgain);
		awb_reg_array[info->port][(awb_index)+=2] = val >> 8;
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

int get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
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
	reg_addr[0] = 0x96;
	reg_addr[1] = 0x18;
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
		vin_err("%s : Serial NOR FLash size set to 0x%x failed\n",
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

	// Serial NOR Flash access command (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
			sensor_info->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access unlock request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(1 * 1000);

	// Serial NOR Flash access unlock subcommand (Host -> Sensor)
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x05;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x01;
	buf[1] = 0x00;
	buf[2] = 0x00;
	buf[3] = 0x00;
	// Execution of a subcommand
	buf[4] = 0x5a;
	buf[5] = 0x01;
	buf_size = 6;

	// Serial NOR Flash read request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(1 * 1000);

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
	buf[5] = 0x01;
	buf_size = 6;

	// Serial NOR Flash read request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Read request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(1 * 1000);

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
	(void)usleep(1 * 1000);

	// Serial NOR Flash access lock request (Host -> Sensor)
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x05;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x00;
	buf[1] = 0x00;
	buf[2] = 0x00;
	buf[3] = 0x00;
	// Execution of a subcommand
	buf[4] = 0x5a;
	buf[5] = 0x01;
	buf_size = 6;

	// Serial NOR Flash read request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
			reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access lock request failed\n",
				sensor_info->sensor_name);
	}
	(void)usleep(1 * 1000);
	return ret;
}

int get_intrinsic_params(sensor_info_t *si, sensor_intrinsic_parameter_t *sip)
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

	sip->major_version = intrin_raw_data[MAJOR_VERSION_ADDR];
	sip->minor_version = intrin_raw_data[MINOR_VERSION_ADDR];
	sip->vendor_id = (intrin_raw_data[VENDOR_ID_ADDR] << 8) | (intrin_raw_data[VENDOR_ID_ADDR + 1]);
	sip->cam_type = intrin_raw_data[CAM_TYPE_ADDR];
	sip->module_serial = intrin_raw_data[MODULE_SERIAL_ADDR_728];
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

int get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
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
	unsigned char value[4] = {0};
	float avg_temp, sensor_temp0, sensor_temp1;

	ret = vin_i2c_read_block_retry(bus, dev_addr, REG16_VAL16, reg_addr, value, 2);
	if (ret < 0) {
		vin_err("sony sensor port:%d read temperature0 reg error\n", port);
		return ret;
	}
	sensor_temp0 = *(uint16_t *)value / 16.0 - 50;
	ret = vin_i2c_read_block_retry(bus, dev_addr, REG16_VAL16, SONY_TEMP_SEN1_REG, value, 2);
	if (ret < 0) {
		vin_err("sony sensor port:%d read temperature1 reg error\n", port);
		return ret;
	}
	sensor_temp1 =  *(uint16_t *)value / 16.0 - 50;
	avg_temp = (sensor_temp0 + sensor_temp1) / 2.0;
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
		val = val | BIT(4);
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
		reg_addr = inject ? SONY_FAULT_INJECT_REG1 : SONY_FAULT_CLEAR_REG1;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(1);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_RAM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG1 : SONY_FAULT_CLEAR_REG1;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(2);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_RAM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG1 : SONY_FAULT_CLEAR_REG1;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(3);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("ram crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_1BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(3);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_2BIT_DATA_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(4);
		ret = hb_vin_i2c_write_reg16_data8(bus, dev_addr, reg_addr, val);
		vin_info("rom crc fault inject:%d, reg_addr:0x%04x, val:0x%02x\n",
				inject, reg_addr, val);
		break;
	case CAMERA_SONY_ROM_CRC_1BIT_ADDRE_ERROR:
		reg_addr = inject ? SONY_FAULT_INJECT_REG2 : SONY_FAULT_CLEAR_REG2;
		val = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		val = val | BIT(5);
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
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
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
	sub_node->diag_info.t.reg.reg_addr = SONY_FAULT_1_REG;
	sub_node->diag_info.t.reg.reg_mask = 0x02;
	sub_node->diag_info.t.reg.reg_active = 0x02;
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
	sub_node->diag_info.t.reg.reg_mask = 0x04;
	sub_node->diag_info.t.reg.reg_active = 0x04;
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
	sub_node->diag_info.t.reg.reg_mask = 0x08;
	sub_node->diag_info.t.reg.reg_active = 0x08;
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
	sub_node->diag_info.t.reg.reg_mask = 0x08;
	sub_node->diag_info.t.reg.reg_active = 0x08;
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
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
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
	sub_node->diag_info.t.reg.reg_mask = 0x20;
	sub_node->diag_info.t.reg.reg_active = 0x20;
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

SENSOR_MODULE_ECF(imx728std, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t imx728std = {
	.module = SENSOR_MNAME(imx728std),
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
