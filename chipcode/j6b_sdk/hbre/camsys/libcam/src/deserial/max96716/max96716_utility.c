//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max96716]:[%s][%d]" fmt, __func__, __LINE__

#include <string.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "./max96716_setting.h"
#include "./max_common.h"

#define MAX_BIT_NUM		8
#define LINK_ALL_FLAG	0x0f
#define LINK_MASK_ALL	0x3
#define INVALID_DESERIAL_ADDR 0xff
#define MAX96716_CSI_LANE_DEFAULT 	(4)
#define MAX96716_CSI_SPEED_1V_DEFAULT	(1200)
#define MAX96716_CSI_SPEED_nV_DEFAULT	(2000)
#define MAX96716_CSI_SPEED_hV_DEFAULT	(2500)
#define MAX96716_CSI_DATATYPE_DEFAULT 	(0x2C)

static inline int32_t max96716_addr_check(uint32_t deserial_addr)
{
	return ((deserial_addr == INVALID_DESERIAL_ADDR) ? -1 : 0);
}

static int32_t max96716_reset(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	usleep(60*1000);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
			RESET_REG, RESET_VAL);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x\n", bus, slave_addr,
				RESET_REG, RESET_VAL);
		return ret;
	}
	usleep(60*1000);
	return ret;
}

static int32_t max96716_get_deserial_link_info(deserial_info_t *deserial_if,
					       pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	uint32_t tmp = 0;
	uint32_t csi_index = 0;

	for (i = 0; i < LINK_MAX; i++) {
		if (deserial_if->sensor_info[i] != NULL) {
			tmp |= (1 << SENSOR_INFO(i)->deserial_port);
			if (((sensor_info_t *)(deserial_if->sensor_info[i]))->sensor_ops != NULL) {
				ret = vin_sensor_emode_parse(SENSOR_INFO(i), 'D');
				if (ret < 0) {
					vin_err("sensor %s datatype parse fail\n", SENSOR_INFO(i)->sensor_name);
					return ret;
				}
				pipe_info->pipe_datatype[i] = ret;
				csi_index = deserial_if->deserial_csi[SENSOR_INFO(i)->deserial_port];
				if (csi_index > CSI_NUM) {
					vin_err("max96716 deserial_csi value only support 0 or 1\n");
					return -1;
				} else {
					pipe_info->pipe_to_csi[i] = csi_index;
				}
			}
			pipe_info->pipe_num++;
		} else if (deserial_if->port_desp[i] != NULL) {
			tmp |= (1 << i);
			ret = vin_string_parse(deserial_if->port_desp[i], 'D');
			if (ret < 0) {
				vin_err("sensor %s datatype parse fail\n", deserial_if->port_desp[i]);
				return ret;
			}
			pipe_info->pipe_datatype[i] = ret;
			csi_index = deserial_if->deserial_csi[i];
			if (csi_index > CSI_NUM) {
				vin_err("max96716 deserial_csi value only support 0 or 1\n");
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

static void max96716_get_pipe_vc(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	int32_t vc = 0;
	int32_t link_vc_arry[LINK_MAX][VC_MAX];

	for (i = 0; i < LINK_MAX; i ++) {
		if (deserial_if->sensor_info[i] != NULL) {
			link_vc_arry[i][0] = vc++;
			if (SENSOR_INFO(i)->config_index & BIT(B_DUAL_ROI))
				link_vc_arry[i][1] = vc++;
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		if (deserial_if->port_desp[i] != NULL) {
			link_vc_arry[i][0] = vc++;
			ret = vin_string_parse(deserial_if->port_desp[i], PDESP_F_SEN_CONFIG_INDEX);
			if ((ret >= 0) && (ret & BIT(B_DUAL_ROI)))
				link_vc_arry[i][1] = vc++;
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		link_vc_arry[i][0] = -1;
		link_vc_arry[i][1] = -1;
	}
	memcpy(pipe_info->pipe_vc_arry, link_vc_arry, sizeof(link_vc_arry));
	return;
}

static void max96716_change_pipe_csi_map(uint32_t *pdata, uint32_t csi_index)
{
	if (csi_index == 1)
		pdata[3] = PIPE_MAP_TO_CSI1;
	else
		pdata[3] = PIPE_MAP_TO_CSI0;
}

static int32_t max96716_change_pipe_setting(uint32_t *pdata, pipe_info_t *pipe_info,
					   uint32_t setting_size, int32_t pipe_index,
					   uint32_t vc_idx, uint32_t vc_num)
{
	deserial_change_pipe_vc(pdata, vc_idx, vc_num);
	max96716_change_pipe_csi_map(pdata, pipe_info->pipe_to_csi[pipe_index]);
	if (SETTING_SIZE - pipe_info->setting_size[pipe_index] < setting_size / sizeof(uint32_t)) {
		vin_err("The setting size is more than %d\n", SETTING_SIZE);
		return -1;
	}
	memcpy(pipe_info->pdata[pipe_index] + pipe_info->setting_size[pipe_index],
	       pdata, setting_size);
	pipe_info->setting_size[pipe_index] += setting_size / sizeof(uint32_t);
	return 0;
}

static int32_t  max96716_get_pipe_setting(pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	uint32_t tmp_size, i;

	for (i = 0; i < LINK_MAX; i++) {
		if (((uint32_t)1 << i) & pipe_info->pipe_config_index) {
			if ((pipe_info->pipe_datatype[i]) == EMODE_RAW12) {
				pipe_info->setting_size[i] = 0;
				if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
					tmp_size = sizeof(max96716_raw_pipe_setting[i]);
					ret = max96716_change_pipe_setting(max96716_raw_pipe_setting[i], pipe_info, tmp_size,
									i, PIPE_VC0_SETTING_IDX, pipe_info->pipe_vc_arry[i][0]);
					if (ret < 0) {
						vin_err("max96716 change pipe setting fail\n");
						return ret;
					}
				}
				if(pipe_info->pipe_vc_arry[i][1] >= 0) {        // override vc1 to dst vc
					tmp_size = sizeof(max96716_raw_pipe_vc1_setting[i]);
					ret = max96716_change_pipe_setting(max96716_raw_pipe_vc1_setting[i], pipe_info, tmp_size,
									i, PIPE_VC1_SETTING_IDX, pipe_info->pipe_vc_arry[i][1]);
					if (ret < 0) {
						vin_err("max96716 change pipe setting fail\n");
						return ret;
					}
				}
			} else if ((pipe_info->pipe_datatype[i]) == EMODE_YUV422) {
				pipe_info->setting_size[i] = 0;
				if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
					tmp_size = sizeof(max96716_yuv_pipe_setting[i]);
					ret = max96716_change_pipe_setting(max96716_yuv_pipe_setting[i], pipe_info, tmp_size,
									i, PIPE_VC0_SETTING_IDX, pipe_info->pipe_vc_arry[i][0]);
					if (ret < 0) {
						vin_err("max96716 change pipe setting fail\n");
						return ret;
					}
				}
			} else {
				vin_err("Don't support datatype %d, i: %d\n", pipe_info->pipe_datatype[i], i);
				return -1;
			}
		}
		vin_info("setting_size[%d] = %d\n", i, pipe_info->setting_size[i]);
	}
	return 0;
}

int32_t max96716_one_shot_reset(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, val, ret1 = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;

	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1};
	device_info_t dev_info;

	dev_info.reg_addr = MAX96716_REV_REG;
	ret1 = deserial_get_dev_rev(deserial_if, &dev_info);
	if (ret1 < 0) {
		vin_warn("max96716 can't get revision!!!\n");
		dev_info.dev_rev = MAX96716_DEVICE_REV4;
	}

	if (dev_info.dev_rev == MAX96716_DEVICE_REV4) {
		ret1 = deserial_get_gmsl_speed(deserial_if, gmsl_speed, LINK_MAX);
		if (ret1 < 0) {
			vin_err("max96716 get gmsl speed fail!!!\n");
			return ret1;
		}
	}

	if (link_mask & (1 << MAX96716_LINK_A)) {
		if (dev_info.dev_rev == MAX96716_DEVICE_REV4) {
			if (gmsl_speed[MAX96716_LINK_A] == GMSL_MODE6) {
				pdata = max96716_linka_oneshot_reset_pre_setting_6g;
				setting_size = sizeof(max96716_linka_oneshot_reset_pre_setting_6g) / sizeof(uint32_t) / 2;
			} else if (gmsl_speed[MAX96716_LINK_A] == GMSL_MODE3){
				pdata = max96716_linka_oneshot_reset_pre_setting_3g;
				setting_size = sizeof(max96716_linka_oneshot_reset_pre_setting_3g) / sizeof(uint32_t) / 2;
			} else {
				vin_dbg("max96716 linka no need to do pre setting\n");
				setting_size = 0;
			}
			if (setting_size > 0) {
				ret1 = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
				if (ret1 < 0) {
					vin_warn("max96716 linka oneshot reset pre setting fail\n ");
				}
			}
		}
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINKA_ONESHOT_RESET_REG);
		val |= 0x20;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
							LINKA_ONESHOT_RESET_REG,
							val);
	}

	if (link_mask & (1 << MAX96716_LINK_B)) {
		if (dev_info.dev_rev == MAX96716_DEVICE_REV4) {
			if (gmsl_speed[MAX96716_LINK_B] == GMSL_MODE6) {
				pdata = max96716_linkb_oneshot_reset_pre_setting_6g;
				setting_size = sizeof(max96716_linkb_oneshot_reset_pre_setting_6g) / sizeof(uint32_t) / 2;
			} else if (gmsl_speed[MAX96716_LINK_B] == GMSL_MODE3){
				pdata = max96716_linkb_oneshot_reset_pre_setting_3g;
				setting_size = sizeof(max96716_linkb_oneshot_reset_pre_setting_3g) / sizeof(uint32_t) / 2;
			} else {
				vin_dbg("max96716 linkb no need to do pre setting\n");
				setting_size = 0;
			}
			if (setting_size > 0) {
				ret1 = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
				if (ret1 < 0) {
					vin_warn("max96716 linkb oneshot reset pre setting fail\n ");
				}
			}
		}
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINKB_ONESHOT_RESET_REG);
		val |= 0x20;
		ret += hb_vin_i2c_write_reg16_data8(bus, slave_addr,
							LINKB_ONESHOT_RESET_REG,
							val);
	}
	return ret;
}

static int32_t max96716_gmsl_speed_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1};
	uint8_t val, gmsl_val;
	int16_t gmsl_reg[LINK_MAX] = {GMSL_REG_LINKA, GMSL_REG_LINKB};
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = deserial_get_gmsl_speed(deserial_if, gmsl_speed, LINK_MAX);
	if (ret < 0) {
		vin_err("max96716 get gmsl speed fail!!!\n");
		return ret;
	}
	for (i = 0; i < LINK_MAX; i++) {
		if (gmsl_speed[i] == -1)
			continue;
		if (gmsl_speed[i] == GMSL_MODE3) {
			gmsl_val = GMSL_3GBPS;
		} else if (gmsl_speed[i] == GMSL_MODE6) {
			gmsl_val = GMSL_6GBPS;
		} else {
			vin_err("max96716 don't support gmsl speed %dgbps\n", gmsl_speed[i]);
			return -1;
		}
		ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, gmsl_reg[i]);
		if (ret < 0) {
			vin_err("read max96716 gmsl speed reg 0x%x fail!!!\n", gmsl_reg[i]);
			return -1;
		}

		if ((i == 0u) && (ret & GMSL_LOCAL_CC) != 0u) {  // here only check reg1, disable local cc is not allow
			vin_err("max96716 gmsl local cc disable reg 0x%x, ret = 0x%x\n", gmsl_reg[i], ret);
			return -1;
		}

		val = ret & SHIFT_8BIT;
		if ((val & GMSL_MASK) == gmsl_val) {  // The current speed is the same as the speed to be set
			vin_info("The rate has already been configured\n");
			continue;
		}
		val &= (~GMSL_MASK);
		val |= gmsl_val;
		vin_info("gmsl speed = %d, gmsl_reg = 0x%x\n", val, gmsl_reg[i]);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, gmsl_reg[i], val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail!!!\n", bus,
				slave_addr, gmsl_reg[i], val);
			return ret;
		}
	}
	return ret;
}

static int32_t max96716_gmsl_err_chanel_phase_fix(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1};
	uint32_t bus = deserial_if->bus_num, setting_size = 0;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t *pdata = NULL;
	device_info_t dev_info;

	dev_info.reg_addr = MAX96716_REV_REG;
	ret = deserial_get_dev_rev(deserial_if, &dev_info);
	if (ret < 0) {
		vin_err("max96716 get revision fail!!!\n");
		return ret;
	}
	if (dev_info.dev_rev != MAX96716_DEVICE_REV4) {
		vin_info("max96716 rev%d no err fix\n", dev_info.dev_rev);
		return RET_OK;
	}
	ret = deserial_get_gmsl_speed(deserial_if, gmsl_speed, LINK_MAX);
	if (ret < 0) {
		vin_err("max96716 get gmsl speed fail!!!\n");
		return ret;
	}
	for (i = 0; i < LINK_MAX; i++) {
		if (gmsl_speed[i] == -1)
			continue;
		if (gmsl_speed[i] == GMSL_MODE3) {
			pdata = max96716_err_fix_3g[i];
			setting_size = sizeof(max96716_err_fix_3g[i])/sizeof(uint32_t)/3;
		} else if (gmsl_speed[i] == GMSL_MODE6) {
			pdata = max96716_err_fix_6g[i];
			setting_size = sizeof(max96716_err_fix_6g[i])/sizeof(uint32_t)/3;
		} else {
			vin_info("max96716 under %dgbps no err fix\n", gmsl_speed[i]);
			return RET_OK;
		}
		ret = vin_i2c_bit_array_write8(bus, slave_addr, REG_WIDTH_16bit, setting_size, pdata);
		if (ret < 0) {
			vin_err("write err chanel phase reg failed!\n");
			return ret;
		}
		vin_info("link%s err fix success\n", (i == 0) ? "a": "b");
	}
	return ret;
}


static int32_t max96716_link_lock_check(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint16_t lock_reg[LINK_MAX] = {LINKA_LOCK_REG, LINKB_LOCK_REG};
	int32_t timeout;

	for (i = 0; i < LINK_MAX; i ++) {
		timeout = 0;
		if (link_mask & (1 << i)) {
			while (timeout <= LINK_LOCK_TIMEOUT) {     // if timeout 100ms, lock fail!
				ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, lock_reg[i]);
				if (ret < 0) {
					vin_err("%s read link %d lock status fail!!!\n",
						deserial_if->deserial_name, i);
					return ret;
				}
				if (ret & LINK_LOCK_MASK) {
					break;
				}
				if (timeout + 20 > LINK_LOCK_TIMEOUT) {
					vin_err("%s link %d lock timeout %dms!!! link lock reg val is 0x%x\n",
						deserial_if->deserial_name, i, timeout, ret);
					return -1;
				}
				usleep(20*1000);
				timeout += 20;
			}
		}
	}
	vin_info("%s link is locked, link_mask 0x%x, lock time is %dms\n",
		 deserial_if->deserial_name, link_mask, timeout);
	return RET_OK;
}

static int32_t max96716_single_link_operate(deserial_info_t *deserial_if, uint32_t link_index)
{
	int32_t ret = 0;
	uint32_t *pdata = NULL;
	uint32_t link_en_val = 0;
	int32_t setting_size = 0;
	uint16_t link_en_reg = 0xf00;
	uint32_t bus = deserial_if->bus_num;
	uint8_t dev = deserial_if->deserial_addr;
	ret = vin_i2c_read_retry(bus, dev, REG16_VAL8, link_en_reg);
	if (ret < 0) {
		vin_err("read reg 0x%2x fail\n", link_en_reg);
		return ret;
	}
	link_en_val = (uint32_t)ret;
	if (link_index == 0x01U) {
		link_en_val &= 0xfcU;
		link_en_val |= 0x01U;
		pdata = max96716_link_enable_setting[0];
		pdata[2] = link_en_val;
		setting_size = sizeof(max96716_link_enable_setting[0])/sizeof(uint32_t)/3U;
	} else if (link_index == 0x02U) {
		link_en_val &= 0xfcU;
		link_en_val |= 0x02U;
		pdata = max96716_link_enable_setting[1];
		pdata[2] = link_en_val;
		setting_size = sizeof(max96716_link_enable_setting[1])/sizeof(uint32_t)/3U;
	} else if (link_index == 0x03U) {
		return 0;
	}
	if ((uint32_t)ret == link_en_val)
		return 0;
	vin_info("single link%s enable val 0x%x\n", (link_index == 0x01U) ? "a": "b", link_en_val);
	ret = vin_i2c_bit_array_write8(bus, dev, REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0) {
		vin_err("single link%s enable fail!\n", (link_index == 0x01U) ? "a": "b");
		return ret;
	}
	(void)usleep(100*1000);
	return 0;
}

static int32_t max96716_link_enable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, linka = 0, linkb = 0;
	uint8_t val = 0, val1 = 0, link_enable;
	uint32_t bus = deserial_if->bus_num, setting_size = 0, link_index;
	uint8_t slave_addr = deserial_if->deserial_addr;
	pipe_info_t pipe_info = {0};
	uint32_t *pdata = NULL;
	if (max96716_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	pipe_info.pipe_num = 0;
	link_index = link_mask & GMSL_MASK;
	ret = max96716_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;
	vin_info("link_index = %d, link_mask = 0x%x, pipe_info.pipe_num = %d\n",
              link_index, link_mask, pipe_info.pipe_num);
	pdata = max96716_video_pipe_config;
	setting_size = sizeof(max96716_video_pipe_config)/sizeof(uint32_t)/2;
	if (pipe_info.pipe_num == 1) {
		if (link_index == 1) {
			pdata[1] = 0x01;  // pipey(input: linka,stream id1)
		} else if (link_index == 2) {
			pdata[1] = 0x30;  // pipez(input: linkb,stream id2)
		} else if (link_index == MAX96716_LINKALL) {
			return 0;
		}
		ret = max96716_single_link_operate(deserial_if, link_index);
		if (ret < 0)
			return -1;
	} else if (pipe_info.pipe_num == 2) {
		if(link_index == MAX96716_LINKALL) {
			ret = vin_deserial_state_check(deserial_if, MAX96716_LINK_A);
			if (ret > 0)
				link_index &= ~(1 << MAX96716_LINK_A);
			ret = vin_deserial_state_check(deserial_if, MAX96716_LINK_B);
			if (ret > 0)
				link_index &= ~(1 << MAX96716_LINK_B);
		}
		pdata[1] = 0x31;
		/* enable current link */
		if (link_index != MAX96716_LINKALL) {
			ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, 0xF00);
			if (ret  < 0) {
				return -1;
			}
			link_enable = (uint8_t)ret;
			if (((link_enable & 0x3U) & link_index) == 0U) {
				link_enable |= link_index;
				ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0xF00, link_enable);
				if (ret < 0) {
					return -1;
				}
				vin_info("enable current link %d link_en 0x%x\n", link_index, link_enable);
			}
		}

		ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, MAX96716_LINK_A + 1);
		if (ret < 0) {
			return -1;
		}
		linka = val = (uint8_t)ret;
		ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, MAX96716_LINK_B + 2);
		if (ret < 0) {
			return -1;
		}
		linkb = val1 = (uint8_t)ret;
		if (link_mask == 1) {
			val &= ~BIT(4);
			val1 |= BIT(2);
		} else if (link_mask == 2) {
			val |= BIT(4);
			val1 &= ~BIT(2);
		} else if (link_mask == MAX96716_LINKALL) {
			val &= ~BIT(4);
			val1 &= ~BIT(2);
		}
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, MAX96716_LINK_A + 1, val);
		if (ret < 0) {
			return -1;
		}
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, MAX96716_LINK_B + 2, val1);
		if (ret < 0) {
			return -1;
		}
	} else {
		vin_err("max96716 link num %d is not support\n", pipe_info.pipe_num);
		return -1;
	}
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("write max96716 video pipe fail!\n");
		return ret;
	}

	if (max96716_link_lock_check(deserial_if, link_mask) == 0)
		return ret;

	ret = max96716_one_shot_reset(deserial_if, link_mask);
	if(ret < 0) {
		vin_err("deserial%d %s one shot reset fail, link %x\n",
			deserial_if->index, deserial_if->deserial_name, link_mask);
		return ret;
	}

	usleep(100 * 1000);
	ret = max96716_link_lock_check(deserial_if, link_mask);
	if (ret < 0) {
		int32_t wa = 0, wb = 0, link_en = 0;
		if (pipe_info.pipe_num == 2) {
			vin_warn("link lock check ret %d, restore reg 0x%x, 0x%x value 0x%x, 0x%x\n",
				ret, (MAX96716_LINK_A + 1), (MAX96716_LINK_B + 2), linka, linkb);
			wa = hb_vin_i2c_write_reg16_data8(bus, slave_addr, MAX96716_LINK_A + 1, linka);
			wb = hb_vin_i2c_write_reg16_data8(bus, slave_addr, MAX96716_LINK_B + 2, linkb);
			if (wa < 0 || wb < 0) {
				vin_err("restore error wa %d wb %d\n", wa, wb);
				return -1;
			}
			/* current link is not locked, disable link_en */
			if (link_index != MAX96716_LINKALL) {
				link_en = hb_vin_i2c_read_reg16_data8(bus, slave_addr, 0xF00);
				if (link_en < 0) {
					vin_err("failed to read link_en\n");
					return -1;
				}
				link_en &= (~link_index);
				(void)hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0xF00, link_en);
				vin_info("disable current link %d link_en 0x%x\n", link_index, link_en);
				return -1;
			}
			/* MAX96716_LINKALL retry check link */
			if (linka & BIT(4)) {
				link_index &= (~1);
			}
			if (linkb & BIT(2)) {
				link_index &= (~2);
			}
			ret = max96716_link_lock_check(deserial_if, link_index);
		}
	}
	return ret;
}

static int32_t max96716_get_pipe_info(deserial_info_t *deserial_if, deserial_pipe_info_t *epipe_info)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info;
	if ((deserial_if == NULL) || (epipe_info == NULL))
		return -1;
	(void)memset((void *)&pipe_info, 0, sizeof(pipe_info));
	ret = max96716_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;

	epipe_info->pipe_num = pipe_info.pipe_num;
	epipe_info->pipe_config_index = pipe_info.pipe_config_index;
	return RET_OK;
}

static int32_t max96716_trig_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link, uint8_t gpio_id)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t trig_pin_num = 0;
	uint8_t gpio_index;
	uint16_t reg_addr;

	for (int32_t i = 0; i < DES_LINK_NUM_MAX; i++)
		if (TRIG_PIN(deserial_if, i) >= 0)
			trig_pin_num++;

	if (trig_pin_num == 1)
		gpio_index = TRIG_PIN(deserial_if, 0);
	else
		gpio_index = TRIG_PIN(deserial_if, deserial_link);

	if (gpio_index > GPIO_INDEX_MAX) {
		vin_err("max96716 trig_pin is %d, exceeded the maximum value %d!\n",
			gpio_index, GPIO_INDEX_MAX);
		return -1;
	}
	val = GPIO_TO_TRIG_VAL;
	reg_addr = REG_ADDR_GPIO(gpio_index);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr, reg_addr, val);
		return ret;
	}
	vin_info("Deserial TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	// config tx
	reg_addr = MAX96716_GPIO_TX_ADDR(deserial_link, gpio_index);
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val &= (~GPIO_ID_MASK);
	val |= (gpio_id + GPIO_ID_OFFSET);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
			slave_addr, reg_addr, val);
		return ret;
	}
	vin_info("Deserial TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			slave_addr, deserial_link, gpio_index, reg_addr, val);
	// enable linkb tx
	if (deserial_link == MAX96716_LINK_B) {
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr - 1);
		val &= (~GPIO_ID_MASK);
		val |= GPIO_TX_GMSL;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr - 1, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr - 1, val);
			return ret;
		}
		vin_info("Deserial TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
				slave_addr, deserial_link, gpio_index, reg_addr - 1, val);
	}
	return ret;
}

static int32_t max96716_diag_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gpio_index = 0;
	uint16_t reg_addr;

	gpio_index = CAMERR_PIN(deserial_if, deserial_link);
	if (gpio_index < 0) {
		vin_err("max96716 link%d sensor err pin not set\n", deserial_link);
		return -1;
	}
	if (gpio_index > GPIO_INDEX_MAX) {
		vin_err("max96716 camerr_pin[%d] is %d, exceeded the maximum value %d!\n",
			deserial_link, gpio_index, GPIO_INDEX_MAX);
		return -1;
	}
	if (deserial_link == MAX96716_LINK_A)
		val = GPIO_BASE_VAL | GPIO_TO_DIAG_VAL;
	else
		val = GPIO_BASE_VAL;

	reg_addr = REG_ADDR_GPIO(gpio_index);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, slave_addr, reg_addr, val);
		return ret;
	}
	vin_info("Deserial RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			slave_addr, deserial_link, gpio_index, reg_addr, val);

	// config rx id
	reg_addr = MAX96716_GPIO_RX_ADDR(deserial_link, gpio_index);
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val &= (~GPIO_ID_MASK);
	val |= deserial_link;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, slave_addr, reg_addr, val);
		return ret;
	}
	vin_info("Deserial RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
			slave_addr, deserial_link, gpio_index, reg_addr, val);

	// enable linkb rx
	if (deserial_link != MAX96716_LINK_A) {
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr - 2);
		val &= (~GPIO_ID_MASK);
		val |= GPIO_LINKB_RX_EN;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr - 2, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr - 2, val);
			return ret;
		}
		vin_info("Deserial RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
				slave_addr, deserial_link, gpio_index, reg_addr - 2, val);
	}
	// modify max96716 mfp6 uart mode to gpio mode
	if (gpio_index == 6) {
		reg_addr = GMSL_REG3;
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
		val &= (~UART_1_EN);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
			return ret;
		}
		vin_info("Deserial RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
				slave_addr, deserial_link, gpio_index, reg_addr, val);
	}
	return ret;
}

static int32_t max96716_mfp_cfg(deserial_info_t *deserial_if,
			uint8_t gpio_mode, uint8_t gpio_id, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	if (max96716_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	if (gpio_mode & GPIO_TX_GMSL) {
		ret = max96716_trig_mode_config(deserial_if, deserial_link, gpio_id);
	} else if (gpio_mode & GPIO_RX_GMSL) {
		ret = max96716_diag_mode_config(deserial_if, deserial_link);
	} else {
		vin_err("max96716 don't support mfp mode 0x%x\n", gpio_mode);
		return -1;
	}
	return ret;
}

static int32_t max96716_phy_speed_tiny_tuning(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t lane_speed, setting_size, bus;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t *pdata = NULL;

	bus = deserial_if->bus_num;
	lane_speed = deserial_if->lane_speed;
	switch (lane_speed) {
	case LANE_SPEED_1249:
		pdata = max96716_1249Mbps_setting;
		setting_size = sizeof(max96716_1249Mbps_setting)/sizeof(uint32_t)/2;
		vin_info("sel 1249Mbps setting!\n");
		break;
	default:
		vin_err("%s lane_speed %dMbps not support\n",
				deserial_if->deserial_name, lane_speed);
		return -RET_ERROR;
	}

	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("write scaler binning register error\n");
		return ret;
	}

	return ret;
}

int32_t max96716_soft_rst_dpll_config(deserial_info_t *deserial_if, uint32_t num)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	uint32_t setting_size = 0;

	pdata = phy_speed_reset_dpll_config[num];
	setting_size = sizeof(phy_speed_reset_dpll_config[num]) / sizeof(uint32_t) / 2;
	ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s phy speed reset dpll hold reg set fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t max96716_phy_speed_normal_tuning(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, i;
	int8_t val;
	uint16_t reg;
	uint32_t phy_speed;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (link_num == 1) {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 1200) / 100;
	} else if (link_num == 2) {
        phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 2000) / 100;
	} else {
		vin_err("max96716 only 2 links support, %d is more than 2\n", link_num);
		return -1;
	}

	/* phy speed config */
	max96716_soft_rst_dpll_config(deserial_if, MAX96716_DPLL_HOLD);
	for (i = 0; i < CSI_NUM; i++) {
		reg = MIPICSIA_SPEED_REG + (i * 3);
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (val < 0) {
			vin_err("read %d@0x%x reg 0x%x fail!\n", bus, slave_addr, reg);
			return -1;
		}
		val &= (~MAXIM_PHYSPEED_MASK);
		val |= phy_speed;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr, reg, val);
			return -1;
		}
	}
	max96716_soft_rst_dpll_config(deserial_if, MAX96716_DPLL_REL);
	return ret;
}

static int32_t max96716_phy_speed_cfg(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, i;
	int8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t phy_speed;
	uint32_t phy_copy, deskew;
	uint32_t setting_size, tuning_mode;


	if (link_num == 1) {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 1200) / 100;
	} else {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 2000) / 100;
	}
	phy_copy = (deserial_if->lane_mode & (1 << 6)) ? 1 : 0;
	/* if lane_speed <=1.5G do not deskew */
	deskew = ((phy_speed >= 15U) && (deserial_if->lane_speed != 1500)) ? 1U : 0U;

	vin_info("deserial%d %s %u link %u00Mbps%s%s\n", deserial_if->index, deserial_if->deserial_name,
			link_num, phy_speed, (deskew) ? " deskew" : "", (phy_copy) ? " copy" : "");
	/* phy deskew config */
	setting_size = sizeof(max96716_phy_deskew_config[deskew])/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8,
		setting_size, max96716_phy_deskew_config[deskew]);
	if (ret < 0) {
		vin_err("deserial%d %s phy deskew setting fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max96716_phy_speed_normal_tuning(deserial_if, link_num);
	if (ret < 0)
		vin_err("max96716 phy speed setting fail\n");

	if (phy_copy == 1) {
		setting_size = sizeof(max96716_phy_copy_init_setting)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, slave_addr, REG16_VAL8,
				      setting_size, max96716_phy_copy_init_setting);
		if (ret < 0)
			vin_info("max96716 phy copy setting fail\n");
	}
	return ret;
}

static int32_t max96716_pipe_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	uint8_t link_num = 0;
	uint8_t val;
	int32_t pipe_config_index, setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = deserial_if->bus_num, i;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	uint32_t phy_type;

	max96716_get_pipe_vc(deserial_if, pipe_info);
	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	ret = max96716_get_pipe_setting(pipe_info);
	if (ret < 0) {
		vin_err("%s get pipe setting fail!!!\n", deserial_if->deserial_name);
		return ret;
	}

	pdata = max96716_tunnel_disable_config;
	setting_size = sizeof(max96716_tunnel_disable_config) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, slave_addr, (int)REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s deserial init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	for (i = 0; i < LINK_MAX; i++) {
		if (((uint32_t)1 << i) & pipe_info->pipe_config_index) {
			setting_size = pipe_info->setting_size[i]/2;
			pdata = pipe_info->pdata[i];
			ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				vin_err("deserial init fail!\n");
				return ret;
			}
		}
	}


#if 0
/* dphy timing setting */
	if (phy_type == 0) {
		pdata = max96716_dphy_timing_config;
		setting_size = sizeof(max96716_dphy_timing_config)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s cphy timing setting fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}
#endif
	return ret;
}

static int32_t max96716_tunnel_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	if (pipe_info->pipe_num > 1) {
		pdata = max96716_tunnel_yzmode_config;
		setting_size = sizeof(max96716_tunnel_yzmode_config)/sizeof(uint32_t)/2;
	} else {
		pdata = max96716_tunnel_ymode_config;
		setting_size = sizeof(max96716_tunnel_ymode_config)/sizeof(uint32_t)/2;
	}
	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s tunnel mode %d pipe setting fail\n",
			deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_num);
		return ret;
	}

	return ret;
}

static int32_t deserial_init_rec_check(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;

	if (deserial_if->deserial_attr & DES_ATTR_SKIP_INIT) {
		ret = -NOT_INIT_FLAG;
		return ret;
	}

	return ret;
}

static int32_t deserializer_stream_on(deserial_info_t *max96716_info, uint32_t port)
{
	int32_t ret = RET_OK, ret1= RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	if((max96716_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) == 0) {
		pdata = max96716_force_stream_on_setting;
		setting_size = sizeof(max96716_force_stream_on_setting) / sizeof(uint32_t) / 3;
		/* force only once */
		ret = hb_vin_i2c_read_reg16_data8(max96716_info->bus_num, max96716_info->deserial_addr, pdata[0]);
		ret1 = hb_vin_i2c_read_reg16_data8(max96716_info->bus_num, max96716_info->deserial_addr, pdata[3]);
		if ((ret >= 0) && (ret & pdata[1]) == pdata[2] && (ret1 >= 0) && (ret1 & pdata[4]) == pdata[5])
			return RET_OK;
	} else {
		pdata = max96716_stream_on_setting;
		setting_size = sizeof(max96716_stream_on_setting) / sizeof(uint32_t) / 3;
	}
	ret = max96716_one_shot_reset(max96716_info, MAX96716_LINKALL);
	if (ret < 0) {
		vin_err("max96716 one shot reset port %x fail\n", MAX96716_LINKALL);
	}
	ret = vin_i2c_bit_array_write8(max96716_info->bus_num, max96716_info->deserial_addr,
			      REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0)
		vin_err("max96716 stream on fail!!!\n");
	return ret;
}

static int32_t deserializer_stream_off(deserial_info_t *max96716_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	if((max96716_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) == 0) {
		pdata = max96716_force_stream_off_setting;
		setting_size = sizeof(max96716_force_stream_off_setting) / sizeof(uint32_t) / 2;
	} else {
		pdata = max96716_stream_off_setting;
		setting_size = sizeof(max96716_stream_off_setting) / sizeof(uint32_t) / 2;
	}
	ret = vin_write_array(max96716_info->bus_num, max96716_info->deserial_addr,
			      REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("max96716 stream off fail!!!\n");
	return ret;
}

static int32_t max96716_link_cfg(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	if (link_num == LINK_MAX) {
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, RESET_REG);
		if (ret < 0) {
			vin_err("read max96716 reg 0x%x fail!!!\n", RESET_REG);
			return -1;
		}
		val &= (~BIT(4)); //close auto link
		val |= MAX96716_LINKALL_REG_VALUE; //enable splitter mode, both linkA and linkB
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, RESET_REG, val);
		if (ret < 0) {
			return -1;
		}
	}

	return ret;
}

static int32_t max96716_ldo_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t setting_size;
	uint32_t *pdata = NULL;

	pdata = max96716_ldo_enable_config;
	setting_size = sizeof(max96716_ldo_enable_config)/sizeof(uint32_t)/3;
	ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
						 REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s ldo init fail\n",
			deserial_if->index, deserial_if->deserial_name);
	}

	return ret;
}

static int32_t max96716_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t setting_size;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;
	pipe_info_t pipe_info = {0};

	ret = max96716_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0) {
		vin_err("max96716 get link mask fail!!!\n");
		return ret;
	}

	ret = deserial_init_rec_check(deserial_if);
	if(ret < 0) {
		if (ret == -NOT_INIT_FLAG) {
			vin_info("des %s not need to init\n", deserial_if->deserial_name);
			return RET_OK;
		}
	}

	ret = max96716_reset(deserial_if);
	if (ret < 0) {
		vin_err("max96716 reset fail!\n");
		return ret;
	}
	if (deserial_if->deserial_attr & DES_ATTR_LDO_ENABLE) {
		ret = max96716_ldo_init(deserial_if);
		if (ret < 0) {
			vin_err("max96716 ldo init fail!\n");
			return ret;
		}
	}
	ret = max96716_gmsl_speed_init(deserial_if);
	if (ret < 0) {
		vin_info("%s gmsl speed init fail!!!\n", deserial_if->deserial_name);
		return ret;
	}
	ret = deserializer_stream_off(deserial_if, 0);
	if (ret < 0)
		return ret;

	if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		ret = max96716_tunnel_config(deserial_if, &pipe_info);
	} else {
		ret = max96716_pipe_config(deserial_if, &pipe_info);
	}
	if (ret < 0) {
		vin_err("max96716 pipe config fail!!!\n");
		return ret;
	}
	ret = max96716_phy_speed_cfg(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("max96716 phy speed config fail!\n");
		return ret;
	}
	ret = max96716_gmsl_err_chanel_phase_fix(deserial_if);
	if (ret < 0) {
		vin_err("max96716 err fix fail!\n");
		return ret;
	}
	ret = max96716_link_cfg(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("max96716 link config fail!\n");
		return ret;
	}
	return ret;
}

static int32_t deserializer_deinit(deserial_info_t *max96716_info)
{
	int32_t ret = RET_OK;

	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_init(deserial_info_t *max96716_info)
{
	int32_t req, ret = RET_OK;
	uint32_t setting_size;
	uint32_t bus;
	uint8_t slave_addr;
	sensor_info_t *sensor_info = NULL;
	uint32_t entry_num = 0;

	if (max96716_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}
	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	if (is_std_sensorlib(max96716_info, &sensor_info) == 1u) {
		entry_num = sensor_info->entry_num;
	} else {
		return RET_OK;
	}
	vin_info("max96716 init begin!\n");
	req = hb_vin_mipi_pre_request((uint32_t)entry_num, 0, 0);
	if (req == 0) {
		ret = max96716_init(max96716_info);
		hb_vin_mipi_pre_result((uint32_t)entry_num, 0, (uint32_t)ret);  	/* PRQA S 2897 */
		if(ret < 0) {
			vin_err("max96716_init fail!\n");
			return ret;
		}
	}

	// swap data lane
	setting_size = sizeof(max96716_swap_data_lane) / sizeof(uint32_t) / 2;
	ret = vin_write_array(max96716_info->bus_num, max96716_info->deserial_addr,
			      REG16_VAL8, setting_size, max96716_swap_data_lane);
	if(ret < 0){
		vin_err("max96716 swap data lane fail!!!\n");
	}

	return ret;
}
static int32_t deserializer_start_physical(const deserial_info_t *max96716_info)
{
	int32_t ret = RET_OK;

	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_reset(const deserial_info_t *max96716_info)
{
	int32_t ret = RET_OK;
	uint32_t gpio;

	if(max96716_info->power_mode == 1u) {
		for(gpio = 0; gpio < max96716_info->gpio_num; gpio++) {
			if(max96716_info->gpio_pin[gpio] >=0) {
				ret = vin_power_ctrl((uint32_t)max96716_info->gpio_pin[gpio],
							max96716_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail gpio %d\n",
						gpio);
					return -RET_ERROR;
				}
			}
		}
		(void)usleep(DES_RESET_DELAY);
		for(gpio = 0; gpio < max96716_info->gpio_num; gpio++) {
			if(max96716_info->gpio_pin[gpio] >= 0) {
				ret =(int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)max96716_info->gpio_pin[gpio],
							1-max96716_info->gpio_level[gpio]));
				if(ret < 0) {
					vin_err("vin_power_ctrl fail gpio %d\n",
						gpio);
					return -RET_ERROR;
				}
			}
		}
	}
	return ret;
}

#ifdef CAM_DIAG

#ifdef CAMERA_FRAMEWORK_HBN
#include "poc_diag.h"
#endif

#if 0
typedef struct node_info_s {
	uint8_t subid;
	uint8_t subevent_id;  // linka/b (1/2), link all 15
	uint8_t subtype;
	uint16_t mask;
	int32_t reg_addr;
	int32_t (*fault_judging)(struct diag_node_info_s *node);
	int32_t (*fault_clear)(struct diag_node_info_s * node);
	int32_t (*cb_inject)(struct diag_node_info_s * node);
	int32_t (*test_fault_inject)(struct diag_node_info_s *node, int32_t inject);
	void *cb_data;
} node_info_t;
#endif

static int32_t get_enrty_num_of_sen(deserial_info_t *des)
{
	uint16_t link;
	sensor_info_t *sen;
	for (link = 0; link < LINK_MAX; link++) {
		sen = des->sensor_info[link];
		if (sen)
			break;
	}
	return (sen ? (sen->entry_num) : -1);
}
static void sub_node_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node, node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = get_enrty_num_of_sen(max96716_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			link = (sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_MASK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96716_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("reg_addr0x%x bit%d, port_mask %d\n", sub_node.reg_addr, i, m_port_mask);
				continue;
			}
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("reg_addr0x%x bit%d, get node fail\n", sub_node.reg_addr, i);
				continue;
			}
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = max96716_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = max96716_info->deserial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			sub_reg_node->fault_clear = sub_node.fault_clear;
			sub_reg_node->cb_data = sub_node.cb_data;
			sub_reg_node->test_fault_inject = sub_node.test_fault_inject;
			if (sub_node.subtype == DES_UNLOCK) {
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

static void node_init(deserial_info_t *max96716_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node;
	entry_num = get_enrty_num_of_sen(max96716_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			link = (node.subevent_id) ? (node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_MASK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96716_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("reg_addr0x%x bit%d, port_mask %d\n", node.reg_addr, i, m_port_mask);
				continue;
			}
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("reg_addr0x%x bit%d, get node fail\n", node.reg_addr, i);
				continue;
			}
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = max96716_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = max96716_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0, linka
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == DES_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
			} else if (node.subtype == DES_VID_LOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			} else {
				reg_node->diag_info.t.reg.reg_active = (uint16_t)1u << i;  // 1: fault
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN;
			}
			cam_diag_node_register(reg_node);
			bit_field++;
		}
	}
}

static void inject_pf(struct diag_node_info_s * node, int32_t inject)
{
	vin_info("diag_id 0x%x, %s\n", node->diag_id, inject ? "inject":"disable");
}
static void ser_errg_ctrl(sensor_info_t *sen, int32_t inject)
{
	uint16_t value1;
	value1 = inject ? 0x10 : 0x08;
	vin_i2c_write_retry(sen->bus_num,
						sen->serial_addr,
						REG16_VAL8,
						SER_ERRG_EN,
						value1);
}

static int32_t decode_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 0:
				reg = DEC_ERR_CNT_A_96716REG;
				break;
			case 1:
				reg = DEC_ERR_CNT_B_96716REG;
				break;
			default:
				reg = -1;
				break;
			}
			if (reg > 0)
				vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
		}
	}
	return 0;
}

static int32_t test_decode_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint8_t i;
	sensor_info_t *sen;
	uint16_t value1, value2;

	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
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

static void decode_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 3;  // bit0~1
	sub_node_info.reg_addr = 0x1b;  // DEC_ERR(bit0~bit1)
	sub_node_info.subid = MAX96716_DEC_ERR;
	sub_node_info.subtype = DES_DEC_ERR_FLAG;
	sub_node_info.fault_clear = decode_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_decode_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t idle_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 2: {
					reg = IDLE_ERR_CNT_96716REG;
					vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
				}
				break;
			case 6: {
					reg = IDLE_ERR_CNT_B_96716REG;
					vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
				}
				break;
			default:
				break;
			}
		}
	}
	return 0;
}

static int32_t test_idle_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint8_t i;
	sensor_info_t *sen;
	uint16_t value1, value2;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 2:
				sen = (sensor_info_t*)des_info->sensor_info[0];
				break;
			case 6:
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

static void idle_word_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 4;  // bit2
	sub_node_info.reg_addr = 0x1b;  // IDLE_ERR(bit2)
	sub_node_info.subid = MAX96716_IDLE_ERR;
	sub_node_info.subtype = DES_IDLE_ERR_FLAG;
	sub_node_info.subevent_id = 0x1;
	sub_node_info.fault_clear = idle_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_idle_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static void linkb_idle_word_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x40;  // bit2
	sub_node_info.reg_addr = 0x5011;  // IDLE_ERR_FLAG_B
	sub_node_info.subid = MAX96716_IDLE_ERR;
	sub_node_info.subtype = DES_IDLE_ERR_FLAG;
	sub_node_info.subevent_id = 0x2;
	sub_node_info.fault_clear = idle_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_idle_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static void line_fault_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1b;  // LFLT_INT(bit3)
	sub_node_info.subid = MAX96716_LEFT_INT;
	sub_node_info.subtype = DES_LFLT_INT;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t max_rtra_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 3: {
					reg = MAX_RT_ERR_CNT_96716REG;
					vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
				}
				break;
			default:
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
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 3: {
					inject_pf(node, inject);
					if (inject) {
						value1 = 0x10; value2 = 0x08;
					} else {
						value1 = 0x08; value2 = 0x20;
					}
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										MAX96716_MAX_RT_LIMIT,
										0x12);
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										MAX96716_ERRG_EN,
										value1);
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										MAX96716_ERRG_CGF,
										value2);
				}
				break;
			default:
				break;
			}
		}
	}
	return 0;
}

static void arq_max_rtra_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1d;  // MAX_RT
	sub_node_info.subid = MAX96716_MAX_RT;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_MAX_RT_FLAG_0;
	sub_node_info.fault_clear = max_rtra_fault_clear;
	sub_node_info.test_fault_inject = test_max_rtra_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t vid_pxl_crc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev, reg;
	int32_t clear_reg[] = {	VID_PXL_CRC_CNT_X_96716REG,
							VID_PXL_CRC_CNT_Y_96716REG,
							VID_PXL_CRC_CNT_Z_96716REG,
							VID_PXL_CRC_CNT_U_96716REG};
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 0: {
					num = sizeof(clear_reg) / sizeof(clear_reg[0]);
					for (j = 0; j < num; j++) {
						vin_i2c_read_retry(bus, dev, REG16_VAL8, clear_reg[j]);
					}
				}
				break;
			default:
				break;
			}
		}
	}
	return 0;
}

static int32_t test_vid_pxl_crc_fault_inject(struct diag_node_info_s *node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint8_t i;
	sensor_info_t *sen;
	uint16_t value1, value2;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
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

static void vid_pxl_crc_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 1;  // bit0
	sub_node_info.reg_addr = 0x1f;  // VID_PXL
	sub_node_info.subid = MAX96716_VID_PXL_CRC;
	sub_node_info.subtype = DES_VID_PXL_CRC_ERR_0;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.fault_clear = vid_pxl_crc_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_vid_pxl_crc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t lcrc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev, reg;
	int32_t clear_reg[] = {	LCRC_ERR_CNT_0_96716REG,
							LCRC_ERR_CNT_1_96716REG,
							LCRC_ERR_CNT_2_96716REG,
							LCRC_ERR_CNT_3_96716REG};
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 3: {
					num = sizeof(clear_reg) / sizeof(clear_reg[0]);
					for (j = 0; j < num; j++) {
						vin_i2c_read_retry(bus, dev, REG16_VAL8, clear_reg[j]);
					}
				}
				break;
			default:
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
	uint16_t value1;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 3:
			case 5:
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

static void video_line_crc_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x1f;  // LCRC
	sub_node_info.subid = MAX96716_LCRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_LCRC_ERR;
	sub_node_info.fault_clear = lcrc_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static void linka_lock_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x13;  // link lock
	sub_node_info.subid = MAX96716_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 1;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static void linkb_lock_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x5009;  // link lock
	sub_node_info.subid = MAX96716_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 2;
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t test_line_memory_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i, num;
	int32_t bus, dev;
	uint16_t value1;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	int32_t dpll_reg[] = {	MAX96716_PYH0_DPLL,
							MAX96716_PYH1_DPLL,
							MAX96716_PYH2_DPLL,
							MAX96716_PYH3_DPLL};

	num = sizeof(dpll_reg) / sizeof(dpll_reg[0]);
	inject_pf(node, inject);
	value1 = inject ? 0x21 : 0x34;
	for (i = 0; i < num; i++) {
		vin_i2c_write_retry(bus,
							dev,
							REG16_VAL8,
							dpll_reg[i],
							value1);
	}
	return 0;
}

static void line_memory_diag_init(deserial_info_t *max96716_info)
{
	node_info_t node_info;
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	node_info.mask = 6;
	node_info.reg_addr = 0x312;
	node_info.subid = MAX96716_LMO_ERR;
	node_info.subtype = DES_LMO_ERR;
	node_info.subevent_id = 1;
	node_info.test_fault_inject = test_line_memory_fault_inject;
	node_init(max96716_info, node_info);
}

static int32_t test_video_lock_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t value, event_id, index, enable_pipe;
	sensor_info_t *sen = NULL;
	int32_t intf_type;

	event_id = DIAG_DEVINDEX(node->diag_id);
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
		value = inject ? 0x03u : enable_pipe;
		vin_i2c_write_retry(sen->bus_num,
							sen->serial_addr,
							REG16_VAL8,
							0x02u,
							value);
	}
	return 0;
}

static void video_lock_diag_init(deserial_info_t *max96716_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_config_index;
	uint32_t vid_lock_regs[2] = {0x1fc, 0x21c};
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	int32_t ret = max96716_get_deserial_link_info(max96716_info, &pipe_info);
	if (ret < 0) {
		vin_err("max9296 get deserial link info fail!!!\n");
		return;
	}

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			node_info.mask = 0x01;  // bit0, vid_lock
			node_info.reg_addr = vid_lock_regs[i];
			node_info.subid = MAX96716_VID_LOCK;
			node_info.subtype = DES_VID_LOCK;
			node_info.subevent_id = i + 1;
			node_info.cb_data = (void*)max96716_info;
			node_info.test_fault_inject = test_video_lock_inject;
			node_init(max96716_info, node_info);
		}
	}
}

static int32_t tun_crc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	vin_i2c_read_retry(bus, dev, REG16_VAL8, MAX96714_MIPITX1_STATUS);

	return 0;
}

static void video_tun_crc_diag_init(deserial_info_t *max96716_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x20;  // bit5
	sub_node_info.reg_addr = 0x341;  // tun crc
	sub_node_info.subid = MAX96716_TUN_CRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_VID_PXL_CRC_ERR_0;
	sub_node_info.fault_clear = tun_crc_fault_clear;
	sub_node_info.cb_data = (void*)max96716_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;	//inject fault use serial inject, same as lcrc
	if (parent_node == NULL) {
		node_init(max96716_info, sub_node_info);
	} else {
		sub_node_init(max96716_info, parent_node, sub_node_info);
	}
}

static int32_t max96716_diag_enable(deserial_info_t *max96716_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;

	if (max96716_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}

	bus = max96716_info->bus_num;
	deserial_addr = max96716_info->deserial_addr;
	pdata = max96716_diag_cfg;
	setting_size = sizeof(max96716_diag_cfg)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial init fail!\n");

	if (max96716_info->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		pdata = max96716_tunnel_diag_cfg;
		setting_size = sizeof(max96716_tunnel_diag_cfg)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0)
			vin_err("deserial tunnel diag init fail!\n");
	}

	return ret;
}

static int32_t deserializer_diag_nodes_init(deserial_info_t *max96716_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t gpio_index = -1;
	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("diag init\n");
	if (max96716_addr_check(max96716_info->deserial_addr) < 0) {
		vin_dbg("deserial addr invalid\n");
		return 0;
	}
	if (is_std_sensorlib(max96716_info, &sensor_info) != 1u)
		return RET_OK;
	ret = max96716_diag_enable(max96716_info);
	if(ret < 0) {
		vin_err("max96716 diag init fail!\n");
		return ret;
	}
	/****************************reg poll*************************/
	line_memory_diag_init(max96716_info);
	video_lock_diag_init(max96716_info);

	/****************************errb*************************/
	gpio_index = ERRB_PIN(max96716_info);
	entry_num = get_enrty_num_of_sen(max96716_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_ERRB, MAX96716_ERRB);
			parent_node->port_mask = vin_port_mask_of_des(max96716_info, LINK_MASK_ALL);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("errb pin %d, gpio_type %d, gpio_active %d\n",
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}
	idle_word_diag_init(max96716_info, parent_node);
	linkb_idle_word_diag_init(max96716_info, parent_node);
	line_fault_diag_init(max96716_info, parent_node);
	arq_max_rtra_diag_init(max96716_info, parent_node);
	vid_pxl_crc_diag_init(max96716_info, parent_node);
	video_line_crc_diag_init(max96716_info, parent_node);
	decode_diag_init(max96716_info, parent_node);
	if (max96716_info->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		video_tun_crc_diag_init(max96716_info, parent_node);
	}
	/****************************link lock*************************/
	gpio_index = LOCK_PIN(max96716_info);
	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			parent_node1->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_UNLOCK, MAX96716_LOCK);
			parent_node1->port_mask = vin_port_mask_of_des(max96716_info, LINK_MASK_ALL);
			parent_node1->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node1);
			vin_dbg("lock pin %d, gpio_type %d, gpio_active %d\n",
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	linka_lock_diag_init(max96716_info, parent_node1);
	linkb_lock_diag_init(max96716_info, parent_node1);

#ifdef CAMERA_FRAMEWORK_HBN
	if (max96716_info->poc_info == NULL)
		max_poc_diag_init(max96716_info);
#endif

	vin_info("diag init end\n");
	return ret;
}
#endif

static int32_t deserial_get_csi_attr(deserial_info_t *des_if, csi_attr_t *csi_attr)
{
	uint32_t i, vc, phy, dt_set = 0U;
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t link = 0, clk_set = 0, cfg_set = 0, link_mask = 0, link_map = 0;
	int32_t dindex = (int32_t)des_if->index;
	char *dname = des_if->deserial_name;
	const char *phy_name[2] = { "dphy", "cphy" };
	sensor_info_t *sen_if = NULL;

	link_map = des_if->link_map;
	for (i = 0; i < (uint32_t)LINK_MAX; i++) {
		sen_if = des_if->sensor_info[i];
		if (sen_if != NULL) {
			link_mask |= ((uint32_t)0x1 << i);
		} else if ((des_if->port_desp[i] != NULL) && (des_if->port_desp[i][0] != '\0')) {
			link_mask |= ((uint32_t)0x1 << i);
		} else {
			continue;
		}
		vc = DES_LINK_MAP_VC(link_map, i);
		if (csi_attr->datatype[vc] == 0U) {
			csi_attr->datatype[vc] = MAX96716_CSI_DATATYPE_DEFAULT;
			dt_set |= ((uint32_t)0x1 << vc);
		}
		link++;
	}

	phy = (DES_LANE_MODE_CPHY(des_if->lane_mode) != 0U) ? (uint32_t)CSI_ATTR_PHY_CPHY : (uint32_t)CSI_ATTR_PHY_DPHY;
	if (csi_attr->phy != phy) {
		vin_info("deserial%d %s csi: default %s config as %s\n", dindex, dname,
			phy_name[csi_attr->phy], phy_name[phy]);
		csi_attr->phy = (uint16_t)phy;
		cfg_set = 1;
	}
	if (csi_attr->lane == 0U) {
		if (des_if->lane_mode == 0U) {
			/* default as 4lane dphy */
			csi_attr->lane = MAX96716_CSI_LANE_DEFAULT;
		} else {
			csi_attr->lane = (uint16_t)DES_LANE_MODE_LANE_NUM(des_if->lane_mode);
			cfg_set = 1;
		}
	}
	if (csi_attr->mipiclk == 0U) {
		if (des_if->lane_speed != 0U) {
			csi_attr->mipiclk = (uint16_t)(csi_attr->lane * des_if->lane_speed);
			cfg_set = 1;
		} else {
			switch (link) {
				case 2:
					if (csi_attr->width >= 3840U)
						csi_attr->mipiclk = (uint16_t)(csi_attr->lane * (uint16_t)MAX96716_CSI_SPEED_hV_DEFAULT);
					else
						csi_attr->mipiclk = (uint16_t)(csi_attr->lane * (uint16_t)MAX96716_CSI_SPEED_nV_DEFAULT);
					break;
				case 1:
					csi_attr->mipiclk = (uint16_t)(csi_attr->lane * (uint16_t)MAX96716_CSI_SPEED_1V_DEFAULT);
					break;
				case 0:
				default:
					return RET_OK;
			}
		}
		clk_set = 1;
	}

	if ((dt_set != 0U) && (clk_set != 0))
		vin_dbg("deserial%d %s %s csi: %s 0x%02x/0x%x %dMbps/%dlane\n", dindex, dname,
			(cfg_set == 0) ? " default" : "config", (csi_attr->phy == CSI_ATTR_PHY_DPHY) ? "dphy" : "cphy",
			MAX96716_CSI_DATATYPE_DEFAULT, dt_set, csi_attr->mipiclk, csi_attr->lane);
	else if (dt_set)
		vin_dbg("deserial%d %s %s csi: %s 0x%02x/0x%x\n", dindex, dname,
			(cfg_set == 0) ? " default" : "config", (csi_attr->phy == CSI_ATTR_PHY_DPHY) ? "dphy" : "cphy",
			MAX96716_CSI_DATATYPE_DEFAULT, dt_set);
	else if (clk_set)
		vin_dbg("deserial%d %s %s csi: %s %dMbps/%dlane\n", dindex, dname,
			(cfg_set == 0) ? " default" : "config", (csi_attr->phy == CSI_ATTR_PHY_DPHY) ? "dphy" : "cphy",
			csi_attr->mipiclk, csi_attr->lane);
	else
	 	/* Do Nothing */;
	return RET_OK;
}

DESERIAL_MAX_MODULE(max96716, max96716_link_enable, NULL, max96716_mfp_cfg, max96716_get_pipe_info);
deserial_module_t max96716 = {
	.module = DESERIAL_MNAME(max96716),
	.init = deserializer_init,
	.stream_on = deserializer_stream_on,
	.stream_off = deserializer_stream_off,
	.start_physical = deserializer_start_physical,
	.deinit = deserializer_deinit,
	.reset = deserializer_reset,
	.get_csi_attr = deserial_get_csi_attr,
#ifdef CAM_DIAG
	.diag_nodes_init = deserializer_diag_nodes_init,
#endif
};

