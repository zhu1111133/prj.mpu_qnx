//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2022 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max_serial]:%s " fmt, __func__

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "cJSON.h"
#include "hb_cam_utility.h"
#include "hb_cam_gpio.h"
#include "hb_i2c.h"
#include "cam_common.h"
#include "./max_serial.h"

#define INVALID_POC_ADDR		(0xFF)
#define DEFAULT_POC_ADDR		(0x28)

#define MAX9296_RSTREG		(0x10)
#define MAX9296_AUTOLINK	BIT(4)
#define DUAL_PATCH_CHECK_REG	(0x83)
#define DUAL_PATCH_CHECK_VAL	BIT(2)

#ifdef CAM_DIAG
#define MAX_BIT_NUM	8
enum max96717_subid_reg {
	MAX96717_SER_MIPI_ERR		= 1,
	MAX96717_SER_POST_ERR		= 2,
};

enum max96717_subid_gpio {
	MAX96717_SER_ERRB			= 15,
};
#endif


static uint32_t max9295_ldo_enable[] = {
	0x10, 0x04, 0x04,
	0x12, 0x10, 0x10,
};
uint32_t max9295_pipeline_raw12_emb_setting[] = {
	0x0312u, 0x04u,   // Double EMB8 on pipe Z
	0x031Eu, 0x2Cu,   // Min BPP = 12 on pipe Z
	0x0111u, 0x50u,   // Max BPP = 16
	0x0110u, 0x60u,   // Disble auto BPP

	//0x0112u, 0x0Eu,   // Limit heartbeat
	0x0057u, 0x00u,
};

uint32_t max9295_pipeline_raw8_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6au,    // Enalbe datatype routing, and set datatype raw
	0x0057u, 0x00u,
};

uint32_t max9295_pipeline_raw10_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6bu,    // Enalbe datatype routing, and set datatype raw
	0x0057u, 0x00u,
};

uint32_t max9295_pipeline_raw12_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6cu,    // Enalbe datatype routing, and set datatype raw
	0x0057u, 0x00u,
};

uint32_t max96717_swap_data_lane_a[] = {
	0x14ce, 0x19,
	0x1417, 0x00,
	0x1432, 0x7f,
};

uint32_t max96717_swap_data_lane_b[] = {
	0x0040, 0x06,
	0x0041, 0x76,
	0x0332, 0x60,
	0x0333, 0x03,
	0x0334, 0x30,
	0x0335, 0x01,
	0x0002, 0x43,
};

uint32_t max96717_swap_data_lane_c[] = {
	0x0570, 0x10,
	0x0383, 0x84,
	0x0004, 0x1a,
	0x0006, 0xb0,
	0x03f0, 0x51,
	0x02d7, 0x20,
	0x02d6, 0x00,
	0x02be, 0x01,
	0x02bf, 0x20,
};

uint32_t max96717_swap_data_lane_d[] = {
	0x02be, 0x10,
};

uint32_t max96717_bpp12dbl_setting[] = {
	0x0313u, 0x40u,
	0x031Eu, 0x38u,
};

uint32_t max96717_bpp10dbl_setting[] = {
	0x0313u, 0x4u,
	0x031Eu, 0x34u,
};

uint32_t max96717_bpp8dbl_setting[] = {
	0x0312u, 0x4u,
	0x031Eu, 0x30u,
};

uint32_t max96717_oneshot_reset_setting[] = {
	0x0010u, 0x21u,
};

uint32_t max96717_pipeline_raw8_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6au,    // Enalbe datatype routing, and set datatype raw
	0x0383u, 0x00u,    // Default Pixel mode
};

uint32_t max96717_pipeline_raw10_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6bu,    // Enalbe datatype routing, and set datatype raw
	0x0383u, 0x00u,    // Default Pixel mode
};

uint32_t max96717_pipeline_raw12_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0318u, 0x6cu,    // Enalbe datatype routing, and set datatype raw
	0x0383u, 0x00u,    // Default Pixel mode
};

uint32_t max9295_pipeline_yuv_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B

	0x0318u, 0x5eu,    // Enalbe datatype routing, and set datatype raw
	0x0057u, 0x00u,
};
uint32_t max96717_pipeline_yuv_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B

	0x0318u, 0x5eu,    // Enalbe datatype routing, and set datatype raw
	0x0383u, 0x00u,    // Default Pixel mode
};

uint32_t max96717_pipeline_tunnel_setting[] = {
	0x0002u, 0x43u,    // Enable pipe Z
	0x0308u, 0x64u,    // Enable CSI B and select pipe Z
	0x0311u, 0x40u,    // Start Video Pipe Z form mipi csi B
	0x0383u, 0x80u,    // Enable Tunnel mode
};

uint32_t max9296_dual_patch[] = {
	0x006B, 0x16,
	0x0073, 0x17,
	0x007B, 0x36,
	0x0083, 0x36,
	0x0093, 0x36,
	0x009B, 0x36,
	0x00A3, 0x36,
	0x00AB, 0x36,
	0x008B, 0x36,
};

uint32_t dvp_serializer_pipex_setting[] = {
	/* DVP configuration for serial pipe X */
	0x01b0, 0x04,
	0x01b1, 0x05,
	0x01b2, 0x06,
	0x01b3, 0x07,
	0x01b4, 0x08,
	0x01b5, 0x09,
	0x01b6, 0x0a,
	0x01b7, 0x0b,
	0x0007, 0xF7, 	// Parellel enable
	0x0002, 0x13, 	// Turn on pipe x
	0x0053, 0x02,   /* pipe x -> stream 2 0x02 */
	0x0100, 0x60,	/* Line-CRC enabled, HS,VS,DE encoding on */
	0x0101, 0x4A,	/* Color bits per pixel */
	0x0311, 0x10,	/* csi-b -> x */
	0x0308, 0x61,	/* csi-b */
};

uint32_t dvp_serializer_max96701_setting[] = {
	0x07, 0x84,
	0x47, 0x33,
	0x67, 0xc4,
	0x43, 0x25,
};

uint32_t serial_rclk_output_enable[] = {
	0x0003, 0x03,	 // Reference PLL output
	0x0006, 0xb0,	 // RCLK output enabale
};

int32_t poc_reset(sensor_info_t *sensor_info, uint8_t slave_addr, uint8_t reset_mask)
{
	int32_t ret = RET_OK;
	int32_t val;
	uint32_t bus = sensor_info->bus_num;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t poc_bus = deserial_if->poc_bus;
	int32_t lock_timeout;
	deserial_pipe_info_t epipe_info;
	maxdes_ops_t *maxops;
	(void)memset((void *)&epipe_info, 0, sizeof(epipe_info));
	maxops = DESERIAL_MAXOPS(deserial_if);

	if (maxops == NULL) {
		vin_err("deserial%d %s ops is null\n", deserial_if->index, deserial_if->deserial_name);
		return -1;
	}
	/* POC Power Down */
	vin_info("deserial%d %s poc_reset 0x%x begain\n",
		deserial_if->index, deserial_if->deserial_name, reset_mask);
	if (maxops->get_pipe_info)
	(void)maxops->get_pipe_info(deserial_if, &epipe_info);
	lock_timeout = epipe_info.pipe_num * 500 - 100 + (20 * sensor_info->deserial_port);
	ret = hb_vin_i2c_try_lock(poc_bus, lock_timeout);
	if (ret < 0)
		return -1;
	val = hb_vin_i2c_read_reg8_data8(poc_bus, slave_addr, POC_REG_ADDR);
	if (val < 0) {
		vin_err("read %d@0x%x reg 0x%x fail\n", poc_bus, slave_addr, POC_REG_ADDR);
		hb_vin_i2c_unlock(poc_bus);
		return -1;
	}
	val &= (~reset_mask);
	ret = hb_vin_i2c_write_reg8_data8(poc_bus, slave_addr, POC_REG_ADDR, (uint8_t)val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", poc_bus,
				slave_addr, POC_REG_ADDR, val);
		hb_vin_i2c_unlock(poc_bus);
		return -1;
	}
	if (!strcmp(deserial_if->deserial_name, "max9296")) {
		ret = hb_vin_i2c_read_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, MAX9296_RSTREG);
		if (ret >= 0) {
			if (!(ret & MAX9296_AUTOLINK)) {
				val = ((uint8_t)ret | MAX9296_AUTOLINK) & (~BIT((uint8_t)sensor_info->deserial_port));
				vin_info("Change %s link_cfg close link_%d : 0x%02x -> 0x%02x\n",
					deserial_if->deserial_name, sensor_info->deserial_port, ret, val);
				ret = hb_vin_i2c_write_reg16_data8(bus, (uint8_t)deserial_if->deserial_addr, MAX9296_RSTREG, val);
				if (ret < 0)
					vin_err("sensor %s set deserial link_cfg fail\n", sensor_info->sensor_name);
				usleep(100*1000);
			}
		}
	}
	vin_info("desreial%d %s poc power down 0x%x, set val: 0x%02x\n",
		deserial_if->index, deserial_if->deserial_name, reset_mask, val);
	hb_vin_i2c_unlock(poc_bus);
	usleep(20 *1000);
	/* POC Powern Up*/
	ret = hb_vin_i2c_try_lock(poc_bus, lock_timeout);
	if (ret < 0)
		return -1;
	val = hb_vin_i2c_read_reg8_data8(poc_bus, slave_addr, (uint8_t)POC_REG_ADDR);
	if (val < 0) {
		vin_err("read %d@0x%x reg 0x%x fail\n", poc_bus, slave_addr, POC_REG_ADDR);
		hb_vin_i2c_unlock(poc_bus);
		return -1;
	}
	val |= reset_mask;
	ret = hb_vin_i2c_write_reg8_data8(poc_bus, slave_addr, POC_REG_ADDR, (uint8_t)val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", poc_bus,
				slave_addr, POC_REG_ADDR, val);
		hb_vin_i2c_unlock(poc_bus);
		return -1;
	}
	vin_info("desreial%d %s poc power up 0x%x, set val: 0x%02x\n",
		deserial_if->index, deserial_if->deserial_name, reset_mask, val);
	hb_vin_i2c_unlock(poc_bus);
	usleep(45 *1000);
	return ret;
}

int32_t dvp_sensor_serial_init(sensor_info_t *sensor_info)
{
	uint32_t setting_size = 0, *pdata = NULL;
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t ser_model;

	ser_model = vin_sensor_emode_parse(sensor_info, 'S');
	if (ser_model == MAX9295A) {
		pdata = dvp_serializer_pipex_setting;
		setting_size = sizeof(dvp_serializer_pipex_setting) / sizeof(uint32_t) / 2;
		ret = vin_write_array(deserial_if->bus_num, sensor_info->serial_addr,
								REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("write serial with dvp sensor register error\n");
			return ret;
		}
	} else if (ser_model == MAX96701) {
		pdata = dvp_serializer_max96701_setting;
		setting_size = sizeof(dvp_serializer_max96701_setting) / sizeof(uint32_t) / 2;
		ret = vin_write_array(deserial_if->bus_num, sensor_info->serial_addr,
								REG8_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("write max96701 base register error\n");
			return ret;
		}
	}

	return ret;
}
int32_t max9295_pipeline_init(uint32_t bus, uint8_t slave_addr,
			      uint8_t datatype, uint32_t emb_flag)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;

	setting_size = sizeof(max9295_ldo_enable) / sizeof(uint32_t) / 3;
	ret = vin_i2c_bit_array_write8(bus, slave_addr, REG_WIDTH_16bit, setting_size, max9295_ldo_enable);
	if (ret < 0) {
		vin_err("max9295 %d@0x%02x enable ldo fail\n", bus, slave_addr);
		return ret;
	}
	switch (datatype) {
		case EMODE_RAW12:
			if (emb_flag == 1) {
				pdata = max9295_pipeline_raw12_emb_setting;
				setting_size = sizeof(max9295_pipeline_raw12_emb_setting)/sizeof(uint32_t)/2;
			} else {
				pdata = max9295_pipeline_raw12_setting;
				setting_size = sizeof(max9295_pipeline_raw12_setting)/sizeof(uint32_t)/2;
			}
			break;
		case EMODE_YUV422:
			pdata = max9295_pipeline_yuv_setting;
			setting_size = sizeof(max9295_pipeline_yuv_setting)/sizeof(uint32_t)/2;
			break;
		case EMODE_RAW10:
			pdata = max9295_pipeline_raw10_setting;
			setting_size = sizeof(max9295_pipeline_raw10_setting)/sizeof(uint32_t)/2;
			break;
		case EMODE_RAW8:
			pdata = max9295_pipeline_raw8_setting;
			setting_size = sizeof(max9295_pipeline_raw8_setting)/sizeof(uint32_t)/2;
			break;
		default:
			vin_err("Don't support datatype 0x%x", datatype);
			return -1;
	}
	ret = vin_write_array(bus, slave_addr, REG16_VAL8,
						  setting_size, pdata);
	if (ret < 0)
		vin_err("serial %d@0x%02x pipeline init fail\n", bus, slave_addr);
	return ret;
}
int32_t max96717_pipeline_init(uint32_t bus, uint8_t slave_addr, uint8_t datatype, sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;
	deserial_info_t *des_if;
	uint32_t phy_type;

	if (sensor_info == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	des_if = (deserial_info_t *)sensor_info->deserial_info;
	if (des_if == NULL) {
		vin_err("camera%d %s des_if= %px\n",
					sensor_info->port, sensor_info->sensor_name, des_if);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	} else {
		phy_type = DES_LANE_MODE_CPHY(des_if->lane_mode);
	}
	if (!strcmp(des_if->deserial_name, "max96724") && (phy_type == 0)) {
		pdata = max96717_oneshot_reset_setting;
		setting_size = sizeof(max96717_oneshot_reset_setting)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("serial %d@0x%02x oneshot_reset_setting \n", bus, slave_addr);
			return ret;
		}
		usleep(100*1000);
	}
	switch (datatype) {
		case EMODE_RAW12:
			if (des_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96717_bpp12dbl_setting;
       				setting_size = sizeof(max96717_bpp12dbl_setting) / sizeof(uint32_t) / 2;
      				ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
               				vin_err("serial %d@0x%02x pipeline max96717_bpp12dbl_setting fail\n", bus, slave_addr);
               				return ret;
       				}
			}
			pdata = max96717_pipeline_raw12_setting;
			setting_size = sizeof(max96717_pipeline_raw12_setting)/sizeof(uint32_t)/2;
			break;
		case EMODE_YUV422:
			pdata = max96717_pipeline_yuv_setting;
			setting_size = sizeof(max96717_pipeline_yuv_setting)/sizeof(uint32_t)/2;
			break;
		case EMODE_RAW10:
			if (des_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96717_bpp10dbl_setting;
       				setting_size = sizeof(max96717_bpp10dbl_setting) / sizeof(uint32_t) / 2;
      				ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
               				vin_err("serial %d@0x%02x pipeline max96717_bpp10dbl_setting fail\n", bus, slave_addr);
               				return ret;
       				}
			}
			pdata = max96717_pipeline_raw10_setting;
			setting_size = sizeof(max96717_pipeline_raw10_setting)/sizeof(uint32_t)/2;
			break;
		case EMODE_RAW8:
			if (des_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96717_bpp8dbl_setting;
       				setting_size = sizeof(max96717_bpp8dbl_setting) / sizeof(uint32_t) / 2;
      				ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
               				vin_err("serial %d@0x%02x pipeline max96717_bpp8dbl_setting fail\n", bus, slave_addr);
               				return ret;
       				}
			}
			pdata = max96717_pipeline_raw8_setting;
			setting_size = sizeof(max96717_pipeline_raw8_setting)/sizeof(uint32_t)/2;
			break;
		default:
			vin_err("Don't support datatype 0x%x", datatype);
			return -1;
	}
	ret = vin_write_array(bus, slave_addr, REG16_VAL8,
						  setting_size, pdata);
	if (ret < 0)
		vin_err("serial %d@0x%02x pipeline init fail\n", bus, slave_addr);
	return ret;
}
int32_t max96717_pipe_tunnel_init(uint32_t bus, uint8_t slave_addr)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	int32_t setting_size = 0;

	pdata = max96717_pipeline_tunnel_setting;
	setting_size = sizeof(max96717_pipeline_tunnel_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("serial %d@0x%02x pipe tunnel init fail\n", bus, slave_addr);
	return ret;
}

int32_t max_serial_lane_config(uint32_t bus, uint8_t slave_addr, int32_t lane_num, int32_t deskew_en)
{
	int32_t ret = RET_OK, val;
	if (lane_num == -FLAG_NOT_FIND) {
		vin_dbg("serial %d@0x%02x lane_num using defalut value\n", bus, slave_addr);
		if (deskew_en == 0)
			return RET_OK;
	}

	if (((lane_num > 0) && (lane_num <= SERIAL_LANE_MAX)) || (deskew_en > 0)) {
		val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8, SRRIAL_MIPI_RX1_REG);
		if (val < 0) {
			vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
				slave_addr, SRRIAL_MIPI_RX1_REG);
			return val;
		}
		if (lane_num > 0) {
			val &= 0xcf;
			val |= (lane_num - 1) << 4;
		}
		val |= (deskew_en << 6);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SRRIAL_MIPI_RX1_REG, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr, SRRIAL_MIPI_RX1_REG, val);
			return ret;
		}
		vin_dbg("serial %d@0x%02x lane_num = %d, SRRIAL_MIPI_RX1_REG = 0x%x\n",
			bus, slave_addr, lane_num, val);
	} else {
		vin_err("serial %d@0x%02x lane_num %d deskew_en %d error\n", bus, slave_addr, lane_num, deskew_en);
		return -1;
	}

	return ret;
}

int32_t max_serial_csi_config(uint32_t bus, uint8_t slave_addr, int32_t nonconticlk, int32_t reset_en)
{
	int32_t ret = RET_OK, val;
	if ((nonconticlk == 0) && (reset_en == 0)) {
		vin_dbg("serial %d@0x%02x csi_config as defalut\n", bus, slave_addr);
		return RET_OK;
	}

	val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8, SRRIAL_MIPI_RX0_REG);
	if (val < 0) {
		vin_err("bus %d@0x%x reg 0x%x read fail\n", bus,
			slave_addr, SRRIAL_MIPI_RX0_REG);
		return val;
	}
	val &= 0xbf;
	val |= (nonconticlk << 6);
	val |= ((reset_en != 0) ? 0x08 : 0x00);

	ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SRRIAL_MIPI_RX0_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr, SRRIAL_MIPI_RX0_REG, val);
		return ret;
	}
	vin_dbg("serial %d@0x%02x nonconticlk = %d reset_en = %d, SRRIAL_MIPI_RX0_REG = 0x%x\n",
		bus, slave_addr, nonconticlk, reset_en, val);

	if (reset_en != 0) {
		val &= 0xf7;
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SRRIAL_MIPI_RX0_REG, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr, SRRIAL_MIPI_RX0_REG, val);
			return ret;
		}
		vin_dbg("serial %d@0x%02x nonconticlk = %d reset_en = %d, SRRIAL_MIPI_RX0_REG = 0x%x\n",
			bus, slave_addr, nonconticlk, 0, val);
	}

	return ret;
}

int32_t serial_pipeline_init(sensor_info_t *sensor_info)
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
		case MAX9295A:
			if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
				vin_err("sensor%d %s S%d max9295 not support tunnel mode\n",
					sensor_info->port, sensor_info->sensor_name, ser_model);
				return -1;
			} else {
				ret = max9295_pipeline_init(bus, slave_addr, datatype, emb_flag);
				if (ret < 0) {
					vin_err("sensor%d %s max9295_pipeline_init fail\n",
						sensor_info->port, sensor_info->sensor_name);
					return ret;
				}
			}
			break;
		case MAX96717:
		case MAX96717F:
		case MAX96793:
			if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
				ret = max96717_pipe_tunnel_init(bus, slave_addr);
				if (ret < 0) {
					vin_err("sensor%d %s max96717_pipe_tunnel_init fail\n",
						sensor_info->port, sensor_info->sensor_name);
					return ret;
				}
			} else {
				ret = max96717_pipeline_init(bus, slave_addr, datatype, sensor_info);
				if (ret < 0) {
					vin_err("sensor%d %s max96717_pipeline_init fail\n",
						sensor_info->port, sensor_info->sensor_name);
					return ret;
				}
			}
			break;
		case MAX96701:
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
	ret = max_serial_lane_config(bus, slave_addr, lane_num, deskew_en);
	if (ret < 0) {
		vin_err("sensor%d %s max_serial_lane_config fail\n",
			sensor_info->port, sensor_info->sensor_name);
			return -1;
	}
	ret = max_serial_csi_config(bus, slave_addr, nonconticlk, reset_en);
	if (ret < 0) {
		vin_err("sensor%d %s max_serial_csi_config fail\n",
			sensor_info->port, sensor_info->sensor_name);
			return -1;
	}
	return ret;
}

int32_t serial_i2c_addr_map(uint32_t bus, uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	if (dst_addr == src_addr)
		return ret;

	val = (uint8_t)(src_addr << 1);
	ret = hb_vin_i2c_write_reg16_data8(bus, dst_addr, SER_I2C_MAP_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			dst_addr, SER_I2C_MAP_REG, val);
	return ret;
}

int32_t gmsl1_serial_i2c_addr_map(uint32_t bus, uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	if (dst_addr == src_addr)
		return ret;

	val = (uint8_t)(src_addr << 1);
	ret = hb_vin_i2c_write_reg8_data8(bus, dst_addr, SER_I2C_MAP_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			dst_addr, SER_I2C_MAP_REG, val);

	return ret;
}

int32_t sensor_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if (dst_addr == src_addr)
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, SENSOR_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			src_addr, SENSOR_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, SENSOR_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			serial_addr, SENSOR_I2C_DST_REG, val);
	return ret;
}

int32_t gmsl1_sensor_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if (dst_addr == src_addr)
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG8_VAL8, GMSL1_SENSOR_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			src_addr, SENSOR_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG8_VAL8, GMSL1_SENSOR_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			serial_addr, SENSOR_I2C_DST_REG, val);
	return ret;
}

int32_t eeprom_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if ((dst_addr == src_addr) || (src_addr == 0))
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, EEPROM_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				src_addr, EEPROM_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8, EEPROM_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				serial_addr, EEPROM_I2C_DST_REG, val);
	return ret;
}

int32_t gmsl1_eeprom_i2c_addr_map(uint32_t bus, uint8_t serial_addr,
		uint8_t dst_addr, uint8_t src_addr)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;

	if ((dst_addr == src_addr) || (src_addr == 0))
		return ret;
	val = (uint8_t)(src_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG8_VAL8, GMSL1_EEPROM_I2C_SRC_REG, val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				src_addr, EEPROM_I2C_SRC_REG, val);
		return ret;
	}
	val = (uint8_t)(dst_addr << 1);
	ret = vin_i2c_write_retry(bus, serial_addr, REG8_VAL8, GMSL1_EEPROM_I2C_DST_REG, val);
	if (ret < 0)
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				serial_addr, EEPROM_I2C_DST_REG, val);
	return ret;
}

int32_t serial_pipe_stream_id_config(uint32_t bus, uint8_t slave_addr,
		uint8_t stream_id)
{
	int32_t ret = RET_OK;
	int32_t val;

	val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8, SERIAL_PIPEZ_ID_REG);
	if (val < 0) {
		vin_err("read serial %d@0x%02x TX_STR_SEL reg fail\n", bus, slave_addr);
		return -1;
	}
	val &= (~SER_STRAME_ID_MASK);
	val |= stream_id;
	ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SERIAL_PIPEZ_ID_REG, (uint8_t)val);
	if (ret < 0)
		vin_err("set serial %d@0x%02x stream_id fail\n", bus, slave_addr);
	return ret;
}

int32_t max_serial_mfp_config(uint32_t bus, uint8_t slave_addr,
		uint8_t gpio_index, uint8_t gpio_mode, uint8_t gpio_id)
{
	int32_t ret = RET_OK;
	int32_t val;

	if (gpio_mode & GPIO_TX_GMSL) {
		val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8,
					 (uint16_t)(REG_ADDR_GPIO(gpio_index) + 1));
		val &= (~GPIO_ID_MASK);
		val |= gpio_id;
		vin_info("Serial TX bus:%d, des_link:%d, mfp:%d, ser_addr:0x%x, reg_addr:0x%04x, val:0x%02x\n",
			bus, gpio_id, gpio_index, slave_addr, (uint16_t)(REG_ADDR_GPIO(gpio_index) + 1), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(REG_ADDR_GPIO(gpio_index) + 1),
					  (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr,
				REG_ADDR_GPIO(gpio_index) + 1,
				val);
			return ret;
		}
	}
	if (gpio_mode & GPIO_RX_GMSL) {
		val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8,
					 (uint16_t)(REG_ADDR_GPIO(gpio_index) + 2));
		val &= (~GPIO_ID_MASK);
		val |= (gpio_id + GPIO_ID_OFFSET);
		vin_info("Serial RX bus:%d, mfp:%d, ser_addr:0x%x, reg_addr:0x%04x, val:0x%02x\n",
			bus, gpio_index, slave_addr, (uint16_t)(REG_ADDR_GPIO(gpio_index) + 2), (uint8_t)val);
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  (uint16_t)(REG_ADDR_GPIO(gpio_index) + 2),
					  (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr,
				(gpio_index * 3) + GPIO_BASE_REG + 2,
				val);
			return ret;
		}
	}

	if ((gpio_mode & GPIO_RX_GMSL) || (gpio_mode & GPIO_TX_GMSL))
	{
		val = GPIO_BASE_VAL | gpio_mode;
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  REG_ADDR_GPIO(gpio_index), (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr,
					GPIO_BASE_REG + (gpio_index * 3),
					val);
			return ret;
		}
	} else {
		val = GPIO_BASE_VAL;
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  REG_ADDR_GPIO(gpio_index), (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr,
					GPIO_BASE_REG + (gpio_index * 3),
					val);
			return ret;
		}
		usleep(5);
		val = GPIO_BASE_VAL | gpio_mode;
		ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
					  REG_ADDR_GPIO(gpio_index), (uint8_t)val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr,
					GPIO_BASE_REG + (gpio_index * 3),
					val);
			return ret;
		}
	}

	return ret;
}

int32_t serial_rclk_output(uint32_t bus, uint8_t slave_addr,
		uint8_t rclk_to_mfp, uint8_t mclk)
{
	int32_t ret = RET_OK;
	int32_t val;
	uint32_t setting_size = 0, *pdata = NULL;

	switch (mclk) {
		case 27:
			ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SER_PLL_SET_REG, SER_OUT27MHZ);
			break;
		case 24:
			ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8, SER_PLL_SET_REG, SER_OUT24MHZ);
			break;
		default:
			vin_err("serial %d@0x%02x Don't support mclk %dMhz\n",
				bus, slave_addr, mclk);
			return ret;
	}
	if(ret < 0) {
		vin_err("serial %d@0x%02x set rclk to mclk = %d fail\n",
			bus, slave_addr, mclk);
		return ret;
	}
	val = vin_i2c_read_retry(bus, slave_addr, REG16_VAL8, SER_PCLK_SET_REG);
	if(val < 0) {
		vin_err("read %d@0x%x reg 0x3f1 fail\n", bus, slave_addr);
		return ret;
	}
	val &= ~SER_PCLK_GPIO_MASK;
	val |= (rclk_to_mfp << 1);
	val |= SER_PCLKEN;
	ret = vin_i2c_write_retry(bus, slave_addr, REG16_VAL8,
				  SER_PCLK_SET_REG, (uint8_t)val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x3f1 val 0x%x fail\n", bus, slave_addr, val);
		return -RET_ERROR;
	}

	pdata = serial_rclk_output_enable;
	setting_size = sizeof(serial_rclk_output_enable) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("serial %d@0x%x rclk out config write enable fail\n",
			bus, slave_addr);
		return -RET_ERROR;
	}

	return ret;
}

static int32_t dual_patch_set(sensor_info_t *sensor_info, int32_t dual_patch_flag)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t deserial_addr = deserial_if->deserial_addr & SHIFT_8BIT;
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = deserial_if->bus_num;
	int32_t setting_size;

	ret = hb_vin_i2c_read_reg16_data8(bus, deserial_addr, MAX9296_RSTREG);
	if (ret < 0) {
		vin_err("sensor%d %s get %s dual link mode fail\n",
			sensor_info->port, sensor_info->sensor_name, deserial_if->deserial_name);
		return -1;
	}
	if (ret & MAX9296_AUTOLINK)
		return 0;
	if (dual_patch_flag == 1) {
		setting_size = sizeof(max9296_dual_patch) / sizeof(uint32_t) / 2;
		ret = vin_write_array(bus, serial_addr, REG16_VAL8, setting_size, max9296_dual_patch);
		if (ret < 0)
			vin_err("sensor%d %s set %s dual path config fail\n",
				sensor_info->port, sensor_info->sensor_name, deserial_if->deserial_name);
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

static int32_t dual_serial_i2c_addr_map(sensor_info_t *sensor_info, maxdes_ops_t *maxops)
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
	int32_t serial_type = vin_sensor_emode_parse(sensor_info, 'S');
	(void)memset((void *)&epipe_info, 0, sizeof(epipe_info));

	vin_info("sensor%d %s seriai i2c map 0x%x begain\n",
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

	if (maxops->get_pipe_info)
		(void)maxops->get_pipe_info(deserial_if, &epipe_info);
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
	if (ret > 0)
		enable_mask |= 0x3;
	else if (ret < 0)
		vin_err("deserial%d %s check %d state fail\n", deserial_if->index, deserial_if->deserial_name, check_id);
	// printf("enable_mask: 0x%x --> 0x%x\n", 1 << sensor_info->deserial_port, enable_mask);
	ret = maxops->link_enable(deserial_if, (uint8_t)enable_mask);
	if (ret < 0) {
		vin_err("deserial%d %s link %d enable fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	if (poc_addr == INVALID_POC_ADDR) {
		hb_vin_i2c_write_reg16_data8(bus, serial_addr, SERIAL_RESET_REG, SERIAL_RESET_VALUE);
		usleep(50*1000);
	}

	if (serial_type == MAX96701) {
		ret = gmsl1_serial_i2c_addr_map(bus, serial_addrh, serial_addr);
		if (ret < 0) {
			vin_err("sensor%d %s serial i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, serial_addrh, serial_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
		/* Map sensor addr */
		ret  = gmsl1_sensor_i2c_addr_map(bus, serial_addr, sensor_addrh, sensor_addr);
		if (ret < 0) {
			vin_err("sensor%d %s sensor i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, sensor_addrh, sensor_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
		/* Map eeprom addr */
		ret  = gmsl1_eeprom_i2c_addr_map(bus, serial_addr, eeprom_addrh, eeprom_addr);
		if (ret < 0) {
			vin_err("sensor%d %s eeprom i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, eeprom_addrh, eeprom_addr);
			hb_vin_i2c_unlock(bus);
		}
	} else {
		/* Map serial addr */
		ret = serial_i2c_addr_map(bus, serial_addrh, serial_addr);
		if (ret < 0) {
			vin_err("sensor%d %s serial i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, serial_addrh, serial_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
		/* Map sensor addr */
		ret  = sensor_i2c_addr_map(bus, serial_addr, sensor_addrh, sensor_addr);
		if (ret < 0) {
			vin_err("sensor%d %s sensor i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, sensor_addrh, sensor_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
		/* Map eeprom addr */
		ret  = eeprom_i2c_addr_map(bus, serial_addr, eeprom_addrh, eeprom_addr);
		if (ret < 0) {
			vin_err("sensor%d %s eeprom i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, eeprom_addrh, eeprom_addr);
			hb_vin_i2c_unlock(bus);
		}
	}

	/* max9296 reverse splitter mode patch config */
	if (strcmp(deserial_if->deserial_name, "max9296") == 0) {
		ret = dual_patch_set(sensor_info, dual_patch_flag);
		if (ret < 0) {
			vin_err("deserial%d %s serial dual patch config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			hb_vin_i2c_unlock(bus);
			return ret;
		}

		ret = maxops->link_enable(deserial_if, MAX9296_LINKALL);
		if (ret < 0) {
			vin_err("deserial%d %s link %d enable fail\n",
					deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
	}
	ret = vin_deserial_state_confirm(deserial_if, sensor_info->deserial_port);
	if (ret < 0)
		vin_err("deserial%d %s confirm %d state fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
	hb_vin_i2c_unlock(bus);
	return ret;
}


static int32_t quad_serial_i2c_addr_map(sensor_info_t *sensor_info, maxdes_ops_t *maxops)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint8_t serial_addr, sensor_addr, eeprom_addr;
	uint8_t poc_addr;
	uint8_t serial_addrh, sensor_addrh, eeprom_addrh;
	uint32_t bus;
	int32_t lock_timeout;
	deserial_pipe_info_t epipe_info;
	uint32_t enable_mask;
	int32_t i;
	int32_t serial_type = vin_sensor_emode_parse(sensor_info, 'S');
	(void)memset((void *)&epipe_info, 0, sizeof(epipe_info));

	vin_info("sensor%d %s serial i2c map 0x%x begin\n",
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
	if (maxops->get_pipe_info)
		(void)maxops->get_pipe_info(deserial_if, &epipe_info);
	lock_timeout = epipe_info.pipe_num * 500 - 100 + (20 * sensor_info->deserial_port);
	/* Link enable */
	ret = hb_vin_i2c_try_lock(bus, lock_timeout);
	if (ret < 0)
		return -1;

	ret = maxops->link_enable(deserial_if, (uint8_t)(1 << sensor_info->deserial_port));
	if (ret < 0) {
		vin_err("deserial%d %s link %d enable fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	if (poc_addr == INVALID_POC_ADDR) {
		hb_vin_i2c_write_reg16_data8(bus, serial_addr, SERIAL_RESET_REG, SERIAL_RESET_VALUE);
		usleep(50*1000);
	}
	// keep enable if other link is init
	enable_mask = REMTCH_MASK(sensor_info->deserial_port);
	for (i = 0; i < 4; i++) {
		ret = vin_deserial_state_check(deserial_if, i);
		if (ret > 0)
			enable_mask |= REMTCH_MASK(i);
		else if (ret < 0)
			vin_err("deserial%d %s check %d state fail\n",
				deserial_if->index, deserial_if->deserial_name, i);
	}
	if (maxops->remote_control != NULL) {
		ret = maxops->remote_control(deserial_if, enable_mask);
		if (ret < 0) {
			vin_err("deserial%d %s remount control channel set 0x%x fail\n",
				deserial_if->index, deserial_if->deserial_name, enable_mask);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
	}
	if (serial_type == MAX96701) {
		ret = gmsl1_serial_i2c_addr_map(bus, serial_addrh, serial_addr);
		if (ret < 0) {
			vin_err("sensor%d %s serial i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, serial_addrh, serial_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}

	} else {
		ret = serial_i2c_addr_map(bus, serial_addrh, serial_addr);
		if (ret < 0) {
			vin_err("sensor%d %s serial i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, serial_addrh, serial_addr);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
	}

	if (maxops->remote_control != NULL) {
		ret = maxops->remote_control(deserial_if, REMTCH_MASK_ALL);
		if (ret < 0) {
			vin_err("deserial%d %s remount control channel set 0x%x fail\n",
				deserial_if->index, deserial_if->deserial_name, REMTCH_MASK_ALL);
			hb_vin_i2c_unlock(bus);
			return ret;
		}
	}
	hb_vin_i2c_unlock(bus);

	if (serial_type == MAX96701) {
		/* Map sensor addr */
		ret  = gmsl1_sensor_i2c_addr_map(bus, serial_addr, sensor_addrh, sensor_addr);
		if (ret < 0) {
			vin_err("sensor%d %s sensor i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, sensor_addrh, sensor_addr);
			return ret;
		}
		/* Map eeprom addr */
		ret  = gmsl1_eeprom_i2c_addr_map(bus, serial_addr, eeprom_addrh, eeprom_addr);
		if (ret < 0) {
			vin_err("sensor%d %s eeprom i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, eeprom_addrh, eeprom_addr);
			return ret;
		}
	} else {
		/* Map sensor addr */
		ret  = sensor_i2c_addr_map(bus, serial_addr, sensor_addrh, sensor_addr);
		if (ret < 0) {
			vin_err("sensor%d %s sensor i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, sensor_addrh, sensor_addr);
			return ret;
		}
		/* Map eeprom addr */
		ret  = eeprom_i2c_addr_map(bus, serial_addr, eeprom_addrh, eeprom_addr);
		if (ret < 0) {
			vin_err("sensor%d %s eeprom i2c addr 0x%02x map 0x%02x fail\n",
				sensor_info->port, sensor_info->sensor_name, eeprom_addrh, eeprom_addr);
			return ret;
		}
	}

	ret = vin_deserial_state_confirm(deserial_if, sensor_info->deserial_port);
	if (ret < 0)
		vin_err("deserial%d %s confirm %d state fail\n",
			deserial_if->index, deserial_if->deserial_name, sensor_info->deserial_port);
	return ret;
}

static int32_t i2c_addr_map(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t bus;
	maxdes_ops_t *maxops;

	vin_info("sensor%d %s i2c map begain\n", sensor_info->port, sensor_info->sensor_name);
	if (deserial_if == NULL) {
		vin_err("sensor%d %s deserial info is null\n", sensor_info->port, sensor_info->sensor_name);
		return -1;
	}
	bus = deserial_if->bus_num;
	maxops = DESERIAL_MAXOPS(deserial_if);

	if (maxops == NULL) {
		vin_err("deserial%d %s ops is null\n", deserial_if->index, deserial_if->deserial_name);
		return -1;
	}

	/* map serial i2c addr */
	if (!strcmp(deserial_if->deserial_name, "max9296") ||
	    !strcmp(deserial_if->deserial_name, "max96718") ||
	    !strcmp(deserial_if->deserial_name, "max96714") ||
	    !strcmp(deserial_if->deserial_name, "max96792") ||
		!strcmp(deserial_if->deserial_name, "max96716")) {
		ret = dual_serial_i2c_addr_map(sensor_info, maxops);
	} else if (!strcmp(deserial_if->deserial_name, "max96712") ||
		   !strcmp(deserial_if->deserial_name, "max96722") ||
		   !strcmp(deserial_if->deserial_name, "max96724")) {
		ret = quad_serial_i2c_addr_map(sensor_info, maxops);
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

static int32_t serial_rclk_output_config(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint8_t serial_rclk_out = 0;
	uint8_t serial_addr = 0;
	uint32_t rclk_mfp = 0;
	int32_t mclk = 0;

	serial_rclk_out = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->serial_rclk_out;
	rclk_mfp = ((emode_data_t *)SENSOR_EMODE_DATA(sensor_info))->rclk_mfp;
	serial_addr = sensor_info->serial_addr;

	if (serial_rclk_out) {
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

	return 0;
}

int32_t max_serial_local_control_config(sensor_info_t *sensor_info, uint8_t enable)
{
	uint8_t serial_addr = sensor_info->serial_addr & SHIFT_8BIT;
	uint32_t bus = sensor_info->bus_num;
	int32_t val = 0, ret = 0;

	val = vin_i2c_read_retry(bus, serial_addr, REG16_VAL8,
					 SER_LOCAL_CC_REG);
	if (val < 0) {
		vin_err("read serial %d@0x%02x SER_LOCAL_CC_REG reg fail\n", bus, serial_addr);
		return -1;
	}

	if (enable) {
		val &= (~BIT(5));
	} else {
		val |= BIT(5);
	}
	ret = vin_i2c_write_retry(bus, serial_addr, REG16_VAL8,
					  SER_LOCAL_CC_REG,
					  (uint8_t)val);
	if (ret < 0) {
		vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			serial_addr, SER_LOCAL_CC_REG, val);
		return ret;
	}

	return 0;
}

int32_t max_serial_init(sensor_info_t *sensor_info)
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

	ret = i2c_addr_map(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s i2c addr map fail\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}

	if (!strcmp(sensor_info->sensor_name, "ovx8dstd") ) 
	{
		// max96717 config
		vin_info("ovx8dstd swap data lane!!!\n");
		setting_size = sizeof(max96717_swap_data_lane_a) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr,
					REG16_VAL8, setting_size, max96717_swap_data_lane_a);
		if(ret < 0){
			vin_err("max96717 swap data lane fail!!!\n");
			return ret;
		}
		usleep(1000);

		setting_size = sizeof(max96717_swap_data_lane_b) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr,
					REG16_VAL8, setting_size, max96717_swap_data_lane_b);
		if(ret < 0){
			vin_err("max96717 swap data lane fail!!!\n");
			return ret;
		}
		usleep(1000);

		setting_size = sizeof(max96717_swap_data_lane_c) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr,
					REG16_VAL8, setting_size, max96717_swap_data_lane_c);
		if(ret < 0){
			vin_err("max96717 swap data lane fail!!!\n");
			return ret;
		}
		usleep(1000);

		setting_size = sizeof(max96717_swap_data_lane_d) / sizeof(uint32_t) / 2;
		ret = vin_write_array(sensor_info->bus_num, sensor_info->serial_addr,
					REG16_VAL8, setting_size, max96717_swap_data_lane_d);
		if(ret < 0){
			vin_err("max96717 swap data lane fail!!!\n");
		}
		usleep(1000);
	}

	/* Serial pipeline config */
	ret = serial_pipeline_init(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s serial pipeline init fail\n",
			sensor_info->port, sensor_info->sensor_name);
		return ret;
	}
	intf_type = vin_sensor_emode_parse(sensor_info, 'I');
	if (intf_type < 0) {
		if (intf_type == -FLAG_NOT_FIND) {
			vin_dbg("sensor%d %s is not the type that find\n",
				sensor_info->port, sensor_info->sensor_name);
		}
	} else if (intf_type == 1) {
		vin_dbg("sensor%d %s is dvp sensor\n",
			sensor_info->port, sensor_info->sensor_name);
		ret = dvp_sensor_serial_init(sensor_info);
		if (ret < 0) {
			vin_err("sensor%d %s serial pipeline init fail\n",
				sensor_info->port, sensor_info->sensor_name);
			return ret;
		}
	}

	if (!strcmp(deserial_if->deserial_name, "max9296") ||
		!strcmp(deserial_if->deserial_name, "max96718") ||
		!strcmp(deserial_if->deserial_name, "max96714") ||
		!strcmp(deserial_if->deserial_name, "max96792") ||
		!strcmp(deserial_if->deserial_name, "max96716")) {
		ret = serial_pipe_stream_id_config(bus, serial_addr, (uint8_t)(sensor_info->deserial_port + 1));
		if (ret < 0) {
			vin_err("sensor%d %s serial_pipe_stream_id_config fail\n",
				sensor_info->port, sensor_info->sensor_name);
			return ret;
		}
	}

	ret = serial_rclk_output_config(sensor_info);
	if (ret < 0) {
		vin_err("sensor%d %s serial_rclk_output_config fail \n",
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
	ret = max_serial_local_control_config(sensor_info, 0);	// rst should disable local i2c 10ms，otherwise mbist error will occur
	if (ret < 0) {
		vin_err("port:%02d serial local control disable fail\n", sensor_info->port);
		return ret;
	}
	ret = max_serial_mfp_config(bus, serial_addr,
				(uint8_t)rst_mfp, GPIO_OUT_HIGH, 0);
	if (ret < 0) {
		vin_err("sensor%d %s serial mfp %d config error, sensor reset fail\n",
			sensor_info->port, sensor_info->sensor_name, rst_mfp);
		return ret;
	}
	usleep(20 *1000);
	ret = max_serial_local_control_config(sensor_info, 1);
	if (ret < 0) {
		vin_err("port:%02d serial local control enable fail\n", sensor_info->port);
		return ret;
	}
	usleep(80 *1000);

	return ret;
}

int32_t max_serial_errb_mfp_map(sensor_info_t *sensor_info)
{
	int32_t ret = -1;
	int32_t ser_errb_mfp = 0;
	uint8_t des_link = 0;
	maxdes_ops_t *maxops = NULL;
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
	maxops = DESERIAL_MAXOPS(deserial_if);
	ser_errb_mfp = vin_sensor_emode_parse(sensor_info, 'E');
	if (ser_errb_mfp < 0)
		return ser_errb_mfp;

	des_link = sensor_info->deserial_port;
	vin_info("sensor%d %s errb map des_link:%d, serial_errb_mfp:%d\n",
		sensor_info->port, sensor_info->sensor_name, des_link, ser_errb_mfp);
	ret = maxops->mfp_cfg(deserial_if, GPIO_RX_GMSL, ser_errb_mfp, des_link);
	if (ret < 0) {
		vin_err("deserial%d %s link %d camerr_pin %d config fail\n",
			deserial_if->index, deserial_if->deserial_name, des_link, ser_errb_mfp);
		return ret;
	}
	ret = max_serial_mfp_config(sensor_info->bus_num, serial_addr,
				ser_errb_mfp, GPIO_TX_GMSL, des_link);
	if (ret < 0) {
		vin_err("sensor%d %s serial mfp %d config fail\n",
			sensor_info->port, sensor_info->sensor_name, ser_errb_mfp);
		return ret;
	}

	return ret;
}



#ifdef CAM_DIAG
static void max_sub_node_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, bit_field, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = sensor_info->port + 1;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			m_diag_id = CAM_SER_DIAG_ID(entry_num, sub_node.subtype, sub_node.subid);
			m_port_mask = 0x0F;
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

static void max_node_init(sensor_info_t *sensor_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, bit_field, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node = NULL;
	entry_num = sensor_info->port + 1;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			m_diag_id = CAM_SER_DIAG_ID(entry_num, node.subtype, node.subid);
			m_port_mask = 0x0F;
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

static void max_inject_pf(struct diag_node_info_s * node, int32_t inject)
{
	vin_info("diag_id 0x%x, %s\n", node->diag_id, inject ? "inject":"disable");
}

static int32_t max_mipi_err_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg, ret;
	unsigned char val[PHY_LP_ERR_SER_MAX96717REG_N];
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	reg = PHY_LP_ERR_SER_MAX96717REG;

	ret = vin_i2c_read_block_retry(bus, dev, REG16_VAL8, reg, val, PHY_LP_ERR_SER_MAX96717REG_N);
	if (ret < 0) {
		vin_err("max serial port:%d read mipi err reg error\n", DIAG_SNR_PORT(node->diag_id));
		return ret;
	} else {
		for (i = 0; i < PHY_LP_ERR_SER_MAX96717REG_N; i++) {
			if (val[i] != 0)
				vin_info("[port%d] max_mipi_err_fault reg %#x, value  0x%x\n",
					DIAG_SNR_PORT(node->diag_id), (reg + 0x4u*i), val[i]);
		}
	}
	return 0;
}

int32_t test_max_mipi_err_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	// TODO: mipi err inject?
	max_inject_pf(node, inject);
	return 0;
}

static void max_mipi_err_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x1;  // bit0, mipi_err
	sub_node_info.reg_addr = 0x1f;  // mipi_err
	sub_node_info.subid = MAX96717_SER_MIPI_ERR;
	sub_node_info.subtype = SER_MIPI_ERR_FLAG;
	sub_node_info.fault_clear = max_mipi_err_fault_clear;
	sub_node_info.cb_data = (void*)sensor_info;
	sub_node_info.test_fault_inject = test_max_mipi_err_fault_inject;
	if (parent_node == NULL) {
		max_node_init(sensor_info, sub_node_info);
	} else {
		max_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
}

static int32_t max_post_err_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	reg = POST_MLBIST_SER_MAX96717REG;

	// TODO: post err clear?
	vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
	return 0;
}

int32_t test_max_post_err_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	// TODO: post err inject?
	max_inject_pf(node, inject);
	return 0;
}

static void max_post_err_diag_init(sensor_info_t *sensor_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0xe0;  // bit7~5, post done
	sub_node_info.reg_addr = 0x1d20;  // post done
	sub_node_info.subid = MAX96717_SER_POST_ERR;
	sub_node_info.subtype = SER_POST_ERR_FLAG;
	sub_node_info.fault_clear = max_post_err_fault_clear;
	sub_node_info.cb_data = (void*)sensor_info;
	sub_node_info.test_fault_inject = test_max_post_err_fault_inject;
	if (parent_node == NULL) {
		max_node_init(sensor_info, sub_node_info);
	} else {
		max_sub_node_init(sensor_info, parent_node, sub_node_info);
	}
}

int32_t max_serial_diag_nodes_init(sensor_info_t *sensor_info)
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
	if (ser_model != (int32_t)MAX96717 && ser_model != (int32_t)MAX96717F)
		return RET_OK;

	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_SER_DIAG_ID((uint8_t)entry_num, SER_ERRB, MAX96717_SER_ERRB);
			// parent_node1->port_mask = vin_port_mask_of_des(max96712_info, LINK_MASK_ALL);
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
	max_mipi_err_diag_init(sensor_info, parent_node);
	max_post_err_diag_init(sensor_info, parent_node);

	vin_info("port%d %s , ser_model = %d, gpio_index = %d serial diag end\n",
		sensor_info->port, sensor_info->sensor_name, ser_model, gpio_index);
	return ret;
}
#endif
