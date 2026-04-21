//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max9296]:[%s][%d]" fmt, __func__, __LINE__

#include <string.h>
#include <stdbool.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "./max9296_setting.h"
#include "./max_common.h"

#define INIT_STATE 1
#define DEINIT_STATE 2
#define DES_RESET_DELAY 2000
#define LINK_MAX	2
#define VC_MAX		2
#define MAX_BIT_NUM		8U
#define LINK_ALL_FLAG	0x0fU
#define LINK_MASK_ALL	0x3
#define INVALID_DESERIAL_ADDR 0xff
#define SETTING_SIZE	128

typedef struct pipe_info_s {
	uint32_t pipe_num;
	uint32_t pipe_config_index;
	uint32_t pipe_datatype[DES_LINK_NUM_MAX];
	uint32_t pipe_to_csi[DES_LINK_NUM_MAX];
	int32_t pipe_vc_arry[LINK_MAX][VC_MAX];
	uint32_t pdata[LINK_MAX][SETTING_SIZE];
	uint32_t setting_size[LINK_MAX];
// coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
}pipe_info_t;


// PRQA S 3206++

static inline int32_t max9296_addr_check(uint32_t deserial_addr)
{
	return ((deserial_addr == (uint32_t)INVALID_DESERIAL_ADDR) ? -1 : 0);
}

static int32_t max9296_reset(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
			RESET_REG, RESET_VAL);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x\n", bus, slave_addr,
				RESET_REG, RESET_VAL);
		return ret;
	}
	(void)usleep(100*1000);
	return ret;
}

static int32_t max9296_get_deserial_link_info(deserial_info_t *deserial_if,
					       pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	uint32_t tmp = 0;
	uint32_t csi_index = 0;

	for (i = 0; i < LINK_MAX; i++) {
		if (deserial_if->sensor_info[i] != NULL) {
			if (((sensor_info_t *)(deserial_if->sensor_info[i]))->sensor_ops != NULL) {
				// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				// coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
				// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				tmp |= (1 << SENSOR_INFO(i)->deserial_port);
				ret = vin_sensor_emode_parse(SENSOR_INFO(i), 'D');
				if (ret < 0) {
					vin_err("sensor%d %s datatype parse fail\n",
						SENSOR_INFO(i)->port, SENSOR_INFO(i)->sensor_name);
					return ret;
				}
				pipe_info->pipe_datatype[i] = (uint32_t)ret;
				csi_index = deserial_if->deserial_csi[SENSOR_INFO(i)->deserial_port];
				if (csi_index > (uint32_t)CSI_NUM) {
					vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
						deserial_if->index, deserial_if->deserial_name);
					return -1;
				} else {
					pipe_info->pipe_to_csi[i] = csi_index;
				}
			}
			pipe_info->pipe_num++;
		} else if (deserial_if->port_desp[i] != NULL) {
			// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			// coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			tmp |= (1 << i);
			ret = vin_string_parse(deserial_if->port_desp[i], 'D');
			if (ret < 0) {
				vin_err("deserial%d %s port_desp[%d] %s datatype parse fail\n",
					deserial_if->index, deserial_if->deserial_name, i, deserial_if->port_desp[i]);
				return ret;
			}
			pipe_info->pipe_datatype[i] = (uint32_t)ret;
			csi_index = deserial_if->deserial_csi[i];
			if (csi_index > (uint32_t)CSI_NUM) {
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
					deserial_if->index, deserial_if->deserial_name);
				return -1;
			} else {
				pipe_info->pipe_to_csi[i] = csi_index;
			}
			pipe_info->pipe_num++;
		}
	}
	pipe_info->pipe_config_index = tmp;

	return RET_OK;
}

static void max9296_get_pipe_vc(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	int32_t vc = 0;
	int32_t link_vc_arry[LINK_MAX][VC_MAX];

	for (i = 0; i < LINK_MAX; i ++) {
		if (deserial_if->sensor_info[i] != NULL) {
			link_vc_arry[i][0] = vc++;
            // coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
			if (SENSOR_INFO(i)->config_index & BIT(B_DUAL_ROI))
				link_vc_arry[i][1] = vc++;
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		if (deserial_if->port_desp[i] != NULL) {
			link_vc_arry[i][0] = vc++;
			ret = vin_string_parse(deserial_if->port_desp[i], PDESP_F_SEN_CONFIG_INDEX);
            // coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
            // coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            // coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            if ((ret >= 0) && (ret & BIT(B_DUAL_ROI)))
				link_vc_arry[i][1] = vc++;
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		link_vc_arry[i][0] = -1;
		link_vc_arry[i][1] = -1;
	}
	(void)memcpy(pipe_info->pipe_vc_arry, link_vc_arry, sizeof(link_vc_arry));
	return;
}

static void max9296_change_pipe_csi_map(uint32_t *pdata, uint32_t csi_index)
{
	if (csi_index == 1U)
		pdata[3] = PIPE_MAP_TO_CSI1;
	else
		pdata[3] = PIPE_MAP_TO_CSI0;
}

static int32_t max9296_change_pipe_setting(uint32_t *pdata, pipe_info_t *pipe_info,
					   uint32_t setting_size, int32_t pipe_index,
					   uint32_t vc_idx, uint32_t vc_num)
{
	deserial_change_pipe_vc(pdata, (int32_t)vc_idx, (int32_t)vc_num);
	max9296_change_pipe_csi_map(pdata, pipe_info->pipe_to_csi[pipe_index]);
	if ((uint32_t)SETTING_SIZE - pipe_info->setting_size[pipe_index] < setting_size / (uint32_t)sizeof(uint32_t)) {
		vin_err("The setting size is more than %d\n", SETTING_SIZE);
		return -1;
	}
	(void)memcpy(pipe_info->pdata[pipe_index] + pipe_info->setting_size[pipe_index],
	       pdata, setting_size);
	pipe_info->setting_size[pipe_index] += (uint32_t)(setting_size / sizeof(uint32_t));
	return 0;
}

// coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t max9296_get_pipe_setting(pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	uint32_t tmp_size, i;

	for (i = 0; i < (uint32_t)LINK_MAX; i++) {
		if (((uint32_t)1 << i) & pipe_info->pipe_config_index) {
			if ((pipe_info->pipe_datatype[i]) == (uint32_t)EMODE_RAW12) {
				pipe_info->setting_size[i] = 0;
				if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
					tmp_size = (uint32_t)sizeof(max9296_raw_pipe_setting[i]);
					ret = max9296_change_pipe_setting(max9296_raw_pipe_setting[i], pipe_info, tmp_size,
									(int32_t)i, PIPE_VC0_SETTING_IDX, (uint32_t)pipe_info->pipe_vc_arry[i][0]);
					if (ret < 0) {
						vin_err("max9296 change pipe setting fail\n");
						return ret;
					}
				}
				if(pipe_info->pipe_vc_arry[i][1] >= 0) {        // override vc1 to dst vc
					tmp_size = (uint32_t)sizeof(max9296_raw_pipe_vc1_setting[i]);
					ret = max9296_change_pipe_setting(max9296_raw_pipe_vc1_setting[i], pipe_info, tmp_size,
									(int32_t)i, PIPE_VC1_SETTING_IDX, (uint32_t)pipe_info->pipe_vc_arry[i][1]);
					if (ret < 0) {
						vin_err("max9296 change pipe setting fail\n");
						return ret;
					}
				}
			} else if ((pipe_info->pipe_datatype[i]) == (uint32_t)EMODE_YUV422) {
				pipe_info->setting_size[i] = 0;
				if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
					tmp_size = (uint32_t)sizeof(max9296_yuv_pipe_setting[i]);
					ret = max9296_change_pipe_setting(max9296_yuv_pipe_setting[i], pipe_info, tmp_size,
									(int32_t)i, PIPE_VC0_SETTING_IDX, (uint32_t)pipe_info->pipe_vc_arry[i][0]);
					if (ret < 0) {
						vin_err("max9296 change pipe setting fail\n");
						return ret;
					}
				}
			} else {
				vin_err("Don't support datatype %d\n", pipe_info->pipe_datatype[i]);
				return -1;
			}
		}
		vin_dbg("setting_size[%d] = %d\n", i, pipe_info->setting_size[i]);
	}
	return 0;
}

static int32_t max9296_gmsl_speed_init(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK;
	int8_t gmsl_tmp[LINK_MAX] = {-1, -1}, gmsl_speed, gmsl_val;
	uint8_t val = 0;
	int16_t gmsl_reg = GMSL_REG;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	ret = deserial_get_gmsl_speed(deserial_if, gmsl_tmp, LINK_MAX);
	if (ret < 0) {
		vin_err("deserial%d %s get gmsl speed fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	if (link_num == 1U) {
		gmsl_speed = gmsl_tmp[0] < 0 ? gmsl_tmp[1] : gmsl_tmp[0];
	} else if (link_num ==2U) {
		if (gmsl_tmp[0] != gmsl_tmp[1]) {
			vin_err("deserial%d %s don't support different gmsl speed of dual links\n",
				deserial_if->index, deserial_if->deserial_name);
			return -1;
		}
		gmsl_speed = gmsl_tmp[0];
	} else {
		vin_err("deserial%d %s only 2 links support, %d is more than 2\n",
			deserial_if->index, deserial_if->deserial_name, link_num);
		return -1;
	}
	if (gmsl_speed == GMSL_MODE3) {
		gmsl_val = GMSL_3GBPS;
	} else if (gmsl_speed == GMSL_MODE6) {
		gmsl_val = GMSL_6GBPS;
	} else {
		vin_err("deserial%d %s don't support gmsl speed %dgbps\n",
			deserial_if->index, deserial_if->deserial_name, gmsl_speed);
		return -1;
	}
	ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, (uint16_t)gmsl_reg);
	if (ret < 0) {
		vin_err("deserial%d %s read gmsl speed reg 0x%x fail\n",
			deserial_if->index, deserial_if->deserial_name, gmsl_reg);
		return -1;
	}
	val = (uint8_t)((uint32_t)(ret) & SHIFT_8BIT);
	if ((val & GMSL_MASK) == (uint8_t)gmsl_val) {  // The current speed is the same as the speed to be set
		vin_info("deserial%d %s the rate has already been configured\n",
			deserial_if->index, deserial_if->deserial_name);
		return RET_OK;
	}
	val &= (uint8_t)(~GMSL_MASK);
	val |= (uint8_t)gmsl_val;
	vin_info("deserial%d %s gmsl speed = %d, gmsl_reg = 0x%x\n",
		deserial_if->index, deserial_if->deserial_name, val, gmsl_reg);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, (uint16_t)gmsl_reg, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
			slave_addr, gmsl_reg, val);
		return ret;
	}
	return ret;
}
static int32_t max9296_link_lock_check(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	int32_t timeout;

	timeout = 0;
	while (timeout <= LINK_LOCK_TIMEOUT) {
		ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_LOCK_REG);
		if (ret < 0) {
			vin_err("deserial%d %s read link lock status fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
		if ((uint32_t)(ret) & LINK_LOCK_MASK) {
			break;
		}
		if (timeout + 20 > LINK_LOCK_TIMEOUT) {
			vin_warn("deserial%d %s link lock timeout %dms, link lock reg val is 0x%x.\n",
				deserial_if->index, deserial_if->deserial_name, timeout, ret);
			return -1;
		}
		(void)usleep(20*1000);
		timeout += 20;
	}
	vin_info("deserial%d %s link is locked, lock time is %dms\n",
		deserial_if->index, deserial_if->deserial_name, timeout);
	return RET_OK;
}

static int32_t max9296_link_enable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, link_cfg = -1;
        uint32_t ulink_cfg = 0;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	pipe_info_t pipe_info;

	if (max9296_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	pipe_info.pipe_num = 0;
	ret = max9296_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;
	if (pipe_info.pipe_num == 2U) {
		link_mask &= 0x3U;
		link_cfg = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_EN_REG);
		val |= link_mask | ONESHOTRESET_MASK;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_EN_REG, val);
		if (ret < 0) {
			vin_err("deserial%d %s write max9296_link_en_reg fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
		(void)usleep(100*1000);
	}
	ret = max9296_link_lock_check(deserial_if);
	if (ret < 0) {
		if (pipe_info.pipe_num == 2U) {
			vin_warn("deserial%d %s link lock check ret %d, restore reg 0x%x value 0x%x\n",
				deserial_if->index, deserial_if->deserial_name, ret, LINK_EN_REG, link_cfg);
			if (link_mask != (uint8_t)LINK_MASK_ALL) {
				(void)hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_EN_REG, (uint8_t)link_cfg);
				return -1;
			}
			/* LINK_MASK_ALL will retry link check */
                        ulink_cfg = (uint32_t)link_cfg;
			ulink_cfg |= ONESHOTRESET_MASK;
                        link_cfg = (int32_t)ulink_cfg;
			ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_EN_REG, (uint8_t)link_cfg);
			if (ret < 0) {
				vin_err("deserial%d %s write max9296_link_en_reg fail\n",
					deserial_if->index, deserial_if->deserial_name);
				return ret;
			}
			(void)usleep(100*1000);
			ret = max9296_link_lock_check(deserial_if);
		}
	}
	return ret;
}

static int32_t max9296_get_pipe_info(deserial_info_t *deserial_if, deserial_pipe_info_t *epipe_info)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info;
	if ((deserial_if == NULL) || (epipe_info == NULL))
		return -1;
	(void)memset((void *)&pipe_info, 0, sizeof(pipe_info));
	ret = max9296_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;

	epipe_info->pipe_num = pipe_info.pipe_num;
	epipe_info->pipe_config_index = pipe_info.pipe_config_index;
	return RET_OK;
}

static int32_t max9296_trig_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link, uint8_t gpio_id)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	uint32_t trig_pin_num = 0;
	uint8_t gpio_index;
	uint16_t reg_addr;

	for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
		if (TRIG_PIN(deserial_if, (uint32_t)i) >= 0)
			trig_pin_num++;

	if (trig_pin_num == 1U)
		gpio_index = (uint8_t)(TRIG_PIN(deserial_if, 0U));
	else
		gpio_index = (uint8_t)(TRIG_PIN(deserial_if, deserial_link));

	if (gpio_index > (uint8_t)GPIO_INDEX_MAX) {
		vin_err("deserial%d %s trig_pin is %d, exceeded the maximum value %d\n",
			deserial_if->index, deserial_if->deserial_name, gpio_index, GPIO_INDEX_MAX);
		return -1;
	}
	val = GPIO_TO_TRIG_VAL;
	reg_addr = (uint16_t)(REG_ADDR_GPIO((uint16_t)gpio_index));
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
        // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr,
			GPIO_BASE_REG + (gpio_index * 3U),
			val);
		return ret;
	}
	vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			deserial_if->index, deserial_if->deserial_name,
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	val = (uint8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, (uint16_t)(reg_addr + 1U));
	val &= (uint8_t)(~GPIO_ID_MASK);
	val |= (gpio_id + GPIO_ID_OFFSET);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, (uint16_t)(reg_addr + 1U), val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr, reg_addr + 1U, val);
		return ret;
	}
	vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			deserial_if->index, deserial_if->deserial_name,
			slave_addr, deserial_link, gpio_index, reg_addr + 1U, val);
	if (gpio_index == 1U) {
		reg_addr = 0x05;
		val = (uint8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
		val &= (uint8_t)(~LOCK_EN);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
			return ret;
		}
		vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			deserial_if->index, deserial_if->deserial_name,
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	}
	if (gpio_index == 5U || gpio_index == 6U) {
		reg_addr = GMSL_MASK;
		val = (uint8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
		val &= (uint8_t)(~UART_1_EN);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
			return ret;
		}
		vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			deserial_if->index, deserial_if->deserial_name,
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	}
	return ret;
}

static int32_t max9296_diag_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	int8_t gpio_index = 0;
	uint16_t reg_addr;

	gpio_index = (int8_t)(CAMERR_PIN(deserial_if, deserial_link));
	if (gpio_index < 0) {
		vin_err("deserial%d %s link%d sensor err pin not set\n",
			deserial_if->index, deserial_if->deserial_name, deserial_link);
		return -1;
	}
	if (gpio_index > GPIO_INDEX_MAX) {
		vin_err("deserial%d %s camerr_pin[%d] is %d, exceeded the maximum value %d\n",
			deserial_if->index, deserial_if->deserial_name,
			deserial_link, gpio_index, GPIO_INDEX_MAX);
		return -1;
	}
	val = GPIO_BASE_VAL | GPIO_TO_DIAG_VAL;
	reg_addr = MAX9296_REG_ADDR_GPIO((uint16_t)gpio_index);
	vin_info("deserial%d %s dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
                // coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr,
			GPIO_BASE_REG + (gpio_index * 3),
			val);
		return ret;
	}
	reg_addr = MAX9296_ERRB_GPIO_RX_ADDR((uint16_t)gpio_index);
	val = (uint8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val &= (uint8_t)(~GPIO_ID_MASK);
	val |= deserial_link;
	vin_info("deserial%d %s dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr, reg_addr, val);
		return ret;
	}
	// modify max9296 mfp5 uart mode to gpio mode
	if (gpio_index == 5) {
		reg_addr = GMSL_MASK;
		val = (uint8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
		val &= (uint8_t)(~UART_1_EN);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
			return ret;
		}
		vin_info("deserial%d %s RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			deserial_if->index, deserial_if->deserial_name,
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	}

	return ret;
}

static int32_t max9296_mfp_cfg(deserial_info_t *deserial_if,
			uint8_t gpio_mode, uint8_t gpio_id, uint8_t deserial_link)
{
	int32_t ret = RET_OK;

	if (max9296_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (gpio_mode & GPIO_TX_GMSL) {
		ret = max9296_trig_mode_config(deserial_if, deserial_link, gpio_id);
	} else if (gpio_mode & GPIO_RX_GMSL) {
		ret = max9296_diag_mode_config(deserial_if, deserial_link);
	} else {
		vin_err("deserial%d %s don't support mfp mode 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, gpio_mode);
		return -1;
	}
	return ret;
}

static int32_t max9296_phy_mode_sel_config(deserial_info_t *deserial_if, uint32_t mode)
{
	int32_t ret = RET_OK;

	if (mode != 0) {
		vin_err("deserial%d %s phy mode %u not support\n",
			deserial_if->index, deserial_if->deserial_name, mode);
		return -1;
	}

	return ret;
}

static int32_t max9296_phy_lane_mode_cfg(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	uint8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t phy_mode;
	uint32_t phy_type;
	uint32_t phy_lane;
	uint32_t setting_size;

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	phy_lane = DES_LANE_MODE_LANE_NUM(deserial_if->lane_mode);
	vin_info("deserial%d %s %s %s %ulane\n", deserial_if->index, deserial_if->deserial_name,
		(phy_mode) ? "4x2" : "2x4", (phy_type) ? "cphy" : "dphy", phy_lane);
	ret = max9296_phy_mode_sel_config(deserial_if, phy_mode);
	if (ret < 0)
		return ret;
	if (phy_type != 0U) {
		vin_err("deserial%d %s phy type %u not support\n",
			deserial_if->index, deserial_if->deserial_name, phy_type);
		return -1;
	}
	for (i = 0; i < CSI_NUM; i++) {
		reg = max9296_phy_lane_reg[i];
		val = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (ret < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return ret;
		}
		val &= (~MAXIM_PHYLANE_MASK);
		val |= ((phy_lane - 1U) << MAXIM_PHYLANE_OFFSET);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr, reg, val);
			return ret;
		}
		vin_dbg("%s W16 %d@0x%02x: 0x%04x = 0x%02x\n",
			deserial_if->deserial_name, bus, slave_addr, reg, val);
	}
	return ret;
}

static int32_t max9296_phy_speed_cfg(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, i;
	int8_t val;
        uint8_t uval = 0;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	uint32_t phy_speed;
	uint32_t phy_copy, phy_type, deskew;
	uint32_t setting_size;

	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	phy_copy = DES_LANE_MODE_COPY(deserial_if->lane_mode);
	if (link_num == 1U) {
		phy_speed = ((deserial_if->lane_speed != 0U) ? deserial_if->lane_speed : 1200U) / 100U;
	} else if (link_num == 2U) {
		phy_speed = ((deserial_if->lane_speed != 0U) ? deserial_if->lane_speed : 2000U) / 100U;
	} else {
		vin_err("deserial%d %s only 2 links support, %d is more than 2\n",
			deserial_if->index, deserial_if->deserial_name, link_num);
		return -1;
	}
	deskew = ((phy_type == 0U) && (phy_speed > 15U)) ? 1U : 0U;
	vin_info("deserial%d %s %u link %u00Mbps%s%s\n", deserial_if->index, deserial_if->deserial_name,
			link_num, phy_speed, (deskew) ? " deskew" : "", (phy_copy) ? " copy" : "");
	/* phy deskew config */
	if (deskew == 1U) {
		setting_size = (uint32_t)(sizeof(max9296_phy_deskew_setting)/sizeof(uint32_t)/2U);
		ret = vin_write_array(bus, slave_addr, (int)REG16_VAL8,
				      (int)setting_size, max9296_phy_deskew_setting);
		if (ret < 0)
			vin_warn("deserial%d %s phy deskew setting wrong\n",
				deserial_if->index, deserial_if->deserial_name);
	}
	/* phy speed config */
	for (i = 0; i < CSI_NUM; i++) {
		reg = (uint16_t)(MIPICSIA_SPEED_REG) + ((uint16_t)i * 3U);
		val = (int8_t)hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (val < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return -1;
		}
                uval = (uint8_t)val;
		uval &= (uint8_t)(~MAXIM_PHYSPEED_MASK);
		uval |= (uint8_t)phy_speed;
                val = (int8_t)uval;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, (uint8_t)val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr, reg, val);
			return -1;
		}
	}
	/* phy copy config */
	if (phy_copy == 1U) {
		setting_size = (uint32_t)(sizeof(max9296_phy_copy_init_setting)/sizeof(uint32_t)/2U);
		ret = vin_write_array(bus, slave_addr, (int)REG16_VAL8,
				      (int)setting_size, max9296_phy_copy_init_setting);
		if (ret < 0)
			vin_err("deserial%d %s phy copy setting fail\n",
				deserial_if->index, deserial_if->deserial_name);
	}
	return ret;
}

static int32_t data_intf_init(deserial_info_t *deserial_if, pipe_info_t *pipe_info, uint8_t *intf_init)
{
	int32_t ret = RET_OK, intf_type, desport;
        uint32_t i;
	uint32_t setting_size = 0;
	uint32_t *pdata = NULL;

	if(*intf_init == 1U)
		return RET_OK;
	vin_dbg("deserial%d %s pipe num = %d, pipe_config_index = %d, intf_init = %d",
		deserial_if->index, deserial_if->deserial_name,
		pipe_info->pipe_num, pipe_info->pipe_config_index, *intf_init);
	for (i = 0; i < (uint32_t)LINK_MAX; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if (pipe_info->pipe_config_index & BIT(i)) {
			desport = (int32_t)i;
		} else {
			continue;
		}
		if (SENSOR_INFO(desport) != NULL) {
			intf_type = vin_sensor_emode_parse(SENSOR_INFO(desport), 'I');
			if (intf_type < 0) {
				vin_dbg("deserial%d %s sensor data type intf_type = %d is not dvp\n",
					deserial_if->index, deserial_if->deserial_name, intf_type);
				continue;
			}
			if (intf_type == (int32_t)DVP) {
				if (pipe_info->pipe_num == 1U) {
					pdata = max9296_datatype_bpp_mux_init_setting[0];
				} else {
					pdata = max9296_datatype_bpp_mux_init_setting[desport];
				}
				setting_size = (uint32_t)(sizeof(max9296_datatype_bpp_mux_init_setting[0]) / sizeof(uint32_t) / 3U);
				ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
									REG_WIDTH_16bit, (int)setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s i2c bit array write data fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
	    	}
		}
		*intf_init = 1;
	}

	return ret;
}

static int32_t max9296_pipe_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	uint8_t intf_init = 0;
	int32_t setting_size = 0;
	uint32_t usetting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = deserial_if->bus_num, i;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	max9296_get_pipe_vc(deserial_if, pipe_info);
	ret = max9296_get_pipe_setting(pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get pipe setting fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	for (i = 0; i < (uint32_t)LINK_MAX; i++) {
		if (((uint32_t)1 << i) & pipe_info->pipe_config_index) {
			usetting_size = pipe_info->setting_size[i]/2U;
                        setting_size = (int32_t)usetting_size;
			pdata = pipe_info->pdata[i];
			ret = data_intf_init(deserial_if, pipe_info, &intf_init);
			if (ret < 0) {
				vin_err("deserial%d %s parse data intf fail\n",
					deserial_if->index, deserial_if->deserial_name);
			}
			ret = vin_write_array(bus, slave_addr, (int)REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("deserial%d %s deserial init fail\n",
					deserial_if->index, deserial_if->deserial_name);
				return ret;
			}
		}
	}
	vin_info("deserial%d %s pipe config done\n",
		deserial_if->index, deserial_if->deserial_name);

	return ret;
}

static int32_t deserializer_stream_on(deserial_info_t *max9296_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}
	phy_type = DES_LANE_MODE_CPHY(max9296_info->lane_mode);
	if ((max9296_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) || (phy_type != 0)) {
		setting_size = sizeof(max9296_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max9296_stream_on_setting;
	} else {
		setting_size = sizeof(max9296_force_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max9296_force_stream_on_setting;
		/* force only once */
		ret = hb_vin_i2c_read_reg16_data8(max9296_info->bus_num, max9296_info->deserial_addr, pdata[5*3+0]);
		if ((ret >= 0) && (ret & pdata[5*3+1]) == pdata[5*3+2])
			return RET_OK;
	}
	ret = vin_i2c_bit_array_write8(max9296_info->bus_num, max9296_info->deserial_addr,
			      REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream on fail\n",
			max9296_info->index, max9296_info->deserial_name);
	return ret;
}

static int32_t deserializer_stream_off(deserial_info_t *max9296_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max9296_info->lane_mode);
	if ((max9296_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) || (phy_type != 0)) {
		setting_size = sizeof(max9296_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max9296_stream_off_setting;
	} else if (max9296_info->deserial_attr & DES_ATTR_FORCEOFF_ENABLE) {
		setting_size = sizeof(max9296_force_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max9296_force_stream_off_setting;
	}

	ret = vin_write_array(max9296_info->bus_num, max9296_info->deserial_addr,
			      (int)REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream off fail\n",
			max9296_info->index, max9296_info->deserial_name);
	return ret;
}

static int32_t deserializer_stream_off_init(deserial_info_t *max9296_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max9296_info->lane_mode);
	if ((max9296_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) || (phy_type != 0)) {
		setting_size = sizeof(max9296_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max9296_stream_off_setting;
	} else {
		setting_size = sizeof(max9296_force_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max9296_force_stream_off_setting;
	}

	ret = vin_write_array(max9296_info->bus_num, max9296_info->deserial_addr,
			      (int)REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream off fail\n",
			max9296_info->index, max9296_info->deserial_name);
	return ret;
}

static int32_t max9296_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info = {0};

	ret = max9296_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get link mask fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max9296_reset(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s reset fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = deserializer_stream_off_init(deserial_if, 0);
	if (ret < 0)
		return ret;
	ret = max9296_gmsl_speed_init(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("deserial%d %s gmsl speed init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		vin_err("deserial%d %s unsupport tunnel mode\n",
			deserial_if->index, deserial_if->deserial_name);
		return -1;
	} else {
		ret = max9296_pipe_config(deserial_if, &pipe_info);
		if (ret < 0) {
			vin_err("deserial%d %s pipe config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}

	ret = max9296_phy_lane_mode_cfg(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s phy lane_mode config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max9296_phy_speed_cfg(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("deserial%d %s phy speed config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t deserializer_deinit(deserial_info_t *max9296_info)
{
	int32_t ret = RET_OK;

	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}
static int32_t deserializer_init(deserial_info_t *max9296_info)
{
	int32_t req, ret = RET_OK;
	sensor_info_t *sensor_info = NULL;
	uint32_t entry_num = 0;

	if (max9296_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}
	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max9296_info, &sensor_info) == 1u) {
		entry_num = sensor_info->entry_num;
	} else {
		return RET_OK;
	}
	vin_info("deserial%d %s init begin\n",
		max9296_info->index, max9296_info->deserial_name);
	req = hb_vin_mipi_pre_request((uint32_t)entry_num, 0, 0);
	if (req == 0) {
		ret = max9296_init(max9296_info);
		(void)hb_vin_mipi_pre_result((uint32_t)entry_num, 0, (uint32_t)ret);		/* PRQA S 2897 */
		if(ret < 0) {
			vin_err("deserial%d %s fail\n",
				max9296_info->index, max9296_info->deserial_name);
			return ret;
		}
	}
	return ret;
}

static int32_t deserializer_start_physical(const deserial_info_t *max9296_info)
{
	int32_t ret = RET_OK;

	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_reset(const deserial_info_t *max9296_info)
{
	int32_t ret = RET_OK;
        uint32_t uret;
	uint32_t gpio;

	if(max9296_info->power_mode == 1u) {
		for(gpio = 0; gpio < max9296_info->gpio_num; gpio++) {
			if(max9296_info->gpio_pin[gpio] >=0) {
				ret = vin_power_ctrl((uint32_t)max9296_info->gpio_pin[gpio],
							max9296_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("deserial%d %s vin_power_ctrl fail gpio %d\n",
						max9296_info->index, max9296_info->deserial_name, gpio);
					return -RET_ERROR;
				}
			}
		}
		(void)usleep(DES_RESET_DELAY);
		for(gpio = 0; gpio < max9296_info->gpio_num; gpio++) {
			if(max9296_info->gpio_pin[gpio] >= 0) {
				uret =(uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)max9296_info->gpio_pin[gpio],
							1-max9296_info->gpio_level[gpio]);
                                ret = (int32_t)uret;

				if(ret < 0) {
					vin_err("deserial%d %s vin_power_ctrl fail gpio %d\n",
						max9296_info->index, max9296_info->deserial_name, gpio);
					return -RET_ERROR;
				}
			}
		}
	}
	return ret;
}

#ifdef CAM_DIAG
static int32_t get_enrty_num_of_sen(deserial_info_t *des)
{
	uint16_t link;
	sensor_info_t *sen;
	for (link = 0; link < (uint16_t)LINK_MAX; link++) {
		sen = des->sensor_info[link];
		if (sen)
			break;
	}
	return (int32_t)(sen != NULL ? ((int32_t)sen->entry_num) : -1);
}

static void sub_node_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node, node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = get_enrty_num_of_sen(max9296_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
        // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((sub_node.mask & (1u << i)) != 0U) {
			link = ((bool)sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1U);
			// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_MASK_ALL : BIT(link-1U);
			m_port_mask = vin_port_mask_of_des(max9296_info, (int32_t)link_mask);
			if (m_port_mask == 0U) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max9296_info->index, max9296_info->deserial_name,
					sub_node.reg_addr, i, m_port_mask);
				continue;
			}
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max9296_info->index, max9296_info->deserial_name,
					sub_node.reg_addr, i);
				continue;
			}
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = (uint32_t)CAM_DIAG_REG;
                        //不允许移动超过 7 位。移动量为 10。
                        //左操作数 "0U" 的基本类型（带符号型）与右操作数 "4U" 的基本类型（无符号型）不同。
                        // coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
                        // coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE((uint32_t)BIT_TYPE, (uint32_t)REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = (uint8_t)max9296_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = (uint8_t)max9296_info->deserial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			sub_reg_node->fault_clear = sub_node.fault_clear;
			sub_reg_node->cb_data = sub_node.cb_data;
			sub_reg_node->test_fault_inject = sub_node.test_fault_inject;
			if (sub_node.subtype == (uint8_t)DES_UNLOCK) {
				sub_reg_node->diag_info.t.reg.reg_active = 0;
				sub_reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				sub_reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				sub_reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}
			cam_diag_add_subnode(parent_node, sub_reg_node);
			bit_field++;
		}
	}
}

static void node_init(deserial_info_t *max9296_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node;
	entry_num = get_enrty_num_of_sen(max9296_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node.mask & (1u << i)) != 0U) {
			link = (node.subevent_id != 0U) ? (node.subevent_id + bit_field) : (i+1U);
            // coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            // coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_MASK_ALL : BIT(link-1U);
			m_port_mask = vin_port_mask_of_des(max9296_info, (int32_t)link_mask);
			if (m_port_mask == 0U) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max9296_info->index, max9296_info->deserial_name,
					node.reg_addr, i, m_port_mask);
				continue;
			}
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max9296_info->index, max9296_info->deserial_name,
					node.reg_addr, i);
				continue;
			}
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = (uint32_t)(CAM_DIAG_REG);
                        //不允许移动超过 7 位, 移动量为 10。
                        //左操作数 "0U" 的基本类型（带符号型）与右操作数 "4U" 的基本类型（无符号型）不同
                        // coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
                        // coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE((uint32_t)(BIT_TYPE), (uint32_t)REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = (uint8_t)max9296_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = (uint8_t)max9296_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == (uint8_t)DES_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
			} else if (node.subtype == (uint8_t)DES_VID_LOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
			} else {
				reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}
			(void)cam_diag_node_register(reg_node);
			bit_field++;
		}
	}
}

static void inject_pf(struct diag_node_info_s * node, int32_t inject)
{
	vin_info("diag_id 0x%x, %s\n", node->diag_id, inject != 0 ? "inject":"disable");
}
static void ser_errg_ctrl(sensor_info_t *sen, int32_t inject)
{
	uint16_t value1;
	value1 = (uint16_t)(inject != 0 ? 0x10 : 0x08);
	(void)vin_i2c_write_retry(sen->bus_num,
						(uint8_t)sen->serial_addr,
						(int32_t)REG16_VAL8,
						SER_ERRG_EN,
						value1);
}

static int32_t decode_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 0:
				reg = DEC_ERR_CNT_A_9296REG;
				break;
			case 1:
				reg = DEC_ERR_CNT_B_9296REG;
				break;
			default:
				reg = 0;
				break;
			}
			if (reg > 0)
				(void)vin_i2c_read_retry((uint32_t)bus, (uint8_t)dev, (int32_t)REG16_VAL8, (uint16_t)reg);
		}
	}
	return 0;
}

static int32_t test_decode_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint8_t i;
	sensor_info_t *sen;

	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 0:
				sen = (sensor_info_t*)des_info->sensor_info[0];
				break;
			case 1:
				sen = (sensor_info_t*)des_info->sensor_info[1];
				break;
			default:
				sen = NULL;
				break;
			}
			if(sen) {
				inject_pf(node, inject);
				ser_errg_ctrl(sen, inject);
			}
		}
	}
	return 0;
}

static void decode_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 3;  // bit0~1
	sub_node_info.reg_addr = 0x1b;  // LFLT_INT(bit3), IDLE_ERR(bit2), DEC_ERR(bit0~bit1)
	sub_node_info.subid = (uint8_t)MAX9296_DEC_ERR;
	sub_node_info.subtype = (uint8_t)DES_DEC_ERR_FLAG;
	sub_node_info.fault_clear = decode_fault_clear;
	sub_node_info.cb_data = (void*)max9296_info;
	sub_node_info.test_fault_inject = test_decode_fault_inject;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static void line_fault_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1b;  // LFLT_INT(bit3)
	sub_node_info.subid = (uint8_t)MAX9296_LEFT_INT;
	sub_node_info.subtype = (uint8_t)DES_LFLT_INT;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static int32_t max_rtra_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = (int32_t) node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 3: {
					reg = MAX_RT_ERR_CNT_9296REG;
					(void)vin_i2c_read_retry((uint32_t)bus, (uint8_t)dev, (int16_t)REG16_VAL8, (uint16_t)reg);
				}
				break;
			default:
		                vin_dbg("%s: switch default %d\n", __func__, i);
				break;
			}
		}
	}
	return 0;
}

static int32_t test_max_rtra_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i;
	int32_t bus, dev;
	uint16_t value1, value2;
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 3: {
					inject_pf(node, inject);
					if (inject) {
						value1 = 0x10; value2 = 0x08;
					} else {
						value1 = 0x08; value2 = 0x20;
					}
					(void)vin_i2c_write_retry((uint32_t)bus,
										(uint8_t)dev,
										(int32_t)REG16_VAL8,
										MAX9296_MAX_RT_LIMIT,
										0x12);
					(void)vin_i2c_write_retry((uint32_t)bus,
										(uint8_t)dev,
										(int32_t)REG16_VAL8,
										MAX9296_ERRG_EN,
										value1);
					(void)vin_i2c_write_retry((uint32_t)bus,
										(uint8_t)dev,
										(int32_t)REG16_VAL8,
										MAX9296_ERRG_CGF,
										value2);
				}
				break;
			default:
		                vin_dbg("%s: switch default %d\n", __func__, i);
				break;
			}
		}
	}
	return 0;
}

static void arq_max_rtra_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1d;  // MAX_RT(bit3)
	sub_node_info.subid = (uint8_t)MAX9296_MAX_RT;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = (uint8_t)DES_MAX_RT_FLAG_0;
	sub_node_info.fault_clear = max_rtra_fault_clear;
	sub_node_info.test_fault_inject = test_max_rtra_fault_inject;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static int32_t vid_pxl_crc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev;
	int32_t clear_reg[] = {	VID_PXL_CRC_CNT_X_9296REG,
							VID_PXL_CRC_CNT_Y_9296REG,
							VID_PXL_CRC_CNT_Z_9296REG,
							VID_PXL_CRC_CNT_U_9296REG};
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 0: {
					num = (uint8_t)(sizeof(clear_reg) / sizeof(clear_reg[0]));
					for (j = 0; j < num; j++) {
						(void)vin_i2c_read_retry((uint32_t)bus, (uint8_t)dev, (int32_t)REG16_VAL8, (uint16_t)clear_reg[j]);
					}
				}
				break;
			default:
		                vin_dbg("%s: switch default %d\n", __func__, i);
				break;
			}
		}
	}
	return 0;
}

static int32_t test_vid_pxl_crc_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint8_t i;
	sensor_info_t *sen;
	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 0:
				sen = (sensor_info_t*)des_info->sensor_info[0];
				if(sen == NULL)
					sen = (sensor_info_t*)des_info->sensor_info[1];
				break;
			default:
				sen = NULL;
				break;
			}
			if(sen) {
				inject_pf(node, inject);
				ser_errg_ctrl(sen, inject);
			}
		}
	}
	return 0;
}

static void vid_pxl_crc_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 1;  // bit0
	sub_node_info.reg_addr = 0x1f;  // VID_PXL
	sub_node_info.subid = (uint8_t)MAX9296_VID_PXL_CRC;
	sub_node_info.subtype = (uint8_t)DES_VID_PXL_CRC_ERR_0;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.fault_clear = vid_pxl_crc_fault_clear;
	sub_node_info.cb_data = (void*)max9296_info;
	sub_node_info.test_fault_inject = test_vid_pxl_crc_fault_inject;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static int32_t lcrc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev;
	int32_t clear_reg[] = {	LCRC_ERR_CNT_0_9296REG,
							LCRC_ERR_CNT_1_9296REG,
							LCRC_ERR_CNT_2_9296REG,
							LCRC_ERR_CNT_3_9296REG};
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 3: {
					num = (uint8_t)(sizeof(clear_reg) / sizeof(clear_reg[0]));
					for (j = 0; j < num; j++) {
						(void)vin_i2c_read_retry((uint32_t)bus, (uint8_t)dev, (int32_t)REG16_VAL8, (uint16_t)clear_reg[j]);
					}
				}
				break;
			default:
		                vin_dbg("%s: switch default %d\n", __func__, i);
				break;
			}
		}
	}
	return 0;
}

static int32_t test_lcrc_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i;
	sensor_info_t *sen;
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	for (i = 0; i < MAX_BIT_NUM; i++) {
                // coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if ((node->diag_info.t.reg.reg_mask & (1U << i)) != 0U) {
			switch (i) {
			case 3:
				sen = (sensor_info_t*)des_info->sensor_info[0];
				if(sen == NULL)
					sen = (sensor_info_t*)des_info->sensor_info[1];
				break;
			default:
				sen = NULL;
				break;
			}
			if(sen) {
				inject_pf(node, inject);
				ser_errg_ctrl(sen, inject);
			}
		}
	}
	return 0;
}

static void video_line_crc_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1f;  // LCRC
	sub_node_info.subid = (uint8_t)MAX9296_LCRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = (uint8_t)DES_LCRC_ERR;
	sub_node_info.fault_clear = lcrc_fault_clear;
	sub_node_info.cb_data = (void*)max9296_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static void link_lock_diag_init(deserial_info_t *max9296_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x13;  // link lock
	sub_node_info.subid = (uint8_t)MAX9296_UNLOCK;
	sub_node_info.subtype = (uint8_t)DES_UNLOCK;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	if (parent_node == NULL) {
		node_init(max9296_info, sub_node_info);
	} else {
		sub_node_init(max9296_info, parent_node, sub_node_info);
	}
}

static int32_t test_line_memory_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i, num;
	int32_t bus, dev;
	uint16_t value1;
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;
	int32_t dpll_reg[] = {	MAX9296_PYH0_DPLL,
							MAX9296_PYH1_DPLL,
							MAX9296_PYH2_DPLL,
							MAX9296_PYH3_DPLL};

	num = (uint8_t)(sizeof(dpll_reg) / sizeof(dpll_reg[0]));
	inject_pf(node, inject);
	value1 = (uint16_t)((bool)inject ? 0x21 : 0x34);
	for (i = 0; i < num; i++) {
		(void)vin_i2c_write_retry((uint32_t)bus,
							(uint8_t)dev,
							(int32_t)REG16_VAL8,
							(uint16_t)dpll_reg[i],
							value1);
	}
	return 0;
}

static void line_memory_diag_init(deserial_info_t *max9296_info)
{
	node_info_t node_info;
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	node_info.mask = 6;
	node_info.reg_addr = 0x312;
	node_info.subid = (uint8_t)MAX9296_LMO_ERR;
	node_info.subevent_id = 1;
	node_info.subtype = (uint8_t)DES_LMO_ERR;
	node_info.test_fault_inject = test_line_memory_fault_inject;
	node_init(max9296_info, node_info);
}

static int32_t test_video_lock_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t value, event_id, index, enable_pipe;
	sensor_info_t *sen = NULL;
	int32_t intf_type;
	// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
	event_id = (uint16_t)DIAG_DEVINDEX(node->diag_id);
	index = event_id & 0x0fu;
	if (index == 0u)
		return -1;
	sen = (sensor_info_t*)des_info->sensor_info[index-1u];
	if(sen) {
		intf_type = vin_sensor_emode_parse(sen, 'I');
		if (intf_type == 1) {
			enable_pipe = 0x13u;  // pipex
		} else {
			enable_pipe = 0x43u;  // pipez
		}
		inject_pf(node, inject);
		value = (inject == 1) ? 0x03u : enable_pipe;
		(void)vin_i2c_write_retry(sen->bus_num,
							(uint8_t)sen->serial_addr,
							REG16_VAL8,
							0x02u,
							value);
	}
	return 0;
}

static void video_lock_diag_init(deserial_info_t *max9296_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_config_index;
	uint32_t vid_lock_regs[2] = {0x1fc, 0x21c};
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	int32_t ret = max9296_get_deserial_link_info(max9296_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			max9296_info->index, max9296_info->deserial_name);
		return;
	}

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint8_t i = 0u; i < (uint8_t)LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			node_info.mask = 0x01;  // bit0, vid_lock
			node_info.reg_addr = (int32_t)vid_lock_regs[i];
			node_info.subid = (uint8_t)MAX9296_VID_LOCK;
			node_info.subtype = (uint8_t)DES_VID_LOCK;
			node_info.subevent_id = i + 1u;
			node_info.cb_data = (void*)max9296_info;
			node_info.test_fault_inject = test_video_lock_inject;
			node_init(max9296_info, node_info);
		}
	}
}

static int32_t max9296_diag_enable(deserial_info_t *max9296_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;

	if (max9296_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}

	bus = max9296_info->bus_num;
	deserial_addr = max9296_info->deserial_addr;
	pdata = max9296_diag_cfg;
	setting_size = (int32_t)(sizeof(max9296_diag_cfg)/sizeof(uint32_t)/2U);
	ret = vin_write_array(bus, deserial_addr, (int)REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s init fail\n",
			max9296_info->index, max9296_info->deserial_name);

	return ret;
}

#ifdef CAMERA_FRAMEWORK_HBN
#include "poc_diag.h"
#endif
// coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_05
static int32_t deserializer_diag_nodes_init(deserial_info_t *max9296_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t gpio_index = -1;
	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("diag init\n");
	if (max9296_addr_check(max9296_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max9296_info->index, max9296_info->deserial_name, max9296_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max9296_info, &sensor_info) != 1u)
		return RET_OK;
	ret = max9296_diag_enable(max9296_info);
	if(ret < 0) {
		vin_err("deserial%d %s diag init fail\n",
			max9296_info->index, max9296_info->deserial_name);
		return ret;
	}
	/****************************errb*************************/
	gpio_index = ERRB_PIN(max9296_info);
	entry_num = get_enrty_num_of_sen(max9296_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			// coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
			// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
			parent_node->diag_id = \
			CAM_DES_DIAG_ID(entry_num, LINK_ALL_FLAG, (uint32_t)DES_ERRB, (uint32_t)MAX9296_ERRB);
			parent_node->port_mask = vin_port_mask_of_des(max9296_info, LINK_MASK_ALL);
			parent_node->diag_type =  (uint32_t)(CAM_GPIO_TYPE(gpio_index));
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = (uint8_t)(CAM_GPIO_TYPE(gpio_index));
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			(void)cam_diag_node_register(parent_node);
			vin_dbg("deserial%d %s errb pin %d, gpio_type %d, gpio_active %d\n",
				max9296_info->index, max9296_info->deserial_name,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}
	decode_diag_init(max9296_info, parent_node);
	line_fault_diag_init(max9296_info, parent_node);
	arq_max_rtra_diag_init(max9296_info, parent_node);
	vid_pxl_crc_diag_init(max9296_info, parent_node);
	video_line_crc_diag_init(max9296_info, parent_node);

	/****************************link lock*************************/
	gpio_index = LOCK_PIN(max9296_info);
	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			// coverity[misra_c_2012_rule_12_2_violation:SUPPRESS], ## violation reason SYSSW_V_12.2_01
			// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
			parent_node1->diag_id = \
			CAM_DES_DIAG_ID(entry_num, LINK_ALL_FLAG, DES_UNLOCK, MAX9296_LOCK);
			parent_node1->port_mask = vin_port_mask_of_des(max9296_info, LINK_MASK_ALL);
			parent_node1->diag_type = (uint32_t)(CAM_GPIO_TYPE(gpio_index));
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = (uint8_t)(CAM_GPIO_TYPE(gpio_index));
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			(void)cam_diag_node_register(parent_node1);
			vin_dbg("deserial%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				max9296_info->index, max9296_info->deserial_name,
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	link_lock_diag_init(max9296_info, parent_node1);

	/****************************reg poll*************************/
	line_memory_diag_init(max9296_info);
	video_lock_diag_init(max9296_info);

#ifdef CAMERA_FRAMEWORK_HBN
	if (max9296_info->poc_info == NULL)
		max_poc_diag_init(max9296_info);
#endif
	vin_info("deserial%d %s diag init end\n",
		max9296_info->index, max9296_info->deserial_name);
	return ret;
}
#endif  //  #ifdef CAM_DIAG

// coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
DESERIAL_MAX_MODULE(max9296, max9296_link_enable, NULL, max9296_mfp_cfg, max9296_get_pipe_info);
deserial_module_t max9296 = {
	.module = DESERIAL_MNAME(max9296),
	.init = deserializer_init,
	.stream_on = deserializer_stream_on,
	.stream_off = deserializer_stream_off,
	.start_physical = deserializer_start_physical,
	.deinit = deserializer_deinit,
	.reset = deserializer_reset,
#ifdef CAM_DIAG
	.diag_nodes_init = deserializer_diag_nodes_init,
#endif
};
// PRQA S --
