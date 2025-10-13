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

#include "hb_camera_error.h"

#include "camera_log.h"

#include "camera_mod_sensor.h"

#define SENSOR_CUSTOM_EMODE_DATA 	int32_t custom_data

#include "camera_mod_sensor_emdata.h"

/**
 * enum MODE_TYPE
 * sensor extra_mode type index with flag char and attr
 * @NO{S10E02C04}
 */
enum MODE_TYPE {
	VENDOR_M24F120D12G3_S0R8T2,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

/**
 * @var emode_data
 * the private data array for different extra_mode
 */
static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[VENDOR_M24F120D12G3_S0R8T2] = {
		.serial_addr = 0x40,	// serial i2c addr
		.sensor_addr = 0x10,	// sensor i2c addr
		.eeprom_addr = 0x50,	// eeprom i2c addr
	},
};

/**
 * @var sensor_emode
 * the extra_mode type struct array for different camera modules
 */
static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(VENDOR_M24F120D12G3_S0R8T2, "0.0.1", "lib_sc121at_calib.so", "0.0.0.1", &emode_data[VENDOR_M24F120D12G3_S0R8T2]),
	SENSOR_EMEND(),
};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	return ret;
}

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
	int32_t ret = RET_OK;
	cam_info("sensor%d i2c%d@0x%02x init as %d\n", sensor_info->port,
		sensor_info->bus_num, sensor_info->sensor_addr, sensor_info->dev_port);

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
