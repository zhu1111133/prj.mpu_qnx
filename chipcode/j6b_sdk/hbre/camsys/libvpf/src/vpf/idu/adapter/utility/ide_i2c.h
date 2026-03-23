//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef IDE_I2C_H
#define IDE_I2C_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define IDE_FD_NUMBER 10
#define IDE_FD_INIT_VAL {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1}

#define I2C_REG8_VAL16  4u
#define I2C_REG16_VAL16 3u
#define I2C_REG16_VAL8  2u
#define I2C_REG8_VAL8   1u

#define IDE_I2C_RETRY_MAX	10
#define IDE_I2C_RETRY_SLEEP_MS	20

int32_t ide_i2c_init(int32_t bus);
int32_t ide_i2c_deinit(int32_t bus);

int32_t ide_i2c_read_reg16_data16(int32_t fd, uint8_t i2c_addr, uint16_t reg_addr);
int32_t ide_i2c_read_reg16_data8(int32_t fd, uint8_t i2c_addr, uint16_t reg_addr);
int32_t ide_i2c_read_reg8_data8(int32_t fd, uint8_t i2c_addr, uint16_t reg_addr);
int32_t ide_i2c_read_reg8_data16(int32_t fd, uint8_t i2c_addr, uint16_t reg_addr);
int32_t ide_i2c_write_reg16_data16(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value);
int32_t ide_i2c_write_reg16_data8(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value);
int32_t ide_i2c_write_reg8_data16(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, uint16_t value);
int32_t ide_i2c_write_reg8_data8(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, uint8_t value);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_read_block_reg16(int32_t fd, uint8_t i2c_addr,
			uint16_t reg_addr, char *buf, uint32_t count);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_read_block_reg8(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_write_block_reg16(int32_t fd, uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_write_block_reg8(int32_t fd,	uint8_t i2c_addr,
		uint16_t reg_addr, char *buf, uint32_t count);
int32_t ide_reg_i2c_read_retry(int32_t bus, uint8_t i2c_addr, int32_t reg_width, uint16_t reg_addr);
int32_t ide_reg_i2c_write_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
			uint16_t reg_addr, uint16_t value);

#ifdef __cplusplus
}
#endif

#endif
