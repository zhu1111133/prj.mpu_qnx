/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[max96724]:[%s][%d]" fmt, __func__, __LINE__

#include <string.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"
#include "./max96724_setting.h"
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

typedef enum {
	I2C_ADDR_WIDTH_8 = 0,
	I2C_ADDR_WIDTH_16 = 1,
} i2c_addr_width_e;

typedef enum {
	I2C_READ_ACCESS = 0,
	I2C_WRITE_ACCESS,
	I2C_READ_ACCESS_MATCH
} i2c_access_type_e;

typedef struct
{
    uint16_t   regAddr;
    uint8_t    regData;
	i2c_addr_width_e  i2c_addr_width;
	int32_t    i2c_addr;
    uint32_t   delay;       // Delay in micro seconds after command execution. A value of 0 will skip the delay
	i2c_access_type_e access_type;
} rb_i2c_reg_t;

#define REG_ARR_SIZE(arr) sizeof(arr) / sizeof(rb_i2c_reg_t)

typedef struct pipe_info_s {
	uint32_t pipe_num;
	uint32_t pipe_config_index;
	uint32_t pipe_datatype[DES_LINK_NUM_MAX];
	uint32_t pipe_to_csi[DES_LINK_NUM_MAX];
	int32_t pipe_vc_arry[LINK_MAX][VC_MAX];
}pipe_info_t;

uint16_t gmsl_reg_mask[LINK_MAX] = {0x0300, 0x3000, 0x0003, 0x0030};
uint32_t gmsl_reg_shift[LINK_MAX] = {8, 12, 0, 4};

static inline int32_t max96724_addr_check(uint32_t deserial_addr)
{
	return ((deserial_addr == INVALID_DESERIAL_ADDR) ? -1 : 0);
}

static int32_t max96724_reset(deserial_info_t *deserial_if)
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
	usleep(100*1000);
	return 0;
}

static uint32_t max96724_get_deserial_link_info(deserial_info_t *deserial_if,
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
			csi_index = deserial_if->deserial_csi[SENSOR_INFO(i)->deserial_port];
			if (csi_index > CSI_NUM) {
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
					deserial_if->index, deserial_if->deserial_name);
				return -1;
			} else {
				pipe_info->pipe_to_csi[pipe_info->pipe_num] = csi_index;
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
			csi_index = deserial_if->deserial_csi[i];
			if (csi_index > CSI_NUM) {
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
					deserial_if->index, deserial_if->deserial_name);
				return -1;
			} else {
				pipe_info->pipe_to_csi[pipe_info->pipe_num] = csi_index;
			}
			pipe_info->pipe_num++;
		}
	}
	vin_info("deserial%d %s config link num is %d\n",
		deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_num);
	pipe_info->pipe_config_index = tmp;

	return RET_OK;
}

static void max96724_get_pipe_vc(deserial_info_t *deserial_if, pipe_info_t *pipe_info, uint8_t *pipe_arr)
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
			deserial_if->sensor_vc[i] = link_vc_arry[i][0];
			if (SENSOR_INFO(tmp_val)->config_index & BIT(B_DUAL_ROI)){
				link_vc_arry[i][1] = vc++;
			}
			else
				link_vc_arry[i][1] = -1;
			continue;
		}
		if (deserial_if->port_desp[tmp_val] != NULL) {
			link_vc_arry[i][0] = vc++;
			deserial_if->sensor_vc[i] = link_vc_arry[i][0];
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
		deserial_if->sensor_vc[i] = -1;
	}
	(void)memcpy(pipe_info->pipe_vc_arry, link_vc_arry, sizeof(link_vc_arry));
	return;
}

static int32_t max96724_get_pipe_info(deserial_info_t *deserial_if, deserial_pipe_info_t *epipe_info)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info;
	if ((deserial_if == NULL) || (epipe_info == NULL))
		return -1;
	(void)memset((void *)&pipe_info, 0, sizeof(pipe_info));
	ret = max96724_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;
	epipe_info->pipe_num = pipe_info.pipe_num;
	epipe_info->pipe_config_index = pipe_info.pipe_config_index;
	return RET_OK;
}

static int32_t max96724_one_shot_reset(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   RESET_ONESHOT_REG,
					   link_mask);
	return ret;
}

static int32_t max96724_gmsl_speed_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	int8_t gmsl_speed[LINK_MAX] = {-1, -1, -1, -1};
	uint16_t val = 0, gmsl_val = 0, gmsl_mask = 0;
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
			vin_dbg("deserial%d %s GMSL_MODE3 gmsl_val %d\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_val);
		} else if (gmsl_speed[i] == GMSL_MODE6) {
			gmsl_val |= GMSL_6GBPS <<  gmsl_reg_shift[i];
			gmsl_mask |= gmsl_reg_mask[i];
			vin_dbg("deserial%d %s GMSL_MODE6  gmsl_val %d\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_val);
		} else {
			vin_err("deserial%d %s don't support gmsl speed %dgbps\n",
				deserial_if->index, deserial_if->deserial_name, gmsl_speed[i]);
			return -1;
		}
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

static int32_t max96724_link_lock_check(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint16_t link_lock_reg[LINK_MAX] = {LINKA_LOCK_REG, LINKB_LOCK_REG, \
					    LINKC_LOCK_REG, LINKD_LOCK_REG};
	int32_t timeout;

	for (i = 0; i < LINK_MAX; i ++) {
		timeout = 0;
		if (link_mask & (1 << i)) {
			while (timeout <= LINK_LOCK_TIMEOUT) {     // if timeout 100ms, lock fail!
				ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, link_lock_reg[i]);
				if (ret < 0) {
					vin_err("deserial%d %s read link %d lock 0x%x fail\n",
						deserial_if->index, deserial_if->deserial_name, i, link_lock_reg[i]);
					return ret;
				}
				if (ret & LINK_LOCK_MASK) {
					break;
				}
				if (timeout + 20 > LINK_LOCK_TIMEOUT) {
					vin_warn("deserial%d %s link %d lock timeout %dms, lock reg 0x%x = 0x%x\n",
						deserial_if->index, deserial_if->deserial_name, i, timeout, link_lock_reg[i], ret);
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

static int32_t max96724_link_enable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, link_cfg, link_cfg_r;
	uint8_t val;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (max96724_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (link_mask > LINK_ALL) {
		vin_err("deserial%d %s the link_mask 0x%x more then max96724 link max 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, link_mask, LINK_ALL);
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
	usleep(50 * 1000);
	if(max96724_link_lock_check(deserial_if, link_mask) == 0) {
		return ret;
	}
	ret = max96724_one_shot_reset(deserial_if, link_mask);
	if(ret < 0) {
		vin_info("deserial%d %s one shot reset wrong\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	usleep(100 * 1000);
	ret = max96724_link_lock_check(deserial_if, link_mask);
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

static int32_t max96724_link_map(deserial_info_t *deserial_if, uint8_t *pipe_arr)
{
	int32_t ret = RET_OK;
	uint16_t tmp = 0x2222;
	uint8_t val;
	uint8_t i = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (pipe_arr == NULL) {
		vin_err("deserial%d %s vc_arr is NULL\n",
			deserial_if->index, deserial_if->deserial_name);
		return -1;
	}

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
	val = tmp >> 8;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
					   LINK_MAP_REG2, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n",
			    bus, slave_addr, LINK_MAP_REG2, val);
	}
	return ret;
}
static int32_t max96724_remote_control(deserial_info_t *deserial_if,
				uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint8_t val = 0xAA;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (max96724_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	val |= (~link_mask);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, REMTCH_REG, val);
	if (ret < 0)
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
			REMTCH_REG, val);
	return ret;
}

static int32_t max96724_trig_mode_config(deserial_info_t *deserial_if,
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
	reg_addr = max96724_mfp_index[trig_pin][deserial_link];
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

static int32_t max96724_diag_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gpio_index = 0;
	uint16_t reg_addr;

	reg_addr = MAX96724_REG1;
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val |= MAX96724_REG1_IIC_EN;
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
	reg_addr = max96724_mfp_index[gpio_index][deserial_link] + 1;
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

static int32_t max96724_mfp_cfg(deserial_info_t *deserial_if, uint8_t gpio_mode,
			 uint8_t gpio_id, uint8_t deserial_link)
{
	int32_t ret = RET_OK;

	if (max96724_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (gpio_mode & GPIO_TX_GMSL) {
		ret = max96724_trig_mode_config(deserial_if, deserial_link, gpio_id);
	} else if (gpio_mode & GPIO_RX_GMSL) {
		ret = max96724_diag_mode_config(deserial_if, deserial_link);
	} else {
		vin_err("deserial%d %s don't support mfp mode 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, gpio_mode);
		return -1;
	}
	return ret;
}

static int32_t max96724_phy_mode_sel_config(deserial_info_t *deserial_if, uint32_t mode)
{
	int32_t ret = RET_OK;
	uint32_t *pdata = NULL;
	uint32_t setting_size = 0;

	if (mode >= (sizeof(max96724_phy_mode_config) / sizeof(max96724_phy_mode_config[0]))) {
		vin_err("deserial%d %s phy mode %u not support\n",
			deserial_if->index, deserial_if->deserial_name, mode);
		return -RET_ERROR;
	}

	pdata = max96724_phy_mode_config[mode];
	setting_size = sizeof(max96724_phy_mode_config[mode]) / sizeof(uint32_t) / 2;
	ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s phy mode %u reg set fail\n",
			deserial_if->index, deserial_if->deserial_name, mode);
		return ret;
	}

	return ret;
}

static int32_t max96724_phy_lane_mode_cfg(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	uint8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint32_t phy_mode;
	uint32_t phy_type, phy_type2, phy_type_csi;
	uint32_t phy_lane, phy_lane_csi;
	uint32_t setting_size;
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
	vin_info("deserial%d %s %s %s%s %ulane\n", deserial_if->index, deserial_if->deserial_name,
		phy_mode_names[phy_mode], (phy_type) ? "cphy" : "dphy",
		(phy_mode >= 2) ? ((phy_type2) ? "+cphy" : "+dphy") : "",
		phy_lane);
	ret = max96724_phy_mode_sel_config(deserial_if, phy_mode);
	if (ret < 0)
		return ret;
	for (i = 0; i < CSI_NUM; i++) {
		reg = max96724_phy_lane_reg[i];
		val = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (ret < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return ret;
		}
		phy_lane_csi = (phy_lane < phy_mode_lanes[phy_mode][i]) ? phy_lane : phy_mode_lanes[phy_mode][i];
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
		pdata = max96724_cphy_timing_config;
		setting_size = sizeof(max96724_cphy_timing_config)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s cphy timing setting fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}
	}

	return ret;
}

static int32_t max96724_soft_rst_dpll_config(deserial_info_t *deserial_if, uint32_t num)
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

static int32_t max96724_phy_speed_cfg(deserial_info_t *deserial_if, uint32_t link_num)
{
	int32_t ret = RET_OK, i;
	uint8_t val;
	uint16_t reg;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint8_t phy_speed, phy_speed2, phy_speed_csi;
	uint32_t phy_mode;
	uint32_t phy_copy, phy_type, phy_type2, deskew;
	uint32_t phy_cp0_src, phy_cp0_dst, phy_cp1_src, phy_cp1_dst;
	uint32_t setting_size;

	phy_mode = DES_LANE_MODE_MODE(deserial_if->lane_mode);
	phy_type = DES_LANE_MODE_CPHY(deserial_if->lane_mode);
	phy_type2 = DES_LANE_MODE_CPHY2(deserial_if->lane_mode);
	phy_copy = DES_LANE_MODE_COPY(deserial_if->lane_mode);
	if (link_num == 1) {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 1200) / 100;
	} else {
		phy_speed = ((deserial_if->lane_speed) ? deserial_if->lane_speed : 2000) / 100;
	}
	/* auto speed2 add if cphy+dphy */
	phy_speed2 = ((phy_mode >= 2U) && (phy_type != phy_type2)) ?
		(((phy_speed + 5U) <= 25U) ? (phy_speed + 5U) : 25U) : 0;
	deskew = ((phy_speed2 > 15U) || ((phy_type == 0U) && (phy_speed > 15U))) ? 1U : 0U;
	vin_info("deserial%d %s %u link %u00Mbps%s%s\n", deserial_if->index, deserial_if->deserial_name,
			link_num, phy_speed, (deskew) ? " deskew" : "", (phy_copy) ? " copy" : "");
	/* phy deskew config */
	setting_size = sizeof(max96724_phy_deskew_config[deskew])/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, slave_addr, REG16_VAL8,
		setting_size, max96724_phy_deskew_config[deskew]);
	if (ret < 0) {
		vin_err("deserial%d %s phy deskew setting fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	/* phy speed config */
    	max96724_soft_rst_dpll_config(deserial_if, MAX96724_DPLL_HOLD);
	for (i = 0; i < CSI_NUM; i++) {
		reg = max96724_phy_speed_reg[i];
		val = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg);
		if (ret < 0) {
			vin_err("read %d@0x%x reg 0x%x fail\n", bus, slave_addr, reg);
			return ret;
		}
		phy_speed_csi = ((phy_speed2 == 0U) || (phy_mode < 2U) || ((phy_mode % 2U) == (i / 2))) ? phy_speed : phy_speed2;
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
	max96724_soft_rst_dpll_config(deserial_if, MAX96724_DPLL_REL);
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

static int32_t data_intf_init(deserial_info_t *deserial_if, pipe_info_t *pipe_info, uint8_t *intf_init)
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
		pdata = max96724_datatype_bpp_mux_init_setting[i];
		setting_size = sizeof(max96724_datatype_bpp_mux_init_setting[0]) / sizeof(uint32_t) / 3;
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

static int32_t max96724_pipe_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK, i;
	uint8_t val = 0, intf_init = 0;
	int32_t pipe_config_index, setting_size, setting_size_vc1 = 0;
	uint32_t pdata_pipe_init[PIPE_SETTING_SIZE];		//use for copy pipe_to_mipi_config, avoid original array modification by multi-thread
	uint32_t pdata_pipe_vc1_init[PIPE_VC1_SETTING_SIZE];
	uint32_t *pdata = NULL;
	uint32_t *pdata_vc1 = NULL;

	/* Link-pipe Map */
	pipe_config_index = pipe_info->pipe_config_index;
	ret = max96724_link_map(deserial_if, max96724_pipe_map[pipe_config_index]);
	if (ret < 0) {
		vin_err("deserial%d %s link map fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	max96724_get_pipe_vc(deserial_if, pipe_info, max96724_pipe_map[pipe_config_index]);
	/* Pipe-mipi config */
	for(i = 0; i < pipe_info->pipe_num; i++) {
		if (pipe_info->pipe_datatype[i] == EMODE_RAW12) {
			if (deserial_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96724_bpp12dbl_setting;
				setting_size = sizeof(max96724_bpp12dbl_setting)/sizeof(uint32_t)/2;
				ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s pipe max96724_bpp12dbl_setting fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
			}
			if(pipe_info->pipe_vc_arry[i][0] >= 0) {        // override vc0 to dst vc
				vin_dbg("deserial%d %s vc0 = %d, i = %d\n",
					deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_vc_arry[i][0], i);
				memcpy(&pdata_pipe_init, max96724_raw_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
				deserial_change_pipe_vc(pdata_pipe_init, (int32_t)PIPE_VC0_SETTING_IDX, (int32_t)pipe_info->pipe_vc_arry[i][0]);
				pdata = pdata_pipe_init;
				setting_size = sizeof(max96724_raw_pipe_to_mipi_config[i])/sizeof(uint32_t)/2;
			}
			if(pipe_info->pipe_vc_arry[i][1] > 0) {        // override vc1 to dst vc
				vin_dbg("deserial%d %s vc1 = %d, i = %d\n",
					deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_vc_arry[i][1], i);
				memcpy(&pdata_pipe_vc1_init, max96724_raw_pipe_vc1_to_mipi_config[i], sizeof(pdata_pipe_vc1_init));
				deserial_change_pipe_vc(pdata_pipe_vc1_init, (int32_t)PIPE_VC1_SETTING_IDX, (int32_t)pipe_info->pipe_vc_arry[i][1]);
				pdata_vc1 = pdata_pipe_vc1_init;
				setting_size_vc1 = sizeof(max96724_raw_pipe_vc1_to_mipi_config[i])/sizeof(uint32_t)/2;
			}
		} else if (pipe_info->pipe_datatype[i] == EMODE_YUV422) {
			setting_size = sizeof(max96724_yuv_pipe_to_mipi_config[i])/sizeof(uint32_t)/2;
			memcpy(&pdata_pipe_init, max96724_yuv_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
			pdata = pdata_pipe_init;
			ret = data_intf_init(deserial_if, pipe_info, &intf_init);
			if (ret < 0) {
				vin_err("deserial%d %s parse data intf fail\n",
					deserial_if->index, deserial_if->deserial_name);
			}
		} else if (pipe_info->pipe_datatype[i] == EMODE_RAW10) {
			if (deserial_if->opt_mode & EMODE_OPT_DBL_MODE) {
				pdata = max96724_bpp10dbl_setting;
				setting_size = sizeof(max96724_bpp10dbl_setting)/sizeof(uint32_t)/2;
				ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
						REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
					vin_err("deserial%d %s pipe max96724_bpp10dbl_setting fail\n",
						deserial_if->index, deserial_if->deserial_name);
					return ret;
				}
			}
			setting_size = sizeof(max96724_raw10_pipe_to_mipi_config[0])/sizeof(uint32_t)/2;
			memcpy(&pdata_pipe_init, max96724_raw10_pipe_to_mipi_config[i], sizeof(pdata_pipe_init));
			pdata = pdata_pipe_init;
		} else {
			vin_err("deserial%d %s Don't support datatype %d\n",
				deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_datatype[i]);
			return ret;
		}
		if (pipe_info->pipe_to_csi[i] == 1) {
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

		// setting_size = sizeof(max96724_raw_pipe_to_mipi_config[0])/sizeof(uint32_t)/2;
		ret = vin_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
				      REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			vin_err("deserial%d %s pipe to mipi config fail\n",
				deserial_if->index, deserial_if->deserial_name);
			return ret;
		}

		if(pipe_info->pipe_vc_arry[i][1] > 0) {
			if (pipe_info->pipe_to_csi[i] == 1) {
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
			// setting_size_vc1 = sizeof(max96724_raw_pipe_vc1_to_mipi_config[0])/sizeof(uint32_t)/2;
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
	/* Pipe enable */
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

static int32_t deserializer_stream_on(deserial_info_t *max96724_info, uint32_t port)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	uint32_t *stream_ctrl_data = NULL;
	uint32_t phy_type;

	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max96724_info->lane_mode);
	if ((max96724_info->deserial_attr & DES_ATTR_FORCEON_DISABLE) || (phy_type != 0)) {
		setting_size = sizeof(max96724_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max96724_stream_on_setting;
	} else {
		if (max96724_info->deserial_attr & DES_ATTR_MCU_INIT_ENABLE) {
			stream_ctrl_data = max96724_force_stream_off_on_setting;
			ret = camera_i2c_write_reg16_data8(max96724_info->bus_num, max96724_info->deserial_addr,
						stream_ctrl_data[0], stream_ctrl_data[1]);
			if (ret < 0)
				vin_err("deserial%d %s stream off fail in deserializer_stream_on\n",
					max96724_info->index, max96724_info->deserial_name);
			usleep(1 * 1000);
			ret = camera_i2c_write_reg16_data8(max96724_info->bus_num, max96724_info->deserial_addr,
						stream_ctrl_data[0], stream_ctrl_data[2]);
			if (ret < 0)
				vin_err("deserial%d %s stream off fail in deserializer_stream_on\n",
					max96724_info->index, max96724_info->deserial_name);
		}
		setting_size = sizeof(max96724_force_stream_on_setting) / sizeof(uint32_t) / 3;
		pdata = max96724_force_stream_on_setting;
		/* force only once */
		ret = hb_vin_i2c_read_reg16_data8(max96724_info->bus_num, max96724_info->deserial_addr, pdata[0]);
		if ((ret >= 0) && (ret & pdata[1]) == pdata[2])
			return RET_OK;
	}
	/* oneshot reset all pipeline, clear bad data before stream on */
	ret = max96724_one_shot_reset(max96724_info, LINK_ALL);
	if (ret < 0) {
		vin_err("deserial%d %s oneshot reset fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}
	ret = vin_i2c_bit_array_write8(max96724_info->bus_num, max96724_info->deserial_addr,
			      REG_WIDTH_16bit, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream on fail\n",
			max96724_info->index, max96724_info->deserial_name);
	return ret;
}

static int32_t deserializer_stream_off(deserial_info_t *max96724_info, uint32_t port)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}

	phy_type = DES_LANE_MODE_CPHY(max96724_info->lane_mode);
	if ((max96724_info->deserial_attr & DES_ATTR_FORCEON_DISABLE) || (phy_type != 0)) {
		setting_size = sizeof(max96724_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max96724_stream_off_setting;
	} else if (max96724_info->deserial_attr & DES_ATTR_FORCEOFF_ENABLE) {
		setting_size = sizeof(max96724_force_stream_off_setting) / sizeof(uint32_t) / 2;
		pdata = max96724_force_stream_off_setting;
	}
	ret = vin_write_array(max96724_info->bus_num, max96724_info->deserial_addr,
			      REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream off fail\n",
			max96724_info->index, max96724_info->deserial_name);
	return ret;
}

static int32_t max96724_tunnel_config(deserial_info_t *deserial_if, pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	int32_t pipe_config_index = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = (uint8_t)deserial_if->deserial_addr;

	pipe_config_index = pipe_info->pipe_config_index;
	max96724_get_pipe_vc(deserial_if, pipe_info, max96724_pipe_map[pipe_config_index]);


	pdata = max96724_tunnel_mode_config;
	setting_size = sizeof(max96724_tunnel_mode_config)/sizeof(uint32_t)/2;

	ret = vin_write_array(bus, slave_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s tunnel mode %d pipe setting fail\n",
			deserial_if->index, deserial_if->deserial_name, pipe_info->pipe_num);
		return ret;
	}

	return ret;
}

static int32_t  max96724_init(deserial_info_t *deserial_if)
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
	ret = max96724_get_deserial_link_info(deserial_if, &pipe_info);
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

	ret = max96724_reset(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s reset fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	ret = max96724_gmsl_speed_init(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s gmsl speed init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	pdata = max96724_base_setting;
	setting_size = sizeof(max96724_base_setting)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s init fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max96724_phy_lane_mode_cfg(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s phy lane_mode config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	ret = max96724_phy_speed_cfg(deserial_if, pipe_info.pipe_num);
	if (ret < 0) {
		vin_err("deserial%d %s phy speed config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		ret = max96724_tunnel_config(deserial_if, &pipe_info);
	} else {
		ret = max96724_pipe_config(deserial_if, &pipe_info);
	}
	if (ret < 0) {
		vin_err("deserial%d %s pipe config fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t deserializer_deinit(deserial_info_t *max96724_info)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t ret = RET_OK;

	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t write_i2c_config(int32_t f_bus, const rb_i2c_reg_t* f_config, uint32_t f_size)
{
	int32_t ret = RET_OK;

	for(uint32_t idx = 0; idx < f_size; idx++)
	{
		if (f_config[idx].access_type == I2C_WRITE_ACCESS)
		{
			if (f_config[idx].i2c_addr_width == I2C_ADDR_WIDTH_8)
			{
				ret = camera_i2c_write_reg8_data8(f_bus, f_config[idx].i2c_addr, (uint8_t)f_config[idx].regAddr, f_config[idx].regData);
			}
			else
			{
				ret = camera_i2c_write_reg16_data8(f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
			}

			if (ret < 0) {
				vin_err("write_i2c_config error - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x value:0x%.2x\n", idx,
					f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr, f_config[idx].regData);
				return ret;
			}
		}
		else if (f_config[idx].access_type == I2C_READ_ACCESS)
		{
			int32_t reg_data = 0;
			if (f_config[idx].i2c_addr_width == I2C_ADDR_WIDTH_8)
			{
				reg_data = camera_i2c_read_reg8_data8(f_bus, f_config[idx].i2c_addr, (uint8_t)f_config[idx].regAddr);
			}
			else
			{
				reg_data = camera_i2c_read_reg16_data8(f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr);
			}

			if (reg_data < 0) {
				vin_err("write_i2c_config read error - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x\n", idx,
					f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr);
				return reg_data;
			}
			else
			{
				vin_info("write_i2c_config read register - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x value:0x%.2x\n", idx,
				f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr, reg_data);
			}
		}

		if (f_config[idx].access_type != I2C_READ_ACCESS_MATCH)
		{
			if (f_config[idx].delay > 0) {
				camera_sys_usleep(f_config[idx].delay);
			}
		}

		if (f_config[idx].access_type == I2C_READ_ACCESS_MATCH)
		{
			int32_t reg_data = 0;
			uint32_t timeout = 0;
			const uint32_t max_timeout = f_config[idx].delay;
			do {
				if (f_config[idx].i2c_addr_width == I2C_ADDR_WIDTH_8) {
					reg_data = camera_i2c_read_reg8_data8(f_bus, f_config[idx].i2c_addr, (uint8_t)f_config[idx].regAddr);
				} else {
					reg_data = camera_i2c_read_reg16_data8(f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr);
				}
				if (reg_data < 0) {
					vin_err("write_i2c_config read error - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x\n", idx,
						f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr);
					return reg_data;
				}
				if ((reg_data & f_config[idx].regData) == f_config[idx].regData) {
					vin_info("write_i2c_config read match - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x value:0x%.2x\n", idx,
						f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr, reg_data);
					break;
				}
				camera_sys_usleep(1000); // sleep 1ms
				timeout += 1000;
			} while (timeout < max_timeout);
			if ((reg_data & f_config[idx].regData) != f_config[idx].regData) {
				vin_err("write_i2c_config read match timeout - idx:%d bus:%d, chip_addr:0x%.2x reg:0x%.4x expected:0x%.2x got:0x%.2x\n", idx,
					f_bus, f_config[idx].i2c_addr, f_config[idx].regAddr, f_config[idx].regData, reg_data & 0xFF);
				return -1;
			}
		}
	}

	return ret;
}

static int32_t deserializer_init_patch(deserial_info_t *max96724_info)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t bus_num = max96724_info->bus_num;

	// unfortunetly we cannot use any max_serial fucntions or max96724 fucntions here,
	// due to lack of GMSL1 support and hardcoded logic for GMSL2 links.
	// so we will just let the init of deserializer to be done, to configure SoC specific
	// pipe and d-phy. and here we will do all the link related work from scratch here.

	// technically we should set HIM mode, but it set by default due to HW design.

	const rb_i2c_reg_t deser_init_link0[] = {
		{ 0x0013, 0x40, I2C_ADDR_WIDTH_16, 0x27, 100000, I2C_WRITE_ACCESS}, // Reset all links (0x40), sleep 100ms.
		// Device reset need to replace with one shot reset once driver is structured correctly
		// { 0x0018, 0x0F, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS }, // one-shot reset all links

		{ 0x0010, 0x11, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // 3Gbps mode
		{ 0x0011, 0x11, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // 3Gbps mode

		//{ 0x0018, 0x0f, I2C_ADDR_WIDTH_16, 100000, I2C_WRITE_ACCESS }, // one shot reset all links
		//{ 0x0005, 0xe0, I2C_ADDR_WIDTH_16, 15000, I2C_WRITE_ACCESS },  // GMSL2 link lock reg???
		//{ 0x040B, 0x40, I2C_ADDR_WIDTH_16, 15000, I2C_WRITE_ACCESS },  // 0x8: Data types = 0x2A, 0x10-12, 0x31-37

		{ 0x0006, 0x01, I2C_ADDR_WIDTH_16, 0x27, 5000, I2C_WRITE_ACCESS }, // enable link A
		{ 0x0000, 0x82, I2C_ADDR_WIDTH_8,  0x40, 1000, I2C_WRITE_ACCESS }, // Link A serializer address map to 0x41
		{ 0x0009, 0x62, I2C_ADDR_WIDTH_8,  0x41, 1000, I2C_WRITE_ACCESS }, // Link A imager address map to 0x31
		{ 0x000A, 0x60, I2C_ADDR_WIDTH_8,  0x41, 1000, I2C_WRITE_ACCESS }, // Link A translate address 0x31 to 0x30
		{ 0x0004, 0x47, I2C_ADDR_WIDTH_8,  0x41, 1000, I2C_WRITE_ACCESS }, // Link A serializer enable configuration link

		{ 0x0006, 0x03, I2C_ADDR_WIDTH_16, 0x27, 5000, I2C_WRITE_ACCESS }, // enable link A, link B
		{ 0x0000, 0x84, I2C_ADDR_WIDTH_8,  0x40, 1000, I2C_WRITE_ACCESS }, // Link B serializer address map to 0x42
		{ 0x0009, 0x64, I2C_ADDR_WIDTH_8,  0x42, 1000, I2C_WRITE_ACCESS }, // Link B imager address map to 0x32
		{ 0x000A, 0x60, I2C_ADDR_WIDTH_8,  0x42, 1000, I2C_WRITE_ACCESS }, // Link B translate address 0x32 to 0x30
		{ 0x0004, 0x47, I2C_ADDR_WIDTH_8,  0x42, 1000, I2C_WRITE_ACCESS }, // Link B serializer enable configuration link

		{ 0x0006, 0x07, I2C_ADDR_WIDTH_16, 0x27, 5000, I2C_WRITE_ACCESS }, // enable link A, link B, link C
		{ 0x0000, 0x86, I2C_ADDR_WIDTH_8,  0x40, 1000, I2C_WRITE_ACCESS }, // Link C serializer address map to 0x43
		{ 0x0009, 0x66, I2C_ADDR_WIDTH_8,  0x43, 1000, I2C_WRITE_ACCESS }, // Link C imager address map to 0x33
		{ 0x000A, 0x60, I2C_ADDR_WIDTH_8,  0x43, 1000, I2C_WRITE_ACCESS }, // Link C translate address 0x33 to 0x30
		{ 0x0004, 0x47, I2C_ADDR_WIDTH_8,  0x43, 1000, I2C_WRITE_ACCESS }, // Link C serializer enable configuration link

		{ 0x0006, 0x0F, I2C_ADDR_WIDTH_16, 0x27, 5000, I2C_WRITE_ACCESS }, // enable link A, link B, link C, link D
		{ 0x0000, 0x88, I2C_ADDR_WIDTH_8,  0x40, 1000, I2C_WRITE_ACCESS }, // Link D serializer address map to 0x44
		{ 0x0009, 0x68, I2C_ADDR_WIDTH_8,  0x44, 1000, I2C_WRITE_ACCESS }, // Link D imager address map to 0x34
		{ 0x000A, 0x60, I2C_ADDR_WIDTH_8,  0x44, 1000, I2C_WRITE_ACCESS }, // Link D translate address 0x34 to 0x30
		{ 0x0004, 0x47, I2C_ADDR_WIDTH_8,  0x44, 1000, I2C_WRITE_ACCESS }, // Link D serializer enable configuration link

		//{ 0x0006, 0x0F, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS }, // enable all links

		// overriden later { 0x0418, 0x2f, I2C_ADDR_WIDTH_16, 0, I2C_WRITE_ACCESS }, // default, PHY1
		// overriden later { 0x041b, 0x2f, I2C_ADDR_WIDTH_16, 0, I2C_WRITE_ACCESS }, // default, PHY2

		// { 0x00F4, 0x1F }, // default, enable all pipes
		{ 0x040B, 0x80, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // soft_bpp_0=0x10, CSI_OUT_EN=0
		// { 0x0B0F, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DE_EN=0
		// { 0x0C0F, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DE_EN=0
		// { 0x0D0F, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DE_EN=0
		// { 0x0E0F, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DE_EN=0
		{ 0x041A, 0xF0, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // yuv_8_10_mux_mode=1 for all pipes

		{ 0x040C, 0x10, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // pipe 0 -> VC0 and pipe 1 -> VC1
		{ 0x040D, 0x32, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // pipe 2 -> VC2 and pipe 3 -> VC3
		{ 0x040E, 0x5E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // dt for pipe 0/1 set as YUV422
		{ 0x040F, 0x7E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // dt for pipe 1/2 set as YUV422
		{ 0x0410, 0x7A, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // dt for pipe 2/3 set as YUV422
		{ 0x0411, 0x90, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // BPP for pipe line 1/2 set as 1E(YUV422)
		{ 0x0412, 0x40, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // BPP for pipe line 2/3 set as 1E(YUV422)
		{ 0x0415, 0xE6, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // override bpp,vc,dt for pipe 0,1
		{ 0x0418, 0xE6, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // override bpp,vc,dt for pipe 2,3

		// { 0x08A0, 0x04, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // default, 2x4 mode
		// { 0x08A3, 0xE4, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // default, 2x4 mode
		// { 0x08A4, 0xE4, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // default, 2x4 mode

		// set up mipi
		// { 0x094A, 0xD0, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY1 4xlanes
		// { 0x098A, 0xD0, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY2 4xlanes

		{ 0x0943, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY1 Auto initial deskew off
		{ 0x0944, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY1 Periodic deskew off
		{ 0x0983, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY2 Auto initial deskew off
		{ 0x0984, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY2 Periodic deskew off

		{ 0x1D00, 0xF4, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // (config_soft_rst_n - PHY1): 0x0
		{ 0x1E00, 0xF4, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // (config_soft_rst_n - PHY2): 0x0
		{ 0x0418, 0xEA, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY1 set to 1000Mbps/lane
		{ 0x041B, 0x2A, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // PHY2 set to 1000Mbps/lane
		{ 0x1D00, 0xF5, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // (config_soft_rst_n - PHY1): 0x1
		{ 0x1E00, 0xF5, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // (config_soft_rst_n - PHY2): 0x1

		// { 0x00f0, 0x62, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },
		// { 0x00f1, 0xea, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },

		// { 0x0913, 0x12, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },
		// { 0x0914, 0x12, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },
		// { 0x00f4, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },

		// --- MIPI Lane Polarity & Copy ---
		{ 0x08a5, 0x08, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },  // Invert the polarity on Data line 0
		{ 0x08A9, 0xC8, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },  // PHY Copy 0: Copy from PHY1 to PHY2

		// Pipe 0 routing
		{ 0x090B, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable 3 mappings
		{ 0x092D, 0x15, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // map to destination controller 1
		{ 0x090D, 0x1E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt (1E) and vc(0)
		{ 0x090E, 0x1E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(1E) and vc(0)
		{ 0x090F, 0x00, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(00,frame start) and vc(0)
		{ 0x0910, 0x00, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(00,frame start) and vc(0)
		{ 0x0911, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(01,frame end) and vc(0)
		{ 0x0912, 0x01, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(01,frame end) and vc(0)

		// Pipe 1 routing
		{ 0x094B, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable 3 mappings
		{ 0x096D, 0x15, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },	// map to destination controller 1
		{ 0x094D, 0x5E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt (1E) and vc(1)
		{ 0x094E, 0x5E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(1E) and vc(1)
		{ 0x094F, 0x40, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(00,frame start) and vc(1)
		{ 0x0950, 0x40, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(00,frame start) and vc(1)
		{ 0x0951, 0x41, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(01,frame end) and vc(1)
		{ 0x0952, 0x41, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(01,frame end) and vc(1)

		// Pipe 2 routing
		{ 0x098B, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable 3 mappings
		{ 0x09AD, 0x15, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // map to destination controller 1
		{ 0x098D, 0x9E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt (1E) and vc(2)
		{ 0x098E, 0x9E, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(1E) and vc(2)
		{ 0x098F, 0x80, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(00,frame start) and vc(2)
		{ 0x0990, 0x80, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(00,frame start) and vc(2)
		{ 0x0991, 0x81, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(01,frame end) and vc(2)
		{ 0x0992, 0x81, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(01,frame end) and vc(2)

		// Pipe 3 routing
		{ 0x09CB, 0x07, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable 3 mappings
		{ 0x09ED, 0x15, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // map to destination controller 1
		{ 0x09CD, 0xDE, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt (1E) and vc(3)
		{ 0x09CE, 0xDE, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(1E) and vc(3)
		{ 0x09CF, 0xC0, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(00,frame start) and vc(3)
		{ 0x09D0, 0xC0, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(00,frame start) and vc(3)
		{ 0x09D1, 0xC1, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // source dt(01,frame end) and vc(3)
		{ 0x09D2, 0xC1, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // destination dt(01,frame end) and vc(3)

		{ 0x0B07, 0x84, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DBL, HVEN
		{ 0x0C07, 0x84, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DBL, HVEN
		{ 0x0D07, 0x84, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DBL, HVEN
		{ 0x0E07, 0x84, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DBL, HVEN

		{ 0x0B96, 0x1B, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DATATYPE=0x03, CONV_GMSL1_EN=1
		{ 0x0C96, 0x1B, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DATATYPE=0x03, CONV_GMSL1_EN=1
		{ 0x0D96, 0x1B, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DATATYPE=0x03, CONV_GMSL1_EN=1
		{ 0x0E96, 0x1B, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // DATATYPE=0x03, CONV_GMSL1_EN=1

		{ 0x04A2, 0x00, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // Turn off auto master link selection
		{ 0x04AF, 0xCF, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // use 25MHz XTAL; AUTO_FS_LINKS = 0, FS_USE_XTAL = 1, FS_LINK_x[3:0] = 1, GMSL1

		// Set FSYNC period to 25M/25 clock cycles. PCLK = 25MHz. Sync freq = 25Hz
		{ 0x04A7, 0x0F, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },
		{ 0x04A6, 0x42, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },
		{ 0x04A5, 0x40, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },

		{ 0x04A0, 0x04, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // FSYNC_MODE=on, use gpio, EN_VS_GEN=1
		{ 0x040B, 0x82, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS },	// soft_bpp_0 = 0x08, CSI_OUT_EN = 1

		{ 0x0004, 0x83, I2C_ADDR_WIDTH_8,  0x41, 5000, I2C_WRITE_ACCESS },
		{ 0x0004, 0x83, I2C_ADDR_WIDTH_8,  0x42, 5000, I2C_WRITE_ACCESS },
		{ 0x0004, 0x83, I2C_ADDR_WIDTH_8,  0x43, 5000, I2C_WRITE_ACCESS },
		{ 0x0004, 0x83, I2C_ADDR_WIDTH_8,  0x44, 5000, I2C_WRITE_ACCESS },
		{ 0x0018, 0x0F, I2C_ADDR_WIDTH_16, 0x27, 0,    I2C_WRITE_ACCESS },   // one-shot reset all links

		{ 0xBCB, 0x01, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS },
		{ 0xCCB, 0x01, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS },
		{ 0xDCB, 0x01, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS },
		{ 0xECB, 0x01, I2C_ADDR_WIDTH_16, 0x27, 50000, I2C_WRITE_ACCESS },

		{ 0x0B08, 0x31, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable FSync transmit on gpi_0
		{ 0x0C08, 0x31, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable FSync transmit on gpi_0
		{ 0x0D08, 0x31, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable FSync transmit on gpi_0
		{ 0x0E08, 0x31, I2C_ADDR_WIDTH_16, 0x27, 0, I2C_WRITE_ACCESS }, // enable FSync transmit on gpi_0
	};
	ret = write_i2c_config(bus_num, deser_init_link0, REG_ARR_SIZE(deser_init_link0));
	if (ret < 0) {
		vin_err("write deser_init_link0 error\n");
		return ret;
	}

	// TODO: poll the status of VID_LOCK on register address 0x108, 0x11A, 0x12C, 0x13E during run time

	return ret;
}

static int32_t deserializer_init(deserial_info_t *max96724_info)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;
	sensor_info_t *sensor_info = NULL;
	uint32_t entry_num = 0;

	if (max96724_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}
	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max96724_info, &sensor_info) == 1u) {
		entry_num = sensor_info->entry_num;
	} else {
		return RET_OK;
	}
	vin_info("deserial%d %s init begin\n",
		max96724_info->index, max96724_info->deserial_name);
	req = hb_vin_mipi_pre_request((uint32_t)entry_num, 0, 0);
	if (req == 0) {
		ret = max96724_init(max96724_info);
		(void)hb_vin_mipi_pre_result((uint32_t)entry_num, 0, (uint32_t)ret);		/* PRQA S 2897 */
		if(ret < 0) {
			vin_err("deserial%d %s max96724_init fail\n",
				max96724_info->index, max96724_info->deserial_name);
			return ret;
		}
	}

	// swap data lane
	setting_size = sizeof(max96724_swap_data_lane) / sizeof(uint32_t) / 2;
	ret = vin_write_array(max96724_info->bus_num, max96724_info->deserial_addr,
			      REG16_VAL8, setting_size, max96724_swap_data_lane);
	if(ret < 0){
		vin_err("max96724 swap data lane fail!!!\n");
	}

	// change to gmsl2
	setting_size = sizeof(max96724_change_to_gmsl_mode2) / sizeof(uint32_t) / 2;
	ret = vin_write_array(max96724_info->bus_num, max96724_info->deserial_addr,
			      REG16_VAL8, setting_size, max96724_change_to_gmsl_mode2);
	if(ret < 0){
		vin_err("max96724 change to gmsl2 fail!!!\n");
	}

	ret = deserializer_init_patch(max96724_info);
	if (ret < 0) {
		vin_err("deserial%d %s init patch fail\n",
			max96724_info->index, max96724_info->deserial_name);
	}
	return ret;
}

static int32_t deserializer_start_physical(const deserial_info_t *max96724_info)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t ret = RET_OK;

	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_reset(const deserial_info_t *max96724_info)
{
	if (DES_ATTR_GMSL1_ENABLE == (max96724_info->deserial_attr & DES_ATTR_GMSL1_ENABLE))
		return RET_OK;
	int32_t ret = RET_OK;
	uint32_t gpio;

	if(max96724_info->power_mode == 1u) {
		for(gpio = 0; gpio < max96724_info->gpio_num; gpio++) {
			if(max96724_info->gpio_pin[gpio] >=0) {
				ret = vin_power_ctrl((uint32_t)max96724_info->gpio_pin[gpio],
						      max96724_info->gpio_level[gpio]);
			}
		}
		(void)usleep(DES_RESET_DELAY);
		for(gpio = 0; gpio < max96724_info->gpio_num; gpio++) {
			if(max96724_info->gpio_pin[gpio] >= 0) {
				ret =(int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)max96724_info->gpio_pin[gpio],
							1-max96724_info->gpio_level[gpio]));
				if(ret < 0) {
					vin_err("deserial%d %s vin_power_ctrl fail\n",
						max96724_info->index, max96724_info->deserial_name);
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

static void sub_node_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = get_enrty_num_of_sen(max96724_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			link = (sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96724_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max96724_info->index, max96724_info->deserial_name,
					sub_node.reg_addr, i, m_port_mask);
				continue;
			}
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96724_info->index, max96724_info->deserial_name,
					sub_node.reg_addr, i);
				continue;
			}
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = max96724_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = max96724_info->deserial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			sub_reg_node->fault_clear = sub_node.fault_clear;
			sub_reg_node->cb_data = sub_node.cb_data;
			sub_reg_node->test_fault_inject = sub_node.test_fault_inject;
			if (sub_node.subtype == MAX96724_UNLOCK) {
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

static void node_init(deserial_info_t *max96724_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node;
	entry_num = get_enrty_num_of_sen(max96724_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			link = (node.subevent_id) ? (node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(max96724_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					max96724_info->index, max96724_info->deserial_name,
					node.reg_addr, i, m_port_mask);
				continue;
			}
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					max96724_info->index, max96724_info->deserial_name,
					node.reg_addr, i);
				continue;
			}
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = max96724_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = max96724_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == DES_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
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
				reg = DEC_ERR_CNT_A_96724REG;
				break;
			case 1:
				reg = DEC_ERR_CNT_B_96724REG;
				break;
			case 2:
				reg = DEC_ERR_CNT_C_96724REG;
				break;
			case 3:
				reg = DEC_ERR_CNT_D_96724REG;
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

static void decode_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3, linka
	sub_node_info.reg_addr = 0x26;  // dec
	sub_node_info.subid = MAX96724_DEC_ERR;
	sub_node_info.subtype = DES_DEC_ERR_FLAG;
	sub_node_info.fault_clear = decode_fault_clear;
	sub_node_info.cb_data = (void*)max96724_info;
	sub_node_info.test_fault_inject = test_decode_fault_inject;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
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
				reg = IDLE_ERR_CNT_A_96724REG;
				break;
			case 1:
				reg = IDLE_ERR_CNT_B_96724REG;
				break;
			case 2:
				reg = IDLE_ERR_CNT_C_96724REG;
				break;
			case 3:
				reg = IDLE_ERR_CNT_D_96724REG;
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

static void idle_word_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3, linka
	sub_node_info.reg_addr = 0x2c;  // idle
	sub_node_info.subid = MAX96724_IDLE_ERR;
	sub_node_info.subtype = DES_IDLE_ERR_FLAG;
	sub_node_info.fault_clear = idle_fault_clear;
	sub_node_info.cb_data = (void*)max96724_info;
	sub_node_info.test_fault_inject = test_idle_fault_inject;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

static int32_t lcrc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev;
	int32_t clear_reg[] = {	LCRC_ERR_CNT_0_96724REG,
							LCRC_ERR_CNT_1_96724REG,
							LCRC_ERR_CNT_2_96724REG,
							LCRC_ERR_CNT_3_96724REG,
							LCRC_ERR_CNT_4_96724REG,
							LCRC_ERR_CNT_5_96724REG,
							LCRC_ERR_CNT_6_96724REG,
							LCRC_ERR_CNT_7_96724REG };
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
			case 5:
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

static void video_line_crc_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3
	sub_node_info.reg_addr = 0x2a;  // lcrc
	sub_node_info.subid = MAX96724_LCRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_LCRC_ERR;
	sub_node_info.fault_clear = lcrc_fault_clear;
	sub_node_info.cb_data = (void*)max96724_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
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
				reg = MAX_RT_ERR_CNT_A_96724REG;
				break;
			case 1:
				reg = MAX_RT_ERR_CNT_B_96724REG;
				break;
			case 2:
				reg = MAX_RT_ERR_CNT_C_96724REG;
				break;
			case 3:
				reg = MAX_RT_ERR_CNT_D_96724REG;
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
				reg1 = MAX96724_GMSLA_ERRG_EN;
				reg2 = MAX96724_GMSLA_ERRG_CGF;
				reg3 = MAX96724_MAX_RT_LIMIT0;
				break;
			case 1:
				reg1 = MAX96724_GMSLB_ERRG_EN;
				reg2 = MAX96724_GMSLB_ERRG_CGF;
				reg3 = MAX96724_MAX_RT_LIMIT1;
				break;
			case 2:
				reg1 = MAX96724_GMSLC_ERRG_EN;
				reg2 = MAX96724_GMSLC_ERRG_CGF;
				reg3 = MAX96724_MAX_RT_LIMIT2;
			break;
			case 3:
				reg1 = MAX96724_GMSLD_ERRG_EN;
				reg2 = MAX96724_GMSLD_ERRG_CGF;
				reg3 = MAX96724_MAX_RT_LIMIT3;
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

static void arq_max_rtra_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3
	sub_node_info.reg_addr = 0x2e;  // MAX_RT
	sub_node_info.subid = MAX96724_MAX_RT;
	sub_node_info.subtype = DES_MAX_RT_FLAG_0;
	sub_node_info.fault_clear = max_rtra_fault_clear;
	sub_node_info.test_fault_inject = test_max_rtra_fault_inject;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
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
				reg = VID_PXL_CRC_CNT_AZ_96724REG;
				break;
			case 1:
				reg = VID_PXL_CRC_CNT_BZ_96724REG;
				break;
			case 2:
				reg = VID_PXL_CRC_CNT_CZ_96724REG;
				break;
			case 3:
				reg = VID_PXL_CRC_CNT_DZ_96724REG;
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

static void vid_pxl_crc_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 15;  // bit0~3
	sub_node_info.reg_addr = 0x45;  // VID_PXL
	sub_node_info.subid = MAX96724_VID_PXL_CRC;
	sub_node_info.subtype = DES_VID_PXL_CRC_ERR_0;
	sub_node_info.fault_clear = vid_pxl_crc_fault_clear;
	sub_node_info.cb_data = (void*)max96724_info;
	sub_node_info.test_fault_inject = test_vid_pxl_crc_fault_inject;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

static void linka_lock_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linka
	sub_node_info.reg_addr = 0x1a;  // link lock
	sub_node_info.subid = MAX96724_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 1;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

static void linkb_lock_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkb
	sub_node_info.reg_addr = 0x0a;  // link lock
	sub_node_info.subid = MAX96724_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 2;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

static void linkc_lock_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkc
	sub_node_info.reg_addr = 0x0b;  // link lock
	sub_node_info.subid = MAX96724_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 3;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

static void linkd_lock_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkd
	sub_node_info.reg_addr = 0x0c;  // link lock
	sub_node_info.subid = MAX96724_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 4;
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

int32_t test_line_memory_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	uint8_t i, num;
	int32_t bus, dev;
	uint16_t value1;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;
	int32_t dpll_reg[] = {	MAX96724_PYH0_DPLL,
							MAX96724_PYH1_DPLL,
							MAX96724_PYH2_DPLL,
							MAX96724_PYH3_DPLL};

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

static void line_memory_diag_init(deserial_info_t *max96724_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_index = 0;
	uint32_t pipe_config_index;
	int32_t ret = max96724_get_deserial_link_info(max96724_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return;
	}
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			for (pipe_index = 0; pipe_index < LINK_MAX; pipe_index++) {
				if (i == max96724_pipe_map[pipe_config_index][pipe_index]) {
					break;
				}
			}

			if (pipe_index < LINK_MAX) {
				node_info.mask = 1 << pipe_index;
			} else {
				vin_err("deserial%d %s link-%d get pipe index fail\n",
						max96724_info->index, max96724_info->deserial_name, i);
				return;
			}
			node_info.reg_addr = 0x40a;
			node_info.subid = MAX96724_LMO_ERR;
			node_info.subtype = DES_LMO_ERR;
			node_info.subevent_id = i + 1;
			node_info.test_fault_inject = test_line_memory_fault_inject;
			node_init(max96724_info, node_info);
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


static void video_lock_diag_init(deserial_info_t *max96724_info)
{
	node_info_t node_info;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_config_index;
	uint32_t pipe_index = 0;
	uint32_t vid_lock_regs[4] = {0x108, 0x11a, 0x12c, 0x13e};
	(void)memset((void*)&node_info, 0, sizeof(node_info_t));
	int32_t ret = max96724_get_deserial_link_info(max96724_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return;
	}

	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			node_info.mask = 0x40;  // bit6, vid_lock
			for (pipe_index = 0; pipe_index < LINK_MAX; pipe_index++) {
				if (i == max96724_pipe_map[pipe_config_index][pipe_index]) {
					break;
				}
			}
			if (pipe_index < LINK_MAX) {
				node_info.reg_addr = vid_lock_regs[pipe_index];
			} else {
				vin_err("deserial%d %s link-%d get pipe index fail\n",
						max96724_info->index, max96724_info->deserial_name, i);
				return;
			}
			node_info.subid = MAX96724_VID_LOCK;
			node_info.subtype = DES_VID_LOCK;
			node_info.subevent_id = i + 1;
			node_info.cb_data = (void*)max96724_info;
			node_info.test_fault_inject = test_video_lock_inject;
			node_init(max96724_info, node_info);
		}
	}
}

static int32_t tun_crc_fault_clear(struct diag_node_info_s * node)
{
	uint8_t i, j, num;
	int32_t bus, dev, reg;
	bus = node->diag_info.t.reg.reg_bus;
	dev = node->diag_info.t.reg.reg_dev;

	vin_i2c_read_retry(bus, dev, REG16_VAL8, MAX96724_MIPITX1_STATUS);

	return 0;
}

static void video_tun_crc_diag_init(deserial_info_t *max96724_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 0x20;  // bit5
	sub_node_info.reg_addr = 0x8b1;  // tun crc
	sub_node_info.subid = MAX96724_TUN_CRC_ERR;
	sub_node_info.subevent_id = LINK_ALL_FLAG;
	sub_node_info.subtype = DES_VID_PXL_CRC_ERR_0;
	sub_node_info.fault_clear = tun_crc_fault_clear;
	sub_node_info.cb_data = (void*)max96724_info;
	sub_node_info.test_fault_inject = test_lcrc_fault_inject;	//inject fault use serial inject, same as lcrc
	if (parent_node == NULL) {
		node_init(max96724_info, sub_node_info);
	} else {
		sub_node_init(max96724_info, parent_node, sub_node_info);
	}
}

int32_t max96724_diag_enable(deserial_info_t *max96724_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;

	if (max96724_info == NULL) {
		vin_err("no deserial here error\n");
		return -1;
	}

	bus = max96724_info->bus_num;
	deserial_addr = max96724_info->deserial_addr;
	pdata = max96724_diag_cfg;
	setting_size = sizeof(max96724_diag_cfg)/sizeof(uint32_t)/2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s init fail\n",
			max96724_info->index, max96724_info->deserial_name);

	if (max96724_info->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		pdata = max96724_tunnel_diag_cfg;
		setting_size = sizeof(max96724_tunnel_diag_cfg)/sizeof(uint32_t)/2;
		ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
		if (ret < 0)
			vin_err("deserial tunnel diag init fail!\n");
	}

	return ret;
}

#ifdef CAMERA_FRAMEWORK_HBN
#include "poc_diag.h"
#endif
static int32_t deserializer_diag_nodes_init(deserial_info_t *max96724_info)
{
	int32_t entry_num;
	int32_t ret = RET_OK;
	int32_t val = 0;
	int32_t gpio_index = -1;
	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("deserial%d %s diag init\n",
		max96724_info->index, max96724_info->deserial_name);
	if (max96724_addr_check(max96724_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			max96724_info->index, max96724_info->deserial_name, max96724_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(max96724_info, &sensor_info) != 1u)
		return RET_OK;
	ret = max96724_diag_enable(max96724_info);
	if(ret < 0) {
		vin_err("deserial%d %s diag init fail\n",
			max96724_info->index, max96724_info->deserial_name);
		return ret;
	}

	if (ERRB_PIN(max96724_info) == LOCK_PIN(max96724_info)) {
		val = hb_vin_i2c_read_reg16_data8(max96724_info->bus_num, max96724_info->deserial_addr, 0x5);
		val |= BIT(4);
		ret = hb_vin_i2c_write_reg16_data8(max96724_info->bus_num, max96724_info->deserial_addr, 0x5, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x\n", max96724_info->bus_num,  max96724_info->deserial_addr,
				0x5, val);
			return ret;
		}
	}
	/****************************reg poll*************************/
	line_memory_diag_init(max96724_info);
	video_lock_diag_init(max96724_info);

	/****************************errb*************************/
	gpio_index = ERRB_PIN(max96724_info);
	entry_num = get_enrty_num_of_sen(max96724_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_ERRB, MAX96724_ERRB);
			parent_node->port_mask = vin_port_mask_of_des(max96724_info, LINK_MASK_ALL);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("deserial%d %s errb pin %d, gpio_type %d, gpio_active %d\n",
				max96724_info->index, max96724_info->deserial_name,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}

	idle_word_diag_init(max96724_info, parent_node);
	video_line_crc_diag_init(max96724_info, parent_node);
	arq_max_rtra_diag_init(max96724_info, parent_node);
	vid_pxl_crc_diag_init(max96724_info, parent_node);
	decode_diag_init(max96724_info, parent_node);
	if (max96724_info->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
		video_tun_crc_diag_init(max96724_info, parent_node);
	}

	/****************************link lock*************************/
	gpio_index = LOCK_PIN(max96724_info);
	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			parent_node1->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_UNLOCK, MAX96724_LOCK);
			parent_node1->port_mask = vin_port_mask_of_des(max96724_info, LINK_MASK_ALL);
			parent_node1->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node1);
			vin_dbg("deserial%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				max96724_info->index, max96724_info->deserial_name,
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	linka_lock_diag_init(max96724_info, parent_node1);
	linkb_lock_diag_init(max96724_info, parent_node1);
	linkc_lock_diag_init(max96724_info, parent_node1);
	linkd_lock_diag_init(max96724_info, parent_node1);

#ifdef CAMERA_FRAMEWORK_HBN
	if (max96724_info->poc_info == NULL)
		max_poc_diag_init(max96724_info);
#endif
	vin_info("deserial%d %s diag init end\n",
		max96724_info->index, max96724_info->deserial_name);
	return ret;
}
#endif

DESERIAL_MAX_MODULE(max96724, max96724_link_enable, max96724_remote_control, max96724_mfp_cfg, max96724_get_pipe_info);
deserial_module_t max96724 = {
	.module = DESERIAL_MNAME(max96724),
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

