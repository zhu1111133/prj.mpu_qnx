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
typedef struct
{
    uint16_t   regAddr;
    uint8_t    regData;
    uint32_t   delay;       // Delay in micro seconds after command execution. A value of 0 will skip the delay
} rb_i2c_reg_t;

#define REG_ARR_SIZE(arr) sizeof(arr) / sizeof(rb_i2c_reg_t)

typedef enum {
	I2C_ADDR_WIDTH_8 = 0,
	I2C_ADDR_WIDTH_16 = 1,
} i2c_addr_width_e;

static int32_t read_i2c_config(int32_t f_bus, int32_t f_i2c_addr, rb_i2c_reg_t* f_config, uint32_t f_size);
static int32_t write_i2c_config(int32_t f_bus, int32_t f_i2c_addr, const rb_i2c_reg_t* f_config, uint32_t f_size, i2c_addr_width_e f_addr_width);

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
	SENSOR_EMADD(VENDOR_M24F195D4G3_S0R8T2, "0.0.1", NULL, "0.0.0.1", &emode_data[VENDOR_M24F195D4G3_S0R8T2]),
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


static int32_t read_i2c_config(int32_t f_bus, int32_t f_i2c_addr, rb_i2c_reg_t* f_config, uint32_t f_size)
{
	int32_t ret = RET_OK;

	for(uint32_t idx = 0; idx < f_size; idx++)
	{
		ret = camera_i2c_read_reg16_data8(f_bus, f_i2c_addr, f_config[idx].regAddr);
		if (ret < 0) {
			vin_err("read_i2c_config error - idx:%d bus:%d, sensor_addr:0x%.2x reg:0x%.4xx\n", idx,
				f_bus, f_i2c_addr, f_config[idx].regAddr);
			return ret;
		}
		else
		{
			f_config[idx].regData = ret;
		}

		if (f_config[idx].delay > 0) {
			camera_sys_usleep(f_config[idx].delay);
		}
	}

	return ret >= 0 ? RET_OK : ret;
}

static int32_t write_i2c_config(int32_t f_bus, int32_t f_i2c_addr, const rb_i2c_reg_t* f_config, uint32_t f_size, i2c_addr_width_e f_addr_width)
{
	int32_t ret = RET_OK;

	for(uint32_t idx = 0; idx < f_size; idx++)
	{
		if (f_addr_width == I2C_ADDR_WIDTH_8)
		{
			ret = camera_i2c_write_reg8_data8(f_bus, f_i2c_addr, (uint8_t)f_config[idx].regAddr, f_config[idx].regData);
		}
		else
		{
			ret = camera_i2c_write_reg16_data8(f_bus, f_i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
		}

		if (ret < 0) {
			vin_err("write_i2c_config error - idx:%d bus:%d, sensor_addr:0x%.2x reg:0x%.4x value:0x%.2x\n", idx,
				f_bus, f_i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
			return ret;
		}

		if (f_config[idx].delay > 0) {
			camera_sys_usleep(f_config[idx].delay);
		}
	}

	return ret;
}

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
	// const uint32_t bus = sensor_info->bus_num;
	// const deserial_info_t *deserial_if = sensor_info->deserial_info;

	// const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;
	// const uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	// const uint8_t sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	// const uint8_t eeprom_addr = sensor_info->eeprom_addr & SHIFT_8BIT;

	int32_t ret = RET_OK;
	// uint8_t val;

	// 1. check for lock
	// 2. readback serializer addre
	// 3. remap serializer address
	// 4. setup remapping

	// const rb_i2c_reg_t ser_init[] =
	// {
	// 	{ 0x04, 0x47, 10000 }, // Enable Configuration link
	// 	// { 0x02, 0x5F, 10000 }, // Enable default 1.5% spread setting
	// 	// { 0x07, 0x84, 2000 },  // Enable DBL, HVEN
	// 	// { 0x0e, 0x04 }, // GPIO_EN_2
	// 	// { 0x0f, 0xbf }, // enable setting gpio
	// 	// { 0x04, 0x87 }

	// 	// crossbar
	// 	{ 0x20, 0x07 },
	// 	{ 0x21, 0x06 },
	// 	{ 0x22, 0x05 },
	// 	{ 0x23, 0x04 },
	// 	{ 0x24, 0x03 },
	// 	{ 0x25, 0x02 },
	// 	{ 0x26, 0x01 },
	// 	{ 0x27, 0x00 },

	// 	// crossbar
	// 	{ 0x30, 0x17 },
	// 	{ 0x31, 0x16 },
	// 	{ 0x32, 0x15 },
	// 	{ 0x33, 0x14 },
	// 	{ 0x34, 0x13 },
	// 	{ 0x35, 0x12 },
	// 	{ 0x36, 0x11 },
	// 	{ 0x37, 0x10 },

	// 	// VS period
	// 	{ 0x47, 0x2A },
	// 	{ 0x48, 0x00 },

	// 	{ 0x67, 0xc4 }, // DBL Align at each rising edge of HS
	// 	{ 0x0e, 0x04 }, // GPIO_EN_2
	// 	{ 0x0f, 0x3E }, // use default value

	// 	{ 0x07, 0x84 }, // Enable DBL, HVEN, default setting
	// 	{ 0x3F, 0x0C }, // crossbar HS
	// 	{ 0x40, 0x0D }, // crossbar VS
	// 	{ 0x67, 0xC4 }, // see above

	// 	{ 0x04, 0x87 }  // Enable video link
	// };

	// ret = write_i2c_config(bus, serial_addr, ser_init, REG_ARR_SIZE(ser_init), I2C_ADDR_WIDTH_8);
	// if (ret < 0) {
	// 	vin_err("write ser_init error\n");
	// 	return ret;
	// }
	// else
	// {
	// 	vin_info("sensor%d serializer i2c%d@0x%02x in it BOSCH done\n", sensor_info->port,
	// 		bus, serial_addr);
	// }

	/* 1.power on*/
	// ret = sensor_poweron(sensor_info);
	// if (ret < 0) {
	// 	cam_err("%d : sensor_poweron %s fail\n", __LINE__, sensor_info->sensor_name);
	// 	return ret;
	// }

	/* 2. sensor mode config */
	// ret = max_serial_init(sensor_info);
	// if (ret < 0) {
	// 	cam_err("max serial init error\n");
	// 	return ret;
	// }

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

	// cam_info("sc121at serializer init done\n");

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

	// const uint32_t bus = sensor_info->bus_num;
	// const deserial_info_t *deserial_if = sensor_info->deserial_info;

	// const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;

	// cam_info("sensor%d start\n", sensor_info->port);

	// ret = camera_i2c_read_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04);
	// cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 value: 0x%x\n", sensor_info->port, bus, def_serial_addr, ret);


	// ret = camera_i2c_write_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04, 0x87);
	// if (ret < 0) {
	// 	cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 set fail\n", sensor_info->port,
	// 		bus, def_serial_addr);
	// 	return ret;
	// }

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
	// const uint32_t bus = sensor_info->bus_num;
	// const deserial_info_t *deserial_if = sensor_info->deserial_info;

	// const uint8_t def_serial_addr = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;

	// cam_info("sensor%d stop\n", sensor_info->port);

	// ret = camera_i2c_write_reg8_data8(bus, (uint8_t)def_serial_addr, 0x04, 0x47);
	// if (ret < 0) {
	// 	cam_err("sensor%d serializer i2c%d@0x%02x link reg 0x04 set fail\n", sensor_info->port,
	// 		bus, def_serial_addr);
	// 	return ret;
	// }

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
	// cam_info("sensor%d deinit as %d\n", sensor_info->port, sensor_info->dev_port);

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