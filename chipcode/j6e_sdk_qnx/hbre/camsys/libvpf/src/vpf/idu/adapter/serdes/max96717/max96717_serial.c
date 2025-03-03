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

#include "max96717_setting.h"

#define DEFAULT_96717_ADDR      (0x40U)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t write_register(int bus, int32_t serial_addr, uint32_t *pdata, int setting_size)
{
	int32_t		ret = HB_DISP_SUCCESS;
	uint16_t	reg_addr, value;
	int32_t		i, len, delay;

	for (i = 0; i < setting_size;) {
		len = (int32_t)pdata[i];
		if (len == 4) {
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)pdata[i + 4];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			vpf_log("init max96717 addr: 0x%x reg:0x%x  value:%x\n", serial_addr, reg_addr,
				value);
			ret = ide_i2c_write_reg16_data8(bus, serial_addr, reg_addr, (uint8_t)value);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("write max96717_init_setting error\n");
				return ret;
			}
			i = i + len + 1;
		} else if (len == 5) {
			reg_addr = (uint16_t)(pdata[i + 2] << 8U | pdata[i + 3]);
			value = (uint16_t)ide_i2c_read_reg16_data8(bus, serial_addr, reg_addr);
			value |= (uint16_t)pdata[i + 4];
			ret = ide_i2c_write_reg16_data8(bus, serial_addr, reg_addr, (uint8_t)value);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("write max96717_init_setting error\n");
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

static int32_t max96717_start(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	int32_t ret = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max96717 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;

	if (si->init_state != WORK_STATE_START) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("start %s,addr(0x%x)\n", si->serial_name, si->serial_addr);
		ret = ide_i2c_write_reg16_data8(si->bus_num, si->serial_addr, SER_REG_REG2, SER_VID_TX_EN_Z);
		if (ret != 0) {
			vpf_err("max96717 fail to write SER_VID_TX_EN_Z reg!\n");
			return ret;
		}
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct serial_setting_info_t max96717_init_info[] = {
	{
		.work_mode = (enum work_mode_t)GMSL2_3Gbps_YUV422_8,
		.width = 2560,
		.height = 1310,
		.setting_info = {max96717_gmsl2_3gbps_yuv422_init_setting, (uint32_t)ARRAY_SIZE(max96717_gmsl2_3gbps_yuv422_init_setting)},
	},
	{
		.work_mode = (enum work_mode_t)GMSL2_6Gbps_YUV422_8,
		.width = 2560,
		.height = 1310,
		.setting_info = {max96717_gmsl2_6gbps_init_setting, (uint32_t)ARRAY_SIZE(max96717_gmsl2_6gbps_init_setting)},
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
			vpf_log("%s, reset pin(%d), level(%d), delay(%d)ms\n", si->serial_name, gpio_pin, gpio_level, power_delay);
			ret = ide_power_ctrl(gpio_pin, !gpio_level, power_delay);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("%s failed! gpio[%d]: %d\n", __func__, gpio_pin, gpio_level);
				return ret;
			}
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
static int32_t max96717_init(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	uint32_t setting_size = 0;
	struct serial_setting_info_t *setting = NULL;
	uint32_t *setting_table = NULL;
	int32_t ret = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max96717 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	ret = serdes_hardware_reset(port_info, PIN_CTRL_FOR_INIT);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max96717 hw reset failed!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;

	if (si->init_state != WORK_STATE_INIT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("init %s, addr(0x%x), workmode(%d)\n", si->serial_name, si->serial_addr, si->work_mode);
		if ((uint32_t)si->work_mode >= ARRAY_SIZE(max96717_init_info)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("no avaliable setting table\n");
			return -HB_DISP_FAILED;
		}
		setting = &max96717_init_info[si->work_mode];
		setting_size = setting->setting_info.setting_size;
		setting_table = setting->setting_info.setting;
		ret = write_register(si->bus_num, si->serial_addr, setting_table, (int)setting_size);
		if (ret < 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("write max96717_init_setting error\n");
	}

	return ret;
}

static int32_t max96717_stop(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;
	int32_t ret = 0;
	uint32_t val = 0;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max96717 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;

	if (si->init_state != WORK_STATE_STOP) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_log("stop serial, addr(0x%x)\n", si->serial_addr);
		val = ide_i2c_read_reg16_data8(si->bus_num, (uint8_t)si->serial_addr, SER_REG_REG2);
		ret = ide_i2c_write_reg16_data8(si->bus_num, (uint8_t)si->serial_addr, SER_REG_REG2, (uint8_t)(val & (~SER_VID_TX_EN_Z)));
		if (ret != 0)
			return ret;
	}

	return 0;
}

static int32_t max96717_deinit(struct port_info_s *port_info)
{
	struct serial_info_s *si = NULL;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("max96717 port info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	if (port_info->serial_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial or deserial info is NULL!\n");
		return -HB_DISP_FAILED;
	}

	si = port_info->serial_info;

	if (si != NULL && si->init_state != WORK_STATE_DEINIT) {
		si->init_state = WORK_STATE_DEINIT;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct adapter_ctrl_ops_t max96717 = {
	.adapter = "max96717",
	.init = max96717_init,
	.start = max96717_start,
	.stop = max96717_stop,
	.deinit = max96717_deinit,
};