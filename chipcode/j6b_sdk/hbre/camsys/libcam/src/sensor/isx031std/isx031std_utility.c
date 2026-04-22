//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[isx031std][%s:%d]:" fmt, __func__, __LINE__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "inc/isx031std_setting.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"
#include "sensor_effect_common.h"
#include "hb_i2c.h"
#include <netinet/in.h>

#define SENSOR_REG_WIDTH    REG16_VAL16
#define SERDES_REG_WIDTH    REG16_VAL8
#define POC_REG_WIDTH       REG8_VAL8

#ifndef I2C_SMBUS_BLOCK_MAX
#define I2C_SMBUS_BLOCK_MAX 32
#endif

#define EFL_X_ADDR_031     (0x00)
#define EFL_Y_ADDR_031     (0x04)
#define COD_X_ADDR_031     (0x08)
#define COD_Y_ADDR_031     (0x12)
#define K1_ADDR_031        (0x1C)
#define K2_ADDR_031        (0x20)
#define P1_ADDR_031        (0xD0)
#define P2_ADDR_031        (0xD8)
#define K3_ADDR_031        (0x2C)
#define K4_ADDR_031        (0x30)
#define K5_ADDR_031        (0xF0)
#define K6_ADDR_031        (0xF8)

#define INTRIN_DATA_SIZE    65
#define INTRIN_DATA_SIZE_LONGHORN    256
#define STR_LEN		128
#define E2PROM_READ 1

#define CONFIG_INDEX_ALL ( \
		TEST_PATTERN | \
		TRIG_SHUTTER_SYNC | \
		TRIG_EXTERNAL | \
		FLIP | \
		MIRROR \
		)

#define CONFIG_INDEX_INIT ( \
		TEST_PATTERN | \
		FLIP | \
		MIRROR \
		)

#define CONFIG_INDEX_START ( \
		TRIG_SHUTTER_SYNC | \
		TRIG_EXTERNAL \
		)

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[HIKVISION_M24F217D4P0A2_S2R0T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SENSING_M24F190D4P0A2_S0R0T7E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.ext_trig_mfp = 0x08,
	},
	[SENSING_M24F190D4P0A2_S2R0T8E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
		.ext_trig_mfp = 0x07,
	},
	[WHETRON_M24F190D4P0A2_S2R0T8] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	/* sensor rst pin reserved */
	[HIKVISION_M24F196D4P1A1_S2T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	/* eeprom reserved*/
	[HIKVISION_M24F196D4P0A1_S2T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LCE_M24F195D4P0A1_S2R8T0E6N2] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[STARFISH_M24F196D4P0A3_S2R0T8E5] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LONGHORN_M24F200D4P0A1_S2R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BRANDY_M24F210D4P1A1_S2T8E5] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[LONGHORN_M24F201D4P2A2_S2R0T8E6] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[HIKVISION_M24F217D4P0A2_S2R0T8E5O2] = {
		.serial_addr = 0x42,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,                // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[HIRIGE_M24F190D4P0A2_S2R0T8E7] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x1a,		// sensor i2c addr
		.eeprom_addr = 0x50,		// eeprom i2c addr
		.serial_rclk_out = 1,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(HIKVISION_M24F217D4P0A2_S2R0T8E5, "0.0.1", "NULL", "NULL", &emode_data[HIKVISION_M24F217D4P0A2_S2R0T8E5]),
	SENSOR_EMADD(SENSING_M24F190D4P0A2_S0R0T7E5, "0.0.1", "NULL", "NULL", &emode_data[SENSING_M24F190D4P0A2_S0R0T7E5]),
    SENSOR_EMADD(SENSING_M24F190D4P0A2_S2R0T8E5, "0.0.1", "NULL", "NULL", &emode_data[SENSING_M24F190D4P0A2_S2R0T8E5]),
    SENSOR_EMADD(WHETRON_M24F190D4P0A2_S2R0T8, "0.0.1", "NULL", "NULL", &emode_data[WHETRON_M24F190D4P0A2_S2R0T8]),
	SENSOR_EMADD(HIKVISION_M24F196D4P1A1_S2T8E5, "0.0.1", "NULL", "NULL", &emode_data[HIKVISION_M24F196D4P1A1_S2T8E5]),
	SENSOR_EMADD(HIKVISION_M24F196D4P0A1_S2T8E5, "0.0.1", "NULL", "NULL", &emode_data[HIKVISION_M24F196D4P0A1_S2T8E5]),
	SENSOR_EMADD(LCE_M24F195D4P0A1_S2R8T0E6N2, "0.0.1", "NULL", "NULL", &emode_data[LCE_M24F195D4P0A1_S2R8T0E6N2]),
	SENSOR_EMADD(STARFISH_M24F196D4P0A3_S2R0T8E5, "0.0.1", "NULL", "NULL", &emode_data[STARFISH_M24F196D4P0A3_S2R0T8E5]),
	SENSOR_EMADD(LONGHORN_M24F200D4P0A1_S2R0T8E6, "0.0.1", "NULL", "NULL", &emode_data[LONGHORN_M24F200D4P0A1_S2R0T8E6]),
	SENSOR_EMADD(BRANDY_M24F210D4P1A1_S2T8E5, "0.0.1", "NULL", "NULL", &emode_data[BRANDY_M24F210D4P1A1_S2T8E5]),
	SENSOR_EMADD(LONGHORN_M24F201D4P2A2_S2R0T8E6, "0.0.1", "NULL", "NULL", &emode_data[LONGHORN_M24F201D4P2A2_S2R0T8E6]),
	SENSOR_EMADD(HIKVISION_M24F217D4P0A2_S2R0T8E5O2, "0.0.1", "NULL", "NULL", &emode_data[HIKVISION_M24F217D4P0A2_S2R0T8E5O2]),
	SENSOR_EMADD(HIRIGE_M24F190D4P0A2_S2R0T8E7, "0.0.1", "NULL", "NULL", &emode_data[HIRIGE_M24F190D4P0A2_S2R0T8E7]),	
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);
static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
	[B_TRIG_SHUTTER_SYNC] = sensor_config_index_trig_shutter_mode,
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,
	[B_FLIP] = sensor_config_index_filp_setting,
	[B_MIRROR] = sensor_config_index_mirror_setting
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	int32_t setting_size = 0;
	deserial_info_t *deserial_if = NULL;
	deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	maxdes_ops_t *maxops;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	deserial_module_t *deserial_ops_s = NULL;

	if (deserial_if == NULL) {
		vin_err("deserial info is null!\n");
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
	vin_info("set isx031 test pattern\n");
	setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
	        SERDES_REG_WIDTH, setting_size, isx031_stream_off_setting);
	if (ret < 0) {
		vin_err("%s set stream off failed\n", sensor_info->sensor_name);
		return ret;
    }
	usleep(40 * 1000);
	setting_size = sizeof(isx031_pattern_mode_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, isx031_pattern_mode_setting);
	if (ret < 0) {
		vin_err("sensor %s write isx031_pattern_mode_setting\n",
				sensor_info->sensor_name);
		return ret;
	}
	setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
	        SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
	if (ret < 0) {
		vin_err("%s set stream on failed\n", sensor_info->sensor_name);
		return ret;
    }
	usleep(100 * 1000);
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
	maxdes_ops_t *maxops;
	int32_t trigger_gpio;
	uint8_t ext_trig_mfp = SENSOR_EMODE_DATA_PARAM(sensor_info, ext_trig_mfp);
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
	if (ext_trig_mfp) {
		for (i = 0; i < 2; i++) {
			ser_trig_mfp = (ext_trig_mfp >> 4*i) & 0x0F;
			if (!ser_trig_mfp)
				continue;
			vin_info("get ext_trig_mfp:0x%x -> extra trig mfp:%d\n", ext_trig_mfp, ser_trig_mfp);
			ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
			if (ret < 0) {
				vin_err("serial mfp%d config fail\n", ser_trig_mfp);
				return ret;
			}
		}
	}
	setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, isx031_stream_off_setting);
	if (ret < 0) {
		vin_err("%s set trig stream off failed\n", sensor_info->sensor_name);
		return ret;
	}
	usleep(10 * 1000);
	setting_size = sizeof(isx031_trigger_shutter_mode_setting) /sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, isx031_trigger_shutter_mode_setting);
	if (ret < 0) {
		vin_err("senor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
		return ret;
	}
	setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
	if (ret < 0) {
		vin_err("%s set stream on failed\n", sensor_info->sensor_name);
		return ret;
	}
	usleep(100 * 1000);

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
	int32_t trigger_gpio;
	uint8_t ext_trig_mfp = SENSOR_EMODE_DATA_PARAM(sensor_info, ext_trig_mfp);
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
	if (ext_trig_mfp) {
		for (i = 0; i < 2; i++) {
			ser_trig_mfp = (ext_trig_mfp >> 4*i) & 0x0F;
			if (!ser_trig_mfp)
				continue;
			vin_info("get ext_trig_mfp:0x%x -> extra trig mfp:%d\n", ext_trig_mfp, ser_trig_mfp);
			ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
			if (ret < 0) {
				vin_err("serial mfp%d config fail\n", ser_trig_mfp);
				return ret;
			}
		}
	}
	setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, isx031_stream_off_setting);
	if (ret < 0) {
		vin_err("%s set trig stream off failed\n", sensor_info->sensor_name);
		return ret;
	}
	usleep(10 * 1000);
	setting_size = sizeof(isx031_trigger_external_mode_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
		SERDES_REG_WIDTH, setting_size, isx031_trigger_external_mode_setting);
	if (ret < 0) {
		vin_err("senor %s write trigger shutter mode setting error\n",
			sensor_info->sensor_name);
		return ret;
	}
	setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
	if (ret < 0) {
		vin_err("%s set stream on failed\n", sensor_info->sensor_name);
		return ret;
	}
	//hotfix: remove the 100ms delay for sensor start
	//usleep(100 * 1000);

	return ret;
}

static int32_t sensor_config_index_trig_none_mode(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	int32_t ser_trig_mfp;
	maxdes_ops_t *maxops;
	int32_t trigger_gpio;
	uint8_t ext_trig_mfp = SENSOR_EMODE_DATA_PARAM(sensor_info, ext_trig_mfp);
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

	setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
			SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
	if (ret < 0) {
		vin_err("%s set stream on failed\n", sensor_info->sensor_name);
		return ret;
	}
	usleep(100 * 1000);

	maxops = DESERIAL_MAXOPS(deserial_if);
	if (maxops == NULL) {
		vin_err("maxops is NULL\n");
		return -1;
	}

	ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
	if (ser_trig_mfp < 0) {
		vin_err("sensor_mode_parse trig pin fail\n");
		return ser_trig_mfp;
	}
	vin_info("port%d %s T%d run in none trigger mode\n",
		sensor_info->port, sensor_info->sensor_name, ser_trig_mfp);
	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_OUT_HIGH, 0U);
	if (ret < 0) {
		vin_err("serial mfp config fail\n");
		return ret;
	}
	if (ext_trig_mfp) {
		for (i = 0; i < 2; i++) {
			ser_trig_mfp = (ext_trig_mfp >> 4*i) & 0x0F;
			if (!ser_trig_mfp)
				continue;
			vin_info("get ext_trig_mfp:0x%x -> extra trig mfp:%d\n", ext_trig_mfp, ser_trig_mfp);
			ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_OUT_HIGH, 0U);
			if (ret < 0) {
				vin_err("serial mfp%d config fail\n", ser_trig_mfp);
				return ret;
			}
		}
	}
    return ret;
}

static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	uint32_t mirror;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	ret = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_addr, ISX031_REVERSE);
	if (ret < 0) {
		vin_err("sensor %s read ISX031_REVERSE error\n",
			sensor_info->sensor_name);
		return ret;
	}
	mirror = (uint32_t)ret ^ (uint32_t)0x0100;
	vin_dbg("sensor %s ISX031_REVERSE 0x%04x\n", sensor_info->sensor_name, mirror);
	ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_addr,
		ISX031_REVERSE, mirror);
	if (ret < 0) {
		vin_err("sensor %s write ISX031_REVERSE error\n",
			sensor_info->sensor_name);
		return ret;
	}
	ret = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_addr, ISX031_REVERSE_APL);
	if (ret < 0) {
		vin_err("sensor %s read ISX031_REVERSE_APL error\n",
			sensor_info->sensor_name);
		return ret;
	}
	mirror = (uint32_t)ret ^ (uint32_t)0x0100;
	vin_dbg("sensor %s ISX031_REVERSE_APL 0x%04x\n", sensor_info->sensor_name, mirror);
	ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_addr,
		ISX031_REVERSE_APL, mirror);
	if (ret < 0) {
		vin_err("sensor %s write ISX031_REVERSE_APL error\n",
			sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info)
{
	/* flip enable */
	uint32_t flip;
	int32_t ret = -1;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	ret = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_addr, ISX031_REVERSE);
	if (ret < 0) {
		vin_err("sensor %s read ISX031_REVERSE error\n",
			sensor_info->sensor_name);
		return ret;
	}
	flip = (uint32_t)ret ^ (uint32_t)0x0001;
	vin_dbg("sensor %s ISX031_REVERSE 0x%04x\n", sensor_info->sensor_name, flip);
	ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_addr,
		ISX031_REVERSE, flip);
	if (ret < 0) {
		vin_err("sensor %s write ISX031_REVERSE error\n",
			sensor_info->sensor_name);
		return ret;
	}
	ret = hb_vin_i2c_read_reg16_data16(sensor_info->bus_num,
		sensor_addr, ISX031_REVERSE_APL);
	if (ret < 0) {
		vin_err("sensor %s read ISX031_REVERSE_APL error\n",
			sensor_info->sensor_name);
		return ret;
	}
	flip = (uint32_t)ret ^ (uint32_t)0x0001;
	vin_dbg("sensor %s ISX031_REVERSE_APL 0x%04x\n", sensor_info->sensor_name, flip);
	ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_addr,
		ISX031_REVERSE_APL, flip);
	if (ret < 0) {
		vin_err("sensor %s write ISX031_REVERSE_APL error\n",
			sensor_info->sensor_name);
	}
	return ret;
}

typedef union _eepromtrans
{
	float dEeepromDouble;
	unsigned char lEeepromLong[4];
} eepromtrans_u;


static int32_t sensor_read_fcnt(sensor_info_t *sensor_info)
{
	int32_t ret = 0, fcnt = 0;
	unsigned char val[4] = {0U};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	ret = hb_vin_i2c_read_block_reg16(sensor_info->bus_num,
				sensor_info->sensor_addr, SONY_FCNT_REG_ADDR, val, 4U);
	if (ret < 0)
		return ret;

	if (DIAG_REG_IS_LITTLE_ENDIAN(DIAG_REG_TYPE_LITTLE_ENDIAN(VALUE_TYPE, REG16_VAL16))) {
		// fcnt = (val[3] << 24 | val[2] << 16 | val[1] << 8 | val[0]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		fcnt = *(uint32_t *)val;
	} else {
		// fcnt = (val[0] << 8 | val[1]) << 16 | (val[2] << 8 | val[3]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		fcnt = ntohl(*(uint32_t *)val);
	}
	return fcnt;
}


static int32_t sensor_mode_config_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, i, vc;
	int32_t setting_size = 0;
	uint32_t val = 0;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t isx031_vc_data[ARRAY_SIZE(isx031_vc_setting)];

	if (deserial_if == NULL) {
		vin_err("deserial info is null!\n");
		return -1;
	}
	if (sensor_info->extra_mode == LONGHORN_M24F201D4P2A2_S2R0T8E6) {
		val = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, isx031_mode_sel_setting[0]);
		if (val != isx031_mode_sel_setting[1]) {
			setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, isx031_stream_off_setting);
			if (ret < 0) {
				vin_err("%s set stream off failed\n", sensor_info->sensor_name);
				return ret;
			}
			usleep(40 * 1000);
			setting_size = sizeof(isx031_mode_sel_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
					SERDES_REG_WIDTH, setting_size, isx031_mode_sel_setting);
			if (ret < 0) {
				vin_err("sensor %s write isx031_mode_sel_setting\n",
						sensor_info->sensor_name);
				return ret;
			}
			setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
			if (ret < 0) {
				vin_err("%s set stream on failed\n", sensor_info->sensor_name);
				return ret;
			}
			usleep(100 * 1000);
		}
	}

	if ( deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		vc = DES_LINK_MAP_VC(deserial_if->link_map, sensor_info->deserial_port);
		val = hb_vin_i2c_read_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, isx031_vc_setting[2]);
		if (vc != -1 && val != vc) {
			memcpy(isx031_vc_data, isx031_vc_setting, sizeof(isx031_vc_data));
			isx031_vc_data[3] = vc;
			setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, isx031_stream_off_setting);
			if (ret < 0) {
				vin_err("%s set stream off failed\n", sensor_info->sensor_name);
				return ret;
			}
			usleep(40 * 1000);
			setting_size = sizeof(isx031_vc_data) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
					SERDES_REG_WIDTH, setting_size, isx031_vc_data);
			if (ret < 0) {
				vin_err("sensor %s write isx031_vc_setting\n",
						sensor_info->sensor_name);
				return ret;
			}
			setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
			ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				SERDES_REG_WIDTH, setting_size, isx031_stream_on_setting);
			if (ret < 0) {
				vin_err("%s set stream on failed\n", sensor_info->sensor_name);
				return ret;
			}
			usleep(100 * 1000);
			vin_info("sensor%d %s link%d set vc %d\n", sensor_info->port, sensor_info->sensor_name, sensor_info->deserial_port, vc);
		}
		//fix the frame number to zero for tunnel report seq fatal
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, sensor_info->sensor_addr,
			SONY_MIPI_FRMNUM_MAX, 0x0);
	}

	// sensor fps set
	if (sensor_info->fps != 30) {
		usleep(100 * 1000);
		uint16_t vmax_offset = (ISX031_DEF_VMAX * 30 / sensor_info->fps) - ISX031_DEF_VMAX;
		vmax_offset = ((vmax_offset >> 8) & 0xff) | ((vmax_offset << 8) & 0xff00);  // LSB
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
					sensor_info->sensor_addr, ISX031_VMAX_OFFSET, vmax_offset);
		if (ret < 0) {
			vin_err("sensor set vmax_offset err!\r\n");
			return ret;
		}
		ret = hb_vin_i2c_write_reg16_data16(sensor_info->bus_num, \
					sensor_info->sensor_addr, ISX031_VMAX, ISX031_DEF_VMAX);
		if (ret < 0) {
			vin_err("sensor set vmax err!\r\n");
			return ret;
		}
	}
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_INIT, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do init fail!!!\n");
		return ret;
	}

	return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	int setting_size, i;
	deserial_info_t *deserial_if = NULL;

	deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	if (deserial_if == NULL) {
		vin_err("no deserial here\n");
		return -1;
	}
	if (!strcmp(deserial_if->deserial_name, "max96712") ||
		!strcmp(deserial_if->deserial_name, "max96724")) {
		setting_size = sizeof(max96712_stream_off_setting) / sizeof(uint32_t) / 2;
		for (i = 0; i < setting_size; ++i) {
			ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num,
				deserial_if->deserial_addr, max96712_stream_off_setting[2 * i],
				(uint8_t)(max96712_stream_off_setting[2 * i + 1] & 0xFF));
			if (ret < 0) {
				vin_err("%s stream off failed\n", deserial_if->deserial_name);
				return ret;
			}
		}
	} else if (!strcmp(deserial_if->deserial_name, "max9296")) {
		setting_size = sizeof(max9296_stream_off_setting) / sizeof(uint32_t) / 2;
		for (i = 0; i < setting_size; ++i) {
			ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num,
				deserial_if->deserial_addr, max9296_stream_off_setting[2 * i],
				(uint8_t)(max9296_stream_off_setting[2 * i + 1] & 0xFF));
			if (ret < 0) {
				vin_err("%s stream off failed\n", deserial_if->deserial_name);
				return ret;
			}
		}
	} else {
		setting_size = sizeof(isx031_stream_off_setting) / sizeof(uint32_t) / 2;
		vin_info("%s sensor_stop setting_size %d\n",
		sensor_info->sensor_name, setting_size);
		for (i = 0; i < setting_size; i++) {
			ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
				sensor_info->sensor_addr, isx031_stream_off_setting[i * 2],
				isx031_stream_off_setting[i * 2 + 1]);
			if (ret < 0) {
				vin_err("%s stream off failed\n", sensor_info->sensor_name);
				return ret;
			}
		}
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

	if (sensor_info->extra_mode == LONGHORN_M24F201D4P2A2_S2R0T8E6) {
		int32_t setting_size = sizeof(fault_notification_mode_setting_LONGHORN) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				REG16_VAL8, setting_size, fault_notification_mode_setting_LONGHORN);
		if (ret < 0) {
			vin_err("sen_errb %d %s fault_notification_mode_setting write error\n",
				sensor_info->port, sensor_info->sensor_name);
			return ret;
		}
	} else {
		int32_t setting_size = sizeof(fault_notification_mode_setting) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->sensor_addr,
				REG16_VAL8, setting_size, fault_notification_mode_setting);
		if (ret < 0) {
			vin_err("sen_errb %d %s fault_notification_mode_setting write error\n",
				sensor_info->port, sensor_info->sensor_name);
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

	if ((deserial_if != NULL) && ((deserial_if->deserial_attr & DES_ATTR_MCU_INIT_ENABLE) != 0U)) {
		fcnt = sensor_read_fcnt(sensor_info);
		if (fcnt > 0) {
			vin_info("[port%d] %s get frame count cnt = %d  under mcu quick launch\n",
				sensor_info->port, sensor_info->sensor_name, fcnt);
			return RET_OK;
		} else if (fcnt < 0) {
			vin_info("[port%d] %s get frame count cnt = %d < 0 under mcu quick launch\n",
				sensor_info->port, sensor_info->sensor_name, fcnt);
			return fcnt;
		} else {
			vin_dbg("[port%d] %s get frame count cnt(%d) ==  0 under mcu quick launch\n",
				sensor_info->port, sensor_info->sensor_name, fcnt);
		}
	}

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
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	uint32_t bus = sensor_info->bus_num;

	pdata = isx031_stream_off_setting;
	setting_size = sizeof(isx031_stream_off_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("write %s register stream off error\n", sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	int setting_size, i;
	deserial_info_t *deserial_if = NULL;

	deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	if (deserial_if == NULL) {
		vin_err("no deserial here\n");
		return -1;
	}
	if (!strcmp(deserial_if->deserial_name, "max96712") ||
		!strcmp(deserial_if->deserial_name, "max96724")) {
		setting_size = sizeof(max96712_stream_on_setting) / sizeof(uint32_t) / 2;
		for (int i = 0; i < setting_size; ++i) {
			ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num,
				deserial_if->deserial_addr, max96712_stream_on_setting[2 * i],
				(uint8_t)(max96712_stream_on_setting[2 * i + 1] & 0xFF));
			if (ret < 0) {
				vin_err("%s strema on failed\n", deserial_if->deserial_name);
				return ret;
			}
		}
	} else if (!strcmp(deserial_if->deserial_name, "max9296")) {
		setting_size = sizeof(max9296_stream_on_setting) / sizeof(uint32_t) / 2;
		for (i = 0; i < setting_size; ++i) {
			ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num,
				deserial_if->deserial_addr, max9296_stream_on_setting[2 * i],
				(uint8_t)(max9296_stream_on_setting[2 * i + 1] & 0xFF));
			if (ret < 0) {
				vin_err("%s stream on failed\n", deserial_if->deserial_name);
				return ret;
			}
		}
	} else {
		setting_size = sizeof(isx031_stream_on_setting) / sizeof(uint32_t) / 2;
		for (i = 0; i < setting_size; i++) {
			ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
				sensor_info->sensor_addr, isx031_stream_on_setting[i * 2],
				isx031_stream_on_setting[i * 2 + 1]);
			if (ret < 0) {
				vin_err("%s : stream on failed\n", sensor_info->sensor_name);
			}
		}
	}
	return ret;
}

static float float_trans_from_char(uint8_t *raw_data, uint8_t base)
{
	eepromtrans_u temp;

	memset(temp.lEeepromLong, 0, sizeof(float));
	memcpy(temp.lEeepromLong, raw_data + base, sizeof(float));

	return temp.dEeepromDouble;
}

static int float_trans_to_char(uint8_t *trans_data, float raw_data, uint8_t base)
{
	eepromtrans_u temp;

	temp.dEeepromDouble = raw_data;
	memcpy(trans_data + base, temp.lEeepromLong, sizeof(float));

	return 0;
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

static int flash_size_set(sensor_info_t *sensor_info)
{
	int ret = 0;
	uint8_t reg_addr[4] = {};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t buf_size = 0;

	// Register Access request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_warn("%s : Register Access request ret %d\n",
			sensor_info->sensor_name, ret);
	}

	// FLASH_SIZE
	reg_addr[0] = 0x8a;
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
		vin_err("%s : Serial NOR FLash size set to 0x%x failed\n",
			sensor_info->sensor_name, buf[2] << 16 | buf[1] << 8 | buf[0]);
	}
	return ret;
}

/* Z-ONE */
static int flash_read_offset_len(sensor_info_t *sensor_info, uint32_t flash_offset, uint8_t addr,
	uint8_t* data, uint32_t bytes)
{
	int ret = 0;
	uint8_t reg_addr[4] = {0};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0};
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
	(void)usleep(3 * 1000);
	// Serial NOR Flash all read request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access request failed\n",
			sensor_info->sensor_name);
	}
	(void)usleep(3 * 1000);
	// Serial NOR Flash Read Subcommand
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x01;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = (flash_offset >> 24) & 0xff;
	buf[1] = (flash_offset >> 16) & 0xff;
	buf[2] = (flash_offset >>  8) & 0xff;
	buf[3] = (flash_offset >>  0) & 0xff;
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
	usleep(10 * 1000);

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
	(void)usleep(3 * 1000);
	// Switch to Regsiter Access Mode.
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_err("%s : Register Access Mode Request failed\n",
			sensor_info->sensor_name);
	}
	(void)usleep(3 * 1000);
	return ret;
}

static int flash_read(sensor_info_t *sensor_info, uint8_t addr,
	uint8_t* data, uint32_t bytes)
{
	int ret = 0;
	uint8_t reg_addr[4] = {0};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0};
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
	buf[1] = 0x08;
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

static int32_t flash_write(sensor_info_t *sensor_info, uint32_t addr,
	uint8_t *data, uint32_t bytes)
{
	int32_t ret = 0;
	uint8_t reg_addr[4] = {};
	uint8_t reg_size = 0;
	uint8_t buf[I2C_SMBUS_BLOCK_MAX] = {0};
	uint8_t buf_size = 0;
	uint8_t offset = 0;

	ret = flash_size_set(sensor_info);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash size set failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000);

	// Serial NOR Flash access unlock request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0xF4);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access unlock request failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000);

	// Serial NOR Flash all read request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0xF7);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access request failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000);

	// Serial NOR Flash Erase Subcommand
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x03;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x00;
	buf[1] = 0x08;
	buf[2] = 0x00;
	buf[3] = 0x00;
	// Execution of a subcommand
	buf[4] = 0x5a;
	buf_size = 5;

	// Serial NOR Flash sector erase request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
		reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash erase request failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000 * 1000);

	// Buffer read request (Host -> Sensor)
	while (bytes > 0) {
		memset(buf, 0, I2C_SMBUS_BLOCK_MAX);
		reg_size = 2;
		memset(reg_addr, 0, reg_size);
		reg_addr[0] = 0x00;
		reg_addr[1] = addr + offset;

		if (bytes > I2C_SMBUS_BLOCK_MAX - reg_size) {
			buf_size = I2C_SMBUS_BLOCK_MAX - reg_size;
			memcpy(buf, data + offset, buf_size);
			ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
				reg_addr, reg_size, buf, buf_size);
			if (ret < 0) {
				vin_err("%s : write reg_addr 0x%x for %d bytes failed\n",
					sensor_info->sensor_name, addr, buf_size);
			}
		} else {
			buf_size = bytes;
			memcpy(buf, data + offset, buf_size);
			ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
				reg_addr, reg_size, buf, buf_size);
			if (ret < 0) {
				vin_err("%s : write reg_addr 0x%x for %d bytes failed\n",
					sensor_info->sensor_name, addr, buf_size);
			}
		}
		offset += buf_size;
		bytes -= buf_size;
	}
	usleep(1000);

	// Serial NOR Flash Write Subcommand
	reg_addr[0] = 0x80;
	reg_addr[1] = 0x00;
	reg_addr[2] = 0x02;
	reg_size = 3;

	// Address settings of the Serial NOR Flash Device
	buf[0] = 0x00;
	buf[1] = 0x08;
	buf[2] = 0x00;
	buf[3] = 0x00;
	// Execution of a subcommand
	buf[4] = 0x5a;
	buf_size = 5;

	// Serial NOR Flash sector write request (Host -> Sensor)
	ret = flash_i2c_write_retry(sensor_info->bus_num, sensor_info->sensor_addr,
		reg_addr, reg_size, buf, buf_size);
	if (ret < 0) {
		vin_err("%s : sSerial NOR FLash write request failed\n",
			sensor_info->sensor_name);
	}
	usleep(100000);

	// Serial NOR Flash all write (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0xFF);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash All Write failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000);

	// Serial NOR Flash access lock request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num,
		sensor_info->sensor_addr, 0xFFFF, 0xF5);
	if (ret < 0) {
		vin_err("%s : Serial NOR FLash Access lock request failed\n",
			sensor_info->sensor_name);
	}
	usleep(1000);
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

#if 0
// for debug
void data_trans(uint8_t *raw_data, uint8_t size)
{
	uint64_t data;

	float intrinsic_val[9][8] = {
		{433.965759, 433.792175, 961.870239, 718.525574, 0.184173, -0.040078, 0.012576, -0.002737},
		{435.231445, 434.846069, 954.734192, 718.173096, 0.179404, -0.031997, 0.008313, -0.001971},
		{441.790314, 441.508453, 959.902954, 718.690857, 0.224429, -0.064115, 0.010673, -0.001307},
		{436.090973, 435.730499, 970.060242, 718.738525, 0.182133, -0.038199, 0.011377, -0.002514},
		{434.681976, 434.515808, 971.333008, 713.064148, 0.181375, -0.036394, 0.010672, -0.002420},
		{440.628845, 440.290710, 960.465759, 723.735596, 0.22079, -0.058774, 0.006814, -0.000351},
		{442.504578, 442.167877, 950.125061, 725.225403, 0.225708, -0.065291, 0.011578, -0.001479},
		{439.687469, 439.457977, 952.696716, 719.186035, 0.222076, -0.060151, 0.008003, -0.000678},
		{442.774628, 442.333954, 962.581482, 723.569214, 0.223152, -0.063500, 0.010194, -0.001171},
	};
	int base_addr[8] = {EFL_X_ADDR_031, EFL_Y_ADDR_031, COD_X_ADDR_031, COD_Y_ADDR_031,
		K1_ADDR_031, K2_ADDR_031, K3_ADDR_031, K4_ADDR_031};

	for (int i = 0; i < 1; ++i) {
		memset(raw_data, 0, size);
		for (int j = 0; j < 8; ++j) {
			float_trans_to_char(raw_data,
				intrinsic_val[i][j], base_addr[j]);
			vin_info("raw_data[%d]=0x%x, 0x%x, 0x%x, 0x%x\n",
				base_addr[j], raw_data[base_addr[j]], raw_data[base_addr[j]+1],
				raw_data[base_addr[j]+2], raw_data[base_addr[j]+3]);
		}
		// for (int k = 0; k < sizeof(raw_data); ++k) {
		// 	vin_info("0x%x\t", raw_data[k]);
		// }
		vin_info("\nend of the %dth group data\n\n", i);
	}
}
#endif

static double double_trans_from_char(uint8_t *raw_data, uint8_t base)
{
	eepromtrans_d temp;

	memset(temp.lEeepromLong, 0, sizeof(double));
	memcpy(temp.lEeepromLong, raw_data + base, sizeof(double));

	return temp.dEeepromDouble;
}

int32_t sensor_intrinsic_params_from_flash_addr0(sensor_info_t *si,
			sensor_intrinsic_parameter_t *sip)
{
	int ret = RET_OK;
	uint8_t intrin_raw_data[INTRIN_DATA_SIZE] = {0};

	ret = flash_read(si, EFL_X_ADDR_031, intrin_raw_data,
		sizeof(intrin_raw_data));
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
	}

	sip->focal_u = float_trans_from_char(intrin_raw_data, EFL_X_ADDR_031);
	sip->focal_v = float_trans_from_char(intrin_raw_data, EFL_Y_ADDR_031);
	sip->center_u = float_trans_from_char(intrin_raw_data, COD_X_ADDR_031);
	sip->center_v = float_trans_from_char(intrin_raw_data, COD_Y_ADDR_031);
	sip->k1 = float_trans_from_char(intrin_raw_data, K1_ADDR_031);
	sip->k2 = float_trans_from_char(intrin_raw_data, K2_ADDR_031);
	sip->k3 = float_trans_from_char(intrin_raw_data, K3_ADDR_031);
	sip->k4 = float_trans_from_char(intrin_raw_data, K4_ADDR_031);

	vin_info("focal_u:%0.12f focal_v:%0.12f center_u:%0.12f center_v:%0.12f\n",
			sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
	vin_info("k1:%0.12f k2:%0.12f k3:%0.12f K4:%0.12f\n",
			sip->k1, sip->k2, sip->k3, sip->k4);

// Register Access request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
		si->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_err("%s : Register Access request failed\n",
			si->sensor_name);
	}
	return RET_OK;
}

int32_t sensor_intrinsic_params_from_flash_addr0_longhorn(sensor_info_t *si,
			sensor_intrinsic_parameter_t *sip )
{
	int ret = RET_OK;
	uint8_t intrin_raw_data[INTRIN_DATA_SIZE_LONGHORN] = {0};

	ret = flash_read_offset_len(si, 0x0C0000, 0, intrin_raw_data, sizeof(intrin_raw_data));
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
	}

	sip->major_version = intrin_raw_data[MAJOR_VERSION_ADDR];
	sip->minor_version = intrin_raw_data[MINOR_VERSION_ADDR];
	sip->vendor_id = (intrin_raw_data[VENDOR_ID_ADDR] << 8) | (intrin_raw_data[VENDOR_ID_ADDR + 1]);
	sip->cam_type = intrin_raw_data[CAM_TYPE_ADDR];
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

	// Register Access request (Host -> Sensor)
	ret = hb_vin_i2c_write_reg16_data8(si->bus_num,
		si->sensor_addr, 0xFFFF, 0x00);
	if (ret < 0) {
		vin_err("%s : Register Access request failed\n",
			si->sensor_name);
	}

	return RET_OK;
}


int32_t sensor_intrinsic_params_from_flash_addr1(sensor_info_t *si,
			sensor_intrinsic_parameter_t *sip)
{
	int ret = RET_OK;
	uint8_t intrin_raw_data[INTRIN_DATA_SIZE] = {0};

	ret = flash_read_offset_len(si, 0x0C0000, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}
	vin_dbg("port:%d offset 0x1A = 0x%02X\n", si->port, intrin_raw_data[0x1A]);
	vin_dbg("cam[%d] new layout offset 0x0C0000\n", si->port);
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));

	/* block 0 */
	ret = flash_read_offset_len(si, 0x0C0000, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}

	sip->major_version = intrin_raw_data[0];
	sip->minor_version = intrin_raw_data[1];
	sip->vendor_id     = intrin_raw_data[4] | intrin_raw_data[5];
	for (int i = 0; i <= 8; i++) {
		sip->serial_num[i] = intrin_raw_data[i + 7];
	}

	vin_info("port %d camera serial number: %s\n", si->port, sip->serial_num);
	sip->cam_type = intrin_raw_data[16];
	sip->image_height  = intrin_raw_data[28] * 100  + intrin_raw_data[29];
	sip->image_width   = intrin_raw_data[30] * 100  + intrin_raw_data[31];
	sip->hfov = double_trans_from_char(&intrin_raw_data[32], 0);

	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	/* block 1 */
	ret = flash_read_offset_len(si, 0x0C0040, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}
	sip->focal_u  = double_trans_from_char(&intrin_raw_data[0 + 8 * 0], 0);
	sip->focal_v  = double_trans_from_char(&intrin_raw_data[0 + 8 * 1], 0);
	sip->center_u = double_trans_from_char(&intrin_raw_data[0 + 8 * 2], 0);
	sip->center_v = double_trans_from_char(&intrin_raw_data[0 + 8 * 3], 0);

	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	/* block 1 */
	ret = flash_read_offset_len(si, 0x0C00C0, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}
	sip->k1 = double_trans_from_char(&intrin_raw_data[0 + 8 * 0], 0);
	sip->k2 = double_trans_from_char(&intrin_raw_data[0 + 8 * 1], 0);
	sip->p1 = double_trans_from_char(&intrin_raw_data[0 + 8 * 2], 0);
	sip->p2 = double_trans_from_char(&intrin_raw_data[0 + 8 * 3], 0);
	sip->k3 = double_trans_from_char(&intrin_raw_data[0 + 8 * 4], 0);
	sip->k4 = double_trans_from_char(&intrin_raw_data[0 + 8 * 5], 0);
	sip->k5 = double_trans_from_char(&intrin_raw_data[0 + 8 * 6], 0);
	sip->k6 = double_trans_from_char(&intrin_raw_data[0 + 8 * 7], 0);

	return RET_OK;
ret_clear:
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	return RET_OK;
}

int32_t sensor_intrinsic_params_from_flash_addr3(sensor_info_t *si,
			sensor_intrinsic_parameter_t *sip)
{
	int ret = RET_OK;
	uint8_t intrin_raw_data[INTRIN_DATA_SIZE] = {0};

	ret = flash_read_offset_len(si, 0x0C8000, 0, intrin_raw_data, 16);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		return ret;
	}
	vin_dbg("port:%d offset 0x0C8000[0x00] = 0x%02X\n", si->port, intrin_raw_data[0x00]);
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));

	/* block 0 */
	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	ret = flash_read_offset_len(si, 0x0C8000, 0, intrin_raw_data, 16);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		return ret;
	}
	sip->cam_type = intrin_raw_data[0x9];
	sip->vendor_id = intrin_raw_data[0x1];
	sip->module_id = intrin_raw_data[0x0];
	/* no serial id, fill as ids */
	sip->module_serial = (intrin_raw_data[0x5] << 24) | (intrin_raw_data[0x6] << 16) |
				(intrin_raw_data[0x7] << 8) | (intrin_raw_data[0x8]);
	sip->crc32_1 = (intrin_raw_data[0xA] << 8) | (intrin_raw_data[0xB]);

	/* block 1 */
	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	ret = flash_read_offset_len(si, 0x0C9000, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}

	sip->major_version = intrin_raw_data[0x2C];
	sip->minor_version = intrin_raw_data[0x2D] | intrin_raw_data[0x2E];
	for (int i = 0; i <= 32; i++) {
		sip->serial_num[i] = intrin_raw_data[i + 0xC];
	}

	vin_info("port %d camera serial number: %s\n", si->port, sip->serial_num);
	sip->image_height  = intrin_raw_data[0xA] * 100  + intrin_raw_data[0xB];
	sip->image_width   = intrin_raw_data[0x8] * 100  + intrin_raw_data[0x9];
	sip->hfov = float_trans_from_char(&intrin_raw_data[0x0], 0);
	sip->year = 2000 + intrin_raw_data[0x30];
	sip->month = intrin_raw_data[0x31];
	sip->day = intrin_raw_data[0x32];

	/* block 2 */
	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	ret = flash_read_offset_len(si, 0x0CA000, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}
	sip->pp_x  = double_trans_from_char(&intrin_raw_data[0 + 8 * 2], 0);
	sip->pp_y  = double_trans_from_char(&intrin_raw_data[0 + 8 * 3], 0);
	sip->cam_skew = double_trans_from_char(&intrin_raw_data[0 + 8 * 4], 0);
	sip->focal_u  = double_trans_from_char(&intrin_raw_data[0 + 8 * 5], 0);
	sip->focal_v  = double_trans_from_char(&intrin_raw_data[0 + 8 * 6], 0);
	sip->center_u = double_trans_from_char(&intrin_raw_data[0 + 8 * 0], 0);
	sip->center_v = double_trans_from_char(&intrin_raw_data[0 + 8 * 1], 0);
	sip->k1 = double_trans_from_char(&intrin_raw_data[0 + 8 * 7], 0);

	memset(intrin_raw_data, 0, sizeof(intrin_raw_data));
	ret = flash_read_offset_len(si, 0x0CA040, 0, intrin_raw_data, INTRIN_DATA_SIZE-1);
	if (ret < 0) {
		vin_err("%s : flash_read failed\n", si->sensor_name);
		goto ret_clear;
	}
	sip->k2 = double_trans_from_char(&intrin_raw_data[0 + 8 * 0], 0);
	sip->k3 = double_trans_from_char(&intrin_raw_data[0 + 8 * 1], 0);
	sip->k4 = double_trans_from_char(&intrin_raw_data[0 + 8 * 1], 0);
	sip->p1 = double_trans_from_char(&intrin_raw_data[0 + 8 * 5], 0);
	sip->p2 = double_trans_from_char(&intrin_raw_data[0 + 8 * 6], 0);
	sip->crc_group1 = (intrin_raw_data[0x38] << 8) | (intrin_raw_data[0x39]);

	return RET_OK;
ret_clear:
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	return ret;
}

static int get_intrinsic_params_from_flash(sensor_info_t *si,
		sensor_intrinsic_parameter_t *sip)
{
	uint64_t data;
	int ret = RET_OK;
	int32_t address_width;

	if (!sip || !si) {
		vin_err("input sip|si is null!\n");
		return -RET_ERROR;
	}
	address_width = vin_sensor_emode_parse(si, 'A');
	if (address_width < 0) {
		vin_err("sensor_mode_parse e2prom address width fail\n");
		return -1;
	}

	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	switch(address_width) {
		case FLASH_ADDR:
			if (si->extra_mode == LONGHORN_M24F201D4P2A2_S2R0T8E6) {
				ret = sensor_intrinsic_params_from_flash_addr0_longhorn(si, sip);
			} else {
				ret = sensor_intrinsic_params_from_flash_addr0(si, sip);
			}
		break;
		case FLASH_ADDR1:
			ret = sensor_intrinsic_params_from_flash_addr1(si, sip);
		break;
		case FLASH_ADDR3:
			ret = sensor_intrinsic_params_from_flash_addr3(si, sip);
		break;
		default:
			return -1;
		break;
	}
	return RET_OK;
}

static int32_t hb_e2prom_read_img_info(int32_t i2c_num, int32_t base_addr, int32_t reg_width,
				uint8_t eeprom_i2c_addr, uint64_t *data)
{
	int32_t val, ret = 0;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width,
			base_addr);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr, val);
		return -RET_ERROR;
	}
	val &= 0xff;
	ret = val;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width,
			base_addr + 1);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr + 1, val);
		return -RET_ERROR;
	}
	ret *= 100;
	ret += val;

	*data = ret;

	return RET_OK;
}

static int32_t hb_e2prom_read_double(int32_t i2c_num, int32_t base_addr, int32_t reg_width,
				uint8_t eeprom_i2c_addr, double *data)
{
	int32_t i, val;
	uint64_t ret = 0;
	int32_t temp = 7;

	for (i = temp; i >= 0; i --) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		val &= 0xff;
		ret <<= 8;
		ret |= val;
	}
	if (base_addr == FOV_ADDR_2) {
		*data = *((float*)&ret);
	} else {
		*data = *((double*)&ret);
	}
	return RET_OK;
}

static int32_t hb_e2prom_read_data(int32_t i2c_num, int32_t byte_num, int32_t reg_width,
				int32_t base_addr, uint8_t eeprom_i2c_addr, uint64_t *data)
{
	int32_t i, val;
	uint64_t ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, reg_width,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		val &= 0xff;
		ret <<= 8;
		ret |= val;
	}
	*data = ret;
	return RET_OK;
}

static int32_t hb_e2prom_read_array(int32_t i2c_num, int32_t byte_num, int32_t reg_width,
				int32_t base_addr, uint8_t eeprom_i2c_addr, uint8_t *data)
{
	int32_t i, val, ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG8_VAL8,
				base_addr + i);
		if (val < 0) {
			vin_err("i2c read fail i2c%d addr:0x%x ret:%d.\n", i2c_num,
					base_addr + i, val);
			return -RET_ERROR;
		}
		data[i] = val;
	}
	return RET_OK;
}

static int32_t get_intrinsic_params_from_e2prom(sensor_info_t *si,
	sensor_intrinsic_parameter_t *sip) {
	int32_t address_width;
	int32_t ret = RET_OK;
	uint64_t data;
	int32_t i2c_num = si->bus_num;
	uint8_t e2prom_i2c_addr = DEFAULT_EEPROM_I2C_ADDR;

	if (si->eeprom_addr) {
		e2prom_i2c_addr = si->eeprom_addr;
	} else {
		vin_info("%s not config eeprom map addr", si->sensor_name);
		return -1;
	}
	vin_info("%s e2prom_i2c_addr = 0x%x i2c:%d\n", si->sensor_name, e2prom_i2c_addr, i2c_num);

	address_width = vin_sensor_emode_parse(si, 'A');
	if (address_width < 0) {
		vin_err("sensor_mode_parse e2prom address width fail\n");
		return -1;
	}
	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));

	if ((si->extra_mode == HIKVISION_M24F196D4P1A1_S2T8E5) ||
		(si->extra_mode == BRANDY_M24F210D4P1A1_S2T8E5)) {
		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_WIDTH_ADDR_2, address_width, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_width = (uint16_t)data;

		if ((ret = hb_e2prom_read_img_info(i2c_num, IMG_HEIGHT_ADDR_2, address_width, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->image_height = (uint16_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, address_width, MAJOR_VERSION_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->major_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, address_width, MINOR_VERSION_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->minor_version = (uint8_t)data;

		if ((ret = hb_e2prom_read_array(i2c_num, 32, MODULE_SERIAL_ADDR_2, address_width,
				e2prom_i2c_addr, sip->serial_num)) < 0)
			return ret;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, address_width, VENDOR_ID_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		sip->vendor_id = (uint8_t)data;

		if ((ret = hb_e2prom_read_data(i2c_num, 1, address_width, CAM_TYPE_ADDR_2, e2prom_i2c_addr, &data)) < 0)
			return ret;
		if (data == 2) {
			sip->cam_type = 0;
		} else {
			sip->cam_type = (uint8_t)data;
		}

		if ((ret = hb_e2prom_read_double(i2c_num, COD_X_ADDR_2, address_width, e2prom_i2c_addr, &sip->center_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, COD_Y_ADDR_2, address_width, e2prom_i2c_addr, &sip->center_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_X_ADDR_2, address_width, e2prom_i2c_addr, &sip->focal_u)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, EFL_Y_ADDR_2, address_width, e2prom_i2c_addr, &sip->focal_v)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, FOV_ADDR_2, address_width, e2prom_i2c_addr, &sip->hfov)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K1_ADDR_2, address_width, e2prom_i2c_addr, &sip->k1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K2_ADDR_2, address_width, e2prom_i2c_addr, &sip->k2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P1_ADDR_2, address_width, e2prom_i2c_addr, &sip->p1)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, P2_ADDR_2, address_width, e2prom_i2c_addr, &sip->p2)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K3_ADDR_2, address_width, e2prom_i2c_addr, &sip->k3)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K4_ADDR_2, address_width, e2prom_i2c_addr, &sip->k4)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K5_ADDR_2, address_width, e2prom_i2c_addr, &sip->k5)) < 0)
			return ret;
		if ((ret = hb_e2prom_read_double(i2c_num, K6_ADDR_2, address_width, e2prom_i2c_addr, &sip->k6)) < 0)
			return ret;
	}
	return RET_OK;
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

	params_use = vin_sensor_emode_parse(si, 'P');
	if (params_use < 0) {
		vin_err("sensor_mode_parse params use fail\n");
		return -1;
	}

	switch(params_use) {
		case FLASH_READ:
		case FLASH_ADDR:
			ret = get_intrinsic_params_from_flash(si, sip);
		break;
		case E2PROM_READ:
			ret = get_intrinsic_params_from_e2prom(si, sip);
		break;
		default:
			return -1;
		break;
	}

	vin_info("img_h:%d img_w:%d type:0x%x vendor:0x%x module_serial:0x%x\n",
			sip->image_height, sip->image_width, sip->cam_type, sip->vendor_id, sip->module_serial);
	vin_info("focal_u:%0.12lf focal_v:%0.12lf center_u:%0.12lf center_v:%0.12lf\n",
			sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
	vin_info("fov:%0.12lf k1:%0.12lf k2:%0.12lf p1:%0.12lf p2:%0.12lf\n",
			sip->hfov, sip->k1, sip->k2, sip->p1, sip->p2);
	vin_info("k3:%0.12lf k4:%0.12lf k5:%0.12lf k6:%0.12lf, crc_group1:%d\n",
			sip->k3, sip->k4, sip->k5, sip->k6, sip->crc_group1);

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

SENSOR_MODULE_ECF(isx031std, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t isx031std = {
	.module = SENSOR_MNAME(isx031std),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.get_sns_params = get_sns_info,
#ifdef CAM_DIAG
	.diag_nodes_init = sensor_diag_nodes_init,
#endif
};
