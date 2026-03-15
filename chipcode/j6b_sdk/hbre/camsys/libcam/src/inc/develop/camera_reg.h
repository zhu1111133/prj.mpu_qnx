//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_reg.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef __CAMERA_REG_H__
#define __CAMERA_REG_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef RLC_SERDES_SUPPORT
#define CAM_I2C_RETRY_MAX	10
#define CAM_I2C_RETRY_SLEEP_MS	20
#else
#define CAM_I2C_RETRY_MAX	20
#define CAM_I2C_RETRY_SLEEP_MS	10
#endif

#define DELAY_FLAG              (0xFFFFU)

#define REG_WIDTH_16bit 16U
#define REG_WIDTH_8bit 8U
// #define I2C_BUS  0
// #define SPI_BUS  1

#define REG8_VAL16  4u
#define REG16_VAL16 3u
#define REG16_VAL8  2u
#define REG8_VAL8   1u

typedef struct _x2_camera_i2c_t {
	uint32_t i2c_addr;
	uint32_t reg_size;
	uint32_t reg;
	uint32_t data;
} x2_camera_i2c_t;

extern int32_t camera_reg_i2c_read8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr);
extern int32_t camera_reg_i2c_read16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr);
extern int32_t camera_reg_i2c_read_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size);
extern int32_t camera_reg_i2c_write8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint8_t value);
extern int32_t camera_reg_i2c_write16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint16_t value);
extern int32_t camera_reg_i2c_write_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size);

extern int32_t camera_reg_i2c_write8_s(uint32_t bus, uint32_t i2c_addr, uint32_t reg_addr,
			uint32_t reg_width, int32_t bit_mask, uint32_t value);
extern int32_t camera_reg_i2c_bit_write8(uint32_t bus, uint32_t i2c_addr, uint32_t reg_addr,
			uint32_t reg_width, int32_t bit_mask, uint32_t value);
extern int32_t camera_reg_i2c_bit_array_write8(uint32_t bus, uint32_t i2c_addr,  uint32_t reg_width,
			int32_t setting_size, uint32_t *cam_setting);
extern int32_t camera_reg_i2c_write_array(uint32_t bus, uint32_t i2c_addr, int32_t reg_width, int32_t setting_size, uint32_t *cam_setting);

extern int32_t camera_reg_i2c_read_retry(uint32_t bus, uint8_t i2c_addr,
			int32_t reg_width, uint16_t reg_addr);
extern int32_t camera_reg_i2c_read_block_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
			uint16_t reg_addr, unsigned char *value, uint32_t count);
extern int32_t camera_reg_i2c_write_retry(uint32_t bus, uint8_t i2c_addr,
			int32_t reg_width, uint16_t reg_addr, uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_REG_H__ */
