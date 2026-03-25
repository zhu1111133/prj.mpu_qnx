//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_i2c.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_reg"

#include "hb_camera_error.h"

#include "camera_reg.h"
#include "camera_i2c.h"
#include "camera_log.h"
#include "camera_sys.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_read8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr)
{
	int32_t val = 0;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		val = camera_i2c_read_reg16_data8((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		val = camera_i2c_read_reg8_data8((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	}
	return val;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_read16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr)
{
	int32_t val = 0;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		val = camera_i2c_read_reg16_data16((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		val = camera_i2c_read_reg8_data16((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr);
	}
	return val;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_read_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret = RET_OK;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_read_block_reg16((uint32_t)bus, (uint8_t)device_addr, (uint16_t)reg_addr, (uint8_t *)buffer, size);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_read_block_reg8((uint32_t)bus, (uint8_t)device_addr, (uint16_t)reg_addr, (uint8_t *)buffer, size);
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write8(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint8_t value)
{
	int32_t ret = RET_OK;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_reg16_data8((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_reg8_data8((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write16(int32_t bus, int32_t reg_width, int32_t sensor_addr, uint32_t reg_addr, uint16_t value)
{
	int32_t ret = RET_OK;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_reg16_data16((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_reg8_data16((uint32_t)bus, (uint8_t)sensor_addr, (uint16_t)reg_addr, value);
	}
	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write_block(int32_t bus, int32_t reg_width, int32_t device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t ret = RET_OK;

	if(reg_width == (int32_t)REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_block_reg16((uint32_t)bus, (uint8_t)device_addr, (uint16_t)reg_addr, (const char *)buffer, size);
	} else {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		ret = camera_i2c_write_block_reg8((uint32_t)bus, (uint8_t)device_addr, (uint16_t)reg_addr, (uint8_t *)buffer, size);
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write8_s(uint32_t bus, uint32_t i2c_addr, uint32_t reg_addr,
		uint32_t reg_width, int32_t bit_mask, uint32_t value)
{
	int32_t ret = RET_OK, lock_ret = RET_OK;
	uint8_t val = 0;
	uint32_t read_value = 0;

	cam_dbg("write8_s %d@0x%02x: width %d reg 0x%x bit_mask 0x%x value %d\n",
		bus, i2c_addr, reg_width, reg_addr, bit_mask, value);
	if(reg_width == REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		lock_ret = camera_i2c_lock(bus);
		if (lock_ret <0)
			return lock_ret;
		/* read reg */
		ret = camera_i2c_read_reg16_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr);
		if (ret < 0) {
			cam_err("write8_s %d@0x%02x read 0x%04x failed ret %d\n",
				bus, i2c_addr, reg_addr, ret);
			camera_i2c_unlock(bus);
			return ret;
		}

		/* set value */
		read_value = (uint32_t)ret & (~(uint32_t)bit_mask);	 // clear bit_mask to 0 for read value
		value &= (uint32_t)bit_mask;	 // except bit_mask other bit cleraed to 0 for value
		val = (uint8_t)read_value | (uint8_t)value;

		/* write reg */
		ret = camera_i2c_write_reg16_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr, val);
		if (ret < 0)
			cam_err("write8_s %d@0x%02x write 0x%04x=0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, val, ret);
		else
			cam_info("write8_s %d@0x%02x: 0x%04x=0x%02x\n",
				bus, i2c_addr, reg_addr, val);
		lock_ret = camera_i2c_unlock(bus);
	} else if (reg_width == REG_WIDTH_8bit) {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		lock_ret = camera_i2c_lock(bus);
		if (lock_ret < 0)
			return lock_ret;
		/* read reg value */
		ret = camera_i2c_read_reg8_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr);
		if (ret < 0) {
			cam_err("write8_s %d@0x%02x read 0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, ret);
			camera_i2c_unlock(bus);
			return ret;
		}

		/* set value */
		read_value = (uint32_t)ret & (~(uint32_t)bit_mask);	 // clear bit_mask to 0 for read value
		value &= (uint32_t)bit_mask;	 // except bit_mask other bit cleraed to 0 for value
		val = (uint8_t)read_value | (uint8_t)value;

		/* write reg */
		ret = camera_i2c_write_reg8_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr, val);
		if (ret < 0)
			cam_err("write8_s %d@0x%02x write 0x%02x=0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, val, ret);
		else
			cam_info("write8_s %d@0x%02x: 0x%02x=0x%02x\n",
				bus, i2c_addr, reg_addr, val);
		lock_ret = camera_i2c_unlock(bus);
	} else {
		cam_err("write8_s %d@0x%02x: reg_width %d invalid\n", bus, i2c_addr, reg_width);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}
	return ret + lock_ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_bit_write8(uint32_t bus, uint32_t i2c_addr, uint32_t reg_addr,
			   uint32_t reg_width, int32_t bit_mask, uint32_t value)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t read_value = 0;

	cam_dbg("write8 %d@0x%02x: width %d reg 0x%x bit_mask 0x%x value %d\n",
		bus, i2c_addr, reg_width, reg_addr, bit_mask, value);
	if(reg_width == REG_WIDTH_16bit) {
		if(reg_addr > 0xffffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		/* read reg */
		ret = camera_i2c_read_reg16_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr);
		if (ret < 0) {
			cam_err("write8 %d@0x%02x read 0x%04x failed ret %d\n",
				bus, i2c_addr, reg_addr, ret);
			return ret;
		}

		/* set value */
		read_value = (uint32_t)ret & (~(uint32_t)bit_mask);	 // clear bit_mask to 0 for read value
		value &= (uint32_t)bit_mask;	 // except bit_mask other bit cleraed to 0 for value
		val = (uint8_t)read_value | (uint8_t)value;

		/* write reg */
		ret = camera_i2c_write_reg16_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr, val);
		if (ret < 0)
			cam_err("write8 %d@0x%02x write 0x%04x=0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, val, ret);
		else
			cam_info("write8 %d@0x%02x: 0x%04x=0x%02x\n",
				bus, i2c_addr, reg_addr, val);
	} else if (reg_width == REG_WIDTH_8bit) {
		if(reg_addr > 0xffU)
			return -HBN_STATUS_CAM_INVALID_PARAMETER;
		/* read reg value */
		ret = camera_i2c_read_reg8_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr);
		if (ret < 0) {
			cam_err("write8 %d@0x%02x read 0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, ret);
			return ret;
		}

		/* set value */
		read_value = (uint32_t)ret & (~(uint32_t)bit_mask);	 // clear bit_mask to 0 for read value
		value &= (uint32_t)bit_mask;	 // except bit_mask other bit cleraed to 0 for value
		val = (uint8_t)read_value | (uint8_t)value;

		/* write reg */
		ret = camera_i2c_write_reg8_data8(bus, (uint8_t)i2c_addr, (uint16_t)reg_addr, val);
		if (ret < 0)
			cam_err("write8 %d@0x%02x write 0x%2x=0x%02x failed ret %d\n",
				bus, i2c_addr, reg_addr, val, ret);
		else
			cam_info("write8 %d@0x%02x: 0x%02x=0x%02x\n",
				bus, i2c_addr, reg_addr, val);
	} else {
		cam_err("write8 %d@0x%02x: reg_width %d invalid\n", bus, i2c_addr, reg_width);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}
	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_bit_array_write8(uint32_t bus, uint32_t i2c_addr,  uint32_t reg_width,
							     int32_t setting_size, uint32_t *cam_setting)
{
	x2_camera_i2c_t i2c_cfg;
	uint32_t bitmask;
	int32_t ret = RET_OK, i, k;

	// i2c_cfg.i2c_addr = i2c_addr;
	// i2c_cfg.reg_size = (uint32_t)reg_width;

	for(i = 0; i < setting_size; i++) {
		i2c_cfg.reg = cam_setting[3 * i];
		bitmask = cam_setting[3 * i + 1];
		i2c_cfg.data = cam_setting[3 * i + 2];
		if (DELAY_FLAG == i2c_cfg.reg) {
			continue;
		}
		k = CAM_I2C_RETRY_MAX;
		do {
			ret = camera_reg_i2c_bit_write8(bus, i2c_addr, i2c_cfg.reg, reg_width,
										(int32_t)bitmask, i2c_cfg.data);
			if (ret == RET_OK) {
				cam_dbg("rega bW8 %d@0x%02x: 0x%2x = 0x%02x M 0x%02x\n",
					bus, i2c_addr,  i2c_cfg.reg, i2c_cfg.data, bitmask);
				break;
			} else {
				cam_warn("rega bW8 %d@0x%02x: 0x%2x = 0x%02x M 0x%02x retry %d\n",
					bus, i2c_addr,  i2c_cfg.reg, i2c_cfg.data, bitmask, CAM_I2C_RETRY_MAX + 1 - k);
			}
			if (k > 0)
				camera_sys_msleep(CAM_I2C_RETRY_SLEEP_MS);
		} while (k--); /* bad case: write 10 time in case of fail */

		if (ret < 0) {
			cam_err("rega bW8 %d@0x%02x: 0x%2x = 0x%02x M 0x%02x failed\n",
				bus, i2c_addr,  i2c_cfg.reg, i2c_cfg.data, bitmask);
			break;
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write_array(uint32_t bus, uint32_t i2c_addr, int32_t reg_width, int32_t setting_size, uint32_t *cam_setting)
{
	x2_camera_i2c_t i2c_cfg;
	int32_t ret = RET_OK, i, k, al, dl;

	i2c_cfg.i2c_addr = i2c_addr;
	i2c_cfg.reg_size = (uint32_t)reg_width;

	for(i = 0; i < setting_size; i++) {
		i2c_cfg.reg = cam_setting[2 * i];
		i2c_cfg.data = cam_setting[2 * i + 1];
		if (DELAY_FLAG == i2c_cfg.reg) {
            camera_sys_msleep((uint32_t)i2c_cfg.data);
            continue;
        }

		k = CAM_I2C_RETRY_MAX;
		do {
			if (i2c_cfg.reg_size == REG16_VAL16) {
				al = 16;
				dl = 16;
				ret = camera_i2c_write_reg16_data16(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint16_t)i2c_cfg.data);
			} else if (i2c_cfg.reg_size == REG16_VAL8) {
				al = 16;
				dl = 8;
				ret = camera_i2c_write_reg16_data8(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			} else {
				al = 8;
				dl = 8;
				ret = camera_i2c_write_reg8_data8(
					(uint32_t)bus, (uint8_t)i2c_cfg.i2c_addr, (uint16_t)i2c_cfg.reg, (uint8_t)i2c_cfg.data);
			}

			if (ret == RET_OK) {
				cam_dbg("rega W%d %d@0x%02x: 0x%0*x = 0x%0*x\n",
					al, bus, i2c_addr, al / 4, i2c_cfg.reg, dl / 4, i2c_cfg.data);
				break;
			} else {
				cam_warn("rega W%d %d@0x%02x: 0x%0*x = 0x%0*x retry %d\n",
					al, bus, i2c_addr, al / 4, i2c_cfg.reg, dl / 4, i2c_cfg.data,
					CAM_I2C_RETRY_MAX + 1 - k);
			}

			if (k > 0)
				camera_sys_msleep(CAM_I2C_RETRY_SLEEP_MS);
		} while (k--); /* bad case: write 10 time in case of fail */

		if (ret < 0) {
			cam_dbg("rega W%d %d@0x%02x: 0x%0*x = 0x%0*x ret %d\n",
				al, bus, i2c_addr, al / 4, i2c_cfg.reg, dl / 4, i2c_cfg.data, ret);
			break;
		}
	}
	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_read_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width, uint16_t reg_addr)
{
	int32_t ret = RET_OK;
	int32_t k, al = 16, dl;

	k = CAM_I2C_RETRY_MAX;
	do {
		if (reg_width == (int32_t)REG16_VAL16) {
			al = 16;
			dl = 16;
			ret = camera_i2c_read_reg16_data16(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)REG16_VAL8) {
			al = 16;
			dl = 8;
			ret = camera_i2c_read_reg16_data8(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)REG8_VAL8) {
			al = 8;
			dl = 8;
			ret = camera_i2c_read_reg8_data8(bus, i2c_addr, reg_addr);
		} else if (reg_width == (int32_t)REG8_VAL16) {
			al = 8;
			dl = 16;
			ret = camera_i2c_read_reg8_data16(bus, i2c_addr, reg_addr);
		} else {
			cam_err("reg R%d %d@0x%02x: reg_width %d invalid\n", al, bus, i2c_addr, reg_width);
			return -HBN_STATUS_CAM_NOT_SUPPORT;
		}
		if (ret >= 0) {
			cam_dbg("reg R%d %d@0x%02x: 0x%0*x = 0x%0*x\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, ret);
			break;
		} else {
			cam_warn("reg R%d %d@0x%02x: 0x%0*x retry %d\n",
				al, bus, i2c_addr, al / 4, reg_addr, CAM_I2C_RETRY_MAX + 1 - k);
		}
		if (k > 0)
			camera_sys_msleep(CAM_I2C_RETRY_SLEEP_MS);
	} while (k--);

	if (ret < 0)
		cam_err("reg R%d %d@0x%02x: 0x%0*x failed\n",
			al, bus, i2c_addr, al / 4, reg_addr);
	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_read_block_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
			uint16_t reg_addr, unsigned char *value, uint32_t count)
{
	int32_t ret = RET_OK;
	int k;

	k = CAM_I2C_RETRY_MAX;
	do {
		if ((reg_width == (int32_t)REG16_VAL16) || (reg_width == (int32_t)REG16_VAL8)) {
			ret = camera_i2c_read_block_reg16(bus, i2c_addr, reg_addr, value, count);
		} else if (reg_width == (int32_t)REG8_VAL8) {
			ret = camera_i2c_read_block_reg8(bus, i2c_addr, reg_addr, value, count);
		} else {
			cam_err("regb R%d %d@0x%02x: reg_width %d invalid\n", count, bus, i2c_addr, reg_width);
			return -HBN_STATUS_CAM_NOT_SUPPORT;
		}
		if (ret >= 0) {
			cam_dbg("regb R%d %d@0x%02x: 0x%x\n", count, bus, i2c_addr, reg_addr);
			break;
		} else {
			cam_warn("regb R%d %d@0x%02x: 0x%x %d retry %d\n", count, bus, i2c_addr, reg_addr,
				ret, CAM_I2C_RETRY_MAX + 1 - k);
		}

		if (k > 0)
			camera_sys_msleep(CAM_I2C_RETRY_SLEEP_MS);
	} while (k--); /* bad case: write 10 time in case of fail */

	if (ret < 0) {
		cam_err("regb R%d %d@0x%02x: 0x%x failed\n", count, bus, i2c_addr, reg_addr);
	}
	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_reg_i2c_write_retry(uint32_t bus, uint8_t i2c_addr, int32_t reg_width,
			uint16_t reg_addr, uint16_t value)
{
	int32_t ret = RET_OK;
	int32_t k, al, dl;

	k = CAM_I2C_RETRY_MAX;
	do {
		if (reg_width == (int32_t)REG16_VAL16) {
			al = 16;
			dl = 16;
			ret = camera_i2c_write_reg16_data16(bus, i2c_addr, reg_addr, value);
		} else if (reg_width == (int32_t)REG16_VAL8) {
			al = 16;
			dl = 8;
			ret = camera_i2c_write_reg16_data8(bus, i2c_addr, reg_addr, (uint8_t)value);
		} else if (reg_width == (int32_t)REG8_VAL8) {
			al = 8;
			dl = 8;
			ret = camera_i2c_write_reg8_data8(bus, i2c_addr, reg_addr, (uint8_t)value);
		} else if (reg_width == (int32_t)REG8_VAL16) {
			al = 8;
			dl = 16;
			ret = camera_i2c_write_reg8_data16(bus, i2c_addr, reg_addr, (uint8_t)value);
		} else {
			cam_err("reg W %d@0x%02x: reg_width %d invalid\n", bus, i2c_addr, reg_width);
			return -HBN_STATUS_CAM_NOT_SUPPORT;
		}
		if (ret == RET_OK) {
			cam_dbg("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value);
			break;
		} else {
			cam_warn("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x retry %d\n",
				al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value,
				CAM_I2C_RETRY_MAX + 1 - k);
		}

		if (k > 0)
			camera_sys_msleep(CAM_I2C_RETRY_SLEEP_MS);
	} while (k--);

	if (ret < 0)
		cam_err("reg W%d %d@0x%02x: 0x%0*x = 0x%0*x failed\n",
			al, bus, i2c_addr, al / 4, reg_addr, dl / 4, value);
	return ret;
}

