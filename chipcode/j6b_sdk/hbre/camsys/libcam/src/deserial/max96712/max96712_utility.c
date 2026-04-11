//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max96712]:[%s][%d]" fmt, __func__, __LINE__

#include <string.h>
#include "../../inc/hb_vin.h"
#include "../hb_cam_utility.h"
#include "../hb_i2c.h"
#include "./max96712_setting.h"
#include "./max_common.h"

#define INIT_STATE 1
#define DEINIT_STATE 2
#define DES_RESET_DELAY 2000
#define LINK_MAX	4
#define VC_MAX		2
#define SETTING_SIZE 128
#define PIPE_VC0_SETTING_IDX 7
#define PIPE_VC1_SETTING_IDX 9
#define LINK_MASK_A	0x1
#define LINK_MASK_B	0x2
#define LINK_MASK_C	0x4
#define LINK_MASK_D	0x8
#define LINK_MASK_ALL	0xF
#define SENSOR_INFO(i) ((sensor_info_t *)(deserial_if->sensor_info[(i)]))
#define MAX_BIT_NUM	8
#define LINK_ALL_FLAG 0x0f
#define INVALID_DESERIAL_ADDR 0xff

typedef struct pipe_info_s {
	uint32_t pipe_num;
	uint32_t pipe_config_index;
	uint32_t pipe_datatype[DES_LINK_NUM_MAX];
	uint32_t pipe_to_csi[DES_LINK_NUM_MAX];
	int32_t pipe_vc_arry[LINK_MAX][VC_MAX];
	uint32_t link_datatype[DES_LINK_NUM_MAX];
	uint32_t link_to_csi[DES_LINK_NUM_MAX];
}pipe_info_t;

uint16_t gmsl_reg_mask[LINK_MAX] = {0x0300, 0x3000, 0x0003, 0x0030};
uint32_t gmsl_reg_shift[LINK_MAX] = {8, 12, 0, 4};

static inline int32_t max96712_addr_check(uint32_t deserial_addr)
{
	return ((deserial_addr == INVALID_DESERIAL_ADDR) ? -1 : 0);
}

int32_t max96712_reset(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   RESET_REG, RESET_VAL);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x\n", bus, slave_addr,
			RESET_REG, RESET_VAL);
		return ret;
	}
	usleep(60*1000);
	return 0;
}

static uint32_t max96712_get_deserial_link_info(deserial_info_t *deserial_if,
					 pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	uint32_t tmp = 0;
	uint32_t csi_index = 0;

	for (i = 0; i < LINK_MAX; i++) {
		if (deserial_if->sensor_info[i] != NULL) {
			tmp |= (1 << SENSOR_INFO(i)->deserial_port);
			ret = vin_sensor_emode_parse(SENSOR_INFO(i), 'D');
			if (ret < 0) {
				vin_err("sensor%d %s datatype parse fail\n",
					SENSOR_INFO(i)->port, SENSOR_INFO(i)->sensor_name);
				return ret;
			}
			pipe_info->pipe_datatype[pipe_info->pipe_num] = ret;
			pipe_info->link_datatype[i] = ret;
			csi_index = deserial_if->deserial_csi[SENSOR_INFO(i)->deserial_port];
			if (csi_index > CSI_NUM) {
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
					deserial_if->index, deserial_if->deserial_name);
				return -1;
			} else {
				pipe_info->pipe_to_csi[pipe_info->pipe_num] = csi_index;
				pipe_info->link_to_csi[i] = csi_index;
			}
			pipe_info->pipe_num++;
		} else if (deserial_if->port_desp[i] != NULL) {
			if (strlen(deserial_if->port_desp[i]) == 0)
				continue;
			tmp |= (1 << i);
			ret = vin_string_parse(deserial_if->port_desp[i], 'D');
			if (ret < 0) {
				vin_err("deserial%d %s port_desp[%d] %s datatype parse fail\n",
					deserial_if->index, deserial_if->deserial_name, i, deserial_if->port_desp[i]);
				return ret;
			}
			pipe_info->pipe_datatype[pipe_info->pipe_num] = ret;
			pipe_info->link_datatype[i] = ret;
			csi_index = deserial_if->deserial_csi[i];
			if (csi_index > CSI_NUM) {
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
					deserial_if->index, deserial_if->deserial_name);
				return -1;
			} else {
				pipe_info->pipe_to_csi[pipe_info->pipe_num] = csi_index;
				pipe_info->link_to_csi[i] = csi_index;
			}
			pipe_info->pipe_num++;
		}
	}
	vin_info("deserial%d %s config link num is %d\n",
		deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_num);
	pipe_info->pipe_config_index = tmp;

	return RET_OK;
}

static void max96712_get_pipe_vc(deserial_info_t *deserial_if, pipe_info_t *pipe_info, uint8_t *pipe_arr)
{
	int32_t ret = RET_OK;
	int32_t i, j;
	int32_t vc = 0;
	int32_t link_vc_arry[LINK_MAX][VC_MAX];
	int32_t map_size;
	int32_t tmp_val;

	for (i = 0; i < LINK_MAX; i ++) {
		if (vc > 4) {
			vin_err("deserial%d %s vc num is more than max 4\n",
				deserial_if->index, deserial_if->deserial_name);
			return;
		}
		tmp_val = pipe_arr[i];
		if ((deserial_if->sensor_info[tmp_val] != NULL)) {
			link_vc_arry[i][0] = vc++;
			deserial_if->sensor_vc[tmp_val] = link_vc_arry[i][0];
			if (SENSOR_INFO(tmp_val)->config_index & BIT(B_DUAL_ROI)){
				link_vc_arry[i][1] = vc++;
			}
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		if (deserial_if->port_desp[tmp_val] != NULL) {
			link_vc_arry[i][0] = vc++;
			deserial_if->sensor_vc[tmp_val] = link_vc_arry[i][0];
			ret = vin_string_parse(deserial_if->port_desp[tmp_val], PDESP_F_SEN_CONFIG_INDEX);
			if ((ret > 0) && (ret & BIT(B_DUAL_ROI))) {
				link_vc_arry[i][1] = vc++;
			}
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		link_vc_arry[i][0] = -1;
		link_vc_arry[i][1] = -1;
		deserial_if->sensor_vc[tmp_val] = -1;
	}
	(void)memcpy(pipe_info->pipe_vc_arry, link_vc_arry, sizeof(link_vc_arry));
	return;
}

static int32_t max96712_get_pipe_info(deserial_info_t *deserial_if, deserial_pipe_info_t *epipe_info)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info;
	if ((deserial_if == NULL) || (epipe_info == NULL))
		return -1;
	(void)memset((void *)&pipe_info, 0, sizeof(pipe_info));
	ret = max96712_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;
	epipe_info->pipe_num = pipe_info.pipe_num;
	epipe_info->pipe_config_index = pipe_info.pipe_config_index;
	return RET_OK;
}

int32_t max96712_one_shot_reset(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   RESET_ONESHOT_REG,
					   link_mask);
	return ret;
}


static int32_t max96712_gmsl1_him_enable(deserial_info_t *deserial_if, uint8_t link_index, uint8_t enable)
{
	int32_t ret = RET_OK;
	uint32_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, MAX96712_GMSL1_REG6(link_index));
	if (ret < 0) {
		vin_err("deserial%d %s read gmsl1 him mode slave_addr 0x%x reg 0x%x fail\n",
			deserial_if->index, deserial_if->deserial_name, slave_addr, MAX96712_GMSL1_REG6(link_index));
		return -1;
	}

	if (enable)
		val = ret | BIT(7);
	else
		val = ret & (~BIT(7));

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, MAX96712_GMSL1_REG6(link_index), val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
			slave_addr, LINK_REG, val);
		return ret;
	}

	return ret;
}

static int32_t max96712_gmsl_speed_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1, -1, -1};
	uint16_t val = 0, gmsl_val = 0, gmsl_mask = 0, gmsl_mode = 0xF0;
	int16_t gmsl_reg = GMSL_REG;
	int32_t gmsl_set_flag = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = deserial_get_gmsl_speed(deserial_if, gmsl_speed, LINK_MAX);
	if (ret < 0) {
		vin_err("deserial%d %s get gmsl speed fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	for (i = 0; i < LINK_MAX; i++) {
		if (gmsl_speed[i] == -1)
			continue;
		if (gmsl_speed[i] == GMSL_MODE3) {
			gmsl_val |= GMSL_3GBPS << gmsl_reg_shift[i];
			gmsl_mask |= gmsl_reg_mask[i];
			gmsl_mode |= BIT(i) << 4;
			vin_dbg("deserial%d %s GMSL_MODE3 gmsl_val %d gmsl_mode 0x%x\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_val, gmsl_mode);
		} else if (gmsl_speed[i] == GMSL_MODE6) {
			gmsl_val |= GMSL_6GBPS <<  gmsl_reg_shift[i];
			gmsl_mask |= gmsl_reg_mask[i];
			gmsl_mode |= BIT(i) << 4;
			vin_dbg("deserial%d %s GMSL_MODE6  gmsl_val %d gmsl_mode 0x%x\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_val, gmsl_mode);
		} else if (gmsl_speed[i] == GMSL_MODE1) {
			gmsl_mode &= ~(BIT(i) << 4);
			max96712_gmsl1_him_enable(deserial_if, i, 1);
			vin_info("deserial%d %s link %d GMSL_MODE1 gmsl_mode 0x%x\n",
				deserial_if->index, deserial_if->deserial_name, i, gmsl_mode);
		} else {
			vin_err("deserial%d %s don't support gmsl speed %dgbps\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_speed[i]);
			return -1;
		}
	}

	if (gmsl_mode != 0xF0) {	// gmsl1 init
		ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
		if (ret < 0) {
			vin_err("deserial%d %s read link gmsl mode slave_addr 0x%x reg 0x%x fail\n",
				deserial_if->index, deserial_if->deserial_name, slave_addr, LINK_REG);
			return -1;
		}

		val = (ret & 0x0F) | gmsl_mode;

		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr, LINK_REG, val);
			return ret;
		}
		deserial_if->opt_mode |= EMODE_OPT_GMSL1_MODE;
	}

	ret = hb_vin_i2c_read_reg16_data16(bus, slave_addr, gmsl_reg);
	if (ret < 0) {
		vin_err("deserial%d %s read gmsl speed slave_addr 0x%x reg 0x%x fail\n",
			deserial_if->index, deserial_if->deserial_name, slave_addr, gmsl_reg);
		return -1;
	}
	val = ret & SHIFT_16BIT;
	if ((val & gmsl_mask) == gmsl_val) {  // The current speed is the same as the speed to be set
		vin_info("deserial%d %s the rate has already been configured\n",
			deserial_if->index, deserial_if->deserial_name);
		return RET_OK;
	}
	val &= (~gmsl_mask);
	val |= gmsl_val;
	vin_dbg("deserial%d %s val = 0x%x, gmsl_val = 0x%x, gmsl_reg = 0x%x\n",
		deserial_if->index, deserial_if->deserial_name, val, gmsl_val, gmsl_reg);
	ret = hb_vin_i2c_write_reg16_data16(bus, slave_addr, gmsl_reg, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
			slave_addr, gmsl_reg, val);
		return ret;
	}
	return ret;
}

static int32_t max96712_link_lock_check(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1, -1, -1};
	uint16_t link_lock_reg[LINK_MAX] = {LINKA_LOCK_REG, LINKB_LOCK_REG, \
					    LINKC_LOCK_REG, LINKD_LOCK_REG};
	uint16_t link_gmsl1_lock_reg[LINK_MAX] = {LINKA_GMSL1_LOCK_REG, LINKB_GMSL1_LOCK_REG, \
					    LINKC_GMSL1_LOCK_REG, LINKD_GMSL1_LOCK_REG};
	uint16_t lock_reg = 0, lock_mask = 0;
	int32_t timeout;

	ret = deserial_get_gmsl_speed(deserial_if, gmsl_speed, LINK_MAX);
	if (ret < 0) {
		vin_err("deserial%d %s get gmsl speed fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	for (i = 0; i < LINK_MAX; i ++) {
		timeout = 0;
		if (link_mask & (1 << i)) {
			while (timeout <= LINK_LOCK_TIMEOUT) {     // if timeout 100ms, lock fail!
				if (gmsl_speed[i] == GMSL_MODE1) {
					lock_reg = link_gmsl1_lock_reg[i];
					lock_mask = LINK_GMSL1_LOCK_MASK;
				} else {
					lock_reg = link_lock_reg[i];
					lock_mask = LINK_LOCK_MASK;
				}

				ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, lock_reg);
				if (ret < 0) {
					vin_err("deserial%d %s read link %d lock 0x%x fail\n",
						deserial_if->index, deserial_if->deserial_name, i, lock_reg);
					return ret;
				}
				if (ret & lock_mask) {
					break;
				}
				if (timeout + 20 > LINK_LOCK_TIMEOUT) {
					vin_warn("deserial%d %s link %d lock timeout %dms, lock reg 0x%x = 0x%x\n",
						deserial_if->index, deserial_if->deserial_name, i, timeout, lock_reg, ret);
					return -1;
				}
				usleep(20*1000);
				timeout += 20;
			}
		}
	}
	vin_info("deserial%d %s link 0x%x locked, lock time is %dms\n",
		 deserial_if->index, deserial_if->deserial_name, link_mask, timeout);
	return RET_OK;
}

int32_t max96712_link_enable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, link_cfg, link_cfg_r;
	uint8_t val;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (max96712_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (link_mask > LINK_ALL) {
		vin_err("deserial%d the link_mask 0x%x more then max96712 link max 0x%x\n",
			deserial_if->index, link_mask, LINK_ALL);
		return -1;
	}
	link_cfg = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
	if (ret < 0) {
		vin_err("read %d@0x%x reg 0x%x fail\n", bus,
			slave_addr, LINK_REG);
		return -1;
	}
	val = ret;
	val |= link_mask;
	vin_info("deserial%d %s link reg 0x%x = 0x%x mask 0x%x val = 0x%x\n",
		deserial_if->index, deserial_if->deserial_name, LINK_REG, ret, link_mask, val);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
			slave_addr, GMSL_REG, val);
		return ret;
	}
	usleep(45 * 1000);
	if(max96712_link_lock_check(deserial_if, link_mask) == 0) {
		return ret;
	}
	ret = max96712_one_shot_reset(deserial_if, link_mask);
	if(ret < 0) {
		vin_err("deserial%d %s one shot reset fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	usleep(100 * 1000);
	ret = max96712_link_lock_check(deserial_if, link_mask);
	if (ret < 0) {
		link_cfg_r = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
		if (link_cfg_r >= 0) {
			if (link_cfg_r == val) {
				vin_info("deserial%d %s link not lock, restore reg 0x%x mask 0x%x val = 0x%x\n",
					deserial_if->index, deserial_if->deserial_name, LINK_REG, link_mask, link_cfg);
			} else {
				vin_warn("deserial%d %s link not lock 0x%x changed, restore reg 0x%x mask 0x%x val = 0x%x\n",
					deserial_if->index, deserial_if->deserial_name, link_cfg, LINK_REG, link_mask, link_cfg_r & (~link_mask));
				link_cfg = link_cfg_r & (~link_mask);
			}
			(void)hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, link_cfg);
		} else {
			vin_err("deserial%d %s link not lock read failed, restore reg 0x%x mask 0x%x val = 0x%x ignore\n",
				deserial_if->index, deserial_if->deserial_name, LINK_REG, link_mask, link_cfg);
		}
	} else {
		link_cfg = val;
	}
	vin_info("deserial%d %s 0x%x end %d as 0x%x\n", deserial_if->index, __func__, link_mask, ret, link_cfg);

	return ret;
}

int32_t max96712_link_disable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint8_t val, link_cfg;
	pipe_info_t pipe_info = {0};
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (max96712_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (link_mask > LINK_ALL) {
		vin_err("deserial%d %s the link_mask 0x%x more then max96712 link max 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, link_mask, LINK_ALL);
		return -1;
	}
	ret = hb_vin_i2c_lock(bus);
	if (ret < 0)
		return -1;

	ret = max96712_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	if (pipe_info.pipe_num < 2u) {
		hb_vin_i2c_unlock(bus);
		return RET_OK;
	}

	link_cfg = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
	if (ret < 0) {
		vin_err("read %d@0x%x reg 0x%x fail\n", bus,
			slave_addr, LINK_REG);
		hb_vin_i2c_unlock(bus);
		return -1;
	}
	val = ret;
	val &= ~link_mask;
	vin_info("deserial%d %s link reg 0x%x = 0x%x mask 0x%x val = 0x%x\n",
		deserial_if->index, deserial_if->deserial_name, LINK_REG, ret, link_mask, val);
	if (link_cfg == val) {
		vin_info("deserial%d %s not need config link cfg, they are same\n",
			deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return RET_OK;
	}
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
			slave_addr, GMSL_REG, val);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	ret = max96712_one_shot_reset(deserial_if, link_mask);
	if(ret < 0) {
		vin_err("deserial%d %s one shot reset fail\n",
			deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);
	return ret;
}

static int32_t max96712_link_map(deserial_info_t *deserial_if, uint8_t *pipe_arr)
{
	int32_t ret = RET_OK;
	uint16_t tmp = 0x2222;
	uint8_t val;
	uint8_t i = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t phy_mode, pipe_copy;

	if (pipe_arr == NULL) {
		vin_err("deserial%d %s vc_arr is NULL\n",
			deserial_if->index, deserial_if->deserial_name);
		return -1;
	}

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	for (i = 0; i < LINK_NUM; i++) {
		tmp |= (pipe_arr[i] << (((i+1) * 4) - 2));
	}
	val = tmp & 0xFF;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   LINK_MAP_REG1, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n",
				bus, slave_addr, LINK_MAP_REG1, val);
	}
	pipe_copy = DES_LANE_MODE_PIPE_COPY(deserial_if->lane_mode);
	if (phy_mode >= 2 || pipe_copy) {
		/* use pipe45 for 4a/b_2x2 */
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
				LINK_MAP_REG3, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n",
					bus, slave_addr, LINK_MAP_REG3, val);
		}
	}
	val = tmp >> 8;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   LINK_MAP_REG2, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n",
			    bus, slave_addr, LINK_MAP_REG2, val);
	}
	if (phy_mode >= 2 || pipe_copy) {
		/* use pipe67 for 4a/b_2x2 */
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
				LINK_MAP_REG4, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n",
					bus, slave_addr, LINK_MAP_REG4, val);
		}
	}
	return ret;
}

int32_t max96712_remote_control(deserial_info_t *deserial_if,
				uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (max96712_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (deserial_if->deserial_attr & DES_ATTR_I2C2_ENABLE) {
		val = 0xF;
		for (i = 0; i < 4; i++) {
			if (link_mask & BIT(i*2)) {
				val |= (~BIT(i));
			}
		}
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, REMTCH_P2_REG, val);
		if (ret < 0)
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
				REMTCH_REG, val);
	} else {
		if (deserial_if->deserial_attr & DES_ATTR_I2C1_ENABLE) {
			val = 0x55;
			val |= (~(link_mask << 1));
		} else {
			val = 0xAA;
			val |= (~link_mask);
		}
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, REMTCH_REG, val);
		if (ret < 0)
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
				REMTCH_REG, val);
	}

	return ret;
}

static int32_t max96712_trig_mode_config(deserial_info_t *deserial_if,
					 uint32_t deserial_link, uint8_t gpio_id)
{
	int32_t ret = RET_OK;
	uint32_t trig_pin_num = 0;
	int32_t trig_pin;
	uint16_t reg_addr;
	int32_t i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t deserial_addr = (uint8_t)(deserial_if->deserial_addr);
	int32_t val;

	for (i = 0; i < DES_LINK_NUM_MAX; i++) {
		if (TRIG_PIN(deserial_if, i) > GPIO_INDEX_MAX) {
			vin_err("deserial%d %s trig_pin[%d] is %d, exceeded the maximum value %d\n",
				deserial_if->index, deserial_if->deserial_name, i, TRIG_PIN(deserial_if, i), GPIO_INDEX_MAX);
			return -1;
		}
		if (TRIG_PIN(deserial_if, i) >= 0)
			trig_pin_num++;
	}

	if (trig_pin_num == 1)
		trig_pin = TRIG_PIN(deserial_if, 0);
	else
		trig_pin = TRIG_PIN(deserial_if, deserial_link);

	reg_addr = REG_ADDR_GPIO(trig_pin);
	ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, reg_addr , GPIO_TO_TRIG);
	vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		deserial_addr, deserial_link, trig_pin, reg_addr, GPIO_TO_TRIG);
	reg_addr = max96712_mfp_index[trig_pin][deserial_link];
	if (deserial_link == LINK_A) {
		val = GPIO_TRIG_VAL0 | (gpio_id + GPIO_ID_OFFSET);
	} else {
		val = GPIO_TRIG_VAL | (gpio_id + GPIO_ID_OFFSET);
	}
	ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, deserial_addr, reg_addr, val);
		return ret;
	}
	vin_info("deserial%d %s TX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		deserial_addr, deserial_link, trig_pin, reg_addr, val);

	return ret;
}

static int32_t max96712_diag_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gpio_index = 0;
	uint16_t reg_addr;

	reg_addr = MAX96712_REG1;
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val |= MAX96712_REG1_IIC_EN;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, slave_addr, reg_addr, val);
		return ret;
	}

	gpio_index = CAMERR_PIN(deserial_if, deserial_link);
	if (gpio_index < 0) {
		vin_err("deserial%d %s link%d sensor err pin not set\n",
			deserial_if->index, deserial_if->deserial_name, deserial_link);
		return -1;
	}
	if (gpio_index > GPIO_INDEX_MAX) {
		vin_err("deserial%d %s camerr_pin[%d] is %d, exceeded the maximum value %d\n",
			deserial_if->index, deserial_if->deserial_name, deserial_link, gpio_index, GPIO_INDEX_MAX);
		return -1;
	}
	if (deserial_link == LINK_A)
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
	vin_info("deserial%d %s RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);

	// config rx id
	reg_addr = max96712_mfp_index[gpio_index][deserial_link] + 1;
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val &= (~GPIO_ID_MASK);
	val |= (GPIO_BCD_RX_EN | deserial_link);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	vin_info("deserial%d %s dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
		return ret;
	}
	vin_info("deserial%d %s RX des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	return ret;
}

int32_t max96712_mfp_cfg(deserial_info_t *deserial_if, uint8_t gpio_mode,
			 uint8_t gpio_id, uint8_t deserial_link)
{
	int32_t ret = RET_OK;

	if (max96712_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (gpio_mode & GPIO_TX_GMSL) {
		ret = max96712_trig_mode_config(deserial_if, deserial_link, gpio_id);
	} else if (gpio_mode & GPIO_RX_GMSL) {
		ret = max96712_diag_mode_config(deserial_if, deserial_link);
	} else {
		vin_err("deserial%d %s don't support mfp mode 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, gpio_mode);
		return -1;
	}
	return ret;
}

static int32_t max96712_phy_mode_sel_config(deserial_info_t *deserial_if, uint32_t mode)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	uint32_t setting_size = 0;

	pdata = max96712_phy_mode_config[mode];
	setting_size = sizeof(max96712_phy_mode_config[mode]) / sizeof(uint32_t) / 2;
	ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s phy mode %u reg set fail\n",
			deserial_if->index, deserial_if->deserial_name, mode);
		return ret;
	}

	return ret;
}

static int32_t max96712_phy_lane_mode_cfg(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	uint8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t phy_mode;
	uint32_t phy_type, phy_type2, phy_type_csi;
	uint32_t phy_lane, phy_lane2, phy_lane_csi;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	const char* phy_mode_names[4] = { "2x4", "4x2", "4a_2x2", "4b_2x2" };
	int32_t phy_mode_lanes[4][4] = {
		{ 2, 4, 4, 2 }, /* 2x4 */
		{ 2, 2, 2, 2 }, /* 4x2 */
		{ 2, 4, 2, 2 }, /* 4a_2x2 */
		{ 2, 2, 4, 2 }, /* 4b_2x2 */
	};
	int32_t phy_mode_modes[4];

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	phy_type2 = DES_LANE_MODE_CPHY2(deserial_if->lane_mode);
	phy_lane = DES_LANE_MODE_LANE_NUM(deserial_if->lane_mode);
	phy_lane2 = DES_LANE_MODE_LANE_NUM2(deserial_if->lane_mode);
	vin_info("deserial%d %s %s %s %ulane %s %ulane\n", deserial_if->index, deserial_if->deserial_name,
		phy_mode_names[phy_mode], (phy_type) ? "cphy" : "dphy", phy_lane,
		((phy_type2) ? "+ cphy" : "+ dphy"), phy_lane2);
	ret = max96712_phy_mode_sel_config(deserial_if, phy_mode);
	if (ret < 0)
		return ret;
	for (i = 0; i < CSI_NUM; i++) {
		reg = max96712_phy_lane_reg[i];
		val = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (ret < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return ret;
		}
		// phy2/3 use phy mode default lane count
		phy_lane_csi = (i < 2) ? ((phy_lane < phy_mode_lanes[phy_mode][i]) ? phy_lane : phy_mode_lanes[phy_mode][i]) : (phy_lane2 < phy_mode_lanes[phy_mode][i]) ? phy_lane2 : phy_mode_lanes[phy_mode][i];
		phy_type_csi = (i < 2) ? phy_type : phy_type2;
		val &= (~(MAXIM_PHYLANE_MASK | MAXIM_CPHYEN_MASK));
		val |= ((phy_type_csi) << MAXIM_CPHYEN_OFFSET);
		val |= ((phy_lane_csi - 1U) << MAXIM_PHYLANE_OFFSET);
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr, reg, val);
			return ret;
		}
		vin_dbg("%s W16 %d@0x%02x: 0x%04x = 0x%02x\n",
			deserial_if->deserial_name, bus, slave_addr, reg, val);
	}
	/* cphy timing setting */
	if (phy_type || phy_type2) {
		pdata = max96712_cphy_timing_config;
		setting_size = sizeof(max96712_cphy_timing_config)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s cphy timing setting fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}
	return ret;
}

int32_t max96712_soft_rst_dpll_config(deserial_info_t *deserial_if, uint32_t num)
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

int32_t max96712_phy_speed_cfg(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, i;
	uint8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint8_t phy_speed, phy_speed2, phy_speed_csi;
	uint32_t phy_speed2_param = 0u;
	uint32_t phy_mode;
	uint32_t phy_copy, phy_type, phy_type2, deskew, pipe_copy;
	uint32_t phy_cp0_src, phy_cp0_dst, phy_cp1_src, phy_cp1_dst;
	uint32_t setting_size;

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	phy_type2 = DES_LANE_MODE_CPHY2(deserial_if->lane_mode);
	//only same phy type can use phy_copy, otherwise use pipe copy
	pipe_copy = DES_LANE_MODE_PIPE_COPY(deserial_if->lane_mode);
	phy_copy = DES_LANE_MODE_COPY(deserial_if->lane_mode) && pipe_copy == 0U;
	if (link_num == 1) {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 1200) / 100;
	} else {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 2000) / 100;
	}
	/* auto speed2 add if cphy+dphy || pipe_copy */
	phy_speed2 = ((phy_mode >= 2U || pipe_copy) && (phy_type != phy_type2)) ?
		(((phy_speed + 5U) <= 25U) ? (phy_speed + 5U) : 25U) : 0;

	ret = camera_deserial_param_parse(deserial_if, "deserial_debug/phy_speed2", ISINT, &phy_speed2_param);
	if (ret == 0 && phy_speed2_param <= 2500u) {
		phy_speed2 = phy_speed2_param / 100u;
		vin_info("deserial%d %s phy_speed2 %u00Mbps\n", deserial_if->index, deserial_if->deserial_name, phy_speed2);
	}

	deskew = ((phy_speed2 > 15U) || ((phy_type == 0U) && (phy_speed > 15U))) ? 1U : 0U;
	vin_info("deserial%d %s %u link %u00Mbps%s%s\n", deserial_if->index, deserial_if->deserial_name,
			link_num, phy_speed, (deskew) ? " deskew" : "", (phy_copy) ? " phy copy" : (pipe_copy) ? " pipe copy" : "");
	/* phy deskew config */
	setting_size = sizeof(max96712_phy_deskew_config[deskew])/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8,
		setting_size, max96712_phy_deskew_config[deskew]);
	if (ret < 0) {
		vin_err("deserial%d %s phy deskew setting fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	/* phy speed config */
    	max96712_soft_rst_dpll_config(deserial_if, MAX96712_DPLL_HOLD);
	for (i = 0; i < CSI_NUM; i++) {
		reg = max96712_phy_speed_reg[i];
		val = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (ret < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return ret;
		}
		phy_speed_csi = ((phy_speed2 == 0U) || (phy_mode < 2U && (0U == pipe_copy)) || ((phy_mode % 2U) == (i / 2))) ? phy_speed : phy_speed2;
		val &= (~MAXIM_PHYSPEED_MASK);
		val |= phy_speed_csi;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
				slave_addr, reg, val);
			return ret;
		}
		vin_dbg("%s W16 %d@0x%02x: 0x%04x = 0x%02x\n",
			deserial_if->deserial_name, bus, slave_addr, reg, val);
	}
	max96712_soft_rst_dpll_config(deserial_if, MAX96712_DPLL_REL);
	/* phy copy config */
	if (phy_copy == 1) {
		phy_cp0_src = DES_LANE_MODE_CP0_SRC(deserial_if->lane_mode);
		phy_cp0_dst = DES_LANE_MODE_CP0_DST(deserial_if->lane_mode);
		phy_cp1_src = DES_LANE_MODE_CP1_SRC(deserial_if->lane_mode);
		phy_cp1_dst = DES_LANE_MODE_CP1_DST(deserial_if->lane_mode);
		if (phy_cp0_src != 0 || phy_cp0_dst != 0) {
			val = BIT(7) | (phy_cp0_dst << 5) | (phy_cp0_src << 3);
			ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, PHY_COPY0_REG, val);
			if (ret < 0) {
				vin_err("deserial%d %s phy copy0 set %d fail\n",
					deserial_if->index, deserial_if->deserial_name, val);
				return ret;
			}
		}
		if (phy_cp1_src != 0 || phy_cp1_dst != 0) {
			val = BIT(7) | (phy_cp1_dst << 5) | (phy_cp1_src << 3);
			ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, PHY_COPY1_REG, val);
			if (ret < 0) {
				vin_err("deserial%d %s phy copy0 set %d fail\n",
					deserial_if->index, deserial_if->deserial_name, val);
				return ret;
			}
		}
	}
	return ret;
}

int32_t data_intf_init(deserial_info_t *deserial_if, pipe_info_t *pipe_info, uint8_t *intf_init)
{
	int32_t ret = RET_OK, i, intf_type, desport;
	uint32_t reg_addr, setting_size = 0, dvp_sensor_num = 0;
	uint32_t *pdata = NULL;

	if(*intf_init == 1)
		return RET_OK;
	vin_dbg("deserial%d %s pipe num = %d, pipe_config_index = %d, intf_init = %d",
		deserial_if->index, deserial_if->deserial_name,
		pipe_info->pipe_num, pipe_info->pipe_config_index, *intf_init);
	for (i = 0; i < LINK_MAX; i++) {
		if (pipe_info->pipe_config_index & BIT(i)) {
			desport = i;
		} else {
			continue;
		}
		if (SENSOR_INFO(desport) != NULL) {
			intf_type = vin_sensor_emode_parse(SENSOR_INFO(desport), 'I');
			if (intf_type < 0) {
				vin_dbg("sensor%d %s data type intf_type = %d is not dvp\n",
					SENSOR_INFO(desport)->port, SENSOR_INFO(desport)->sensor_name,
					intf_type);
				continue;
			} else if (intf_type == DVP) {
				dvp_sensor_num++;
			} else {
				vin_dbg("sensor%d %s data type not define\n",
					SENSOR_INFO(desport)->port, SENSOR_INFO(desport)->sensor_name);
			}
		}
	}
	for (i = 0; i < dvp_sensor_num; i++) {
		pdata = max96712_datatype_bpp_mux_init_setting[i];
		setting_size = sizeof(max96712_datatype_bpp_mux_init_setting[0]) / sizeof(uint32_t) / 3;
		ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
							REG_WIDTH_16bit, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s i2c bit array write data fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}
	*intf_init = 1;

	return ret;
}

static uint32_t *max96712_pipe_setting_get(deserial_info_t *deserial_if, uint32_t *buff, uint32_t bsize, uint32_t *pdata, uint32_t psize, int32_t *setting_size)
{
	uint32_t phy_mode, pipe_copy, size, i;

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	pipe_copy = DES_LANE_MODE_PIPE_COPY(deserial_if->lane_mode);
	/* 4x2 / 2x4 mode: direct use */
	if (phy_mode < 2 && (0 == pipe_copy)) {
		*setting_size = (int32_t)(psize /sizeof(uint32_t) / 2U);
		return pdata;
	}
	/* 4a_2x2 / 4b_2x2 mode: copy and modify pipi0~3 to pipe 4~7 */
	size = (bsize < psize) ? bsize : psize;
	memcpy(buff, pdata, size);
	size = size / sizeof(uint32_t) / 2U;
	for (i = 0U; i < size; i ++) {
		if ((buff[i * 2] >= 0x900U) && (buff[i * 2] < 0xA00U))
			buff[i * 2] += 0x100U;
	}
	*setting_size = (int32_t)size;
	return buff;
}

static int32_t max96712_pipe_con_config(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint32_t phy_mode;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint16_t reg;
	uint8_t val;

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	/*
	 * pipe con setting:
	 * 4a_2x2: 2WxH pipi0(M)+1 -> csi-e / pipe2(M)+3 -> csi-f
	 * 4b_2x2: 2WxH pipi0(M)+1 -> csi-c / pipe2(M)+3 -> csi-d
	 */
	for (i = 0; i < CSI_NUM; i++) {
		if ((phy_mode % 2U) == (uint32_t)(i / 2))
			continue;
		reg = max96712_csi_con_reg[i];
		val = ((i % 2) == 0) ? 0x83U : 0xACU;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg, val);
		if (ret < 0) {
			vin_err("bus %d@0x%x reg 0x%x val 0x%x write fail\n", bus,
					slave_addr, reg, val);
			return ret;
		}
	}

	return ret;
}

static int32_t max96712_gmsl1_pipe_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK, i;
	uint8_t val = 0, intf_init = 0;
	int32_t pipe_config_index, setting_size = 0;
	uint32_t pdata_pipe_init[PIPE_SETTING_SIZE];		//use for copy pipe_to_mipi_config, avoid original array modification by multi-thread
	uint32_t *pdata = NULL;

	pipe_config_index = pipe_info->pipe_config_index;
	max96712_get_pipe_vc(deserial_if, pipe_info, max96712_pipe_map[pipe_config_index]);
	/* Pipe config, gmsl1 mode linkA-D map to PIPE0-3 */
	for(i = 0; i < LINK_MAX; i++) {
		if ((pipe_config_index & (uint32_t)0x01 << i) == 0)
			continue;

		if (pipe_info->link_datatype[i] == EMODE_YUV422) {
			if(deserial_if->sensor_vc[i] >= 0) {

				ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr, REG_WIDTH_16bit,
					 sizeof(max96712_datatype_bpp_mux_init_setting[i]) / sizeof(uint32_t) / 3,
					 max96712_datatype_bpp_mux_init_setting[i]);
				if (ret < 0) {
					vin_err("deserial%d %s i2c bit array write data fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}

				ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num, deserial_if->deserial_addr, MAX96712_GMSL1_REG7(i), 0x84U);	//enable dbl\hs\vs
				if (ret < 0) {
					vin_err("deserial%d %s set gmsl1 reg7 fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}

				ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num, deserial_if->deserial_addr, MAX96712_GMSL1_REG8(i), 0x21U);
				if (ret < 0) {
					vin_err("deserial%d %s set gmsl1 reg7 fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}

				ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num, deserial_if->deserial_addr, MAX96712_GMSL1_REGF(i), 0x01U);
				if (ret < 0) {
					vin_err("deserial%d %s set gmsl1 reg7 fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}

				setting_size = sizeof(max96712_yuv_pipe_to_mipi_config[i])/sizeof(uint32_t)/2;
				memcpy(&pdata_pipe_init, max96712_yuv_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
				deserial_change_pipe_vc(pdata_pipe_init, (int32_t)PIPE_VC0_SETTING_IDX, (int32_t)deserial_if->sensor_vc[i]);
				pdata = pdata_pipe_init;
			}
		} else {
			vin_err("deserial%d %s gmsl1 pipe config don't support datatype %d\n",
				deserial_if->index, deserial_if->deserial_name, pipe_info->link_datatype[i]);
			return ret;
		}
		if (pipe_info->link_to_csi[i] == 1) {
			if (pdata == NULL) {
				vin_err("deserial%d %s config is null\n",
					deserial_if->index, deserial_if->deserial_name);
				return -RET_ERROR;
			}
			pdata[3] = PIPE_MAP_TO_CSI1;
		} else {
			if (pdata == NULL) {
				vin_err("deserial%d %s config is null\n",
					deserial_if->index, deserial_if->deserial_name);
				return -RET_ERROR;
			}
			pdata[3] = PIPE_MAP_TO_CSI0;
		}

		// setting_size = sizeof(max96712_raw_pipe_to_mipi_config[0])/sizeof(uint32_t)/2;
		ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
				      REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s pipe to mipi config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}

		val |= (1 << i);
	}
	/* Pipe enable */
	ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num, deserial_if->deserial_addr,
					   PIPE_ENABLE_REG, val);
	if (ret < 0)
		vin_err("deserial%d %s pipe config fail\n",
			deserial_if->index, deserial_if->deserial_name);

	return ret;
}

static int32_t max96712_pipe_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK, i;
	uint8_t val = 0, intf_init = 0;
	int32_t pipe_config_index, setting_size, setting_size_vc1 = 0;
	uint32_t pdata_pipe_init[PIPE_SETTING_SIZE];		//use for copy pipe_to_mipi_config, avoid original array modification by multi-thread
	uint32_t pdata_pipe_vc1_init[PIPE_VC1_SETTING_SIZE];
	uint32_t pdata_pipe_copy_init[PIPE_SETTING_SIZE];
	uint32_t *pdata = NULL;
	uint32_t *pdata_vc1 = NULL;
	uint32_t *pdata_pipe_copy = NULL;
	uint32_t phy_mode, pipe_copy;
	uint8_t pipe_copy_mask = 0;
	uint32_t pdata_buf0[32];
	uint32_t pdata_buf1[32];

	/* Link-pipe Map */
	pipe_config_index = pipe_info->pipe_config_index;
	ret = max96712_link_map(deserial_if, max96712_pipe_map[pipe_config_index]);
	if (ret < 0) {
		vin_err("deserial%d %s link map fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	ret = camera_deserial_param_parse(deserial_if, "deserial_debug/pipe_copy_mask", ISINT, &pipe_copy_mask);
	if (ret < 0) {
		pipe_copy_mask = 0;
	} else {
		vin_info("deserial%d %s pipe copy mask %x\n", deserial_if->index, deserial_if->deserial_name, pipe_copy_mask);
	}

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	pipe_copy = DES_LANE_MODE_PIPE_COPY(deserial_if->lane_mode);
	max96712_get_pipe_vc(deserial_if, pipe_info, max96712_pipe_map[pipe_config_index]);
	/* Pipe-mipi config */
	for(i = 0; i < pipe_info->pipe_num; i++) {
		if (pipe_info->pipe_datatype[i] == EMODE_RAW12) {
			if (deserial_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96712_bpp12dbl_setting;
				setting_size = sizeof(max96712_bpp12dbl_setting)/sizeof(uint32_t)/3;
				ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
					REG_WIDTH_16bit, setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s pipe max96712_bpp12dbl_setting fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
			}
			if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
				vin_dbg("deserial%d %s vc0 = %d, i = %d\n",
					deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_vc_arry[i][0], i);
				memcpy(&pdata_pipe_init, max96712_raw_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
				pdata = max96712_pipe_setting_get(deserial_if, pdata_buf0, sizeof(pdata_buf0),
					pdata_pipe_init, sizeof(max96712_raw_pipe_to_mipi_config[i]), &setting_size);
				deserial_change_pipe_vc(pdata, (int32_t)PIPE_VC0_SETTING_IDX, (int32_t)pipe_info->pipe_vc_arry[i][0]);
				/* if pipe_copy, pipe 0-3=>PortB Pipe 4-7=>PortA */
				if (pipe_copy) {
					memcpy(&pdata_pipe_copy_init, max96712_raw_pipe_to_mipi_config[i], sizeof(pdata_pipe_copy_init));
					pdata_pipe_copy = pdata_pipe_copy_init;
					deserial_change_pipe_vc(pdata_pipe_copy, (int32_t)PIPE_VC0_SETTING_IDX, (int32_t)pipe_info->pipe_vc_arry[i][0]);
				}
			}
			if(pipe_info->pipe_vc_arry[i][1] > 0) {        // override vc1 to dst vc
				vin_dbg("deserial%d %s vc1 = %d, i = %d\n",
					deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_vc_arry[i][1], i);
				memcpy(&pdata_pipe_vc1_init, max96712_raw_pipe_vc1_to_mipi_config[i], sizeof(pdata_pipe_vc1_init));
				pdata_vc1 = max96712_pipe_setting_get(deserial_if, pdata_buf1, sizeof(pdata_buf1),
					pdata_pipe_vc1_init, sizeof(max96712_raw_pipe_vc1_to_mipi_config[i]), &setting_size_vc1);
				deserial_change_pipe_vc(pdata_vc1, (int32_t)PIPE_VC1_SETTING_IDX, (int32_t)pipe_info->pipe_vc_arry[i][1]);
			}
		} else if (pipe_info->pipe_datatype[i] == EMODE_YUV422) {
			memcpy(&pdata_pipe_init, max96712_yuv_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
			pdata = max96712_pipe_setting_get(deserial_if, pdata_buf0, sizeof(pdata_buf0),
				pdata_pipe_init, sizeof(max96712_yuv_pipe_to_mipi_config[i]), &setting_size);
			ret = data_intf_init(deserial_if, pipe_info, &intf_init);
			if (ret < 0) {
				vin_err("deserial%d %s parse data intf fail\n",
					deserial_if->index, deserial_if->deserial_name);
			}

			if (pipe_copy) {
				memcpy(&pdata_pipe_copy_init, max96712_yuv_pipe_to_mipi_config[i], sizeof(pdata_pipe_copy_init));
				pdata_pipe_copy = pdata_pipe_copy_init;
			}
		} else if (pipe_info->pipe_datatype[i] == EMODE_RAW10) {
			if (deserial_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96712_bpp10dbl_setting;
				setting_size = sizeof(max96712_bpp10dbl_setting)/sizeof(uint32_t)/3;
				ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
					REG_WIDTH_16bit, setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s pipe max96712_bpp10dbl_setting fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
			}
			memcpy(&pdata_pipe_init, max96712_raw10_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
			pdata = max96712_pipe_setting_get(deserial_if, pdata_buf0, sizeof(pdata_buf0),
				pdata_pipe_init, sizeof(max96712_raw10_pipe_to_mipi_config[i]), &setting_size);

			if (pipe_copy) {
				memcpy(&pdata_pipe_copy_init, max96712_raw10_pipe_to_mipi_config[i], sizeof(pdata_pipe_copy_init));
				pdata_pipe_copy = pdata_pipe_copy_init;
			}
		} else if (pipe_info->pipe_datatype[i] == EMODE_RAW8) {
			if (deserial_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96712_bpp8dbl_setting;
				setting_size = sizeof(max96712_bpp8dbl_setting)/sizeof(uint32_t)/3;
				ret = vin_i2c_bit_array_write8(deserial_if->bus_num, deserial_if->deserial_addr,
					REG_WIDTH_16bit, setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s pipe max96712_bpp8dbl_setting fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
			}
			memcpy(&pdata_pipe_init, max96712_raw8_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
			pdata = max96712_pipe_setting_get(deserial_if, pdata_buf0, sizeof(pdata_buf0),
				pdata_pipe_init, sizeof(max96712_raw8_pipe_to_mipi_config[i]), &setting_size);

			if (pipe_copy) {
				memcpy(&pdata_pipe_copy_init, max96712_raw8_pipe_to_mipi_config[i], sizeof(pdata_pipe_copy_init));
				pdata_pipe_copy = pdata_pipe_copy_init;
			}

		} else {
			vin_err("deserial%d %s Don't support datatype %d\n",
				deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_datatype[i]);
			return ret;
		}
		if ((pipe_info->pipe_to_csi[i] == 1) || (phy_mode == 3U)) {
			if (pdata == NULL) {
				vin_err("deserial%d %s config is null\n",
					deserial_if->index, deserial_if->deserial_name);
				return -RET_ERROR;
			}
			pdata[3] = PIPE_MAP_TO_CSI1;
		} else {
			if (pdata == NULL) {
				vin_err("deserial%d %s config is null\n",
					deserial_if->index, deserial_if->deserial_name);
				return -RET_ERROR;
			}
			pdata[3] = PIPE_MAP_TO_CSI0;
		}
		// setting_size = sizeof(max96712_raw_pipe_to_mipi_config[0])/sizeof(uint32_t)/2;
		ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s pipe to mipi config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}

		if (pipe_copy) {
			if (pdata_pipe_copy == NULL) {
				vin_err("deserial%d %s pipe copy config is null\n",
					deserial_if->index, deserial_if->deserial_name);
				return -RET_ERROR;
			}
			pdata_pipe_copy[3] = PIPE_MAP_TO_CSI1;
			ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
							REG16_VAL8, setting_size, pdata_pipe_copy);
			if (ret < 0) {
				vin_err("deserial%d %s pipe to mipi config fail\n",
					deserial_if->index, deserial_if->deserial_name);
				return ret;
			}
		}

		if(pipe_info->pipe_vc_arry[i][1] > 0) {
			if ((pipe_info->pipe_to_csi[i] == 1) || (phy_mode == 3U)) {
				if (pdata_vc1 == NULL) {
					vin_err("deserial%d %s config is null\n",
						deserial_if->index, deserial_if->deserial_name);
					return -RET_ERROR;
				}
				pdata_vc1[3] = PIPE_MAP_TO_CSI1;
			} else {
				if (pdata_vc1 == NULL) {
					vin_err("deserial%d %s config is null\n",
						deserial_if->index, deserial_if->deserial_name);
					return -RET_ERROR;
				}
				pdata_vc1[3] = PIPE_MAP_TO_CSI0;
			}
			ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
				      REG16_VAL8, setting_size_vc1, pdata_vc1);
			if (ret < 0) {
				vin_err("deserial%d %s pipe vc1 to mipi config fail\n",
					deserial_if->index, deserial_if->deserial_name);
				return ret;
			}
		}
		val |= (1 << i);
	}
	/* Pipe enable: all pipe if 4a_2x2/4b_2x2/pipe_copy */
	if (phy_mode >= 2U || pipe_copy) {
		val |= (val << 4);
		if (pipe_copy_mask) {
			val &= (~pipe_copy_mask);
		}

	}
	/* superframe if 4a_2x2/4b_2x2 */
	if (phy_mode >= 2U) {
		ret = max96712_pipe_con_config(deserial_if);
		if (ret < 0) {
			vin_err("deserial%d %s pipe con config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}
	ret = hb_vin_i2c_write_reg16_data8(deserial_if->bus_num, deserial_if->deserial_addr,
					   PIPE_ENABLE_REG, val);
	if (ret < 0)
		vin_err("deserial%d %s pipe config fail\n",
			deserial_if->index, deserial_if->deserial_name);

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

static int32_t deserializer_stream_on(deserial_info_t *max96712_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	uint32_t phy_type, phy_mode;

	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max96712_info->lane_mode);
	phy_mode = DES_LANE_MODE_MODE(max96712_info->lane_mode);
	if(phy_mode >= 2) {
		if (phy_type == 0)
			max96712_info->deserial_attr &= ~(DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE);
		else
			max96712_info->deserial_attr |= DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE;
	}
	// 4+2x2 mode, deafult force enable
	// dphy, DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE=0, set force streamon(default)
	// cphy, DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE=1, set force streamon
	// Otherwise, set normal streamon
	if(((phy_type == 0) && ((max96712_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) == 0)) ||
		((phy_type != 0) && ((max96712_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) != 0))) {

		setting_size = sizeof(max96712_force_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max96712_force_stream_on_setting;
		/* force only once */
		ret = hb_vin_i2c_read_reg16_data8(max96712_info->bus_num, max96712_info->deserial_addr, pdata[0]);
		if ((ret >= 0) && (ret & pdata[1]) == pdata[2])
			return RET_OK;
	} else {
		setting_size = sizeof(max96712_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max96712_stream_on_setting;
	}
	ret = vin_i2c_bit_array_write8(max96712_info->bus_num, max96712_info->deserial_addr,
			      REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream on fail\n",
			max96712_info->index, max96712_info->deserial_name);
	return ret;
}

static int32_t deserializer_stream_off(deserial_info_t *max96712_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max96712_info->lane_mode);
	if (((phy_type == 0) && ((max96712_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) != 0)) ||
		((phy_type != 0) && ((max96712_info->deserial_attr & DES_ATTR_FORCEON_DPHY_DISABLE_CPHY_ENABLE) == 0))) {
		setting_size = sizeof(max96712_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max96712_stream_off_setting;
	} else if (max96712_info->deserial_attr & DES_ATTR_FORCEOFF_ENABLE) {
		setting_size = sizeof(max96712_force_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max96712_force_stream_off_setting;
	}

	ret = vin_write_array(max96712_info->bus_num, max96712_info->deserial_addr,
			      REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream off fail\n",
			max96712_info->index, max96712_info->deserial_name);
	return ret;
}

static int32_t max96712_iic_port_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}

	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;

	if ((deserial_if->deserial_attr & DES_ATTR_I2C1_ENABLE) && (deserial_if->deserial_attr & DES_ATTR_I2C2_ENABLE)) {
		vin_err("deserial%d %s enable both iic1 and iic2!\n",
				deserial_if->index, deserial_if->deserial_name);
		return -1;
	}

	if (deserial_if->deserial_attr & DES_ATTR_I2C2_ENABLE) {
		pdata = max96712_iic2_en;
		setting_size = sizeof(max96712_iic2_en)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("Deserial%d %s enable iic2 fail!\n",
					deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	} else if (deserial_if->deserial_attr & DES_ATTR_I2C1_ENABLE) {
		pdata = max96712_iic1_en;
		setting_size = sizeof(max96712_iic1_en)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("Deserial%d %s enable iic1 fail!\n",
					deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}

	return ret;
}

int32_t  max96712_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;
	pipe_info_t pipe_info = {0};

	if (deserial_if == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}
	vin_info("deserial%d %s init begin\n", deserial_if->index, deserial_if->deserial_name);
	ret = max96712_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;

	ret = deserial_init_rec_check(deserial_if);
	if(ret < 0) {
		if (ret == -NOT_INIT_FLAG) {
			vin_info("deserial%d %s not need to init\n",
				deserial_if->index, deserial_if->deserial_name);
			return RET_OK;
		}
	}

	ret = max96712_reset(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s reset fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	pdata = max96712_base_setting;
	setting_size = sizeof(max96712_base_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	ret = max96712_gmsl_speed_init(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s gmsl speed init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	if (deserial_if->deserial_attr & DES_ATTR_LDO_ENABLE) {
		pdata = max96712_ldo_enable_config;
		setting_size = sizeof(max96712_ldo_enable_config)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s ldo init fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}
	ret = max96712_phy_lane_mode_cfg(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s phy lane_mode config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max96712_phy_speed_cfg(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("deserial%d %s phy speed config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		vin_err("deserial%d %s unsupport tunnel mode\n",
			deserial_if->index, deserial_if->deserial_name);
		return -1;
	} else if (deserial_if->opt_mode & EMODE_OPT_GMSL1_MODE) {
		ret = max96712_gmsl1_pipe_config(deserial_if, &pipe_info);
	} else {
		ret = max96712_pipe_config(deserial_if, &pipe_info);
	}
	if (ret < 0) {
		vin_err("deserial%d %s pipe config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	ret = max96712_iic_port_init(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s iic port config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t deserializer_deinit(deserial_info_t *max96712_info)
{
	int32_t ret = RET_OK;

	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}
static int32_t deserializer_init(deserial_info_t *max96712_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;
	sensor_info_t *sensor_info = NULL;
	uint32_t entry_num = 0;

	if (max96712_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}
	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max96712_info, &sensor_info) == 1u) {
		entry_num = sensor_info->entry_num;
	} else {
		return RET_OK;
	}
	vin_info("deserial%d %s init begin\n",
		max96712_info->index, max96712_info->deserial_name);
	req = hb_vin_mipi_pre_request((uint32_t)entry_num, 0, 0);
	if (req == 0) {
		ret = max96712_init(max96712_info);
		(void)hb_vin_mipi_pre_result((uint32_t)entry_num, 0, (uint32_t)ret);		/* PRQA S 2897 */
		if(ret < 0) {
			vin_err("deserial%d %s max96712_init fail\n",
				max96712_info->index, max96712_info->deserial_name);
			return ret;
		}
	}
	return ret;
}

static int32_t deserializer_start_physical(const deserial_info_t *max96712_info)
{
	int32_t ret = RET_OK;

	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_reset(const deserial_info_t *max96712_info)
{
	int32_t ret = RET_OK;
	uint32_t gpio;

	if(max96712_info->power_mode == 1u) {
		for(gpio = 0; gpio < max96712_info->gpio_num; gpio++) {
			if(max96712_info->gpio_pin[gpio] >=0) {
				ret = vin_power_ctrl((uint32_t)max96712_info->gpio_pin[gpio],
						      max96712_info->gpio_level[gpio]);
			}
		}
		(void)usleep(DES_RESET_DELAY);
		for(gpio = 0; gpio < max96712_info->gpio_num; gpio++) {
			if(max96712_info->gpio_pin[gpio] >= 0) {
				ret =(int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)max96712_info->gpio_pin[gpio],
							1-max96712_info->gpio_level[gpio]));
				if(ret < 0) {
					vin_err("deserial%d %s vin_power_ctrl fail\n",
						max96712_info->index, max96712_info->deserial_name);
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
	for (link = 0; link < LINK_MAX; link++) {
		sen = des->sensor_info[link];
		if (sen)
			break;
	}
	return (sen ? (sen->entry_num) : -1);
}

static void sub_node_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = get_enrty_num_of_sen(max96712_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			link = (sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96712_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max96712_info->index, max96712_info->deserial_name,
					sub_node.reg_addr, i, m_port_mask);
				continue;
			}
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96712_info->index, max96712_info->deserial_name,
					sub_node.reg_addr, i);
				continue;
			}
			(void)memset((void *)sub_reg_node, 0, sizeof(diag_node_info_t));
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = max96712_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = max96712_info->deserial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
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

static void node_init(deserial_info_t *max96712_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node;
	entry_num = get_enrty_num_of_sen(max96712_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			link = (node.subevent_id) ? (node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96712_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max96712_info->index, max96712_info->deserial_name,
					node.reg_addr, i, m_port_mask);
				continue;
			}
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96712_info->index, max96712_info->deserial_name,
					node.reg_addr, i);
				continue;
			}
			(void)memset((void *)reg_node, 0, sizeof(diag_node_info_t));
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = max96712_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = max96712_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == DES_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
				if (node.subid == MAX96712_UNLOCK_TIMEOUT) {
					reg_node->diag_info.t.reg.reg_active = 0;
					reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START;
					reg_node->fault_judging = node.fault_judging;
					reg_node->diag_info.t.reg.reg_test = 1;
				}
			} else if (node.subtype == DES_VID_LOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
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
				reg = DEC_ERR_CNT_A_96712REG;
				break;
			case 1:
				reg = DEC_ERR_CNT_B_96712REG;
				break;
			case 2:
				reg = DEC_ERR_CNT_C_96712REG;
				break;
			case 3:
				reg = DEC_ERR_CNT_D_96712REG;
				break;
			default:
				reg = -1;
				break;
			}
			if(reg > 0) {
				vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
			}
		}
	}
	return 0;
}

int32_t test_decode_fault_inject(struct diag_node_info_s * node, int32_t inject)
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
			case 2:
				sen = (sensor_info_t*)des_info->sensor_info[2];
				break;
			case 3:
				sen = (sensor_info_t*)des_info->sensor_info[3];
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

static void decode_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3, linka
	sub_node_info.reg_addr = 0x26;  // dec
	sub_node_info.subid = MAX96712_DEC_ERR;
	sub_node_info.subtype = DES_DEC_ERR_FLAG;
	sub_node_info.fault_clear = decode_fault_clear;
	sub_node_info.cb_data = (void*)max96712_info;
	sub_node_info.test_fault_inject = test_decode_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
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
			case 0:
				reg = IDLE_ERR_CNT_A_96712REG;
				break;
			case 1:
				reg = IDLE_ERR_CNT_B_96712REG;
				break;
			case 2:
				reg = IDLE_ERR_CNT_C_96712REG;
				break;
			case 3:
				reg = IDLE_ERR_CNT_D_96712REG;
				break;
			default:
				reg = -1;
				break;
			}
			if(reg > 0) {
				vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
			}
		}
	}
	return 0;
}

int32_t test_idle_fault_inject(struct diag_node_info_s * node, int32_t inject)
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
			case 2:
				sen = (sensor_info_t*)des_info->sensor_info[2];
				break;
			case 3:
				sen = (sensor_info_t*)des_info->sensor_info[3];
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

static void idle_word_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3, linka
	sub_node_info.reg_addr = 0x2c;  // idle
	sub_node_info.subid = MAX96712_IDLE_ERR;
	sub_node_info.subtype = DES_IDLE_ERR_FLAG;
	sub_node_info.fault_clear = idle_fault_clear;
	sub_node_info.cb_data = (void*)max96712_info;
	sub_node_info.test_fault_inject = test_idle_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static int32_t lcrc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev;
	int32_t clear_reg[] = {	LCRC_ERR_CNT_0_96712REG,
							LCRC_ERR_CNT_1_96712REG,
							LCRC_ERR_CNT_2_96712REG,
							LCRC_ERR_CNT_3_96712REG,
							LCRC_ERR_CNT_4_96712REG,
							LCRC_ERR_CNT_5_96712REG,
							LCRC_ERR_CNT_6_96712REG,
							LCRC_ERR_CNT_7_96712REG };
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

int32_t test_lcrc_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i;
	sensor_info_t *sen;
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t value1;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 3:
				sen = (sensor_info_t*)des_info->sensor_info[0];
				if(sen == NULL)
					sen = (sensor_info_t*)des_info->sensor_info[1];
				if(sen == NULL)
					sen = (sensor_info_t*)des_info->sensor_info[2];
				if(sen == NULL)
					sen = (sensor_info_t*)des_info->sensor_info[3];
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

static void video_line_crc_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x2a;  // lcrc
	sub_node_info.subid = MAX96712_LCRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_LCRC_ERR;
	sub_node_info.fault_clear = lcrc_fault_clear;
	sub_node_info.cb_data = (void*)max96712_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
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
			case 0:
				reg = MAX_RT_ERR_CNT_A_96712REG;
				break;
			case 1:
				reg = MAX_RT_ERR_CNT_B_96712REG;
				break;
			case 2:
				reg = MAX_RT_ERR_CNT_C_96712REG;
				break;
			case 3:
				reg = MAX_RT_ERR_CNT_D_96712REG;
				break;
			default:
				reg = -1;
				break;
			}
			if(reg > 0) {
				vin_i2c_read_retry(bus, dev, REG16_VAL8, reg);
			}
		}
	}
	return 0;
}

int32_t test_max_rtra_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i;
	int32_t bus, dev, reg1, reg2, reg3, value1, value2, value3;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 0:
				reg1 = MAX96712_GMSLA_ERRG_EN;
				reg2 = MAX96712_GMSLA_ERRG_CGF;
				reg3 = MAX96712_MAX_RT_LIMIT0;
				break;
			case 1:
				reg1 = MAX96712_GMSLB_ERRG_EN;
				reg2 = MAX96712_GMSLB_ERRG_CGF;
				reg3 = MAX96712_MAX_RT_LIMIT1;
				break;
			case 2:
				reg1 = MAX96712_GMSLC_ERRG_EN;
				reg2 = MAX96712_GMSLC_ERRG_CGF;
				reg3 = MAX96712_MAX_RT_LIMIT2;
			break;
			case 3:
				reg1 = MAX96712_GMSLD_ERRG_EN;
				reg2 = MAX96712_GMSLD_ERRG_CGF;
				reg3 = MAX96712_MAX_RT_LIMIT3;
				break;
			default:
				reg1 = -1; reg2 = -1; reg3 = -1;
				break;
			}
			if (reg1 >= 0 && reg2 >= 0 && reg3 >=0) {
					if (inject) {
						vin_info("diag_id 0x%x, inject\n", node->diag_id);
						value1 = 0x10; value2 = 0x08; value3 = 0x12;
					} else {
						vin_info("diag_id 0x%x, disable\n", node->diag_id);
						value1 = 0x08; value2 = 0x20; value3 = 0x72;
					}
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										(uint16_t)reg1,
										(uint16_t)value1);
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										(uint16_t)reg2,
										(uint16_t)value2);
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										(uint16_t)reg3,
										(uint16_t)value3);
			}
		}
	}
	return 0;
}

static void arq_max_rtra_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3
	sub_node_info.reg_addr = 0x2e;  // MAX_RT
	sub_node_info.subid = MAX96712_MAX_RT;
	sub_node_info.subtype = DES_MAX_RT_FLAG_0;
	sub_node_info.fault_clear = max_rtra_fault_clear;
	sub_node_info.test_fault_inject = test_max_rtra_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static int32_t vid_pxl_crc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 0:
				reg = VID_PXL_CRC_CNT_AZ_96712REG;
				break;
			case 1:
				reg = VID_PXL_CRC_CNT_BZ_96712REG;
				break;
			case 2:
				reg = VID_PXL_CRC_CNT_CZ_96712REG;
				break;
			case 3:
				reg = VID_PXL_CRC_CNT_DZ_96712REG;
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

int32_t test_vid_pxl_crc_fault_inject(struct diag_node_info_s * node, int32_t inject)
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
			case 2:
				sen = (sensor_info_t*)des_info->sensor_info[2];
				break;
			case 3:
				sen = (sensor_info_t*)des_info->sensor_info[3];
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

static void vid_pxl_crc_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3
	sub_node_info.reg_addr = 0x45;  // VID_PXL
	sub_node_info.subid = MAX96712_VID_PXL_CRC;
	sub_node_info.subtype = DES_VID_PXL_CRC_ERR_0;
	sub_node_info.fault_clear = vid_pxl_crc_fault_clear;
	sub_node_info.cb_data = (void*)max96712_info;
	sub_node_info.test_fault_inject = test_vid_pxl_crc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static int32_t mem_ecc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 7: {
					reg = MEM_ECC_ERR2_CNT_96712REG;
					vin_i2c_write_retry(bus, dev, REG16_VAL8, reg, 0x02);
				}
				break;
			default:
				break;
			}
		}
	}
	return 0;
}

int32_t test_mem_ecc_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i;
	int32_t bus, dev;
	uint16_t value1, value2;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	for (i = 0; i < MAX_BIT_NUM; i++) {
		if ((node->diag_info.t.reg.reg_mask & ((uint8_t)1 << i)) != 0) {
			switch (i) {
			case 7: {
					inject_pf(node, inject);
					value1 = inject ? 0x02 : 0x00;
					vin_i2c_write_retry(bus,
										dev,
										REG16_VAL8,
										MEM_ECC_FAULT_INJECT_96712REG,
										value1);
				}
				break;
			default:
				break;
			}
		}
	}
	return 0;
}

static void mem_ecc_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 128;  // bit7
	sub_node_info.reg_addr = 0x45;  // VID_PXL
	sub_node_info.subid = MAX96712_MEM_ECC;
	sub_node_info.subtype = DES_MEM_ECC_ERR2;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.fault_clear = mem_ecc_fault_clear;
	sub_node_info.test_fault_inject = test_mem_ecc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static void linka_lock_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linka
	sub_node_info.reg_addr = 0x1a;  // link lock
	sub_node_info.subid = MAX96712_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 1;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static void linkb_lock_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkb
	sub_node_info.reg_addr = 0x0a;  // link lock
	sub_node_info.subid = MAX96712_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 2;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static void linkc_lock_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkc
	sub_node_info.reg_addr = 0x0b;  // link lock
	sub_node_info.subid = MAX96712_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 3;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

static void linkd_lock_diag_init(deserial_info_t *max96712_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkd
	sub_node_info.reg_addr = 0x0c;  // link lock
	sub_node_info.subid = MAX96712_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 4;
	if (parent_node == NULL) {
		node_init(max96712_info, sub_node_info);
	} else {
		sub_node_init(max96712_info, parent_node, sub_node_info);
	}
}

int32_t test_line_memory_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i, num;
	int32_t bus, dev;
	uint16_t value1;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	int32_t dpll_reg[] = {	MAX96712_PYH0_DPLL,
							MAX96712_PYH1_DPLL,
							MAX96712_PYH2_DPLL,
							MAX96712_PYH3_DPLL};

	num = sizeof(dpll_reg) / sizeof(dpll_reg[0]);
	if (inject) {
		vin_info("diag_id 0x%x, inject\n", node->diag_id);
		value1 = 0x21;
	} else {
		vin_info("diag_id 0x%x, disable\n", node->diag_id);
		value1 = 0x34;
	}
	for (i = 0; i < num; i++) {
		vin_i2c_write_retry(bus,
							dev,
							REG16_VAL8,
							dpll_reg[i],
							value1);
	}
	return 0;
}

static void line_memory_diag_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_index = 0;
	uint32_t pipe_config_index;
	int32_t ret = max96712_get_deserial_link_info(max96712_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			max96712_info->index, max96712_info->deserial_name);
		return;
	}
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			for (pipe_index = 0; pipe_index < LINK_MAX; pipe_index++) {
				if (i == max96712_pipe_map[pipe_config_index][pipe_index]) {
					break;
				}
			}

			if (pipe_index < LINK_MAX) {
				node_info.mask = 1 << pipe_index;
			} else {
				vin_err("deserial%d %s link-%d get pipe index fail\n",
						max96712_info->index, max96712_info->deserial_name, i);
				return;
			}
			node_info.reg_addr = 0x40a;
			node_info.subid = MAX96712_LMO_ERR;
			node_info.subtype = DES_LMO_ERR;
			node_info.subevent_id = i + 1;
			node_info.test_fault_inject = test_line_memory_fault_inject;
			node_init(max96712_info, node_info);
		}
	}
}

int32_t test_video_lock_inject(struct diag_node_info_s * node, int32_t inject)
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


static void video_lock_diag_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_config_index;
	uint32_t pipe_index = 0;
	uint32_t vid_lock_regs[4] = {0x108, 0x11a, 0x12c, 0x13e};
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	int32_t ret = max96712_get_deserial_link_info(max96712_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			max96712_info->index, max96712_info->deserial_name);
		return;
	}

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			node_info.mask = 0x40;  // bit6, vid_lock
			for (pipe_index = 0; pipe_index < LINK_MAX; pipe_index++) {
				if (i == max96712_pipe_map[pipe_config_index][pipe_index]) {
					break;
				}
			}
			if (pipe_index < LINK_MAX) {
				node_info.reg_addr = vid_lock_regs[pipe_index];
			} else {
				vin_err("deserial%d %s link-%d get pipe index fail\n",
						max96712_info->index, max96712_info->deserial_name, i);
				return;
			}
			node_info.subid = MAX96712_VID_LOCK;
			node_info.subtype = DES_VID_LOCK;
			node_info.subevent_id = i + 1;
			node_info.cb_data = (void*)max96712_info;
			node_info.test_fault_inject = test_video_lock_inject;
			node_init(max96712_info, node_info);
		}
	}
}

#ifdef CAMERA_FRAMEWORK_HBN
#include "cam_runtime.h"
#include "poc_diag.h"
#else
static sensor_info_t* get_sensor_by_port(int32_t port)
{
       uint32_t port_index;
       sensor_info_t *get = NULL;
       board_info_t *g_bcfg = get_board_cfg();
       if (g_bcfg && (port < g_bcfg->port_number) &&
               ((g_bcfg->port_mask == 0) || (g_bcfg->port_mask & (0x1 << port)) != 0)) {
               get = &(g_bcfg->sensor_info[port]);
       }
       return get;
}
#endif

static int32_t cam_diag_disable_link(int32_t port)
{
       int32_t ret = RET_OK;
       sensor_info_t *sen_info;
       deserial_info_t *des_info;
       if (port >= CAM_MAX_NUM)
		return -1;
       sen_info = get_sensor_by_port(port);
	   if (sen_info == NULL)
	   		return -1;
       des_info = sen_info->deserial_info;
       if (des_info == NULL) {
               return -1;
       }
	   max96712_link_disable(des_info, (uint8_t)(1 << sen_info->deserial_port));
       return ret;
}

static void cam_diag_disable_link_by_port(uint32_t port_mask)
{
	int32_t i = 0, ret;
	uint32_t mask = port_mask;

	while (mask != 0U) {
		if ((mask & (uint32_t)(0x1 << i)) != 0U) {
			ret = cam_diag_disable_link(i);
			vin_info("port %d disable link %s\n", i, (ret < 0) ? "ignore" : "success");
			mask &= ~(0x1U << i);
		}
		i++;
	}
}

static int32_t unlock_timeout_judging(diag_node_info_t *node)
{
	int32_t ret = 0;
	int32_t fault = 0;
	uint32_t bus = node->diag_info.t.reg.reg_bus;
	uint8_t dev_addr = node->diag_info.t.reg.reg_dev;
	uint16_t reg_addr = node->diag_info.t.reg.reg_addr;
	int32_t mask = node->diag_info.t.reg.reg_mask;
	int32_t active = node->diag_info.t.reg.reg_active;
#ifdef CAMERA_FRAMEWORK_HBN
	cam_diag_mgr_t *mgr = camera_g_diag();
#else
	board_info_t *g_bcfg = get_board_cfg();
	cam_diag_mgr_t *mgr = &g_bcfg->cam_diag_mgr;
#endif

	if (node->diag_info.t.reg.reg_test == 1u) {
		ret = hb_vin_i2c_read_reg16_data8(bus, dev_addr, reg_addr);
		if (ret < 0) {
			vin_err("read reg error\n");
			return ret;
		}

		fault = ((ret & mask) == active ? 1 : 0);
		node->diag_info.t.reg.reg_value = ret;
		vin_dbg("diag_id 0x%x, bus 0x%x, dev 0x%x, reg 0x%x, val 0x%x, fault %d\n",
				node->diag_id, bus, dev_addr, reg_addr, ret, fault);
		ret = 0;
		if (fault != 0) {
			node->diag_info.t.reg.reg_max++;
		} else {
			node->diag_info.t.reg.reg_max = 0u;
		}
		if (node->diag_info.t.reg.reg_max * mgr->diag_polling_ms >= mgr->disable_link_timeout) {
			vin_dbg("diag id:0x%x, continue_diag_count:%d, disable_link_timeout:%dms\n",
					node->diag_id, \
					node->diag_info.t.reg.reg_max, \
					mgr->disable_link_timeout);
			cam_diag_disable_link_by_port(node->port_mask);
			node->diag_info.t.reg.reg_test = 0u;
			ret = 1;
		}
	}
	return ret;
}


static void linka_unlock_timeout_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	(void)memset((void *)&node_info, 0, sizeof(node_info));
	node_info.mask = 8;  // bit3, linka
	node_info.reg_addr = 0x1a;
	node_info.subid = MAX96712_UNLOCK_TIMEOUT;
	node_info.subtype = DES_UNLOCK;
	node_info.subevent_id = 1;
	node_info.fault_judging = unlock_timeout_judging;

	node_init(max96712_info, node_info);
}

static void linkb_unlock_timeout_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	(void)memset((void *)&node_info, 0, sizeof(node_info));
	node_info.mask = 8;  // bit3, linkb
	node_info.reg_addr = 0x0a;
	node_info.subid = MAX96712_UNLOCK_TIMEOUT;
	node_info.subtype = DES_UNLOCK;
	node_info.subevent_id = 2;
	node_info.fault_judging = unlock_timeout_judging;
	node_init(max96712_info, node_info);
}

static void linkc_unlock_timeout_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	(void)memset((void *)&node_info, 0, sizeof(node_info));
	node_info.mask = 8;  // bit3, linkc
	node_info.reg_addr = 0x0b;
	node_info.subid = MAX96712_UNLOCK_TIMEOUT;
	node_info.subtype = DES_UNLOCK;
	node_info.subevent_id = 3;
	node_info.fault_judging = unlock_timeout_judging;
	node_init(max96712_info, node_info);
}

static void linkd_unlock_timeout_init(deserial_info_t *max96712_info)
{
	node_info_t node_info;
	(void)memset((void *)&node_info, 0, sizeof(node_info));
	node_info.mask = 8;  // bit3, linkd
	node_info.reg_addr = 0x0c;
	node_info.subid = MAX96712_UNLOCK_TIMEOUT;
	node_info.subtype = DES_UNLOCK;
	node_info.subevent_id = 4;
	node_info.fault_judging = unlock_timeout_judging;
	node_init(max96712_info, node_info);
}

int32_t max96712_diag_enable(deserial_info_t *max96712_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;

	if (max96712_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}

	bus = max96712_info->bus_num;
	deserial_addr = max96712_info->deserial_addr;
	pdata = max96712_diag_cfg;
	setting_size = sizeof(max96712_diag_cfg)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s init fail\n",
			max96712_info->index, max96712_info->deserial_name);

	return ret;
}


static int32_t deserializer_diag_nodes_init(deserial_info_t *max96712_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t gpio_index = -1;
	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("deserial%d %s diag init\n",
		max96712_info->index, max96712_info->deserial_name);
	if (max96712_addr_check(max96712_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96712_info->index, max96712_info->deserial_name, max96712_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max96712_info, &sensor_info) != 1u)
		return RET_OK;
	ret = max96712_diag_enable(max96712_info);
	if(ret < 0) {
		vin_err("deserial%d %s diag init fail\n",
			max96712_info->index, max96712_info->deserial_name);
		return ret;
	}
	/****************************reg poll*************************/
	line_memory_diag_init(max96712_info);
	video_lock_diag_init(max96712_info);
	linka_unlock_timeout_init(max96712_info);
	linkb_unlock_timeout_init(max96712_info);
	linkc_unlock_timeout_init(max96712_info);
	linkd_unlock_timeout_init(max96712_info);

	/****************************errb*************************/
	gpio_index = ERRB_PIN(max96712_info);
	entry_num = get_enrty_num_of_sen(max96712_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_ERRB, MAX96712_ERRB);
			parent_node->port_mask = vin_port_mask_of_des(max96712_info, LINK_MASK_ALL);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("deserial%d %s errb pin %d, gpio_type %d, gpio_active %d\n",
				max96712_info->index, max96712_info->deserial_name,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}
	idle_word_diag_init(max96712_info, parent_node);
	video_line_crc_diag_init(max96712_info, parent_node);
	arq_max_rtra_diag_init(max96712_info, parent_node);
	vid_pxl_crc_diag_init(max96712_info, parent_node);
	mem_ecc_diag_init(max96712_info, parent_node);
	decode_diag_init(max96712_info, parent_node);

	/****************************link lock*************************/
	gpio_index = LOCK_PIN(max96712_info);
	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			parent_node1->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_UNLOCK, MAX96712_LOCK);
			parent_node1->port_mask = vin_port_mask_of_des(max96712_info, LINK_MASK_ALL);
			parent_node1->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node1);
			vin_dbg("deserial%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				max96712_info->index, max96712_info->deserial_name,
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	linka_lock_diag_init(max96712_info, parent_node1);
	linkb_lock_diag_init(max96712_info, parent_node1);
	linkc_lock_diag_init(max96712_info, parent_node1);
	linkd_lock_diag_init(max96712_info, parent_node1);

#ifdef CAMERA_FRAMEWORK_HBN
	if (max96712_info->poc_info == NULL)
		max_poc_diag_init(max96712_info);
#endif
	vin_info("deserial%d %s diag init end\n",
		max96712_info->index, max96712_info->deserial_name);
	return ret;
}
#endif

DESERIAL_MAX_MODULE(max96712, max96712_link_enable, max96712_remote_control, max96712_mfp_cfg, max96712_get_pipe_info);
deserial_module_t max96712 = {
	.module = DESERIAL_MNAME(max96712),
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

