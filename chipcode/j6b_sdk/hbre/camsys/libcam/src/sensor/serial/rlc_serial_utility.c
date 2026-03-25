//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2022 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[rlc_serial]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "cJSON.h"
#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./rlc_serial.h"

#define INVALID_POC_ADDR		(0xFF)
#define DEFAULT_POC_ADDR		(0x28)

#define DUAL_PATCH_CHECK_REG	(0x83)
#define DUAL_PATCH_CHECK_VAL	BIT(2)

#ifdef CAM_DIAG
#define MAX_BIT_NUM	8

enum rlc90311_subid_reg {
	/*0-3 RESERVED FOR 96717 */
	RLC90311_SER_MRC_CRC_MRX_ECC_ERR		= 4,
	RLC90311_SER_MAC_OVERFLOW_ERR		    = 5,
	RLC90311_SER_SRAM_ECC_ERR		        = 6,
	RLC90311_SER_ADAPTOR_OVERFLOW_ERR       = 7, //TX AND RX
	RLC90311_SER_REVERSE_CHANNEL_ERR        = 8,
};


enum rlc90311_subid_gpio {
	RLC90311_SER_ERRB			= 15,
};

#endif

uint32_t rlc90605_base_config[] = {
	//ser cfg
	0x4521, 0x3F,
	0x486f, 0x01,
	0x4428, 0xFE,
	0x4554, 0x73, //sigdet 73(16~3.2G) 70(1.6&2G)
	0x4558, 0x07,
	0x4555, 0x0B,
	0x1421, 0x80,
	0x1422, 0x96,
	0x1423, 0x98,
	0x1700, 0x01,
	0x4400, 0x01,
	0xffff, 0x0a, //10ms
	//P2P lane swap
	0x04D1, 0x11,  //L0-2, L1—1
	0x04D2, 0x23,  //L2-4, L3-3
	0x04D3, 0x00,  //clk--0
	0x04D4, 0x10,  //L4 PN swap
	//RESET_SENSOR MFP0
	0x301d, 0x00,
	0x3019, 0x80,
	//mrxcontroller
	0x0031, 0xC0, //rstmrxctrl
	0x0031, 0xF0, //rstmrx
	//mfp4 mclk 24MHz
	0x3032, 0x00, //mfp4
	0x3036, 0x09, //mfp4 mclk mode
	0x4533, 0x3F,
	0x4564, 0x01,
	0x4562, 0x3e,
	0x4563, 0x3f,
	0x4565, 0x05,
	0x444b, 0x78,
	0x441d, 0x02,
	0xffff, 0x20, //20ms
	0x0031, 0xC0,
	0x0031, 0x00, //rst mrx release
	0x3019, 0xa0, //mfp0 high
	0xffff, 0x0a, //10ms
};

uint32_t rlc90311_base_config_yuv[] = {
    //ser cfg
    0x4521, 0x3F,
    0x486f, 0x01,
    0x4428, 0xFE,
    0x4554, 0x73,
    0x4558, 0x07,
    0x4555, 0x0B,
    0x1421, 0x80,
    0x1422, 0x96,
    0x1423, 0x98,
    0x1700, 0x01,
    0x4400, 0x01,

    0xFFFFU,0x32u,//sleep 1 

    0x04D1, 0x11, //P2P lane swap
    0x04D2, 0x23,
    0x04D3, 0x00,
    0x04D4, 0x10,
  
    0x301d, 0x00,
    0x3019, 0x80,
   
	//2lane
    0x0600, 0x42,
	0x0637, 0x80,
	0x063b, 0x81,
	0x063f, 0x02,
	0x0643, 0x03,
    //
    0x0031, 0xC0, //rstmrxctrl
    0x0031, 0xF0, //rstmrx
    
    0x3032, 0x00, //mfp4
    0x3036, 0x09, //mfp4
    0x4533, 0x3F,
    0x4564, 0x01,
    0x4562, 0x3e,
    0x4563, 0x3f,
    0x4565, 0x05,
    0x444b, 0x87, //27Mhz
    0x441d, 0x02,

    0xFFFFU,0x32u,//sleep 1

    0x0031, 0xC0,
    0x0031, 0x00, //rstmrxrelease
    0x3019, 0xa0, //mfp0 high

	/*diag enable*/
    0xFFFFU,0x10u,//sleep 1
    0x4c04, 0xBF,
    0x4c05, 0x6C, 
    0x4c07, 0x40, 
    0x4c08, 0x13,
    0x3809, 0x59, 
    0x0002, 0x02, 
    0x0001, 0x10, 
    0x0608, 0x07,
    0x4832, 0x01,
    0x4834, 0x08,
    0x482f, 0xFE, 
    0x4831, 0x77,
    0x3821, 0x14, 
    0x3823, 0x2B,
    0x4832, 0x61,
    0x482F, 0x9e,
	0xFFFFU,0x32u,//sleep 1
};

uint32_t rlc91201_base_config_yuv[] = {
	0x4521, 0x3F,
	0x486f, 0x01,
	0x4428, 0xFE,
	0x4554, 0x73, //(16~3.2G)
	0x4558, 0x07,
	0x4555, 0x0B,
	0x1421, 0x80,
	0x1422, 0x96,
	0x1423, 0x98,
	0x1700, 0x01,
	0x4400, 0x01,
	0xFFFFU,0x32u,//sleep
	0x0031, 0xC0, //rstmrxctrl
	0x0031, 0xF0, //rstmrx+
	0x0440, 0x07, //打开cphy使能
	0x048c, 0x03, //关闭eq
	0x048e, 0x50, //Cfg_xcfg_dw0b_c
	0x044b, 0x06, //Cfg_cphy_t0_cali_ini
	0x044c, 0x06, //Cfg_cphy_t1_cali_ini
	0x044d, 0x06, //Cfg_cphy_t2_cali_ini
	0x044e, 0x06, //Cfg_cphy_t3_cali_ini
	0x04a8, 0x55, //Cfg_xcfg_dw12_a
	0x0600, 0xC2, //Cphy 2trio
	0x0637, 0x80, //lane0
	0x063b, 0x81, //
	0x063f, 0x02, //lane2
	0x0643, 0x03, //lane3+
	0x0031, 0xC0,
	0x0031, 0x00,  //rst mrx release
	0xFFFFU,0x32u,//sleep
};

uint32_t rlc_serial_gpio_reg_mapping[] = {
	0x3019,  // GPIO0
	0xffff,
	0xffff,
	0x3000,  // GPIO3
	0x3032,  // GPIO4
	0x3014,  // GPIO5
	0x3005,  // GPIO6
	0x301e,  // GPIO7
	0x3023,  // GPIO8
	0x3028,  // GPIO9
	0x302d,  // GPIO10
};

#define RLC_REG_ADDR_GPIO(index) rlc_serial_gpio_reg_mapping[index]

int32_t rlc_serial_lane_config(uint32_t bus, uint8_t slave_addr, int32_t lane_num, int32_t deskew_en)
{
	// To be implemented later ,if needed 
	int32_t ret = RET_OK;
	return ret;
}

int32_t rlc_serial_csi_config(uint32_t bus, uint8_t slave_addr, int32_t nonconticlk, int32_t reset_en)
{
	// To be implemented later ,if needed 
	int32_t ret = RET_OK;
	return ret;
}

int32_t rlc90605_pipeline_init(uint32_t bus, uint8_t slave_addr, uint8_t datatype, sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	setting_size = sizeof(rlc90605_base_config) / sizeof(uint32_t) / 2;
	pdata = rlc90605_base_config;
	ret = vin_write_array(sensor_info->bus_num, slave_addr,
		REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("%s deserial%d %s rlc90605_base_config fail\n", __func__,
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}


int32_t rlc90311_pipeline_init(uint32_t bus, uint8_t slave_addr,
			      uint8_t datatype, uint8_t link)
{
    int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
    //serial config
	pdata = rlc90311_base_config_yuv;
	setting_size = sizeof(rlc90311_base_config_yuv) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0){
		vin_err("rlc90311 %d@0x%02x enable ldo fail\n", bus, slave_addr);
		return ret;
	}

	return ret;
}

int32_t rlc91201_pipeline_init(uint32_t bus, uint8_t slave_addr, uint8_t datatype, sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
	deserial_info_t *des_if;

	if (sensor_info == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	des_if = (deserial_info_t *)sensor_info->deserial_info;
	if (des_if == NULL) {
		vin_err("camera%d %s des_if= %px\n",
			sensor_info->port, sensor_info->sensor_name, des_if);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	switch (datatype) {
		case EMODE_YUV422:
			pdata = rlc91201_base_config_yuv;
			setting_size = sizeof(rlc91201_base_config_yuv) / sizeof(uint32_t) / 2;
			break;
		default:
			vin_err("Don't support datatype 0x%x", datatype);
			return -1;
	}
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("serial %d@0x%02x pipeline init fail\n", bus, slave_addr);

	return ret;
}

//int32_t max_serial_dbl_config(sensor_info_t *sensor_info)
//{
//	int32_t ret = RET_OK;
//	deserial_info_t *deserial_if = sensor_info->deserial_info;
//	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
//	uint32_t bus = deserial_if->bus_num;
//	uint32_t setting_size = 0, *pdata = NULL;
//
//	if (deserial_if->double_mode) {
//		vin_info("Serial TX bus:%d dbl mode en\n", bus);
//		pdata = serializer_bpp12dbl_setting;
//		setting_size = sizeof(serializer_bpp12dbl_setting)/sizeof(uint32_t)/2;
//		ret = vin_write_array(bus, serial_addr, REG16_VAL8,
//							setting_size, pdata);
//		if (ret < 0) {
//			vin_err("serial rclk out config write enable fail!\n");
//			return -RET_ERROR;
//		}
//	}
//	return ret;
//}

static int32_t serial_pipeline_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t slave_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	int32_t datatype, ser_model, lane_num;
	int32_t csi_mode, nonconticlk = 0, deskew_en = 0, reset_en = 0;
	uint32_t emb_flag = 0;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	emb_flag = (sensor_info->config_index & BIT(B_EMBEDDED_MODE)) ? 1 : 0;
	datatype = vin_sensor_emode_parse(sensor_info, 'D');
	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	switch (ser_model) {
		case RLC90605:
			ret = rlc90605_pipeline_init(bus, slave_addr, datatype, sensor_info);
			if (ret < 0) {
				vin_err("sensor%d %s rlc90605_pipeline_init fail\n",
					sensor_info->port, sensor_info->sensor_name);
				return ret;
			}
			break;
		case RLC90311:
			ret = rlc90311_pipeline_init(bus, slave_addr, datatype, sensor_info->deserial_port);
			if (ret < 0) {
				vin_err("sensor%d %s rlc90311_pipeline_init fail\n",
					sensor_info->port, sensor_info->sensor_name);
				return ret;
			}
			break;
		case RLC91201:
			ret = rlc91201_pipeline_init(bus, slave_addr, datatype, sensor_info);
			if (ret < 0) {
				vin_err("sensor%d %s rlc91201_pipeline_init fail\n",
					sensor_info->port, sensor_info->sensor_name);
				return ret;
			}
			break;
		default:
			vin_err("sensor%d %s Don't support serial 0x%x\n",
				sensor_info->port, sensor_info->sensor_name, ser_model);
			return -1;
	}
	csi_mode = vin_sensor_emode_parse(sensor_info, 'C');
	if (csi_mode >= 0) {
		nonconticlk = (csi_mode & EMODE_CSI_NONCONTICLK) ? 1 : 0;
		deskew_en = (csi_mode & EMODE_CSI_DESKEW_EN) ? 1 : 0;
		reset_en = (csi_mode & EMODE_CSI_RESET_EN) ? 1 : 0;
	}
	lane_num = vin_sensor_emode_parse(sensor_info, 'N');
	ret = rlc_serial_lane_config(bus, slave_addr, lane_num, deskew_en);
	if (ret < 0) {
		vin_err("sensor%d %s rlc_serial_lane_config fail\n",
			sensor_info->port, sensor_info->sensor_name);
			return -1;
	}
	ret = rlc_serial_csi_config(bus, slave_addr, nonconticlk, reset_en);
	if (ret < 0) {
		vin_err("sensor%d %s rlc_serial_csi_config fail\n",
			sensor_info->port, sensor_info->sensor_name);
			return -1;
	}
	return ret;
}

int32_t rlc_serial_mfp_config(uint32_t bus, uint8_t slave_addr,
		uint8_t gpio_index, uint8_t gpio_mode, uint8_t gpio_id)
{
	int32_t ret = RET_OK;
	int32_t val;

	if (gpio_index > 10 || (gpio_index > 0 && gpio_index < 3)) {
		vin_err("rlc not support gpio%d config\n", gpio_index);
		return -1;
	}
	if (gpio_mode & GPIO_TX_GMSL) {

		val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8,
					 (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 2));
		val &= (~GPIO_ID_MASK);
		val |= gpio_id;
		vin_info("RLC Serial TX_mode bus:%d, ser_addr:0x%x, des_link:%d, mfp:%d, reg_addr:0x%04x, val:0x%02x (GPIO_ID)\n",
			bus, slave_addr, gpio_id, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 2), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 2),
					  (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr,
				RLC_REG_ADDR_GPIO(gpio_index) + 2,
				val);
			return ret;
		}

		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)),
					  (uint8_t)RLC_GPIO_INPUT_MODE);
		vin_info("RLC Serial TX_mode bus:%d, ser_addr:0x%x, des_link:%d, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_id, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)), RLC_GPIO_INPUT_MODE);
	}

	if (gpio_mode & GPIO_RX_GMSL) {
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 4),
					  (uint8_t)RLC_GPIO_SET_GPIO_MODE);
		vin_info("RLC Serial RX_mode bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 4), RLC_GPIO_SET_GPIO_MODE);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)),
					  (uint8_t)0x0A);
		vin_info("RLC Serial RX_mode bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)), 0x0A);
		val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8,
					 (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 3));
		val &= (~GPIO_ID_MASK);
		val |= (gpio_id + GPIO_ID_OFFSET);
		vin_info("RLC Serial RX_mode bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x (GPIO_ID)\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 3), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 3),
					  (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr,
				(uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 3),
				val);
			return ret;
		}
	}

	if (gpio_mode & RLC_GPIO_OUT_HIGH) {
		vin_info("RLC Serial rst sensor bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 4), RLC_GPIO_SET_GPIO_MODE);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index) + 4),
					  (uint8_t)RLC_GPIO_SET_GPIO_MODE);
		val = GPIO_BASE_VAL;
		vin_info("RLC Serial rst sensor bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)), (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr,
					(uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)),
					val);
			return ret;
		}
		usleep(20 * 1000);
		val = GPIO_BASE_VAL | RLC_GPIO_OUT_HIGH;
		vin_info("RLC Serial rst sensor bus:%d, ser_addr:0x%x, mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			bus, slave_addr, gpio_index, (uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  REG_ADDR_GPIO(gpio_index), (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr,
					(uint16_t)(RLC_REG_ADDR_GPIO(gpio_index)),
					val);
			return ret;
		}
		usleep(10 * 1000);
	}

	return ret;
}

static int32_t check_dual_patch_is_set(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint8_t another_ser_addr;
	uint32_t bus = sensor_info->bus_num;
	int32_t dual_patch_flag = 0;

	if (sensor_info->deserial_port == 1)
		another_ser_addr = serial_addr - 1;
	else
		another_ser_addr = serial_addr + 1;
#ifdef CAMERA_FRAMEWORK_HBN
	/* read without retry */
	ret = camera_i2c_read_reg16_data8(bus, another_ser_addr, DUAL_PATCH_CHECK_REG);
#else
	ret = hb_vin_i2c_read_reg16_data8(bus, another_ser_addr, DUAL_PATCH_CHECK_REG);
#endif
	if ((ret < 0) || (ret & DUAL_PATCH_CHECK_VAL) == 0)
		dual_patch_flag = 1;

	return dual_patch_flag;
}

int32_t rlc_serial_i2c_addr_map(uint32_t bus, uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	if (dst_addr == src_addr)
		return ret;

//	val = (uint8_t)(src_addr << 1);
    val = (uint8_t)src_addr;
	ret = hb_vin_i2c_write_reg16_data8(bus, dst_addr, RLC_SER_I2C_MAP_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			dst_addr, RLC_SER_I2C_MAP_REG, val);
	return ret;
}

int32_t rlc_sensor_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if (dst_addr == src_addr)
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, RLC_SENSOR_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			src_addr, RLC_SENSOR_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, RLC_SENSOR_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			serial_addr, RLC_SENSOR_I2C_DST_REG, val);
	return ret;
}

int32_t rlc_eeprom_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if ((dst_addr == src_addr) || (src_addr == 0))
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, RLC_EEPROM_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				src_addr, RLC_EEPROM_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, RLC_EEPROM_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				serial_addr, RLC_EEPROM_I2C_DST_REG, val);
	return ret;
}


static int32_t rsemi_serial_i2c_addr_map(sensor_info_t *sensor_info, rlcdes_ops_t *rlcops)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t serial_addr, sensor_addr, eeprom_addr;
	uint8_t poc_addr;
	uint8_t serial_addrh, sensor_addrh, eeprom_addrh;
	uint32_t bus;
	int32_t dual_patch_flag = 0;
	int32_t lock_timeout;
	uint32_t enable_mask, check_id;
	deserial_pipe_info_t epipe_info;
	(void)memset((void *)&epipe_info, 0, sizeof(epipe_info));

	vin_info("rmesi sensor%d %s seriai i2c map 0x%x begin\n",
		sensor_info->port, sensor_info->sensor_name, sensor_info->serial_addr);
	if (deserial_if == NULL) {
		vin_err("sensor%d %s deserial info is null\n", sensor_info->port, sensor_info->sensor_name);
		return -1;
	}
	poc_addr = deserial_if->poc_addr & SHIFT_8BIT;
	bus = deserial_if->bus_num;
	serial_addrh = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_addr;
	sensor_addrh = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->sensor_addr;
	eeprom_addrh = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->eeprom_addr;
	serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	sensor_addr = sensor_info->sensor_addr & SHIFT_8BIT;
	eeprom_addr = sensor_info->eeprom_addr & SHIFT_8BIT;

	if (rlcops->get_pipe_info)
		(void)rlcops->get_pipe_info(deserial_if, &epipe_info);
	
	lock_timeout = epipe_info.pipe_num * 500 - 100 + (20 * sensor_info->deserial_port);
	/* map serial i2c addr */
	ret = hb_vin_i2c_try_lock(bus, lock_timeout);
	if (ret < 0)
		return -1;
	if (epipe_info.pipe_num == 2u)
		dual_patch_flag = check_dual_patch_is_set(sensor_info);

	// keep enable if other link is init
	enable_mask = 1 << sensor_info->deserial_port;
	check_id = (enable_mask == 0x1 ? 1 : 0);
	ret = vin_deserial_state_check(deserial_if, check_id);
//	if (ret > 0)
//		enable_mask |= 0x3;
//	else if (ret < 0)
//		vin_err("deserial%d %s check %d state fail\n", deserial_if->index, deserial_if->deserial_name, check_id);
	// printf("enable_mask: 0x%x --> 0x%x\n", 1 << sensor_info->deserial_port, enable_mask);
	
//	ret = maxops->link_enable(deserial_if, (uint8_t)enable_mask);  //switch link 1,2,4,8
    ret = rlcops->link_enable(deserial_if, (uint8_t)enable_mask);
	if (ret < 0) {
		vin_err("deserial%d %s link %d enable fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	if (poc_addr == INVALID_POC_ADDR) {
		hb_vin_i2c_write_reg16_data8(bus, serial_addr, SERIAL_RSEMI_RESET_REG, SERIAL_RSENI_RESET_VALUE);
		usleep(50*1000);
	}

  	/* Map serial addr */
    vin_info("start map serial addr 0x%x,0x%x\n",serial_addrh, serial_addr);
	ret = rlc_serial_i2c_addr_map(bus, serial_addrh, serial_addr);
	if (ret < 0) {
		vin_err("sensor%d %s serial i2c addr 0x%02x map 0x%02x fail\n",
			sensor_info->port, sensor_info->sensor_name, serial_addrh, serial_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

    usleep(500 *1000);
    /* Map sensor addr */
	vin_info("start map sensor addr 0x%x,0x%x\n",sensor_addrh, sensor_addr);
	ret  = rlc_sensor_i2c_addr_map(bus, serial_addr, sensor_addrh, sensor_addr);
	if (ret < 0) {
		vin_err("sensor%d %s sensor i2c addr 0x%02x map 0x%02x fail\n",
			sensor_info->port, sensor_info->sensor_name, sensor_addrh, sensor_addr);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

   	/* Map eeprom addr */
	vin_info("start map E2 addr 0x%x,0x%x\n",eeprom_addrh, eeprom_addr);
	ret  = rlc_eeprom_i2c_addr_map(bus, serial_addr, eeprom_addrh, eeprom_addr);
	if (ret < 0) {
		vin_err("sensor%d %s eeprom i2c addr 0x%02x map 0x%02x fail\n",
			sensor_info->port, sensor_info->sensor_name, eeprom_addrh, eeprom_addr);
		hb_vin_i2c_unlock(bus);
	}

	ret  = hb_vin_i2c_write_reg16_data8(bus, deserial_if->deserial_addr, 0X1700, 0X01);
    if (ret < 0) {
		vin_err("swtich i2c err\n");
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	ret = vin_deserial_state_confirm(deserial_if, sensor_info->deserial_port);
	if (ret < 0)
		vin_err("deserial%d %s confirm %d state fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);

	if (!strcmp(deserial_if->deserial_name, "rlc91206")) {
		//ret = rlcops->link_enable(deserial_if, 0x0f);
		ret = hb_vin_i2c_write_reg16_data8(bus, deserial_if->deserial_addr, 0x1434, 0x0f);
		ret += hb_vin_i2c_write_reg16_data8(bus, deserial_if->deserial_addr, 0x1701, 0x01);
		if (ret < 0) {
			vin_err("enable all link failed\n");
			hb_vin_i2c_unlock(bus);
			return ret;
		}
	}

	hb_vin_i2c_unlock(bus);
	return ret;
}

static int32_t rlc_i2c_addr_map(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t bus;
	rlcdes_ops_t *rlcops;
	int32_t ser_model;

	vin_info("sensor%d %s i2c map begain\n", sensor_info->port, sensor_info->sensor_name);
	if (deserial_if == NULL) {
		vin_err("sensor%d %s deserial info is null\n", sensor_info->port, sensor_info->sensor_name);
		return -1;
	}
	bus = deserial_if->bus_num;
	rlcops = DESERIAL_RLCOPS(deserial_if);

	if (rlcops == NULL) {
		vin_err("deserial%d %s ops is null\n", deserial_if->index, deserial_if->deserial_name);
		return -1;
	}

	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	/* map serial i2c addr */
	if (!strcmp(deserial_if->deserial_name, "rlc91210") ||
		   !strcmp(deserial_if->deserial_name, "rlc91206")) {
		ret = rsemi_serial_i2c_addr_map(sensor_info, rlcops);
	} else {
		vin_err("sensor%d %s don't support deserial%d %s\n",
			sensor_info->port, sensor_info->sensor_name,
			deserial_if->index, deserial_if->deserial_name);
		return -1;
	}
	if (ret < 0)
		vin_err("sensor%d %s serial_addr map fail\n", sensor_info->port, sensor_info->sensor_name);

	return ret;
}

static int32_t rlc_serial_rclk_output_config(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t serial_rclk_out = 0;
	uint8_t serial_addr = 0;
	uint32_t rclk_mfp = 0;
	int32_t mclk = 0;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	serial_rclk_out = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_rclk_out;
	rclk_mfp = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->rclk_mfp;
	serial_addr = sensor_info->serial_addr;

	if (serial_rclk_out) {
		if (!strcmp(deserial_if->deserial_name, "rlc91210")) {
			vin_info("sensor%d %s rlc91210 don't need rclk output config here\n",
				sensor_info->port, sensor_info->sensor_name);
		} else {
			switch (rclk_mfp) {
				case 4:
					ret = vin_i2c_write_retry(sensor_info->bus_num, serial_addr,
							REG16_VAL8, PIO_SLEW_1, MFP4_MASK_PIO);
					break;
				default:
					vin_info("sensor%d %s serial rclk out mfp: %d",
						sensor_info->port, sensor_info->sensor_name, rclk_mfp);
			}
			if (ret < 0) {
				vin_err("sensor%d %s serial 0x%x write %u mfp reg fail\n",
					sensor_info->port, sensor_info->sensor_name, serial_addr, rclk_mfp);
				return -RET_ERROR;
			}
			mclk = vin_sensor_emode_parse(sensor_info, 'M');
			if (mclk < 0) {
				vin_err("sensor%d %s embode serial rclk parse fail\n",
					sensor_info->port, sensor_info->sensor_name);
				return -RET_ERROR;
			}
			vin_info("sensor%d %s serial mfp%d out %dM rclk config\n",
				sensor_info->port, sensor_info->sensor_name, rclk_mfp, mclk);
			ret = serial_rclk_output(sensor_info->bus_num, serial_addr, rclk_mfp, mclk);
			if (ret < 0) {
				vin_err("sensor%d %s serial rclk out config write mclk setting fail\n",
					sensor_info->port, sensor_info->sensor_name);
				return -RET_ERROR;
			}
		}
	}

	return 0;
}

int32_t rlc_serial_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t poc_addr, poc_map;
	uint8_t poc_mask;
	uint32_t bus = sensor_info->bus_num;
	int32_t rst_mfp, intf_type;
	int32_t setting_size;
	int32_t poc_mode;
	uint32_t poc_opbit;
	uint32_t poc_opbits[] = POC_MODE_OPBITS;
	uint32_t poc_addrdft[] = POC_MODE_ADDR_DEFT;

	if (deserial_if == NULL) {
		vin_err("sensor%d %s no deserial here error\n",
			sensor_info->port, sensor_info->sensor_name);
		return -1;
	}
	bus = deserial_if->bus_num;;

	vin_info("sensor%d %s serial_init begain\n",
		sensor_info->port, sensor_info->sensor_name);
	/* POC reset */
	if (deserial_if->poc_addr != INVALID_POC_ADDR) {
		if (deserial_if->poc_mode >= ARRAY_SIZE(poc_opbits)) {
			vin_err("sensor%d %s poc_mode %d not support\n",
				sensor_info->port, sensor_info->sensor_name, deserial_if->poc_mode);
			return -1;
		}
		poc_mode = deserial_if->poc_mode;
		poc_addr = deserial_if->poc_addr ? deserial_if->poc_addr : poc_addrdft[poc_mode];
		poc_map = deserial_if->poc_map ? deserial_if->poc_map : POC_MAP_DEFT;

		if ((poc_addr == POC_MPQ_ADDR_DEFT) && (deserial_if->poc_mode == POC_MODE_MAX20087)) {
			/* set once, TODO: delete after J6B evm config set poc_mode=1 */
			vin_info("deserial%d %s poc_mode set as %d with poc_addr 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->poc_mode, poc_addr);
			poc_mode = POC_MODE_MPQ5862;
			deserial_if->poc_mode = poc_mode;
		}
		poc_opbit = poc_opbits[poc_mode];
		poc_mask = POC_OP_MASK(poc_map, poc_opbit, sensor_info->deserial_port);
		vin_info("deserial%d %s poc_map = 0x%x, poc_mask = 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, poc_map, poc_mask);
		ret = poc_reset(sensor_info, (uint8_t)poc_addr, poc_mask);
		if (ret < 0) {
			vin_err("sensor%d %s poc reset 0x%x fail\n",
				sensor_info->port, sensor_info->sensor_name, poc_mask);
			return ret;
		}
		vin_info("sensor%d %s poc reset 0x%x done\n",
			sensor_info->port, sensor_info->sensor_name, poc_mask);
	} else {
		vin_info("sensor%d %s no action required for poc\n",
			sensor_info->port, sensor_info->sensor_name);
	}

	ret = rlc_i2c_addr_map(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s i2c addr map fail\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

	/* Serial pipeline config */
	ret = serial_pipeline_init(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s serial pipeline init fail\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

    if (!strcmp(deserial_if->deserial_name, "rlc91206") && (sensor_info->eeprom_addr != 0xFF)) {
        usleep(500*1000);
		vin_info("enable eeprom  %d 0x%x\n",sensor_info->bus_num, sensor_info->sensor_addr);
        ret = hb_vin_i2c_write_reg16_data8(sensor_info->bus_num, sensor_info->sensor_addr, 0x3035, 0x0c);
        if (ret < 0)
	    {
		  vin_err("enable eeprom fail!\n");
		  return ret;
	    }
        return ret;
	}

	intf_type = vin_sensor_emode_parse(sensor_info, 'I');
	if (intf_type < 0) {
		if (intf_type == -FLAG_NOT_FIND) {
			vin_dbg("sensor%d %s is not the type that find\n",
				sensor_info->port, sensor_info->sensor_name);
		}
	}

	ret = rlc_serial_rclk_output_config(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s rlc_serial_rclk_output_config fail \n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

	/* Sensor reset */
	rst_mfp = vin_sensor_emode_parse(sensor_info, 'R');
	if (rst_mfp < 0) {
		if (rst_mfp == -FLAG_NOT_FIND) {
			vin_info("sensor%d %s not has reset pin\n",
				sensor_info->port, sensor_info->sensor_name);
			return RET_OK;
		}
		vin_err("sensor%d %s sensor_mode_parse rst mfp %d fail\n",
			sensor_info->port, sensor_info->sensor_name, rst_mfp);
		return -1;
	}
	vin_info("sensor%d %s rst_mfp is %d\n",
		sensor_info->port, sensor_info->sensor_name, rst_mfp);
	if (!strcmp(deserial_if->deserial_name, "rlc91210")) {
		vin_info("sensor%d %s rlc91210 don't need rst_mfp config here\n",
			sensor_info->port, sensor_info->sensor_name);
	}
	return ret;
}

int32_t rlc_serial_errb_mfp_map(sensor_info_t *sensor_info)
{
	int32_t ret = -1;
	int32_t ser_errb_mfp = 0;
	uint8_t des_link = 0;
	rlcdes_ops_t *rlcops = NULL;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;

	if (deserial_if == NULL) {
		vin_err("sensor%d %s deserial info is null\n", sensor_info->port, sensor_info->sensor_name);
		return -1;
	}

#ifdef CAM_DIAG
	if (sensor_info->diag_mask_disabled & BIT(SNR_ERRB_CHECK))
		return 0;
#endif
	rlcops = DESERIAL_RLCOPS(deserial_if);
	ser_errb_mfp = vin_sensor_emode_parse(sensor_info, 'E');
	if (ser_errb_mfp < 0)
		return ser_errb_mfp;

	des_link = sensor_info->deserial_port;
	vin_info("sensor%d %s errb map des_link:%d, serial_errb_mfp:%d\n",
		sensor_info->port, sensor_info->sensor_name, des_link, ser_errb_mfp);
	ret = rlcops->mfp_cfg(deserial_if, GPIO_RX_GMSL, ser_errb_mfp, des_link);
	if (ret < 0) {
		vin_err("deserial%d %s link %d camerr_pin %d config fail\n",
			deserial_if->index, deserial_if->deserial_name, des_link, ser_errb_mfp);
		return ret;
	}
	ret = rlc_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_errb_mfp, GPIO_TX_GMSL, des_link);
	if (ret < 0) {
		vin_err("sensor%d %s serial mfp %d config fail\n",
			sensor_info->port, sensor_info->sensor_name, ser_errb_mfp);
		return ret;
	}

	return ret;
}



#ifdef CAM_DIAG
static void rlc_sub_node_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, bit_field, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = sensor_info->port + 1;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			m_diag_id = CAM_SER_DIAG_ID(entry_num, sub_node.subtype, sub_node.subid);
			//	m_port_mask = 0x0F;
			m_port_mask = 0xff;  //enable all pipe, because ay7 pipeline is 4-7
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("sensor_info->port serial %d %s reg_addr0x%x bit%d, get node fail\n",
					sensor_info->port, sensor_info->sensor_name,
					sub_node.reg_addr, i);
				continue;
			}
			(void)memset((void *)sub_reg_node, 0, sizeof(diag_node_info_t));
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = sensor_info->serial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			sub_reg_node->fault_clear = sub_node.fault_clear;
			sub_reg_node->cb_data = sub_node.cb_data;
			sub_reg_node->test_fault_inject = sub_node.test_fault_inject;
			if (sub_node.subtype == SER_POST_ERR_FLAG) {
				sub_reg_node->diag_info.t.reg.reg_active = 0;
				sub_reg_node->diag_flag = DIAG_MON_DELAY | DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				sub_reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				sub_reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}


			vin_info("sensor_info->port serial %d %s reg_addr0x%x bit%d, sub_node.subtype= %d, sub_reg_node->diag_id = %#x\n",
				sensor_info->port, sensor_info->sensor_name,
				sub_node.reg_addr, i, sub_node.subtype, sub_reg_node->diag_id);
			cam_diag_add_subnode(parent_node, sub_reg_node);
			bit_field++;
		}
	}
}

static void rlc_node_init(sensor_info_t *sensor_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, bit_field, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node = NULL;
	entry_num = sensor_info->port + 1;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			m_diag_id = CAM_SER_DIAG_ID(entry_num, node.subtype, node.subid);
		
			//	m_port_mask = 0x0F;
            	m_port_mask = 0xff; //enable all pipe, because ay7 pipeline is 4-7

			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("sensor_info->port serial %d %s reg_addr0x%x bit%d, get node fail\n",
					sensor_info->port, sensor_info->sensor_name,
					node.reg_addr, i);
				continue;
			}
			(void)memset((void *)reg_node, 0, sizeof(diag_node_info_t));
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = sensor_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = sensor_info->serial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->fault_judging = node.fault_judging;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == SER_POST_ERR_FLAG) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_MON_DELAY | DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}


			vin_info("sensor_info->port serial %d %s reg_addr0x%x bit%d, node.subtype= %d, reg_node->diag_id = %#x\n",
				sensor_info->port, sensor_info->sensor_name,
				node.reg_addr, i, node.subtype, reg_node->diag_id);
			cam_diag_node_register(reg_node);
			bit_field++;
		}
	}
}
static void irq_mac_overflow_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 1;  
	sub_node_info.reg_addr = 0x4838;  
	sub_node_info.subtype = RLC_SER_MAC_OVERFLOW_ERR;
	sub_node_info.subid = RLC90311_SER_MRC_CRC_MRX_ECC_ERR;

	sub_node_info.cb_data = (void*)sensor_info;
	if (parent_node == NULL) {
		rlc_node_init(sensor_info, sub_node_info);
	} else {
		rlc_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
}


static void irq_sram_ecc_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x08;  
	sub_node_info.reg_addr = 0x483a;  
	sub_node_info.subtype = RLC_SER_SRAM_ECC_ERR;
	sub_node_info.subid = RLC90311_SER_SRAM_ECC_ERR;

	sub_node_info.cb_data = (void*)sensor_info;
	if (parent_node == NULL) {
		rlc_node_init(sensor_info, sub_node_info);
	} else {
		rlc_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
}

#if 0
int32_t reverse_channel_test(diag_node_info_t *node)
{
    if (node == NULL) {
        vin_err("%s: null node pointer\n", __func__);
        return RET_ERROR;
    }

    uint8_t reg_val = hb_vin_i2c_read_reg16_data8(node->diag_info.t.reg.reg_bus,
                    node->diag_info.t.reg.reg_dev, 0x4838);

    if ((reg_val & 0x20) == 0 && (reg_val & 0x40) == 0) {
        return RET_OK;
    }
    if (reg_val & 0x20) {
        vin_err("reverse channel rx err\n");
    }
    
    if (reg_val & 0x40) {
        vin_err("reverse channel tx err\n");
    }

    return RET_ERROR;
}
#endif

static void reverse_channel_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x60;  
	sub_node_info.reg_addr = 0x4838;  
	sub_node_info.subtype = RLC_SER_REVERSE_CHANNEL_ERR;
	sub_node_info.subid = RLC90311_SER_REVERSE_CHANNEL_ERR;
//	sub_node_info.fault_judging = reverse_channel_test;

	sub_node_info.cb_data = (void*)sensor_info;
	if (parent_node == NULL) {
		rlc_node_init(sensor_info, sub_node_info);
	} else {
		rlc_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
}


int32_t mrx_crc_and_ecc_test(diag_node_info_t *node)
{
	int32_t ret = RET_OK;

    uint8_t reg_val = hb_vin_i2c_read_reg16_data8(node->diag_info.t.reg.reg_bus,
                    node->diag_info.t.reg.reg_dev, 0x0614);

	if(reg_val & 0x07)
	{
	  vin_err("mrx_crc and ecc err %d\n", reg_val);
      ret = hb_vin_i2c_write_reg16_data8(node->diag_info.t.reg.reg_bus,
                          node->diag_info.t.reg.reg_dev, 0x0614, 0xff);
	  if (ret < 0)
	  {
		vin_err("clear mrx_crc and ecc flag err\n");
	  }
      return RET_ERROR;
	}
	return RET_OK;
}

static void mrx_crc_and_ecc_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{

	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x07;  
	sub_node_info.reg_addr = 0x0614;  
	sub_node_info.subtype = RLC_SER_MRC_CRC_MRX_ECC_ERR;
	sub_node_info.subid = RLC90311_SER_MRC_CRC_MRX_ECC_ERR;

	sub_node_info.cb_data = (void*)sensor_info;
	sub_node_info.fault_judging = mrx_crc_and_ecc_test;
	if (parent_node == NULL) {
		rlc_node_init(sensor_info, sub_node_info);
	} else {
		rlc_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
    vin_info("register mrx_crc_and_ecc_diag_init\n");
}


int32_t adaptor_overflow_test(diag_node_info_t *node)
{
    if (node == NULL) {
        vin_err("%s: null node pointer\n", __func__);
        return RET_ERROR;
    }

    uint8_t reg_val = hb_vin_i2c_read_reg16_data8(node->diag_info.t.reg.reg_bus,
                    node->diag_info.t.reg.reg_dev, 0x3820);

    if ((reg_val & 0x04) == 0 && (reg_val & 0x10) == 0) {
        return RET_OK;
    }
    if (reg_val & 0x04) {
        vin_err("RX err! Register value: 0x%02X\n", reg_val);
    }
    
    if (reg_val & 0x10) {
        vin_err("TX err! Register value: 0x%02X\n", reg_val);
    }

    return RET_ERROR;
}


static void adaptor_overflow_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x14;  
	sub_node_info.reg_addr = 0x3820;   
	sub_node_info.subtype = RLC_SER_ADAPTOR_OVERFLOW_ERR;
	sub_node_info.subid = RLC90311_SER_ADAPTOR_OVERFLOW_ERR;

	sub_node_info.cb_data = (void*)sensor_info;
	sub_node_info.fault_judging = adaptor_overflow_test;
	if (parent_node == NULL) {
		rlc_node_init(sensor_info, sub_node_info);
	} else {
		rlc_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
    vin_info("register mrx_crc_and_ecc_diag_init\n");
}

int32_t rlc_serial_diag_nodes_init(sensor_info_t *sensor_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t gpio_index, ser_model = -1;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;
	deserial_info_t *deserial_if = sensor_info->deserial_info;

	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	gpio_index = ERRB_PIN(deserial_if);
	entry_num = sensor_info->port + 1;

	vin_info("port%d %s , ser_model = %d, gpio_index = %d serial diag init\n",
		sensor_info->port, sensor_info->sensor_name, ser_model, gpio_index);


	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_SER_DIAG_ID((uint8_t)entry_num, SER_ERRB, RLC90311_SER_ERRB);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_info("camera serial port %d ser_model = %d err pin %d, gpio_type %d, gpio_active %d， parent_node->diag_id = %#x\n",
				sensor_info->port, ser_model,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active, parent_node->diag_id);
		}
	}
	
//	irq_mac_overflow_diag_init(sensor_info, parent_node);
	irq_sram_ecc_diag_init(sensor_info, parent_node);
    reverse_channel_diag_init(sensor_info, parent_node);
	mrx_crc_and_ecc_diag_init(sensor_info, parent_node);
	adaptor_overflow_diag_init(sensor_info, parent_node);
    

	vin_info("port%d %s , ser_model = %d, gpio_index = %d serial diag end\n",
		sensor_info->port, sensor_info->sensor_name, ser_model, gpio_index);
	return ret;
}
#endif
