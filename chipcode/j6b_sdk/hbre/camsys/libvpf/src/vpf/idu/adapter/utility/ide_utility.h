//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef IDE_UTILITY_H
#define IDE_UTILITY_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define GPIO_HIGH			(1)
#define GPIO_LOW			(0)
#define REG_WIDTH_16BIT		(16)
#define REG_WIDTH_8BIT		(8)
#define I2C_BUS				(0)
#define SPI_BUS				(1)
#define SETTING_STEP		(2)

enum IDE_STATUS{
	IDE_INIT = 1,
	IDE_DEINIT,
	IDE_START,
	IDE_STOP,
	IDE_POWERON,
	IDE_POWEROFF
};

struct ide_i2c_t {
	uint32_t i2c_addr;
	uint32_t reg_size;
	uint32_t reg;
	uint32_t data;
};

struct ide_spi_t {
	uint64_t tx_buf;
	uint64_t rx_buf;
	uint32_t reg;
	uint32_t reg_size;
	uint32_t len;
	uint32_t data;
	uint32_t speed_hz;
	uint32_t bits_per_word;
};

void ide_doffset(uint32_t *x, uint32_t n);
int32_t ide_power_ctrl(uint32_t gpio, int32_t on_off, int32_t power_delay);
int32_t ide_i2c_read16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr);
int32_t ide_i2c_read8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr);
int32_t ide_i2c_write16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint16_t value);
int32_t ide_i2c_write8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint8_t value);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_write_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ide_i2c_read_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size);
int32_t ide_write_array(int32_t bus, uint32_t i2c_addr, int32_t reg_width, int32_t setting_size, uint32_t *cam_setting);

#ifdef __cplusplus
}
#endif
#endif
