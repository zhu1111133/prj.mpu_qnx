/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2019 Horizon Robotics.
 * All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt) "[rlc91206]:[%s][%d]" fmt, __func__, __LINE__

#include <string.h>
#include "../../inc/hb_vin.h"
#include "../hb_cam_utility.h"
#include "../hb_i2c.h"
#include "./rlc91206_setting.h"
#include "./max_common.h"
#include "./rlc_common.h"

#define INIT_STATE 1
#define DEINIT_STATE 2
#define DES_RESET_DELAY 2000
#define LINK_MAX 4
#define VC_MAX 2
#define SETTING_SIZE 128
#define PIPE_VC0_SETTING_IDX 7
#define PIPE_VC1_SETTING_IDX 9
#define LINK_MASK_A 0x1
#define LINK_MASK_B 0x2
#define LINK_MASK_C 0x4
#define LINK_MASK_D 0x8
#define LINK_MASK_ALL 0xF
#define SENSOR_INFO(i) ((sensor_info_t *)(deserial_if->sensor_info[(i)]))
#define MAX_BIT_NUM 8
#define LINK_ALL_FLAG 0x0f
#define INVALID_DESERIAL_ADDR 0xff

typedef struct pipe_info_s
{
	uint32_t pipe_num;
	uint32_t pipe_config_index;
	uint32_t pipe_datatype[DES_LINK_NUM_MAX];
	uint32_t pipe_to_csi[DES_LINK_NUM_MAX];
	int32_t pipe_vc_arry[LINK_MAX][VC_MAX];
} pipe_info_t;

static inline int32_t rlc91206_addr_check(uint32_t deserial_addr)
{
	return ((deserial_addr == INVALID_DESERIAL_ADDR) ? -1 : 0);
}

int32_t rlc91206_reset(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
									   RESET_REG, RESET_VAL);
	if (ret < 0)
	{
		vin_err("write %d@0x%x reg 0x%x val 0x%x\n", bus, slave_addr,
				RESET_REG, RESET_VAL);
		return ret;
	}
	usleep(100 * 1000);
	return 0;
}

static uint32_t rlc91206_get_deserial_link_info(deserial_info_t *deserial_if,
												pipe_info_t *pipe_info)
{
	int32_t ret = RET_OK;
	int32_t i;
	uint32_t tmp = 0;
	uint32_t csi_index = 0;

	for (i = 0; i < LINK_MAX; i++)
	{
		if (deserial_if->sensor_info[i] != NULL)
		{
			tmp |= (1 << SENSOR_INFO(i)->deserial_port);
			ret = vin_sensor_emode_parse(SENSOR_INFO(i), 'D');
			if (ret < 0)
			{
				vin_err("sensor%d %s datatype parse fail\n",
						SENSOR_INFO(i)->port, SENSOR_INFO(i)->sensor_name);
				return ret;
			}
			pipe_info->pipe_datatype[pipe_info->pipe_num] = ret;
			csi_index = deserial_if->deserial_csi[SENSOR_INFO(i)->deserial_port];
			if (csi_index > CSI_NUM)
			{
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
						deserial_if->index, deserial_if->deserial_name);
				return -1;
			}
			else
			{
				pipe_info->pipe_to_csi[pipe_info->pipe_num] = csi_index;
			}
			pipe_info->pipe_num++;
		}
		else if (deserial_if->port_desp[i] != NULL)
		{
			if (strlen(deserial_if->port_desp[i]) == 0)
				continue;
			tmp |= (1 << i);
			ret = vin_string_parse(deserial_if->port_desp[i], 'D');
			if (ret < 0)
			{
				vin_err("deserial%d %s port_desp[%d] %s datatype parse fail\n",
						deserial_if->index, deserial_if->deserial_name, i, deserial_if->port_desp[i]);
				return ret;
			}
			pipe_info->pipe_datatype[pipe_info->pipe_num] = ret;
			csi_index = deserial_if->deserial_csi[i];
			if (csi_index > CSI_NUM)
			{
				vin_err("deserial%d %s deserial_csi value only support 0 or 1\n",
						deserial_if->index, deserial_if->deserial_name);
				return -1;
			}
			else
			{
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

static int32_t rlc91206_get_pipe_info(deserial_info_t *deserial_if, deserial_pipe_info_t *epipe_info)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info;
	if ((deserial_if == NULL) || (epipe_info == NULL))
		return -1;
	(void)memset((void *)&pipe_info, 0, sizeof(pipe_info));
	ret = rlc91206_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
		return ret;
	epipe_info->pipe_num = pipe_info.pipe_num;
	epipe_info->pipe_config_index = pipe_info.pipe_config_index;
	return RET_OK;
}

static int32_t rlc91206_link_lock_check(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint16_t link_lock_reg[LINK_MAX] = {LINKAB_LOCK_REG, LINKAB_LOCK_REG,
										LINKCD_LOCK_REG, LINKCD_LOCK_REG};

	uint16_t link_lock_mask[LINK_MAX] = {LINKA_LOCK_MASK, LINKB_LOCK_MASK,
										 LINKC_LOCK_MASK, LINKD_LOCK_MASK};
	int32_t timeout;

	for (i = 0; i < LINK_MAX; i++)
	{
		timeout = 0;
		if (link_mask & (1 << i))
		{
			while (timeout <= LINK_LOCK_TIMEOUT)
			{ // if timeout 100ms, lock fail!
				ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, link_lock_reg[i]);
				if (ret < 0)
				{
					vin_err("deserial%d %s read link %d lock 0x%x fail\n",
							deserial_if->index, deserial_if->deserial_name, i, link_lock_reg[i]);
					return ret;
				}
				if (ret & link_lock_mask[i])
				{ // link judge
					break;
				}
				if (timeout + 20 > LINK_LOCK_TIMEOUT)
				{
					vin_warn("deserial%d %s link %d lock timeout %dms, lock reg 0x%x = 0x%x\n",
							 deserial_if->index, deserial_if->deserial_name, i, timeout, link_lock_reg[i], ret);
					return -1;
				}
				usleep(20 * 1000);
				timeout += 20;
			}
		}
	}
	vin_info("deserial%d %s link 0x%x locked, lock time is %dms\n",
			 deserial_if->index, deserial_if->deserial_name, link_mask, timeout);
	return RET_OK;
}

int32_t rlc91206_link_enable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK, link_cfg, link_cfg_r;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (rlc91206_addr_check(deserial_if->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}

	if (link_mask > LINK_ALL)
	{
		vin_err("deserial%d the link_mask 0x%x more then rlc91206 link max 0x%x\n",
				deserial_if->index, link_mask, LINK_ALL);
		return -1;
	}

#if 0
	link_cfg = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG); // current link |link
	if (ret < 0)
	{
		vin_err("read %d@0x%x reg 0x%x fail\n", bus,
				slave_addr, LINK_REG);
		return -1;
	}

	val = ret;
	val |= link_mask;
	vin_info("deserial%d %s link reg 0x%x = 0x%x mask 0x%x val = 0x%x\n",
			 deserial_if->index, deserial_if->deserial_name, LINK_REG, ret, link_mask, val);

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, val); // switch link 1,2,4,8;01,03;07;0f
	if (ret < 0)
	{
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr, LINK_REG, val);
		return ret;
	}
#else
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, link_mask); // switch link 1,2,4,8;01,02;04;08
	if (ret < 0)
	{
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr, LINK_REG, val);
		return ret;
	}
#endif

	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, UPDATE_I2C_CONFIG, UPDATE_I2C_CONFIG_VAL); // switch link
	if (ret < 0)
	{
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr, LINK_REG, val);
		return ret;
	}

	usleep(50 * 1000);
	if (rlc91206_link_lock_check(deserial_if, link_mask) == 0)
	{
		return ret;
	}

	// UNUSED
	// ret = rlc91206_one_shot_reset(deserial_if, link_mask);
	if (ret < 0)
	{
		vin_err("deserial%d %s one shot reset fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	usleep(100 * 1000);
	ret = rlc91206_link_lock_check(deserial_if, link_mask);
	if (ret < 0)
	{
		link_cfg_r = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
		if (link_cfg_r >= 0)
		{
			if (link_cfg_r == val)
			{
				vin_info("deserial%d %s link not lock, restore reg 0x%x mask 0x%x val = 0x%x\n",
						 deserial_if->index, deserial_if->deserial_name, LINK_REG, link_mask, link_cfg);
			}
			else
			{
				vin_warn("deserial%d %s link not lock 0x%x changed, restore reg 0x%x mask 0x%x val = 0x%x\n",
						 deserial_if->index, deserial_if->deserial_name, link_cfg, LINK_REG, link_mask, link_cfg_r & (~link_mask));
				link_cfg = link_cfg_r & (~link_mask);
			}
			(void)hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, link_cfg);
		}
		else
		{
			vin_err("deserial%d %s link not lock read failed, restore reg 0x%x mask 0x%x val = 0x%x ignore\n",
					deserial_if->index, deserial_if->deserial_name, LINK_REG, link_mask, link_cfg);
		}
	}
	else
	{
		link_cfg = val;
	}
	vin_info("deserial%d %s 0x%x end %d as 0x%x\n", deserial_if->index, __func__, link_mask, ret, link_cfg);

	return ret;
}

int32_t rlc91206_link_disable(deserial_info_t *deserial_if, uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint8_t val, link_cfg;
	pipe_info_t pipe_info = {0};
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (rlc91206_addr_check(deserial_if->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (link_mask > LINK_ALL)
	{
		vin_err("deserial%d %s the link_mask 0x%x more then rlc91206 link max 0x%x\n",
				deserial_if->index, deserial_if->deserial_name, link_mask, LINK_ALL);
		return -1;
	}
	ret = hb_vin_i2c_lock(bus);
	if (ret < 0)
		return -1;

	ret = rlc91206_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
	{
		vin_err("deserial%d %s get deserial link info fail\n",
				deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	if (pipe_info.pipe_num < 2u)
	{
		hb_vin_i2c_unlock(bus);
		return RET_OK;
	}

	link_cfg = ret = hb_vin_i2c_read_reg16_data8(bus, slave_addr, LINK_REG);
	if (ret < 0)
	{
		vin_err("read %d@0x%x reg 0x%x fail\n", bus,
				slave_addr, LINK_REG);
		hb_vin_i2c_unlock(bus);
		return -1;
	}
	val = ret;
	val &= ~link_mask;
	vin_info("deserial%d %s link reg 0x%x = 0x%x mask 0x%x val = 0x%x\n",
			 deserial_if->index, deserial_if->deserial_name, LINK_REG, ret, link_mask, val);
	if (link_cfg == val)
	{
		vin_info("deserial%d %s not need config link cfg, they are same\n",
				 deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return RET_OK;
	}
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, LINK_REG, val);
	if (ret < 0)
	{
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus,
				slave_addr, GMSL_REG, val);
		hb_vin_i2c_unlock(bus);
		return ret;
	}

	// ret = rlc91206_one_shot_reset(deserial_if, link_mask);
	if (ret < 0)
	{
		vin_err("deserial%d %s one shot reset fail\n",
				deserial_if->index, deserial_if->deserial_name);
		hb_vin_i2c_unlock(bus);
		return ret;
	}
	hb_vin_i2c_unlock(bus);
	return ret;
}

int32_t rlc91206_remote_control(deserial_info_t *deserial_if,
				uint8_t link_mask)
{
	int32_t ret = RET_OK;
	uint8_t val;
	uint32_t i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	if (rlc91206_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}

	return ret;
}

static int32_t rlc91206_trig_mode_config(deserial_info_t *deserial_if,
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

	reg_addr = rlc91206_gpio_reg_mapping[trig_pin];
	ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, reg_addr , RLC_GPIO_INPUT_MODE);
	vin_info("RLC Deserial%d %s TX_mode des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		deserial_addr, deserial_link, trig_pin, reg_addr, RLC_GPIO_INPUT_MODE);
	reg_addr = rlc91206_gpio_reg_mapping[trig_pin] + 2;
	val = gpio_id + GPIO_ID_OFFSET;
	ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, deserial_addr, reg_addr, val);
		return ret;
	}
	vin_info("RLC Deserial%d %s TX_mode des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x (GPIO_ID)\n",
		deserial_if->index, deserial_if->deserial_name,
		deserial_addr, deserial_link, trig_pin, reg_addr, val);
	reg_addr = rlc91206_gpio_reg_mapping[trig_pin] + 5;
	val = hb_vin_i2c_read_reg16_data8(bus, deserial_addr, reg_addr);
	val |= BIT(deserial_link);
	ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
			bus, deserial_addr, reg_addr, val);
		return ret;
	}
	vin_info("RLC Deserial%d %s TX_mode des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		deserial_addr, deserial_link, trig_pin, reg_addr, val);

	return ret;
}

static int32_t rlc91206_diag_mode_config(deserial_info_t *deserial_if, uint8_t deserial_link)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	int8_t gpio_index = 0;
	uint16_t reg_addr;

	gpio_index = CAMERR_PIN(deserial_if, deserial_link);
	if (gpio_index < 0) {
		vin_err("deserial%d %s link%d sensor err pin not set\n",
			deserial_if->index, deserial_if->deserial_name, deserial_link);
		return -1;
	}
	if (gpio_index > RLC_GPIO_INDEX_MAX) {
		vin_err("deserial%d %s camerr_pin: %d out range [0 ~ 16], err gpio !\n",
			deserial_if->index, deserial_if->deserial_name, deserial_link, gpio_index);
		return -1;
	}
	// config dir
	reg_addr = rlc91206_gpio_reg_mapping[gpio_index];
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, RLC_GPIO_OUTPUT_MODE);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, RLC_GPIO_OUTPUT_MODE);
		return ret;
	}
	vin_info("RLC Deserial%d %s RX_mode des_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name, slave_addr,
			deserial_link, gpio_index, reg_addr, RLC_GPIO_OUTPUT_MODE);
	// config rx id
	reg_addr = rlc91206_gpio_reg_mapping[gpio_index] + 3;
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val &= (~GPIO_ID_MASK);
	val |= deserial_link;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	vin_info("RLC Deserial%d %s RX_mode dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x (GPIO_ID)\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
		return ret;
	}
	#if 0
	// config gpio_mode
	reg_addr = rlc91206_gpio_reg_mapping[gpio_index] + 4;
	val = (gpio_index < 2) ? (RLC_DISABLE_I2C_MODE | RLC_GPIO_SET_GPIO_MODE) : RLC_GPIO_SET_GPIO_MODE;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, RLC_GPIO_OUTPUT_MODE);
		return ret;
	}
	vin_info("RLC Deserial%d %s RX_mode dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	#endif
	// config link
	reg_addr = rlc91206_gpio_reg_mapping[gpio_index] + 6;
	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, reg_addr);
	val |= BIT(deserial_link);
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, reg_addr, val);
	vin_info("RLC Deserial%d %s RX_mode dev_addr:0x%x, des_link:%d mfp:%d, reg_addr:0x%04x, val:0x%02x\n",
		deserial_if->index, deserial_if->deserial_name,
		slave_addr, deserial_link, gpio_index, reg_addr, val);
	if (ret < 0) {
		vin_err("write %d@0x%x reg 0x%x val 0x%x write fail\n",
				bus, slave_addr, reg_addr, val);
		return ret;
	}

	return ret;
}

int32_t rlc91206_mfp_cfg(deserial_info_t *deserial_if, uint8_t gpio_mode,
			 uint8_t gpio_id, uint8_t deserial_link)
{
	int32_t ret = RET_OK;

	if (rlc91206_addr_check(deserial_if->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			deserial_if->index, deserial_if->deserial_name, deserial_if->deserial_addr);
		return 0;
	}
	if (gpio_mode & GPIO_TX_GMSL) {
		ret = rlc91206_trig_mode_config(deserial_if, deserial_link, gpio_id);
	} else if (gpio_mode & GPIO_RX_GMSL) {
		ret = rlc91206_diag_mode_config(deserial_if, deserial_link);
	} else {
		vin_err("deserial%d %s don't support mfp mode 0x%x\n",
			deserial_if->index, deserial_if->deserial_name, gpio_mode);
		return -1;
	}
	return ret;
}

static int32_t deserial_init_rec_check(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;

	if (deserial_if->deserial_attr & BIT(1))
	{
		ret = -NOT_INIT_FLAG;
		return ret;
	}

	return ret;
}

static int32_t deserializer_stream_on(deserial_info_t *rlc91206_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size;
	uint32_t *pdata = NULL;
	uint32_t phy_type;

	uint32_t bus = rlc91206_info->bus_num;

	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}

	if (rlc91206_info->deserial_attr & DES_ATTR_MCU_INIT_ENABLE)
    {
      if (hb_vin_i2c_read_reg16_data8(bus, rlc91206_info->deserial_addr, RLC_VERSION_REG))
	  {
		setting_size = sizeof(rlc91206_stream_off_porta_setting_version1) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_off_porta_setting_version1;
	  }
	  else
	  {
		setting_size = sizeof(rlc91206_stream_off_porta_setting_version0) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_off_porta_setting_version0;
	  }
 
	  ret = vin_write_array(rlc91206_info->bus_num, rlc91206_info->deserial_addr,
						  REG16_VAL8, setting_size, pdata);
	  if (ret < 0)
		vin_err("deserial%d %s stream off porta fail\n",
				rlc91206_info->index, rlc91206_info->deserial_name);
    }
    
	usleep(100 * 1000);

	if (hb_vin_i2c_read_reg16_data8(bus, rlc91206_info->deserial_addr, RLC_VERSION_REG))
	{
		setting_size = sizeof(rlc91206_stream_on_setting_version1) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_on_setting_version1;
	}
	else
	{
		setting_size = sizeof(rlc91206_stream_on_setting_version0) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_on_setting_version0;
	}

	ret = vin_write_array(rlc91206_info->bus_num, rlc91206_info->deserial_addr,
						  REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream on fail\n",
				rlc91206_info->index, rlc91206_info->deserial_name);
	return ret;
}

static int32_t deserializer_stream_off(deserial_info_t *rlc91206_info, uint32_t port)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t phy_type;
	uint32_t bus = rlc91206_info->bus_num;

	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}

	if (hb_vin_i2c_read_reg16_data8(bus, rlc91206_info->deserial_addr, RLC_VERSION_REG))
	{
		setting_size = sizeof(rlc91206_stream_off_setting_version1) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_off_setting_version1;
	}
	else
	{
		setting_size = sizeof(rlc91206_stream_off_setting_version0) / sizeof(uint32_t) / 2;
		pdata = rlc91206_stream_off_setting_version0;
	}

	ret = vin_write_array(rlc91206_info->bus_num, rlc91206_info->deserial_addr,
						  REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s stream off fail\n",
				rlc91206_info->index, rlc91206_info->deserial_name);
	return ret;
}

int32_t rlc91206_bypass_serial_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;
	uint8_t link_mask = 0xF0, bypass_addr;
	uint32_t setting_size;
	if (deserial_if->deserial_addr != 0x2a || deserial_if->bus_num != 4)
	{
		vin_err("avm deserial or bus not mattch\n");
		return -1;
	}
	// close all link
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
									   LINK_REG,
									   link_mask);
	// change bypass-serial addr
	ret = hb_vin_i2c_read_reg16_data8(bus, 0x40, 0x0);
	if (ret == 0x80)
	{
		bypass_addr = 0xC0;
		ret = hb_vin_i2c_write_reg16_data8(bus, 0x40,
										   0x0,
										   bypass_addr);
		setting_size = sizeof(rlc91206_bypass_serial_init_setting) / sizeof(uint32_t) / 2;
		ret = vin_write_array(bus, bypass_addr / 2, REG16_VAL8,
							  setting_size, rlc91206_bypass_serial_init_setting);
		if (ret < 0)
			vin_err("deserial%d %s bypass serial init setting fail\n",
					deserial_if->index, deserial_if->deserial_name);
	}
	// change bypass-serial addr
	ret = hb_vin_i2c_read_reg16_data8(bus, 0x42, 0x0);
	if (ret == 0x84)
	{
		bypass_addr = 0xC4;
		ret = hb_vin_i2c_write_reg16_data8(bus, 0x42,
										   0x0,
										   bypass_addr);
		setting_size = sizeof(rlc91206_bypass_serial_init_setting) / sizeof(uint32_t) / 2;
		ret = vin_write_array(bus, bypass_addr / 2, REG16_VAL8,
							  setting_size, rlc91206_bypass_serial_init_setting);
		if (ret < 0)
			vin_err("deserial%d %s bypass serial init setting fail\n",
					deserial_if->index, deserial_if->deserial_name);
	}
	// open all link
	link_mask = 0xFF;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr,
									   LINK_REG,
									   link_mask);
	return ret;
}

static int32_t rlc91206_rlinc_speed_config(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK, i;
	uint32_t bus = deserial_if->bus_num;
	uint8_t deserial_addr = deserial_if->deserial_addr;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	int8_t rlinc_speed[LINK_MAX] = {-1, -1, -1, -1};
	uint8_t speed_index = 0;

	ret = rlc_deserial_get_gmsl_speed(deserial_if, rlinc_speed, LINK_MAX);
	if (ret < 0) {
		vin_err("deserial%d %s get rlinc speed fail\n",
			deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	for (i = 0; i < LINK_MAX; i++) {
		if (rlinc_speed[i] == -1)
			continue;
		if (rlinc_speed[i] / 3 - 1 > speed_index)
			speed_index = rlinc_speed[i] / 3 - 1;
	}
	vin_info("%s : %s mode !\n", __func__, (speed_index == 0) ? "3G" : "6G");

	pdata = rlc91206_rlinc_speed_setting[speed_index];
	setting_size = sizeof(rlc91206_rlinc_speed_setting[speed_index]) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0) {
		vin_err("deserial%d %s rlc91206_rlinc_speed_setting fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	return ret;
}

int32_t rlc91206_init(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;
	pipe_info_t pipe_info = {0};

	if (deserial_if == NULL)
	{
		vin_err("no deserial here error\n");
		return -1;
	}
	vin_info("deserial%d %s init begin\n", deserial_if->index, deserial_if->deserial_name);
	ret = rlc91206_get_deserial_link_info(deserial_if, &pipe_info);
	if (ret < 0)
	{
		vin_err("deserial%d %s get deserial link info fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}
	bus = deserial_if->bus_num;
	deserial_addr = deserial_if->deserial_addr;

	ret = deserial_init_rec_check(deserial_if);
	if (ret < 0)
	{
		if (ret == -NOT_INIT_FLAG)
		{
			vin_info("deserial%d %s not need to init\n",
					 deserial_if->index, deserial_if->deserial_name);
			return RET_OK;
		}
	}

	ret = rlc91206_reset(deserial_if);
	if (ret < 0)
	{
		vin_err("deserial%d %s reset fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	usleep(100 * 1000);

	ret = rlc91206_rlinc_speed_config(deserial_if);
	if (ret < 0) {
		vin_err("deserial%d %s rlc91206_rlinc_speed_config fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	pdata = rlc91206_base0_setting;
	setting_size = sizeof(rlc91206_base0_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
	{
		vin_err("deserial%d %s init fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	// version judge
	if (hb_vin_i2c_read_reg16_data8(bus, deserial_addr, RLC_VERSION_REG)) // version1
	{
		vin_info("current rlc91206 is version1\n");
		ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, 0x0040, 0x0c);
		ret |= hb_vin_i2c_write_reg16_data8(bus, deserial_addr, 0x003f, 0x02);
	}
	else
	{
		vin_info("current rlc91206 is version0\n");
		ret = hb_vin_i2c_write_reg16_data8(bus, deserial_addr, 0x003f, 0x0f);
	}

	if (ret < 0)
	{
		vin_err("deserial version config err\n");
		return ret;
	}

	pdata = rlc91206_base1_setting;
	setting_size = sizeof(rlc91206_base1_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
	{
		vin_err("deserial%d %s init fail\n",
				deserial_if->index, deserial_if->deserial_name);
		return ret;
	}

	return ret;
}

static int32_t deserializer_deinit(deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;

	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_init(deserial_info_t *rlc91206_info)
{
	int32_t req, ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus, deserial_addr;
	sensor_info_t *sensor_info = NULL;
	uint32_t entry_num = 0;

	if (rlc91206_info == NULL)
	{
		vin_err("no deserial here error\n");
		return -1;
	}
	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(rlc91206_info, &sensor_info) == 1u)
	{
		entry_num = sensor_info->entry_num;
	}
	else
	{
		return RET_OK;
	}
	vin_info("deserial%d %s init begin\n",
			 rlc91206_info->index, rlc91206_info->deserial_name);
	req = hb_vin_mipi_pre_request((uint32_t)entry_num, 0, 0);
	if (req == 0)
	{
		ret = rlc91206_init(rlc91206_info);
		(void)hb_vin_mipi_pre_result((uint32_t)entry_num, 0, (uint32_t)ret); /* PRQA S 2897 */
		if (ret < 0)
		{
			vin_err("deserial%d %s rlc91206_init fail\n",
					rlc91206_info->index, rlc91206_info->deserial_name);
			return ret;
		}
	}
	return ret;
}

static int32_t deserializer_start_physical(const deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;

	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0)
	{
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
				rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}
	// to do
	return ret;
}

static int32_t deserializer_reset(const deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;
	uint32_t gpio;

	if (rlc91206_info->power_mode == 1u)
	{
		for (gpio = 0; gpio < rlc91206_info->gpio_num; gpio++)
		{
			if (rlc91206_info->gpio_pin[gpio] >= 0)
			{
				ret = vin_power_ctrl((uint32_t)rlc91206_info->gpio_pin[gpio],
									 rlc91206_info->gpio_level[gpio]);
			}
		}
		(void)usleep(DES_RESET_DELAY);
		for (gpio = 0; gpio < rlc91206_info->gpio_num; gpio++)
		{
			if (rlc91206_info->gpio_pin[gpio] >= 0)
			{
				ret = (int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)rlc91206_info->gpio_pin[gpio],
																		 1 - rlc91206_info->gpio_level[gpio]));
				if (ret < 0)
				{
					vin_err("deserial%d %s vin_power_ctrl fail\n",
							rlc91206_info->index, rlc91206_info->deserial_name);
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


static void sub_node_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node,
		node_info_t sub_node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *sub_reg_node = NULL;
	entry_num = get_enrty_num_of_sen(rlc91206_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((sub_node.mask & ((uint8_t)1u << i)) != 0) {
			link = (sub_node.subevent_id) ? (sub_node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, sub_node.subtype, sub_node.subid);
			link_mask = (sub_node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(rlc91206_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					rlc91206_info->index, rlc91206_info->deserial_name,
					sub_node.reg_addr, i, m_port_mask);
				continue;
			}
			sub_reg_node = cam_diag_get_nodes(1);
			if (sub_reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					rlc91206_info->index, rlc91206_info->deserial_name,
					sub_node.reg_addr, i);
				continue;
			}
			(void)memset((void *)sub_reg_node, 0, sizeof(diag_node_info_t));
			sub_reg_node->diag_id = m_diag_id;
			sub_reg_node->port_mask = m_port_mask;
			sub_reg_node->diag_status = 0;
			sub_reg_node->diag_type = CAM_DIAG_REG;
			sub_reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			sub_reg_node->diag_info.t.reg.reg_bus = rlc91206_info->bus_num;
			sub_reg_node->diag_info.t.reg.reg_dev = rlc91206_info->deserial_addr;
			sub_reg_node->diag_info.t.reg.reg_addr = sub_node.reg_addr;
			sub_reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;  // bit0~3, linka
			sub_reg_node->diag_info.t.reg.reg_pmask = sub_node.reserve_param;
			sub_reg_node->fault_judging = sub_node.fault_judging;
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

static void node_init(deserial_info_t *rlc91206_info, node_info_t node)
{
	int32_t entry_num;
	uint32_t i, link, bit_field, link_mask, m_port_mask, m_diag_id;
	diag_node_info_t *reg_node;
	entry_num = get_enrty_num_of_sen(rlc91206_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	for (i = 0, bit_field = 0; i < MAX_BIT_NUM; i++) {
		if ((node.mask & ((uint8_t)1u << i)) != 0) {
			link = (node.subevent_id) ? (node.subevent_id + bit_field) : (i+1);
			m_diag_id = CAM_DES_DIAG_ID(entry_num, link, node.subtype, node.subid);
			link_mask = (node.subevent_id == LINK_ALL_FLAG) ? LINK_ALL : BIT(link-1);
			m_port_mask = vin_port_mask_of_des(rlc91206_info, link_mask);
			if (m_port_mask == 0) {
				bit_field++;
				vin_info("deserial%d %s reg_addr0x%x bit%d, port_mask %d\n",
					rlc91206_info->index, rlc91206_info->deserial_name,
					node.reg_addr, i, m_port_mask);
				continue;
			}
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				bit_field++;
				vin_err("deserial%d %s reg_addr0x%x bit%d, get node fail\n",
					rlc91206_info->index, rlc91206_info->deserial_name,
					node.reg_addr, i);
				continue;
			}
			(void)memset((void *)reg_node, 0, sizeof(diag_node_info_t));
			reg_node->diag_id = m_diag_id;
			reg_node->port_mask = m_port_mask;
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = rlc91206_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = rlc91206_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = node.reg_addr;
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			reg_node->fault_clear = node.fault_clear;
			reg_node->cb_data = node.cb_data;
			reg_node->test_fault_inject = node.test_fault_inject;
			if (node.subtype == DES_UNLOCK) {
				reg_node->diag_info.t.reg.reg_active = 0;
				reg_node->diag_flag = DIAG_LINK_LOCK | DIAG_MON_START | DIAG_REPORT_EN;
				if (node.subid == RLC91206_UNLOCK_TIMEOUT) {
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


static void linka_lock_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 2;  // bit3, linka
	sub_node_info.reg_addr = 0xb6;  // link lock
	sub_node_info.subid = RLC91206_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 1;
	if (parent_node == NULL) {
		node_init(rlc91206_info, sub_node_info);
	} else {
		sub_node_init(rlc91206_info, parent_node, sub_node_info);
	}
}

static void linkb_lock_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 1;  // bit3, linkb
	sub_node_info.reg_addr = 0xb6;  // link lock
	sub_node_info.subid = RLC91206_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 2;
	if (parent_node == NULL) {
		node_init(rlc91206_info, sub_node_info);
	} else {
		sub_node_init(rlc91206_info, parent_node, sub_node_info);
	}
}

static void linkc_lock_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 16;  // bit3, linkc
	sub_node_info.reg_addr = 0xb7;  // link lock
	sub_node_info.subid = RLC91206_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 3;
	if (parent_node == NULL) {
		node_init(rlc91206_info, sub_node_info);
	} else {
		sub_node_init(rlc91206_info, parent_node, sub_node_info);
	}
}

static void linkd_lock_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	node_info_t sub_node_info;
	(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
	sub_node_info.mask = 8;  // bit3, linkd
	sub_node_info.reg_addr = 0xb7;  // link lock
	sub_node_info.subid = RLC91206_UNLOCK;
	sub_node_info.subtype = DES_UNLOCK;
	sub_node_info.subevent_id = 4;
	if (parent_node == NULL) {
		node_init(rlc91206_info, sub_node_info);
	} else {
		sub_node_init(rlc91206_info, parent_node, sub_node_info);
	}
}


int32_t rlc91206_diag_enable(deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	uint32_t bus = rlc91206_info->bus_num;
	uint32_t deserial_addr = rlc91206_info->deserial_addr;

	pdata = rlc91206_diag_setting;
	setting_size = sizeof(rlc91206_diag_setting) / sizeof(uint32_t) / 2;
	ret = vin_write_array(bus, deserial_addr, REG16_VAL8, setting_size, pdata);
	if (ret < 0)
		vin_err("deserial%d %s diag init fail\n",
				rlc91206_info->index, rlc91206_info->deserial_name);

	return ret;
}

static void mac_crc_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info = {0};
	node_info_t sub_node_info;
	uint32_t pipe_config_index;
	uint16_t mac_crc_regs[4] = {0x5827, 0x5c27, 0x6027, 0x6427};
	ret = rlc91206_get_deserial_link_info(rlc91206_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			rlc91206_info->index, rlc91206_info->deserial_name);
		return;
	}
	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
			sub_node_info.mask = 0x01;
			sub_node_info.reg_addr = mac_crc_regs[i];
			sub_node_info.subid = RLC91206_MAC_CRC;
			sub_node_info.subtype = RLC_DES_MAC_CRC;
			sub_node_info.cb_data = (void*)rlc91206_info;
			sub_node_info.subevent_id = i+1;
			if (parent_node == NULL) {
				node_init(rlc91206_info, sub_node_info);
			} else {
				sub_node_init(rlc91206_info, parent_node, sub_node_info);
			}
		}
	}
}

static void routing_overflow_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
	int32_t ret = RET_OK;
	pipe_info_t pipe_info = {0};
	node_info_t sub_node_info;
	uint32_t pipe_config_index;
	uint16_t routing_overflow_regs[4] = {0xB89D, 0xBA9D, 0xBC9D, 0xBE9D};
	ret = rlc91206_get_deserial_link_info(rlc91206_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			rlc91206_info->index, rlc91206_info->deserial_name);
		return;
	}
	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
			sub_node_info.mask = 0x40;
			sub_node_info.reg_addr = routing_overflow_regs[i];
			sub_node_info.subid = RLC91206_ROUTING_OVERFLOW;
			sub_node_info.subtype = RLC_DES_ROUTING_OVERFLOW;
			sub_node_info.cb_data = (void*)rlc91206_info;
			sub_node_info.subevent_id = i+1;
			if (parent_node == NULL) {
				node_init(rlc91206_info, sub_node_info);
			} else {
				sub_node_init(rlc91206_info, parent_node, sub_node_info);
			}
		}
	}
}

static int32_t adaptor_tx_overflow_fault_judging(diag_node_info_t *node)
{
	int32_t ret = RET_OK;
	int32_t fault = 0;
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t reg_addr = 0;
	static uint8_t reg_value = 0;

	uint8_t link_index = ((node->diag_id >> 12) & 0xF) - 1;
	if (node->diag_info.t.reg.reg_pmask == link_index) {
		reg_addr = node->diag_info.t.reg.reg_addr;
		ret = hb_vin_i2c_read_reg16_data8(des_info->bus_num, des_info->deserial_addr, reg_addr);
		if (ret < 0) {
			vin_err("diag_id: 0x%x read adaptor_tx_overflow reg error\n", node->diag_id);
			return ret;
		}
		reg_value = ret;
	}
	fault = (reg_value & node->diag_info.t.reg.reg_mask) ? 1 : 0;
	if (fault != 0)
		vin_warn("diag_id: 0x%x, val: 0x%02x, mask: 0x%x, link: %d, fault: %d\n",
			node->diag_id, reg_value, node->diag_info.t.reg.reg_mask, link_index, fault);

	return fault;
}

static int32_t adaptor_rx_overflow_fault_judging(diag_node_info_t *node)
{
	int32_t ret = RET_OK;
	int32_t fault = 0;
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t reg_addr = 0;
	static uint8_t reg_value = 0;

	uint8_t link_index = ((node->diag_id >> 12) & 0xF) - 1;
	if (node->diag_info.t.reg.reg_pmask == link_index) {
		reg_addr = node->diag_info.t.reg.reg_addr;
		ret = hb_vin_i2c_read_reg16_data8(des_info->bus_num, des_info->deserial_addr, reg_addr);
		if (ret < 0) {
			vin_err("diag_id: 0x%x read adaptor_rx_overflow reg error\n", node->diag_id);
			return ret;
		}
		reg_value = ret;
	}
	fault = (reg_value & node->diag_info.t.reg.reg_mask) ? 1 : 0;
	if (fault != 0)
		vin_warn("diag_id: 0x%x, val: 0x%02x, mask: 0x%x, link: %d, fault: %d\n",
			node->diag_id, reg_value, node->diag_info.t.reg.reg_mask, link_index, fault);

	return fault;
}

static void adaptor_overflow_diag_init(deserial_info_t *rlc91206_info, diag_node_info_t *parent_node)
{
    int32_t ret = RET_OK;
	pipe_info_t pipe_info = {0};
	node_info_t sub_node_info;
	uint32_t pipe_config_index;
	int8_t last_link = 0, i = 0;
	ret = rlc91206_get_deserial_link_info(rlc91206_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			rlc91206_info->index, rlc91206_info->deserial_name);
		return;
	}
	pipe_config_index = pipe_info.pipe_config_index;
	for (i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & BIT(i)) {
			last_link = i;
		}
	}
	for (i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
			sub_node_info.mask = BIT(i);
			sub_node_info.reg_addr = 0x7024;
			sub_node_info.reserve_param = last_link;
			sub_node_info.subid = RLC91206_IRQ_TX_OVERFLOW;
			sub_node_info.subtype = RLC_DES_IRQ_TX_OVERFLOW;
			sub_node_info.cb_data = (void*)rlc91206_info;
			sub_node_info.fault_judging = adaptor_tx_overflow_fault_judging;
			sub_node_info.subevent_id = i+1;
			if (parent_node == NULL) {
				node_init(rlc91206_info, sub_node_info);
			} else {
				sub_node_init(rlc91206_info, parent_node, sub_node_info);
			}
			(void)memset((void *)&sub_node_info, 0, sizeof(sub_node_info));
			sub_node_info.mask = BIT(i);
			sub_node_info.reg_addr = 0x7020;
			sub_node_info.reserve_param = last_link;
			sub_node_info.subid = RLC91206_IRQ_RX_OVERFLOW;
			sub_node_info.subtype = RLC_DES_IRQ_RX_OVERFLOW;
			sub_node_info.cb_data = (void*)rlc91206_info;
			sub_node_info.fault_judging = adaptor_rx_overflow_fault_judging;
			sub_node_info.subevent_id = i+1;
			if (parent_node == NULL) {
				node_init(rlc91206_info, sub_node_info);
			} else {
				sub_node_init(rlc91206_info, parent_node, sub_node_info);
			}
		}
	}
}

int32_t video_lock_fault_inject(struct diag_node_info_s * node, int32_t inject)
{
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t value, event_id, index;
	sensor_info_t *sen = NULL;

	event_id = DIAG_DEVINDEX(node->diag_id);
	index = event_id & 0x0fu;
	if (index == 0u)
		return -1;
	sen = (sensor_info_t*)des_info->sensor_info[index-1u];
	if(sen) {
		value = inject ? 0x00u : 0x03u;
		vin_i2c_write_retry(sen->bus_num, sen->serial_addr, REG16_VAL8, 0x4820u, value);
	}
	return 0;
}

static int32_t video_lock_status_judging(diag_node_info_t *node)
{
	int32_t ret = RET_OK;
	int32_t fault = 0;
	deserial_info_t *des_info = (deserial_info_t*)node->cb_data;
	uint16_t reg_addr;

	reg_addr = node->diag_info.t.reg.reg_addr;
	ret = hb_vin_i2c_read_reg16_data8(des_info->bus_num, des_info->deserial_addr, reg_addr);
	if (ret < 0) {
		vin_err("diag_id: 0x%x read video lock reg error\n", node->diag_id);
		return ret;
	}

	fault = (ret != node->diag_info.t.reg.reg_value) ? 0 : 1;
	if (fault != 0)
		vin_warn("diag_id: 0x%x, reg_addr: 0x%x, new_val: 0x%02x, last_val: 0x%02x\n",
			node->diag_id, reg_addr, ret, node->diag_info.t.reg.reg_value);
	node->diag_info.t.reg.reg_value = ret;
	return fault;
}

static void video_lock_diag_init(deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;
	diag_node_info_t *reg_node;
	int32_t entry_num;
	pipe_info_t pipe_info = {0};
	uint32_t pipe_config_index, link_mask;
	uint32_t vid_lock_regs[4] = {0x58b8, 0x5cb8, 0x60b8, 0x64b8};

	ret = rlc91206_get_deserial_link_info(rlc91206_info, &pipe_info);
	if (ret < 0) {
		vin_err("deserial%d %s get deserial link info fail\n",
			rlc91206_info->index, rlc91206_info->deserial_name);
		return;
	}
	entry_num = get_enrty_num_of_sen(rlc91206_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	pipe_config_index = pipe_info.pipe_config_index;
	for (uint32_t i = 0; i < LINK_MAX; i++) {
		if (pipe_config_index & (uint32_t)0x01 << i) {
			reg_node = cam_diag_get_nodes(1);
			if (reg_node == NULL) {
				vin_err("deserial%d %s link: %d get node fail\n",
					rlc91206_info->index, rlc91206_info->deserial_name, i);
				continue;
			}
			link_mask = (i+1 == LINK_ALL_FLAG) ? LINK_ALL : BIT(i);
			reg_node->diag_id = CAM_DES_DIAG_ID(entry_num, i+1, DES_VID_LOCK, RLC91206_VID_LOCK);
			reg_node->port_mask = vin_port_mask_of_des(rlc91206_info, link_mask);
			reg_node->diag_status = 0;
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_flag = DIAG_MON_START | DIAG_REPORT_EN | DIAG_MON_DELAY;
			reg_node->diag_info.t.reg.reg_active = 0;
			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG16_VAL8);
			reg_node->diag_info.t.reg.reg_bus = rlc91206_info->bus_num;
			reg_node->diag_info.t.reg.reg_dev = rlc91206_info->deserial_addr;
			reg_node->diag_info.t.reg.reg_addr = vid_lock_regs[i];
			reg_node->diag_info.t.reg.reg_mask = (uint16_t)1u << i;
			reg_node->fault_judging = video_lock_status_judging;
			reg_node->test_fault_inject = video_lock_fault_inject;
			reg_node->cb_data = (void*)rlc91206_info;
			cam_diag_node_register(reg_node);
			vin_info("video lock diag_id: 0x%x, config_index: %d, link: %d, reg_addr: 0x%x, diag_flag: 0x%x\n",
				reg_node->diag_id, pipe_config_index, i, reg_node->diag_info.t.reg.reg_addr, reg_node->diag_flag);
		}
	}
}

static int32_t deserializer_diag_nodes_init(deserial_info_t *rlc91206_info)
{
	int32_t ret = RET_OK;
    int32_t entry_num;
	int32_t gpio_index = -1;

	sensor_info_t *sensor_info = NULL;
	diag_node_info_t *parent_node = NULL;
	diag_node_info_t *parent_node1 = NULL;

	vin_info("deserial%d %s diag init\n",
		rlc91206_info->index, rlc91206_info->deserial_name);
	if (rlc91206_addr_check(rlc91206_info->deserial_addr) < 0) {
		vin_dbg("deserial%d %s addr 0x%02x invalid\n",
			rlc91206_info->index, rlc91206_info->deserial_name, rlc91206_info->deserial_addr);
		return 0;
	}
	if (is_std_sensorlib(rlc91206_info, &sensor_info) != 1u)
		return RET_OK;


	ret = rlc91206_diag_enable(rlc91206_info);
	if(ret < 0) {
		vin_err("deserial%d %s diag init fail\n",
			rlc91206_info->index, rlc91206_info->deserial_name);
		return ret;
	}

    /****************************errb*************************/
	gpio_index = ERRB_PIN(rlc91206_info);
	entry_num = get_enrty_num_of_sen(rlc91206_info);
	entry_num = (entry_num < 0) ? 0xf : entry_num;
	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_ERRB, RLC91206_ERRB);
			parent_node->port_mask = vin_port_mask_of_des(rlc91206_info, LINK_MASK_ALL);
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("deserial%d %s errb pin %d, gpio_type %d, gpio_active %d\n",
				rlc91206_info->index, rlc91206_info->deserial_name,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}

	mac_crc_diag_init(rlc91206_info, parent_node);
	routing_overflow_diag_init(rlc91206_info, parent_node);
	adaptor_overflow_diag_init(rlc91206_info, parent_node);
	video_lock_diag_init(rlc91206_info);

	/****************************link lock*************************/
	gpio_index = LOCK_PIN(rlc91206_info);

	if (gpio_index > 0) {
		parent_node1 = cam_diag_get_nodes(1);
		if (parent_node1) {
			parent_node1->diag_id = \
			CAM_DES_DIAG_ID((uint8_t)entry_num, LINK_ALL_FLAG, DES_UNLOCK, RLC91206_LOCK);
			parent_node1->port_mask = vin_port_mask_of_des(rlc91206_info, LINK_MASK_ALL);
			parent_node1->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_flag = DIAG_MON_START;
			parent_node1->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node1->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node1->diag_info.t.gpio.gpio_active = 0;
			parent_node1->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node1);
			vin_info("deserial%d %s lock pin %d, gpio_type %d, gpio_active %d\n",
				rlc91206_info->index, rlc91206_info->deserial_name,
				parent_node1->diag_info.t.gpio.gpio_index,
				parent_node1->diag_info.t.gpio.gpio_type,
				parent_node1->diag_info.t.gpio.gpio_active);
		}
	}
	linka_lock_diag_init(rlc91206_info, parent_node1);
	linkb_lock_diag_init(rlc91206_info, parent_node1);
	linkc_lock_diag_init(rlc91206_info, parent_node1);
	linkd_lock_diag_init(rlc91206_info, parent_node1);

	vin_info("deserial%d %s diad init end\n",
		rlc91206_info->index, rlc91206_info->deserial_name);

	return ret;
}
#endif

DESERIAL_MAX_MODULE(rlc91206, rlc91206_link_enable, rlc91206_remote_control, rlc91206_mfp_cfg, rlc91206_get_pipe_info);
deserial_module_t rlc91206 = {
	.module = DESERIAL_MNAME(rlc91206),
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
