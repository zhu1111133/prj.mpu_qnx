//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <getopt.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>

#include "ide_i2c.h"
#include "vpf_log.h"
#include "adapter_base.h"
#include "ide_utility.h"

#include "inc/max9295_setting.h"

#define DEFAULT_SERIAL_ADDR (0x40U)
#define DEFAULT_DESERIAL_ADDR (0x48U)
#define INVALID_DEV_ADDR (0xFFU)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t write_register(int bus, int deserial_addr, int serial_addr, uint32_t *pdata, int setting_size)
{
	int32_t		ret = HB_DISP_SUCCESS;
	uint8_t		i2c_slave;
	uint16_t	reg_addr, value;
	int32_t		i, len, delay;

	for (i = 0; i < setting_size;) {
		len = (int32_t)pdata[i];
		if (len == 4) {
			i2c_slave = (uint8_t)(pdata[i + 1] >> 1);
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)pdata[i + 4];
			if (deserial_addr != 0 && i2c_slave == DEFAULT_DESERIAL_ADDR) {
				i2c_slave = (uint8_t)deserial_addr;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				vpf_log("init deserial addr: 0x%x reg:0x%x value:%x\n", i2c_slave, reg_addr,
					value);
			} else if (serial_addr != 0 && i2c_slave == DEFAULT_SERIAL_ADDR) {
				i2c_slave = (uint8_t)serial_addr;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				vpf_log("init max9295 addr: 0x%x reg:0x%x  value:%x\n", i2c_slave, reg_addr,
					value);
			} else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("error config, serial_addr: %d, i2c_slave: %d\n", serial_addr, i2c_slave);
				return ret;
			}
			ret = ide_reg_i2c_write_retry((uint32_t)bus, i2c_slave, (int32_t)I2C_REG16_VAL8, reg_addr, value);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("write max9295_init_setting error\n");
				return ret;
			}
			i = i + len + 1;
		} else if (len == 5) {
			i2c_slave = (uint8_t)(pdata[i + 1] >> 1U);
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)ide_reg_i2c_read_retry(bus, i2c_slave, (int32_t)I2C_REG16_VAL8, reg_addr);
			value |= (uint16_t)pdata[i + 4];
			if (deserial_addr != 0 && i2c_slave == DEFAULT_DESERIAL_ADDR) {
				i2c_slave = (uint8_t)deserial_addr;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_log("init deserial addr: 0x%x reg:0x%x  value:%x\n", i2c_slave, reg_addr,
					value);
			} else if (serial_addr != 0 && i2c_slave == DEFAULT_SERIAL_ADDR) {
				i2c_slave = (uint8_t)serial_addr;
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_log("init max9295 addr: 0x%x reg:0x%x  value:%x\n", i2c_slave, reg_addr,
					value);
			} else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("error config, serial_addr: %d, i2c_slave: %d\n", serial_addr, i2c_slave);
				return ret;
			}

			ret = ide_reg_i2c_write_retry((uint32_t)bus, i2c_slave, (int32_t)I2C_REG16_VAL8, reg_addr, value);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("write max9295_init_setting error\n");
				return ret;
			}
			i = i + len + 1;
		} else if (len == 0) {
			delay = (int32_t)pdata[i + 1] * 1000;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_log("sleep %dms", delay/1000);
			usleep(delay);
			i = i + 2;
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("error len:%d\n", len);
		}
	}
	return ret;
}

static int32_t max9295_start(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	struct deserial_info_s *di = NULL;
	int32_t ret = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max9295 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL || port_info->deserial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;
	di = port_info->deserial_info;

	if (si->init_state != WORK_STATE_START) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("start %s \n", si->serial_name);
		/* start register already set ,just change serial state*/
	}

	if (di->init_state != WORK_STATE_START && (uint32_t)di->deserial_addr != INVALID_DEV_ADDR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("start %s\n", di->deserial_name);
		ret = ide_reg_i2c_write_retry(di->bus_num, di->deserial_addr, I2C_REG16_VAL8, DES_REG_BACKTOP12, DES_CSI_OUT_EN);
		if (ret != 0)
			return ret;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct serial_setting_info_t max9295_init_info[] = {
	{
		.work_mode = (enum work_mode_t)MAX9295_SINGLE_PORTA_PIPEZ_YUV422_8,
		.width = 1920,
		.height = 1080,
		.setting_info = {max9295_A2Z_yuv422_init_setting, (uint32_t)ARRAY_SIZE(max9295_A2Z_yuv422_init_setting)},
	},
	{
		.work_mode = (enum work_mode_t)MAX9295_SINGLE_PORTB_PIPEZ_YUV422_8,
		.width = 1920,
		.height = 1080,
		.setting_info = {max9295_B2Z_yuv422_init_setting, (uint32_t)ARRAY_SIZE(max9295_B2Z_yuv422_init_setting)},
	},
	{
		.work_mode = (enum work_mode_t)MAX9295_SINGLE_A2XY_B2ZU_YUV422_8,
		.width = 1920,
		.height = 1080,
		.setting_info = {max9295_A2XY_B2ZU_yuv422_init_setting, (uint32_t)ARRAY_SIZE(max9295_A2XY_B2ZU_yuv422_init_setting)},
	},
	{
		.work_mode = (enum work_mode_t)MAX9295_DUL_PORT_YUV422_8,
		.width = 1920,
		.height = 1080,
		.setting_info = {max9295_dual_yuv422_init_setting, (uint32_t)ARRAY_SIZE(max9295_dual_yuv422_init_setting)},
	},
};

static int32_t serdes_hardware_reset(struct port_info_s *port_info, enum pin_ctrl_purpose_e purpose)
{
	uint32_t i = 0;
	int32_t ret = 0;
	struct serial_info_s *si = port_info->serial_info;
	uint32_t gpio_pin = 0;
	int32_t gpio_level, power_delay = 0;
	struct pin_ctrl_info_s *pi = NULL;

	if (si != NULL && si->init_state != WORK_STATE_INIT) {
		pi = &si->pin_ctrl_info[purpose];
		for (i = 0; i < (uint32_t)pi->pin_ctrl_num; i++) {
			gpio_pin = (uint32_t)pi->pin_ctrl[i].gpio_pin;
			if (gpio_pin == 0u) {
				continue;
			}
			gpio_level = pi->pin_ctrl[i].gpio_level;
			power_delay = pi->pin_ctrl[i].power_delay;
			ret = ide_power_ctrl(gpio_pin, gpio_level, power_delay);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("%s failed! gpio[%d]: %d\n", __func__, gpio_pin, gpio_level);
				return ret;
			}
		}
	}

	return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_04
static int32_t max9295_init(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	struct deserial_info_s *di = NULL;
	uint32_t setting_size = 0;
	struct serial_setting_info_t *setting = NULL;
	uint32_t *setting_table = NULL;
	int32_t ret = 0;
	int32_t devid = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max9295 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	ret = serdes_hardware_reset(port_info, PIN_CTRL_FOR_INIT);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max9295 hw reset failed!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL || port_info->deserial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;
	di = port_info->deserial_info;

	if (si->init_state != WORK_STATE_INIT) {
		devid = ide_reg_i2c_read_retry(si->bus_num, (uint8_t)si->serial_addr, (int32_t)I2C_REG16_VAL8, SER_REG_DEVID);
		if (MAX9295E_DEVID != devid) {
			vpf_err("max9295e devid check failed (0x%x)\n", devid);
			return -HB_DISP_FAILED;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("init %s\n", si->serial_name);
		if ((uint32_t)si->work_mode >= ARRAY_SIZE(max9295_init_info)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("no avaliable setting table\n");
			return -HB_DISP_FAILED;
		}
		setting = &max9295_init_info[si->work_mode];
		setting_size = setting->setting_info.setting_size;
		setting_table = setting->setting_info.setting;
		ret = write_register(si->bus_num, di->deserial_addr, si->serial_addr, setting_table, (int)setting_size);
		if (ret < 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("write max9295_init_setting error\n");
	}

	return ret;
}

static int32_t max9295_stop(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	struct deserial_info_s *di = NULL;
	int32_t ret = 0;
	uint32_t val = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max9295 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL || port_info->deserial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;
	di = port_info->deserial_info;

	if (si->init_state != WORK_STATE_STOP) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("stop %s\n", si->serial_name);
		/*  Do not need close serial pipe */
	}

	if (di->init_state != WORK_STATE_STOP  && (uint32_t)di->deserial_addr != INVALID_DEV_ADDR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("stop deserial\n");
		val = ide_reg_i2c_read_retry(di->bus_num, (uint8_t)di->deserial_addr, (int32_t)I2C_REG16_VAL8, DES_REG_BACKTOP12);
		ret = ide_reg_i2c_write_retry((uint32_t)di->bus_num, (uint8_t)di->deserial_addr, (int32_t)I2C_REG16_VAL8, DES_REG_BACKTOP12, (uint8_t)(val & (~DES_CSI_OUT_EN)));
		if (ret != 0)
			return ret;
	}

	return 0;
}

static int32_t max9295_deinit(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	struct deserial_info_s *di = NULL;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max9295 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL || port_info->deserial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;
	di = port_info->deserial_info;

	if (si != NULL && si->init_state != WORK_STATE_DEINIT) {
		si->init_state = WORK_STATE_DEINIT;
	}

	if (di != NULL && di->init_state != WORK_STATE_DEINIT) {
		di->init_state = WORK_STATE_DEINIT;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct adapter_ctrl_ops_t max9295 = {
	.adapter = "max9295",
	.init = max9295_init,
	.start = max9295_start,
	.stop = max9295_stop,
	.deinit = max9295_deinit,
};