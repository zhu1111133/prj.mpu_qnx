//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics.
 * All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)		"[poc_diag]:[%s][%d]" fmt, __func__, __LINE__

#include <stdio.h>

#include "./cam_diag.h"
#include "./poc_diag.h"
#include "hb_i2c.h"

#if defined CAMERA_FRAMEWORK_HBN && defined CAM_DIAG
#include "camera_mod_poc_data.h"

typedef int32_t (*test_fault_inject_t)(struct diag_node_info_s *node, int32_t inject);

static int32_t poc_probe(uint8_t bus_num, uint8_t dev_addr);
static int32_t poc_uv_fault_inject(struct diag_node_info_s *node, int32_t inject);
static int32_t poc_ov_fault_inject(struct diag_node_info_s *node, int32_t inject);
static test_fault_inject_t poc_get_fault_inject_func(enum cam_diag_poc_subtype err);

static int32_t poc_diag_node_init(poc_diag_info_t *info) {
  /* for (int32_t n = 0; n < POC_MAX_NUM; n++) { */
    /* if (!info[n].enabled) continue; */
  int32_t n = 0;
  int32_t gpio_index = info->poc_int_gpio;
  diag_node_info_t *parent_node = NULL;

  if (gpio_index > 0) {
    parent_node = cam_diag_get_nodes(1);
    if (parent_node) {
      parent_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, 0xF, POC_INT_ERR, info[n].poc_id);
      parent_node->port_mask = info[n].port_mask;
      parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
      parent_node->diag_flag = DIAG_MON_START;
      parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
      parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
      parent_node->diag_info.t.gpio.gpio_active = 0;
      parent_node->diag_info.t.gpio.gpio_count = 3;
      cam_diag_node_register(parent_node);
      vin_dbg("POC%d INT: %d, gpio_type %d, gpio_active %d\n",
        info[n].poc_id,
	parent_node->diag_info.t.gpio.gpio_index,
        parent_node->diag_info.t.gpio.gpio_type,
        parent_node->diag_info.t.gpio.gpio_active);
    }
  }

    // Register VIN/VDD node
    for (int32_t err = POC_UVDD_ERR; err <= POC_OVIN_ERR; err++) {
      diag_node_info_t *reg_node = cam_diag_get_nodes(1);
      if (NULL == reg_node) {
        vin_err("Failed get diag nodes\n");
        return -1;
      }
      reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, 0xF, err, info[n].poc_id);
      reg_node->diag_status = 0;
      reg_node->port_mask = info[n].port_mask;
      reg_node->diag_type = CAM_DIAG_REG;
      reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
      reg_node->test_fault_inject = poc_get_fault_inject_func(err);
      reg_node->cb_inject = NULL;
      reg_node->fault_clear = NULL;
      reg_node->fault_judging = NULL;
      reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
      reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;
      reg_node->diag_info.t.reg.reg_addr = REG_STAT1_ADDR;
      reg_node->diag_info.t.reg.reg_mask = BIT(err - POC_UVDD_ERR);
      reg_node->diag_info.t.reg.reg_active = BIT(err - POC_UVDD_ERR);
      reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
      if (parent_node)
	cam_diag_add_subnode(parent_node, reg_node);
      else
	cam_diag_node_register(reg_node);
      vin_dbg("POC%d ID:[%02X] CH:[%c] ERR:[%d] I2C%d:[0x%02X - 0x%02X)]\n",
        info[n].poc_id, reg_node->diag_id, '*', err,
        reg_node->diag_info.t.reg.reg_bus, reg_node->diag_info.t.reg.reg_addr,
        reg_node->diag_info.t.reg.reg_mask);
    }

    // Register output node
    for (int32_t ch = 0; ch < POC_CHANNEL_NUM; ch++) {
      if (info[n].pchn_mask[ch] == 0) continue;
      for (int32_t err = POC_UV_ERR; err <= POC_TS_ERR; err++) {
        diag_node_info_t *reg_node = cam_diag_get_nodes(1);
        if (NULL == reg_node) {
          vin_err("Failed get diag nodes\n");
          return -1;
        }
        reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, ch + 1, err, info[n].poc_id);
        reg_node->diag_status = 0;
        reg_node->port_mask = info[n].pchn_mask[ch];
        reg_node->diag_type = CAM_DIAG_REG;
        reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
        reg_node->cb_inject = NULL;
        reg_node->test_fault_inject = poc_get_fault_inject_func(err);
        reg_node->fault_clear = NULL;
        reg_node->fault_judging = NULL;
        reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
        reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;
        if (ch < 2) {
          reg_node->diag_info.t.reg.reg_addr = REG_STAT2_L_ADDR;
          reg_node->diag_info.t.reg.reg_mask = BIT(4 * ch + err);
          reg_node->diag_info.t.reg.reg_active = BIT(4 * ch + err);
        } else if (ch < 4 ) {
          reg_node->diag_info.t.reg.reg_addr = REG_STAT2_H_ADDR;
          reg_node->diag_info.t.reg.reg_mask = BIT(4 * ch + err - 8);
          reg_node->diag_info.t.reg.reg_active = BIT(4 * ch + err - 8);
        }
        reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
        vin_dbg("POC%d ID:[%02X] CH:[%d] ERR:[%d] I2C%d:[0x%02X - 0x%02X]\n",
          info[n].poc_id, reg_node->diag_id, ch + 1, err, reg_node->diag_info.t.reg.reg_bus,
          reg_node->diag_info.t.reg.reg_addr, reg_node->diag_info.t.reg.reg_mask);
      if (parent_node)
	cam_diag_add_subnode(parent_node, reg_node);
      else
        cam_diag_node_register(reg_node);
      }
    }
  /* } */

  return 0;
}

#if 0
int32_t max_poc_diag_init(board_info_t *board_info) {
  if (NULL == board_info) {
    vin_err("board_info null!\n");
    return -1;
  }

  poc_diag_info_t poc_info[POC_MAX_NUM] = { 0 };
  for (int32_t n = 0; n < POC_MAX_NUM; n++) {
    poc_info[n].enabled = false;
    poc_info[n].poc_id = n;
  }

  for (int32_t i = 0; i < board_info->port_number; i++) {
    deserial_info_t *deserial_info =  // NOLINTNEXTLINE
      (deserial_info_t *) board_info->sensor_info[i].deserial_info;
    if (deserial_info == NULL)  continue;
    int32_t poc_addr = deserial_info->poc_addr;
    int32_t poc_bus = board_info->sensor_info[i].bus_num;
    int32_t rx = board_info->sensor_info[i].entry_num;
    if (poc_probe(poc_bus, poc_addr) != 0) continue;

    bool match = false;
    for (int32_t n = 0; n < POC_MAX_NUM; n++) {
      if (match)  break;
      if (!poc_info[n].enabled) {
        match = true;
        poc_info[n].enabled = true;
        poc_info[n].rx = rx;
        poc_info[n].dev_addr = poc_addr;
        poc_info[n].bus_num = poc_bus;
      }

      if (poc_info[n].enabled &&
        (poc_addr == poc_info[n].dev_addr) &&
        (poc_bus == poc_info[n].bus_num)) {
        poc_info[n].port_mask |= (1 << board_info->sensor_info[i].deserial_port);
        break;
      }
    }
  }

  return poc_diag_node_init(poc_info);
}
#else
int32_t max_poc_diag_init(deserial_info_t *deserial_info) {
  poc_diag_info_t poc_info = { 0 };
    int32_t poc_addr, poc_bus, rx, link, ch, mask, l = 0;

    if (deserial_info == NULL)  return -1;

    poc_addr = deserial_info->poc_addr;
    poc_bus = deserial_info->bus_num;
    rx = deserial_info->index;

    if (deserial_info->poc_bus == deserial_info->bus_num) {
      if (poc_probe(poc_bus, poc_addr) != 0) return 0;
    } else {
      poc_bus = deserial_info->poc_bus;
    }

    poc_info.enabled = true;
    poc_info.poc_id = rx;
    poc_info.poc_int_gpio = PINT_PIN(deserial_info);
    poc_info.rx = rx;
    poc_info.dev_addr = poc_addr;
    poc_info.bus_num = poc_bus;
    for (int32_t link = 0; link < POC_CHANNEL_NUM; link++) {
	mask = vin_port_mask_of_des(deserial_info, BIT(link));
	if (mask == 0)
		continue;
	ch = POC_LINK_TO_PORT(deserial_info->poc_map, link);
	poc_info.pchn_mask[ch] = mask;
	poc_info.port_mask |= mask;
	l++;
    }

    vin_info("poc%d %d@0x%02x diag %d port: 0x%x[%x %x %x %x]\n",
	rx, poc_bus, poc_addr, l, poc_info.port_mask,
	poc_info.pchn_mask[0], poc_info.pchn_mask[1],
	poc_info.pchn_mask[2], poc_info.pchn_mask[3]);
  return poc_diag_node_init(&poc_info);
}
#endif

static int32_t poc_probe(uint8_t bus_num, uint8_t dev_addr) {
  if ((dev_addr == 0x00) || (dev_addr == 0xff)) return -1;
  int ret = hb_vin_i2c_read_reg8_data8(bus_num, dev_addr, REG_ID_ADDR);
  if (ret == 0x21) return 0;
  return -1;
}

static int32_t poc_uv_fault_inject(struct diag_node_info_s *node, int32_t inject) {
  if (NULL == node) {
    vin_err("Inject request for NULL node\n");
    return -1;
  }

  uint32_t diag_id = node->diag_id;
  int32_t err = DIAG_SUBTYPE(diag_id);

  // CH0: Input, CH1~4: Output
  int32_t ch = DIAG_DEVINDEX(diag_id) & _DIAG_DEV_LINK_MASK;
  uint8_t bus_num = node->diag_info.t.reg.reg_bus;
  uint8_t dev_addr = node->diag_info.t.reg.reg_dev;

  vin_dbg("POC fault inject @0x%X\n. Err: %d, CH: %d, I2C: %d\n",
    diag_id, err, ch, bus_num);

  if (POC_UV_ERR == err) {
    int32_t reg_val = hb_vin_i2c_read_reg8_data8(bus_num, dev_addr, 0x1);
    if (reg_val >= 0) {
      if (inject) {
        reg_val &= ~(1 << (ch - 1));
      } else {
        reg_val |= (1 << (ch - 1));
      }
      int32_t ret = hb_vin_i2c_write_reg8_data8(bus_num, dev_addr, 0x1, reg_val);
      return ret;
    } else {
      vin_err("Failed read POC reg\n");
      return -1;
    }
  }

  vin_err("Invalid err inject request: %d\n", err);
  return -1;
}

/**
 * @brief POC OV fault inject. Both OV[4:1] and OVIN fault bit will be set
 *
 * @param node Diag node
 * @param inject 1 for inject request and 0 for fault clear
 * @return int32_t fault inject result
 */
static int32_t poc_ov_fault_inject(struct diag_node_info_s *node, int32_t inject) {
  if (NULL == node) {
    vin_err("Inject request for NULL node\n");
    return -1;
  }

  uint32_t diag_id = node->diag_id;
  int32_t err = DIAG_SUBTYPE(diag_id);

  // CH0: Input, CH1~4: Output
  int32_t ch = DIAG_DEVINDEX(diag_id) & _DIAG_DEV_LINK_MASK;
  uint8_t bus_num = node->diag_info.t.reg.reg_bus;
  uint8_t dev_addr = node->diag_info.t.reg.reg_dev;

  vin_dbg("POC fault inject @0x%X\n. Err: %d, CH: %d, I2C: %d\n",
    diag_id, err, ch, bus_num);

  if ((POC_OV_ERR == err) || (POC_OVIN_ERR == err)) {
    int32_t reg_val = hb_vin_i2c_read_reg8_data8(bus_num, dev_addr, REG_MASK_ADDR);
    if (reg_val >= 0) {
      int32_t ret = 0;
      if (inject) {
        reg_val |= BIT(7);
        ret |= hb_vin_i2c_write_reg8_data8(bus_num, dev_addr, REG_CONFIG_ADDR, 0x10);
        ret |= hb_vin_i2c_write_reg8_data8(bus_num, dev_addr, REG_MASK_ADDR, reg_val);
      } else {
        reg_val &= ~BIT(7);
        ret |= hb_vin_i2c_write_reg8_data8(bus_num, dev_addr, REG_CONFIG_ADDR, 0x1f);
        ret |= hb_vin_i2c_write_reg8_data8(bus_num, dev_addr, REG_MASK_ADDR, reg_val);
      }
      return ret;
    } else {
      vin_err("Failed read POC reg\n");
      return -1;
    }
  }

  vin_err("Invalid POC err inject request: %d\n", err);
  return -1;
}

static test_fault_inject_t poc_get_fault_inject_func(enum cam_diag_poc_subtype err) {
  if (POC_UV_ERR == err)  return poc_uv_fault_inject;
  if ((POC_OV_ERR == err) || (POC_OVIN_ERR == err))  return poc_ov_fault_inject;
  return NULL;
}

static int32_t mpq_poc_diag_node_init(poc_diag_info_t *info)
{
	int32_t n = 0;
	int32_t gpio_index = info->poc_int_gpio;
	diag_node_info_t *parent_node = NULL;

	if (gpio_index > 0) {
		parent_node = cam_diag_get_nodes(1);
		if (parent_node) {
			parent_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, 0xF, POC_INT_ERR, info[n].poc_id);
			parent_node->port_mask = info[n].port_mask;
			parent_node->diag_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_flag = DIAG_MON_START;
			parent_node->diag_info.t.gpio.gpio_type = CAM_GPIO_TYPE(gpio_index);
			parent_node->diag_info.t.gpio.gpio_index = (uint32_t)gpio_index;
			parent_node->diag_info.t.gpio.gpio_active = 0;
			parent_node->diag_info.t.gpio.gpio_count = 3;
			cam_diag_node_register(parent_node);
			vin_dbg("POC%d INT: %d, gpio_type %d, gpio_active %d\n",
				info[n].poc_id,
				parent_node->diag_info.t.gpio.gpio_index,
				parent_node->diag_info.t.gpio.gpio_type,
				parent_node->diag_info.t.gpio.gpio_active);
		}
	}

	// Register input node
	for (int32_t ch = 0; ch < POC_CHANNEL_NUM; ch++) {
		if (info[n].pchn_mask[ch] == 0) continue;
		for (int32_t err = POC_UVIN_ERR; err <= POC_OVIN_ERR; err++) {
			diag_node_info_t *reg_node = cam_diag_get_nodes(1);
			if (NULL == reg_node) {
				vin_err("Failed get diag nodes\n");
				return -1;
			}
			reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, ch + 1, err, info[n].poc_id);
			reg_node->diag_status = 0;
			reg_node->port_mask = info[n].pchn_mask[ch];
			reg_node->diag_type = CAM_DIAG_REG;
			reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
			reg_node->cb_inject = NULL;
			reg_node->test_fault_inject = poc_get_fault_inject_func(err);
			reg_node->fault_clear = NULL;
			reg_node->fault_judging = NULL;
			reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
			reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;

			reg_node->diag_info.t.reg.reg_addr = MPQ_REG_GLOBAL_STATE_REPORT;
			reg_node->diag_info.t.reg.reg_mask = BIT(6 + err - POC_UVIN_ERR - ch * 2);
			reg_node->diag_info.t.reg.reg_active = BIT(6 + err - POC_UVIN_ERR - ch * 2);

			reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
			vin_dbg("POC%d ID:[%02X] CH:[%d] ERR:[%d] I2C%d:[0x%02X - 0x%02X]\n",
			info[n].poc_id, reg_node->diag_id, ch + 1, err, reg_node->diag_info.t.reg.reg_bus,
			reg_node->diag_info.t.reg.reg_addr, reg_node->diag_info.t.reg.reg_mask);
			if (parent_node)
				cam_diag_add_subnode(parent_node, reg_node);
			else
				cam_diag_node_register(reg_node);
		}
	}

	// Register ov node
	for (int32_t ch = 0; ch < POC_CHANNEL_NUM; ch++) {
		if (info[n].pchn_mask[ch] == 0) continue;
		diag_node_info_t *reg_node = cam_diag_get_nodes(1);
		if (NULL == reg_node) {
			vin_err("Failed get diag nodes\n");
			return -1;
		}
		reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, ch + 1, POC_OV_ERR, info[n].poc_id);
		reg_node->diag_status = 0;
		reg_node->port_mask = info[n].pchn_mask[ch];
		reg_node->diag_type = CAM_DIAG_REG;
		reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
		reg_node->cb_inject = NULL;
		reg_node->test_fault_inject = poc_get_fault_inject_func(POC_OV_ERR);
		reg_node->fault_clear = NULL;
		reg_node->fault_judging = NULL;
		reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
		reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;

		reg_node->diag_info.t.reg.reg_addr = MPQ_REG_CHN_STATE_REPORT_II;
		reg_node->diag_info.t.reg.reg_mask = (BIT(7) | BIT(6)) >> (ch * 2);
		reg_node->diag_info.t.reg.reg_active = (BIT(7) | BIT(6)) >> (ch * 2);

		reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
		vin_dbg("POC%d ID:[%02X] CH:[%d] ERR:[%d] I2C%d:[0x%02X - 0x%02X]\n",
		info[n].poc_id, reg_node->diag_id, ch + 1, POC_OV_ERR, reg_node->diag_info.t.reg.reg_bus,
		reg_node->diag_info.t.reg.reg_addr, reg_node->diag_info.t.reg.reg_mask);

		if (parent_node)
			cam_diag_add_subnode(parent_node, reg_node);
		else
			cam_diag_node_register(reg_node);
	}

	// Register oc node
	for (int32_t ch = 0; ch < POC_CHANNEL_NUM; ch++) {
		if (info[n].pchn_mask[ch] == 0) continue;
		diag_node_info_t *reg_node = cam_diag_get_nodes(1);
		if (NULL == reg_node) {
			vin_err("Failed get diag nodes\n");
			return -1;
		}
		reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, ch + 1, POC_OC_ERR, info[n].poc_id);
		reg_node->diag_status = 0;
		reg_node->port_mask = info[n].pchn_mask[ch];
		reg_node->diag_type = CAM_DIAG_REG;
		reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
		reg_node->cb_inject = NULL;
		reg_node->test_fault_inject = poc_get_fault_inject_func(POC_OC_ERR);
		reg_node->fault_clear = NULL;
		reg_node->fault_judging = NULL;
		reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
		reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;

		reg_node->diag_info.t.reg.reg_addr = MPQ_REG_CHN_STATE_REPORT_I;
		reg_node->diag_info.t.reg.reg_mask = (BIT(7) | BIT(6)) >> (ch * 2);
		reg_node->diag_info.t.reg.reg_active = (BIT(7) | BIT(6)) >> (ch * 2);

		reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
		vin_dbg("POC%d ID:[%02X] CH:[%d] ERR:[%d] I2C%d:[0x%02X - 0x%02X]\n",
		info[n].poc_id, reg_node->diag_id, ch + 1, POC_OC_ERR, reg_node->diag_info.t.reg.reg_bus,
		reg_node->diag_info.t.reg.reg_addr, reg_node->diag_info.t.reg.reg_mask);

		if (parent_node)
			cam_diag_add_subnode(parent_node, reg_node);
		else
			cam_diag_node_register(reg_node);
	}

	// Register ts node
	for (int32_t ch = 0; ch < POC_CHANNEL_NUM; ch++) {
		if (info[n].pchn_mask[ch] == 0) continue;
		diag_node_info_t *reg_node = cam_diag_get_nodes(1);
		if (NULL == reg_node) {
			vin_err("Failed get diag nodes\n");
			return -1;
		}
		reg_node->diag_id = CAM_POC_DIAG_ID(info[n].rx, ch + 1, POC_TS_ERR, info[n].poc_id);
		reg_node->diag_status = 0;
		reg_node->port_mask = info[n].pchn_mask[ch];
		reg_node->diag_type = CAM_DIAG_REG;
		reg_node->diag_flag = DIAG_REPORT_EN | DIAG_MON_START;
		reg_node->cb_inject = NULL;
		reg_node->test_fault_inject = poc_get_fault_inject_func(POC_TS_ERR);
		reg_node->fault_clear = NULL;
		reg_node->fault_judging = NULL;
		reg_node->diag_info.t.reg.reg_bus = info[n].bus_num;
		reg_node->diag_info.t.reg.reg_dev = info[n].dev_addr;

		reg_node->diag_info.t.reg.reg_addr = MPQ_REG_CHN_STATE_REPORT_I;
		reg_node->diag_info.t.reg.reg_mask = (BIT(3) | BIT(2)) >> (ch * 2);
		reg_node->diag_info.t.reg.reg_active = (BIT(3) | BIT(2)) >> (ch * 2);

		reg_node->diag_info.t.reg.reg_type = DIAG_REG_TYPE(BIT_TYPE, REG8_VAL8);
		vin_dbg("POC%d ID:[%02X] CH:[%d] ERR:[%d] I2C%d:[0x%02X - 0x%02X]\n",
		info[n].poc_id, reg_node->diag_id, ch + 1, POC_TS_ERR, reg_node->diag_info.t.reg.reg_bus,
		reg_node->diag_info.t.reg.reg_addr, reg_node->diag_info.t.reg.reg_mask);

		if (parent_node)
			cam_diag_add_subnode(parent_node, reg_node);
		else
			cam_diag_node_register(reg_node);
	}


  return 0;
}

int32_t mpq_poc_diag_init(deserial_info_t *deserial_info)
{
	poc_diag_info_t poc_info = { 0 };
	int32_t poc_addr, poc_bus, rx, link, ch, mask, l = 0;

    	if (deserial_info == NULL)  return -1;

	poc_addr = deserial_info->poc_addr;
	poc_bus = deserial_info->bus_num;
	rx = deserial_info->index;

	poc_info.enabled = true;
	poc_info.poc_id = rx;
	poc_info.poc_int_gpio = PINT_PIN(deserial_info);
	poc_info.rx = rx;
	poc_info.dev_addr = poc_addr;
	poc_info.bus_num = poc_bus;
	for (int32_t link = 0; link < POC_CHANNEL_NUM; link++) {
		mask = vin_port_mask_of_des(deserial_info, BIT(link));
		if (mask == 0)
			continue;
		ch = POC_LINK_TO_PORT(deserial_info->poc_map, link);
		poc_info.pchn_mask[ch] = mask;
		poc_info.port_mask |= mask;
		l++;
	}

	vin_info("poc%d %d@0x%02x diag %d port: 0x%x[%x %x]\n",
		rx, poc_bus, poc_addr, l, poc_info.port_mask,
		poc_info.pchn_mask[0], poc_info.pchn_mask[1]);
	return mpq_poc_diag_node_init(&poc_info);
}

#endif // CAMERA_FRAMEWORK_HBN && CAM_DIAG
