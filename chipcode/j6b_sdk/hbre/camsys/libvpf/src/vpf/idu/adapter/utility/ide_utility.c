//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/file.h>
#ifdef __QNX__
#include <hw/i2c.h>
#endif
#include <dlfcn.h>

#include <hbn_idu_vnode.h>
#include "ide_utility.h"
#include "ide_gpio.h"
#include "ide_i2c.h"
#include "vpf_log.h"

#define IDE_I2C_DELAY		(0xffffU)

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void ide_doffset(uint32_t *x, uint32_t n)
{
	switch (n) {
	case 2:
		*x = ((((*x) & 0xff00U) >> 8U) | (((*x) & 0xffU) << 8U));
		break;
	case 3:
		*x = (((*x) & 0x0000ff00U) + (((*x) & 0xff0000U) >> 16U) + (((*x) & 0xffU) << 16U));
		break;
	case 4:
		*x = ((((((*x) & 0xff000000U) >> 8U) + (((*x) & 0xff0000U) << 8U)) >> 16U) |
			(((((*x) & 0xff00U) >> 8U) + (((*x) & 0xffU) << 8U)) << 16U));
		break;
	default:
		*x = 0U;
		break;
	}
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ide_power_ctrl(uint32_t gpio, int32_t on_off, int32_t power_delay)
{
	int32_t ret = HB_DISP_SUCCESS;

	ret = ide_gpio_export(gpio);
	if(ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio-%d export fail, ret= %d\n", gpio, ret);
		return ret;
	}
	usleep((uint32_t)power_delay * 1000u);

	ret = ide_gpio_set_dir(gpio, 1);
	if(ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("gpio-%d set dir fail, ret= %d\n", gpio, ret);
		ide_gpio_unexport(gpio);
		return ret;
	}
	if(GPIO_HIGH == on_off) {
		ide_gpio_set_value(gpio, 1);
	} else {
		ide_gpio_set_value(gpio, 0);
	}
	usleep((uint32_t)power_delay * 1000u);
	ide_gpio_unexport(gpio);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t ide_write_array(int32_t bus, uint32_t i2c_addr, int32_t reg_width, int32_t setting_size, uint32_t *ide_setting)
{
	struct ide_i2c_t i2c_cfg;
	int32_t ret = HB_DISP_SUCCESS, i, k;

	i2c_cfg.i2c_addr = i2c_addr;
	i2c_cfg.reg_size = (uint32_t)reg_width;

	for(i = 0; i < setting_size; i++) {
		i2c_cfg.reg = ide_setting[SETTING_STEP * i];
		i2c_cfg.data = ide_setting[SETTING_STEP * i + 1];
		if (i2c_cfg.reg == IDE_I2C_DELAY) {
			usleep(i2c_cfg.data * 1000U);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_dbg("%s sleep %dms\n", __func__, i2c_cfg.data);
			continue;
		}
		if (i2c_cfg.reg_size == (uint32_t)REG_WIDTH_16BIT)
			ret = ide_i2c_write_reg16_data8(bus, (uint8_t)i2c_cfg.i2c_addr,
						(uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
		else
			ret = ide_i2c_write_reg8_data8(bus, (uint8_t)i2c_cfg.i2c_addr,
					(uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
		k = IDE_I2C_RETRY_MAX;
		while (ret < 0 && k-- > 0) {
			if (k % 10 == 9)
				usleep(200 * 1000);
			if (i2c_cfg.reg_size == (uint32_t)REG_WIDTH_16BIT)
				ret = ide_i2c_write_reg16_data8(bus, (uint8_t)i2c_cfg.i2c_addr,
						(uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			else
				ret = ide_i2c_write_reg8_data8(bus, (uint8_t)i2c_cfg.i2c_addr,
						(uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			usleep(20u * 1000u);
		}
		if (ret < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("ide write 0x%2x fail \n", i2c_cfg.reg);
			break;
		}
	}

	return ret;
}

#ifndef __QNX__
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_write_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret = HB_DISP_SUCCESS;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_block_reg16(bus, (uint8_t)device_addr, (uint16_t)reg_addr, buffer, (uint32_t)size);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_block_reg8(bus, (uint8_t)device_addr, (uint16_t)reg_addr, buffer, size);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_read_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret = HB_DISP_SUCCESS;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_read_block_reg16(bus, (uint8_t)device_addr, (uint16_t)reg_addr, buffer, size);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_read_block_reg8(bus, (uint8_t)device_addr, (uint16_t)reg_addr, buffer, size);
	}

	return ret;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_write16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint16_t value)
{
	int32_t ret = HB_DISP_SUCCESS;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_reg16_data16(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_reg8_data16(bus, (uint8_t)sensor_addr,(uint16_t)reg_addr, value);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_write8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint8_t value)
{
	int32_t ret = HB_DISP_SUCCESS;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_reg16_data8(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		ret = ide_i2c_write_reg8_data8(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_read16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr)
{
	int32_t val = 0;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		val = ide_i2c_read_reg16_data16(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		val = ide_i2c_read_reg8_data16(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_log(" reg_addr 0x%x val 0x%x\n", reg_addr, val);

	return val;
}

/*addr: 8 or 16BIT, read data: 8BIT*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ide_i2c_read8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr)
{
	int32_t val = 0;

	if(reg_width == REG_WIDTH_16BIT) {
		if(reg_addr > 0xffffU)
			return -HB_DISP_FAILED;
		val = ide_i2c_read_reg16_data8(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	} else {
		if(reg_addr > 0xffU)
			return -HB_DISP_FAILED;
		val = ide_i2c_read_reg8_data8(bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	}

	return val;
}
