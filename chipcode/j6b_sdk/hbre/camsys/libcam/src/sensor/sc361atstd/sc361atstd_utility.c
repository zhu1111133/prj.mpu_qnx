/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2019 Horizon Robotics, Inc.
 * All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt) "[sc361atstd][%s:%d]:" fmt, __func__, __LINE__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "inc/sc361atstd_setting.h"
#include "sensorstd_common.h"
#ifdef RLC_SERDES_SUPPORT
#include "./serial/rlc_serial.h"
#else
#include "./serial/max_serial.h"
#endif
#include "sensor_effect_common.h"
#include "hb_i2c.h"
#include <netinet/in.h>
#include "cam_calib_lib.h"

#define SENSOR_REG_WIDTH REG16_VAL16
#define SERDES_REG_WIDTH REG16_VAL8
#define POC_REG_WIDTH REG8_VAL8

#ifndef I2C_SMBUS_BLOCK_MAX
#define I2C_SMBUS_BLOCK_MAX 32
#endif

#define EFL_X_ADDR_031 (0x00)
#define EFL_Y_ADDR_031 (0x04)
#define COD_X_ADDR_031 (0x08)
#define COD_Y_ADDR_031 (0x12)
#define K1_ADDR_031 (0x1C)
#define K2_ADDR_031 (0x20)
#define P1_ADDR_031 (0xD0)
#define P2_ADDR_031 (0xD8)
#define K3_ADDR_031 (0x2C)
#define K4_ADDR_031 (0x30)
#define K5_ADDR_031 (0xF0)
#define K6_ADDR_031 (0xF8)

#define INTRINC_X_ADDR_BL_031 (0x40)
#define INTRIND_X_ADDR_BL_031 (0x44)
#define COD_X_ADDR_BL_031 (0x48)

#define INTRINE_Y_ADDR_BL_031 (0x4C)
#define INTRINY_Y_ADDR_BL_031 (0x50)
#define COD_Y_ADDR_BL_031 (0x54)

#define INTRINE_ZX_ADDR_BL_031 (0x58)
#define INTRINE_ZY_ADDR_BL_031 (0x5C)
#define INTRINE_Z_ADDR_BL_031 (0x60)

#define K1_ADDR_BL_031 (0x64)
#define K2_ADDR_BL_031 (0x68)
#define K3_ADDR_BL_031 (0x6C)
#define K4_ADDR_BL_031 (0x70)
#define K5_ADDR_BL_031 (0x74)
#define CHECK_CRC (0xCC)

#define INTRIN_DATA_SIZE 128
#define INTRIN_DATA_SIZE_LONGHORN 256
#define STR_LEN 128
#define FLASH_READ 0
#define E2PROM_READ 1

#define CONFIG_INDEX_ALL ( \
	TEST_PATTERN |         \
	TRIG_SHUTTER_SYNC |    \
	TRIG_EXTERNAL |        \
	FLIP |                 \
	MIRROR)

#define CONFIG_INDEX_INIT ( \
	TEST_PATTERN |          \
	FLIP |                  \
	MIRROR)

#define CONFIG_INDEX_START ( \
	TRIG_SHUTTER_SYNC |      \
	TRIG_EXTERNAL)

static emode_data_t emode_data[MODE_TYPE_MAX] = {
	[JGET_M24F217D4P0A2_S5R0T8E5] = {
		.serial_addr = 0x40,  // serial i2c addr
		.sensor_addr = 0x30,  // sensor i2c addr
		.eeprom_addr = 0x50,  // eeprom i2c addr
		.serial_rclk_out = 0, // 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 0,		  // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
	[BLDCA_M27F217D4P0A2_S2R0T8E5] = {
		.serial_addr = 0x40,  // serial i2c addr
		.sensor_addr = 0x30,  // sensor i2c addr
		.eeprom_addr = 0x50,  // eeprom i2c addr
		.serial_rclk_out = 1, // 0: serial rclk disabl, 1: serial_rclk enable
		.rclk_mfp = 4,		  // if serial_rclk_out = 1, the rclk output on rclk_mfp
	},
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(JGET_M24F217D4P0A2_S5R0T8E5, "0.0.1", "NULL", "NULL", &emode_data[JGET_M24F217D4P0A2_S5R0T8E5]),
	SENSOR_EMADD(BLDCA_M27F217D4P0A2_S2R0T8E5, "0.0.1", "NULL", "NULL", &emode_data[BLDCA_M27F217D4P0A2_S2R0T8E5]),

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
	[B_MIRROR] = sensor_config_index_mirror_setting};

static int32_t sensor_config_index_test_pattern(sensor_info_t *sensor_info)
{
	int32_t i, ret = RET_OK;
	// to do
	return ret;
}

static int32_t sensor_config_index_trig_shutter_mode(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	#ifdef RLC_SERDES_SUPPORT
	rlcdes_ops_t *rlcops;
	#else
	maxdes_ops_t *maxops;
	#endif
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	if ((deserial_if != NULL)) {
		#ifdef RLC_SERDES_SUPPORT
		rlcops = DESERIAL_RLCOPS(deserial_if);
		#else
		maxops = DESERIAL_MAXOPS(deserial_if);
		#endif
		ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
		if (ser_trig_mfp < 0) {
			vin_err("sensor_mode_parse trig pin fail\n");
			return ret;
		}
		for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
			if (TRIG_PIN(deserial_if, i) >= 0)
				trig_pin_num++;
		if (trig_pin_num == 1)
			gpio_id = 1;
		else
			gpio_id = sensor_info->deserial_port;
		#ifdef RLC_SERDES_SUPPORT
		ret = rlcops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		#else
		ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		#endif
		if (ret < 0) {
			vin_err("%s mfp trig config fail !!!\n", deserial_if->deserial_name);
			return ret;
		}
		#ifdef RLC_SERDES_SUPPORT
		if (!strncmp(deserial_if->deserial_name, "rlc", 3))
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		else
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		#else
		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		#endif
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	} else {
		   vin_dbg("deserial_if is NULL, must be direct connect\n");
	}
	// to do
	return ret;
}

static int32_t sensor_config_index_mirror_setting(sensor_info_t *sensor_info)
{
	/* mirror enable */
	int32_t ret = RET_OK;
	// to do
	return ret;
}

static int32_t sensor_config_index_trig_external_mode(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t trig_pin_num = 0;
	int32_t ser_trig_mfp;
	uint8_t gpio_id;
	#ifdef RLC_SERDES_SUPPORT
	rlcdes_ops_t *rlcops;
	#else
	maxdes_ops_t *maxops;
	#endif
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	if ((deserial_if != NULL)) {
		#ifdef RLC_SERDES_SUPPORT
		rlcops = DESERIAL_RLCOPS(deserial_if);
		#else
		maxops = DESERIAL_MAXOPS(deserial_if);
		#endif
		ser_trig_mfp = vin_sensor_emode_parse(sensor_info, 'T');
		if (ser_trig_mfp < 0) {
			vin_err("sensor_mode_parse trig pin fail\n");
			return ret;
		}
		for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
			if (TRIG_PIN(deserial_if, i) >= 0)
				trig_pin_num++;
		if (trig_pin_num == 1)
			gpio_id = 1;
		else
			gpio_id = sensor_info->deserial_port;
		#ifdef RLC_SERDES_SUPPORT
		ret = rlcops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		#else
		ret = maxops->mfp_cfg(deserial_if, GPIO_TX_GMSL, gpio_id, sensor_info->deserial_port);
		#endif
		if (ret < 0) {
			vin_err("%s mfp trig config fail !!!\n", deserial_if->deserial_name);
			return ret;
		}
		#ifdef RLC_SERDES_SUPPORT
		if (!strncmp(deserial_if->deserial_name, "rlc", 3))
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		else
			ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
					ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		#else
		ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_trig_mfp, GPIO_RX_GMSL, gpio_id);
		#endif
		if (ret < 0) {
			vin_err("serial mfp config fail\n");
			return ret;
		}
	} else {
		   vin_dbg("deserial_if is NULL, must be direct connect\n");
	}
	// to do
	return ret;
}

static int32_t sensor_config_index_filp_setting(sensor_info_t *sensor_info)
{
	/* flip enable */
	int32_t ret = RET_OK;
	// to do
	return ret;
}

typedef union _eepromtrans
{
	float dEeepromDouble;
	unsigned char lEeepromLong[4];
} eepromtrans_u;

static int32_t sensor_read_fcnt(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	// to do
	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	deserial_info_t *deserial_if = NULL;
	deserial_if = (deserial_info_t *)sensor_info->deserial_info;
	#ifdef RLC_SERDES_SUPPORT
	ret = rlc_serial_init(sensor_info);
	if (ret < 0)
	{
		vin_err("rlc serial init fail!\n");
		return ret;
	}
	#else
	ret = max_serial_init(sensor_info);
	if (ret < 0) {
		vin_err("max serial init fail!\n");
		return ret;
	}
	#endif

	if (sensor_info->fps == 20) {
		usleep(100 * 1000);
	    vin_info("set sc361at fps to 20fps!\n");
		ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, \
					sensor_info->sensor_addr, 0x3230, 0x10);
		if (ret < 0) {
			vin_err("set sensor fps to 20fps fail!\n");
			return ret;
		}
	}

#if 0
	ret = sensor_mode_config_init(sensor_info);
	if (ret < 0) {
		vin_err("%d : init %s fail\n", __LINE__, sensor_info->sensor_name);
		return ret;
	}
#endif
	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do fail!!!\n");
		return ret;
	}

	if (sensor_info->deserial_info != NULL) {
		/* sensor errb serial -> desrial mfp map */
		#ifdef RLC_SERDES_SUPPORT
		ret = rlc_serial_errb_mfp_map(sensor_info);
		#else
		ret = max_serial_errb_mfp_map(sensor_info);
		#endif
		if (ret < 0) {
			if (ret == -FLAG_NOT_FIND) {
				vin_warn("port:%d sensor errb not set mfp\n", sensor_info->port);
				ret = 0;
			} else {
				vin_err("port:%d sensor errb map fail\n", sensor_info->port);
			}
		}
	}

	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = sensor_info->bus_num;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	pdata = sc361at_stream_on_setting;
	setting_size = sizeof(sc361at_stream_on_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("write %s register stream on error\n", sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = sensor_info->bus_num;
	uint32_t sensor_addr = sensor_info->sensor_addr;
	pdata = sc361at_stream_off_setting;
	setting_size = sizeof(sc361at_stream_off_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, sensor_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("write %s register stream off error\n", sensor_info->sensor_name);
	}
	return ret;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	// to do
	return ret;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	// to do
	return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
	int ret = RET_OK;
	// to do
	return ret;
}





static int get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
	int32_t ret = RET_OK;

	if ((sp == NULL) || (si == NULL))
	{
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

static int32_t hb_e2prom_read_data(int32_t i2c_num, int32_t byte_num, int32_t base_addr,
			    uint8_t eeprom_i2c_addr, uint64_t *data)
{
	int32_t i, val;
	uint64_t ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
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



static int32_t hb_e2prom_read_array(int32_t i2c_num, int32_t byte_num, int32_t base_addr, uint8_t eeprom_i2c_addr,
		uint8_t *data)
{
	int32_t i, val, ret = 0;
	for (i = 0; i < byte_num; i ++) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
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

static int32_t hb_e2prom_read_double(int32_t i2c_num, int32_t base_addr, uint8_t eeprom_i2c_addr, double *data)
{
	int32_t i, val, temp;
	uint64_t ret = 0;

	if (base_addr == FOV_ADDR_2) {
		temp = 3;
	} else {
		temp = 7;
	}
	for (i = temp; i >= 0; i --) {
		val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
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

static int32_t hb_e2prom_read_img_info(int32_t i2c_num, int32_t base_addr, uint8_t eeprom_i2c_addr,
                    uint64_t *data)
{
	int32_t val, ret = 0;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
			base_addr);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr, val);
		return -RET_ERROR;
	}
	val &= 0xff;
	ret = val;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
			base_addr + 1);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr + 1, val);
		return -RET_ERROR;
	}
	
	ret = (ret << 8) | val;

	*data = ret;

	return RET_OK;
}


static int32_t hb_e2prom_read_img_size(int32_t i2c_num, int32_t base_addr, uint8_t eeprom_i2c_addr,
                    uint64_t *data)
{
	int32_t val, ret = 0;

	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
			base_addr);
	if (val < 0) {
		vin_warn("e2prom read img info i2c_num %d addr 0x%x ret %d\n",
				i2c_num, base_addr, val);
		return -RET_ERROR;
	}
	val &= 0xff;
	ret = val;
  
	val = vin_i2c_read_retry(i2c_num, eeprom_i2c_addr, REG16_VAL8,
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




static int32_t get_intrinsic_params(sensor_info_t *si,
									sensor_intrinsic_parameter_t *sip)
{
	int32_t i2c_num;
	uint64_t data;
	uint8_t serial_num[40] = {0};
	int32_t ret = RET_OK;
	uint8_t e2prom_i2c_addr = DEFAULT_EEPROM_I2C_ADDR;

	if (!sip || !si) {
		vin_err("input intrinsic or sensor info is null!\n");
		return -RET_ERROR;
	}
	
	i2c_num = si->bus_num;
	if (si->eeprom_addr) {
		e2prom_i2c_addr = si->eeprom_addr;
	} else {
		vin_info("%s not config eeprom map addr", si->sensor_name);
		return -1;
	}
	vin_info("%s e2prom_i2c_addr = 0x%x i2c:%d\n", si->sensor_name, e2prom_i2c_addr, i2c_num);

	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));

	if ((ret = hb_e2prom_read_img_size(i2c_num, IMG_WIDTH_H_JG, e2prom_i2c_addr, &data)) < 0)
		return ret;
	sip->image_width = (uint16_t)data;
	
	if ((ret = hb_e2prom_read_img_size(i2c_num, IMG_HEIGHT_H_JG, e2prom_i2c_addr, &data)) < 0)
		return ret;
	sip->image_height = (uint16_t)data;


    if ((ret = hb_e2prom_read_double(i2c_num, COD_X_ADDR_JG, e2prom_i2c_addr, &sip->center_u)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, COD_Y_ADDR_JG, e2prom_i2c_addr, &sip->center_v)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, EFL_X_ADDR_JG, e2prom_i2c_addr, &sip->focal_u)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, EFL_Y_ADDR_JG, e2prom_i2c_addr, &sip->focal_v)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, FOV_ADDR_JG, e2prom_i2c_addr, &sip->hfov)) < 0)
		return ret;
	
	if ((ret = hb_e2prom_read_double(i2c_num, P1_ADDR_JG, e2prom_i2c_addr, &sip->p1)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, P2_ADDR_JG, e2prom_i2c_addr, &sip->p2)) < 0)
		return ret;

	if ((ret = hb_e2prom_read_double(i2c_num, K1_ADDR_JG, e2prom_i2c_addr, &sip->k1)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, K2_ADDR_JG, e2prom_i2c_addr, &sip->k2)) < 0)
		return ret;
	
	if ((ret = hb_e2prom_read_double(i2c_num, K3_ADDR_JG, e2prom_i2c_addr, &sip->k3)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, K4_ADDR_JG, e2prom_i2c_addr, &sip->k4)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, K5_ADDR_JG, e2prom_i2c_addr, &sip->k5)) < 0)
		return ret;
	if ((ret = hb_e2prom_read_double(i2c_num, K6_ADDR_JG, e2prom_i2c_addr, &sip->k6)) < 0)
		return ret;
	
	if ((ret = hb_e2prom_read_array(i2c_num, 21, MODULE_SERIAL_JG, e2prom_i2c_addr, sip->serial_num)) < 0)
			return ret;
	
	if ((ret = hb_e2prom_read_data(i2c_num, 1, VENDOR_ID_ADDR_JG, e2prom_i2c_addr, &data)) < 0)
			return ret;
	sip->vendor_id = (uint8_t)data;

	if ((ret = hb_e2prom_read_data(i2c_num, 1, YEAR_ADDR_JG, e2prom_i2c_addr, &data)) < 0)
			return ret;
	sip->year = (uint8_t)data;

	if ((ret = hb_e2prom_read_data(i2c_num, 1, MONTH_ADDR_JG, e2prom_i2c_addr, &data)) < 0)
			return ret;
	sip->month = (uint8_t)data;

	if ((ret = hb_e2prom_read_data(i2c_num, 1, DAY_ADDR_JG, e2prom_i2c_addr, &data)) < 0)
			return ret;
	sip->day = (uint8_t)data;


	vin_info("img_h:%d img_w:%d type:0x%x vendor:0x%x module_serial:0x%x\n",
			sip->image_height, sip->image_width, sip->cam_type, sip->vendor_id, sip->module_serial);
	vin_info("focal_u:%0.12lf focal_v:%0.12lf center_u:%0.12lf center_v:%0.12lf\n",
			sip->focal_u, sip->focal_v, sip->center_u, sip->center_v);
	vin_info("fov:%0.12lf k1:%0.12lf k2:%0.12lf p1:%0.12lf p2:%0.12lf\n",
			sip->hfov, sip->k1, sip->k2, sip->p1, sip->p2);
	vin_info("k3:%0.12lf k4:%0.12lf k5:%0.12lf k6:%0.12lf, crc_group1:%d, year:%d, month:%d, day:%d\n",
			sip->k3, sip->k4, sip->k5, sip->k6, sip->crc_group1, sip->year, sip->month, sip->day);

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



int32_t row_column_test(diag_node_info_t *node)
{
    if (node == NULL) {
        vin_err("%s: null node pointer\n", __func__);
        return RET_ERROR;
    }

    uint8_t test_val = (uint8_t)node->diag_info.t.reg.reg_test;
    uint8_t reg_val = hb_vin_i2c_read_reg16_data8(node->diag_info.t.reg.reg_bus,
                    node->diag_info.t.reg.reg_dev, node->diag_info.t.reg.reg_addr);


    uint8_t row_column_flags = reg_val & 0x0C;
    if (row_column_flags == 0) {
        return RET_OK;
    }

    if (reg_val & 0x04) {
        vin_err("row id monitor err! Register value: 0x%02X\n", reg_val);
    }
    
    if (reg_val & 0x08) {
        vin_err("column id monitor err! Register value: 0x%02X\n", reg_val);
    }
    return RET_ERROR;
}




static int32_t sensor_diag_nodes_init(sensor_info_t *sensor_info)
{
	int32_t ret = 0;


	uint32_t port_id = 0;
	diag_node_info_t *diag_node = NULL;
	diag_node_info_t *sub_node = NULL;
	diag_node = cam_diag_get_nodes(8);
	sub_node = cam_diag_get_nodes(8);

	if (diag_node == NULL || sub_node == NULL) {
		vin_err("cam_diag_get_nodes failed\n");
		return -RET_ERROR;
	}
	vin_info("diag_nodes info port: %d, name: %s, bus: %d, addr: 0x%x, errb: %d, gpio_type: %d\n",
			 sensor_info->dev_port, sensor_info->sensor_name, sensor_info->bus_num,
			 sensor_info->sensor_addr, sensor_info->sensor_errb, CAM_GPIO_TYPE(sensor_info->sensor_errb));



	port_id = sensor_info->dev_port + 1;
	diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ERRB_CHECK, CAMERA_OV_ERRB_ERROR);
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
	cam_diag_node_register(diag_node);



  sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROW_COLUMN_ID, CAMERA_OV_COLUMN_ID_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = 0x4513;
	sub_node->fault_judging = row_column_test;
    cam_diag_add_subnode(diag_node, sub_node);

    sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_TEMP, CAMERA_OV_TEMP_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = 0x9cae;
	sub_node->diag_info.t.reg.reg_mask = 0x01;
	sub_node->diag_info.t.reg.reg_active = 0x01;
	cam_diag_add_subnode(diag_node, sub_node);



    sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_ROM_CRC, CAMERA_OV_ROM_CRC_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = 0x3a83;
	sub_node->diag_info.t.reg.reg_mask = 0x10;
	sub_node->diag_info.t.reg.reg_active = 0x10;
	cam_diag_add_subnode(diag_node, sub_node);

    sub_node = sub_node + 1;
	sub_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_PLL_CLOCK, CAMERA_OV_PLL_CLOCK_ERROR);
	sub_node->diag_type = CAM_DIAG_REG;
	sub_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
	sub_node->diag_status = 0;
	sub_node->port_mask = vin_port_mask_of_snr(sensor_info);
	sub_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
	sub_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	sub_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	sub_node->diag_info.t.reg.reg_addr = 0x9cb4;
	sub_node->diag_info.t.reg.reg_mask = 0x01;
	sub_node->diag_info.t.reg.reg_active = 0x01;
	cam_diag_add_subnode(diag_node, sub_node);


	// diag_node = diag_node + 1;
	// diag_node->diag_id = CAM_SNR_DIAG_ID(port_id, SNR_FCNT_TEST, CAMERA_OV_FCNT_ERROR);
	// diag_node->diag_type = CAM_DIAG_REG;
	// diag_node->diag_flag = DIAG_MON_START;
	// diag_node->diag_status = 0;
	// diag_node->port_mask = vin_port_mask_of_snr(sensor_info);
	// diag_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(VALUE_TYPE, REG16_VAL16);
	// diag_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
	// diag_node->diag_info.t.reg.reg_dev = sensor_info->sensor_addr;
	// diag_node->diag_info.t.reg.reg_addr = 0x4868;
	// diag_node->diag_info.t.reg.reg_test = sensor_info->fps;
	// diag_node->diag_info.t.reg.reg_max = 0;
	// diag_node->diag_info.t.reg.reg_min = 0;
	// diag_node->fault_judging = cam_fps_check;
	// cam_diag_node_register(diag_node);
	//add camera serial diag
	#ifdef RLC_SERDES_SUPPORT
	rlc_serial_diag_nodes_init(sensor_info);
	#else
	max_serial_diag_nodes_init(sensor_info);
	#endif

	return 0;
}

SENSOR_MODULE_ECF(sc361atstd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t sc361atstd = {
    .module = SENSOR_MNAME(sc361atstd),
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
