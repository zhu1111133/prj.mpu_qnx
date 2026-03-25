//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdint.h>
#include "camera_log.h"
#include "vpf_data_info.h"
#include "camera_mod_txser.h"
#include "hb_camera_error.h"

#include "mcu_camera_txser.h"
#include "mcu_camera_list.h"


int32_t camera_txser_ops_bind(txser_info_t *txs_if)
{
	int32_t ret = RET_OK;

	return ret;
}

int32_t camera_txser_config_parse(txser_config_t *cfg, vcon_attr_t *vcon, txser_info_t *txs_if)
{
	int32_t ret = RET_OK;
	int32_t i;

	if ((cfg == NULL) || (vcon == NULL) || (txs_if == NULL))
		return -RET_ERROR;

	txs_if->index = vcon->tx_phy_index;
	txs_if->bus_type = I2C_BUS;
	if ((cfg->bus_select == 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_MAIN) != 0)) {
		txs_if->bus_num = vcon->bus_main;
	} else if ((cfg->bus_select != 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_SEC) != 0)) {
		txs_if->bus_num = vcon->bus_second;
	} else {
		cam_err("vcon no valid %s bus attr error\n", (cfg->bus_select) ? "second" : "main");
		return -1;
	}
	txs_if->txser_addr = cfg->addr;
	txs_if->lane_mode = cfg->lane_mode;

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	txs_if->gpio_num = 0;
	if ((cfg->gpio_enable != 0U) && ((cfg->gpio_enable & BIT(31)) != 0U)) {
		if ((vcon->attr_valid & VCON_ATTR_V_GPIO_SER) == 0) {
			cam_err("vcon no valid ser 0x%x gpio attr error\n",
				cfg->gpio_enable);
			return -1;
		}
		for (i = VGPIO_SER_BASE; i < (VGPIO_SER_BASE + VGPIO_SER_NUM); i++) {
			if ((cfg->gpio_enable & BIT(i - VGPIO_SER_BASE)) == 0U)
				continue;
			if (vcon->gpios[i] != 0) {
				txs_if->gpio_pin[txs_if->gpio_num] = vcon->gpios[i];
				txs_if->gpio_level[txs_if->gpio_num] =
					(cfg->gpio_level & BIT(i - VGPIO_SER_BASE)) ? 1 : 0;
				txs_if->gpio_num++;
			}
		}
		if (txs_if->gpio_num == 0) {
			cam_warn("vcon no such ser 0x%x gpio attr\n", cfg->gpio_enable);
		}
	}
#endif
	txs_if->txser_name = cfg->name;
	txs_if->bus_timeout = cfg->bus_timeout;
	if (cfg->reset_delay == 0) {
		cfg->reset_delay = 20;
	}
	txs_if->reset_delay = cfg->reset_delay;
	txs_if->txser_attr = cfg->flags;
	txs_if->gpio_enable = cfg->gpio_enable;
	txs_if->gpio_levels = cfg->gpio_level;

	return ret;
}

int32_t camera_txser_init(txser_info_t *txs_if)
{
	int32_t ret;
	int32_t gpio_done = 0;
	int32_t tindex;
	char *tname;
	txser_module_t *m;

	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -RET_ERROR;
	tindex = txs_if->index;
	tname = txs_if->txser_name;
	m = TXSER_MODULE_T(txs_if->txser_ops);
	if (m->init == NULL) {
		cam_err("txser%d %s module init call invalid error\n", tindex, tname);
		return -RET_ERROR;
	}
	ret = m->init(txs_if);
	if (ret < 0) {
		cam_err("txser%d %s init error %d\n", tindex, tname, ret);
		return -RET_ERROR;
	}
	return ret;
}

int32_t camera_txser_deinit(txser_info_t *txs_if)
{
	int32_t ret = 0;
	int32_t tindex;
	char *tname;
	txser_module_t *m;

	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -RET_ERROR;
	tindex = txs_if->index;
	tname = txs_if->txser_name;
	m = TXSER_MODULE_T(txs_if->txser_ops);
	if (m->deinit != NULL)
		ret = m->deinit(txs_if);
	return ret;
}

