/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file sc121at.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_fmt(fmt)		"[sc121at]:" fmt

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "hb_camera_error.h"

#include "cam_common.h"
#include "camera_log.h"

#include "camera_mod_sensor.h"
#include "camera_mod_deserial_data.h"

#include "./serial/max_serial.h"

#define SENSOR_CUSTOM_EMODE_DATA 	int32_t custom_data

#include "camera_mod_sensor_emdata.h"

/**
 * enum MODE_TYPE
 * sensor extra_mode type index with flag char and attr
 * @NO{S10E02C04}
 */
// sensor: M,G to be defined
// serial: todo
enum MODE_TYPE {
	VENDOR_M24F195D4G3_S0R8T2,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

/**
 * @var emode_data
 * the private data array for different extra_mode
 */
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[VENDOR_M24F195D4G3_S0R8T2] = {
		.serial_addr = 0x40,	// serial i2c addr
		.sensor_addr = 0x30,	// sensor i2c addr
		.eeprom_addr = 0x50,	// eeprom i2c addr
	},
};

/**
 * @var sensor_emode
 * the extra_mode type struct array for different camera modules
 */
static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(VENDOR_M24F195D4G3_S0R8T2, "0.0.1", "lib_sc121at_calib.so", "0.0.0.1", &emode_data[VENDOR_M24F195D4G3_S0R8T2]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	return ret;
};

/**
 * @var sensor_config_index_funcs
 * the config_index bit mask funcs array for different function
 */
static const sensor_config_func sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_TEST_PATTERN] = sensor_config_index_test_pattern,
};

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor init operation: keep stream off after done
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_init(sensor_info_t *sensor_info)
{
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t ret = RET_OK;
	uint8_t val;

	cam_info("sensor%d i2c%d@0x%02x init as %d\n", sensor_info->port,
		sensor_info->bus_num, sensor_info->sensor_addr, sensor_info->dev_port);

	// switch back to GMLS1 mode, deserializer is setting it GMLS2 during init:
	// chipcode/j6b_sdk/hbre/camsys/libcam/src/deserial/max96724/max96724_utility.c: 1202
	// technically we should set HIM mode, but it set by default due to HW design.

	val = camera_i2c_read_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006);
	val &= ~(1 < (4 + sensor_info->deserial_port)); // clear upper bit based on link index

	ret = camera_i2c_write_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, 0x0006, val);
	if (ret < 0) {
		cam_err("sensor%d deserial i2c%d@0x%02x link reg 0x06 set fail\n", sensor_info->port,
			sensor_info->bus_num, deserial_if->deserial_addr);
		return ret;
	}
	else
	{
		cam_info("sensor%d deserial i2c%d@0x%02x link reg 0x06 -> 0x%x\n", sensor_info->port,
			sensor_info->bus_num, deserial_if->deserial_addr, val);
	}

	/* 1.power on*/
	// ret = sensor_poweron(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 2. sensor mode config */
	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		cam_err("max serial init error\n");
		return ret;
	}

	cam_info("sc121at serializer init done\n");

	/* 3. sensor mode config */
	// ret = sensor_mode_config_init(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 4. config_index_init */
	// ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	// if (ret < 0) {
	// 	cam_err("sensor config_index do init fail!!!\n");
	// 	return ret;
	// }

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor start operation: stream on
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	cam_info("sensor%d start\n", sensor_info->port);

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor stop operation: stream off
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	cam_info("sensor%d stop\n", sensor_info->port);

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor deinit operation: restore the status befor init
 *
 * @param[in] sensor_info: sensor module struct
 *
 * @return 0:Success, <0:Failure
 */
static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	cam_info("sensor%d deinit as %d\n", sensor_info->port, sensor_info->dev_port);

	return ret;
}

SENSOR_MODULE_EC(sc121at, sensor_emode, sensor_config_index_funcs);
sensor_module_t sc121at = {
	.module = SENSOR_MNAME(sc121at),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
};
