/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[ovx1fstd]:" fmt

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <string.h>
#include <math.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "inc/ovx1fstd_setting.h"
#include "sensor_effect_common.h"
#include "inc/ov_common_setting.h"

#include "cam_common.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"

#define TUNING_LUT
#define VERSION_SENSING     "1.0.0"
#define VERSION_OF_ovx1f    "2.1.0"

#define FPS_HTS
#define BUF_LEN  128
#define X3C_PCLK 	 90008100
#define DEFAULT_SENSOR_ADDR		(0x10)
#define DEFAULT_SERIAL_ADDR		(0x40)
#define DEFAULT_DESERIAL_ADDR	(0x29)

#define EEPROM_I2C_ADDR_ALIAS_ID        (0x51)
#define FRAME_SKIP_COUNT    1u
#define ALIGN_4(num)	(((uint32_t)(num) + 0x03U) & (0xFFFFFFFcU))

typedef int32_t (*SENSOR_CONFIG_FUNC)(sensor_info_t *sensor_info);

#define CONFIG_INDEX_ALL ( \
	AE_DISABLE | \
	AWB_DISABLE | \
	TEST_PATTERN | \
	FLIP | \
	MIRROR | \
	TRIG_STANDARD | \
	TRIG_SHUTTER_SYNC \
)

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[OFILM_M24F195D4_S4I1] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x36,		// sensor i2c addr
		.eeprom_addr = 0xFF,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[SCT21_M24F195D4_S4I1] = {
		.serial_addr = 0x40,		// serial i2c addr
		.sensor_addr = 0x30,		// sensor i2c addr
		.eeprom_addr = 0xFF,		// eeprom i2c addr
		.serial_rclk_out = 0,		// 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,          // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(OFILM_M24F195D4_S4I1, "0.0.1", "NULL", "NULL", &emode_data[OFILM_M24F195D4_S4I1]),
	SENSOR_EMADD(SCT21_M24F195D4_S4I1, "0.0.1", "NULL", "NULL", &emode_data[SCT21_M24F195D4_S4I1]),
	SENSOR_EMEND()
};

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);
static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info);

#define CONFIG_INDEX_START ( \
		TRIG_EXTERNAL  \
		)

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_TRIG_EXTERNAL] = sensor_config_index_trig_external_mode,
};

typedef struct fcnt_tv_s {
	struct timeval tv;
	uint32_t fcnt;
} fcnt_tv_t;

typedef struct fcnt_check_s {
	fcnt_tv_t fcnt_tv;
	int32_t running;
} fcnt_check_t;

typedef union diag_mask {
	uint32_t value;
	struct {
		uint32_t sensor_group_hold_off:1;
		uint32_t sensor_temperature:1;
		uint32_t sensor_test_pattern:1;
		uint32_t sensor_system_check:1;
		uint32_t serdes_lock:1;
		uint32_t sensor_fcnt_test:1;
		uint32_t sensor_i2c_crc:1;
		uint32_t sensor_poc_check:1;
		uint32_t reserved:24;
	};
} diag_mask_u;

typedef struct sensor_info_ex_s {
	fcnt_check_t fcnt_check;
	diag_mask_u diag_mask;
}sensor_info_ex_t;
static sensor_info_ex_t sensor_info_exs[CAM_MAX_NUM];

/* from j3 auto hb_cam_interface.h */
typedef struct sensor_status_info_s {
    int32_t temperature;
    uint32_t sensor_status;
} sensor_status_info_t;

uint16_t skip_frame_count[CAM_MAX_NUM] = {0};

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info)
{
	return 0;
}

static int32_t sensor_poweron(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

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

	ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
	if (ret < 0) {
		vin_err("%s mfp trig config fail!!!\n", deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t ovx1f_serial_crossbar_init(sensor_info_t *sensor_info)
{
	int32_t ret = 0, setting_size = 0;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

	setting_size = sizeof(ofilm_max96701_crossbar_setting) /
			sizeof(uint32_t) / 2;

	ret = vin_write_array(sensor_info->bus_num, serial_addr, REG8_VAL8,
		 setting_size, ofilm_max96701_crossbar_setting);
	if (ret < 0) {
		vin_err("ovx1f init serial crossbar error\n");
	}

	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	int32_t entry_num = sensor_info->entry_num;

	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init error\n");
		return ret;
	}

	ret = ovx1f_serial_crossbar_init(sensor_info);
	if (ret < 0) {
		vin_err("ovx1f init crossbar error\n");
		return ret;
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
	sensor_info_ex_t *sensor_info_ex = &sensor_info_exs[sensor_info->dev_port];
	int32_t ret = RET_OK, tmp = 0;
	int32_t entry_num = sensor_info->entry_num;

	ret = sensor_config_do(sensor_info, CONFIG_INDEX_START, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do start fail!!!\n");
		return ret;
	}

	if (!SENSOR_CONFIG_ISEN(sensor_info, (TRIG_SHUTTER_SYNC | TRIG_EXTERNAL))) {
		ret = hb_vin_i2c_write_reg8_data8(bus, sensor_info->serial_addr, 0x0f, 0xb1);
		if (ret < 0) {
			vin_err("ovx1f free run set error\n");
			return ret;
		}
	} else {
		ret = hb_vin_i2c_write_reg8_data8(bus, sensor_info->serial_addr, 0x0f, 0xb0);
		if (ret < 0) {
			vin_err("ovx1f trigger run set error\n");
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = (deserial_info_t *)(sensor_info->deserial_info);
	sensor_info_ex_t *sensor_info_ex = &sensor_info_exs[sensor_info->dev_port];
	int32_t setting_size = 0, i;
	uint8_t value;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;

	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	return ret;
}

static int32_t sensor_poweroff(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	return ret;
}


static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size, i;
	uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;

	return ret;
}

static int32_t get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
{
	int32_t ret = RET_OK;

	return ret;
}

SENSOR_MODULE_ECF(ovx1fstd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t ovx1fstd = {
	.module = SENSOR_MNAME(ovx1fstd),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.get_sns_params = get_sns_info,
};
