/*
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_vin_vcon_dev.c
 *
 * @NO{S10E01C02}
 * @ASIL{B}
 */

#include "hobot_vin_vcon_ops.h"
#include "hobot_vin_vcon_dev.h"
#include "hobot_vin_vcon_dev_os.h"

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief vin vcon device gpio attr init from dts
 *
 * @param[in] vcon: vin vcon device struct
 *
 * @return valid mask of attr valid
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hobot_vin_vcon_probe_attr_init_gpio(struct vcon_device_s *vcon)
{
	uint32_t valid = 0U;
	struct vcon_attr_s *info = &vcon->info;

	valid |= hobot_vin_vcon_of_read_array(vcon, "gpio_poc", &info->gpios[VGPIO_POC_BASE],
			(uint32_t)VGPIO_POC_NUM, VCON_ATTR_INVGPIO, VCON_ATTR_V_GPIO_POC);
	valid |= hobot_vin_vcon_of_read_array(vcon, "gpio_des", &info->gpios[VGPIO_DES_BASE],
			(uint32_t)VGPIO_DES_NUM, VCON_ATTR_INVGPIO, VCON_ATTR_V_GPIO_DES);
	valid |= hobot_vin_vcon_of_read_array(vcon, "gpio_ser", &info->gpios[VGPIO_SER_BASE],
			(uint32_t)VGPIO_SER_NUM, VCON_ATTR_INVGPIO, VCON_ATTR_V_GPIO_SER);
	valid |= hobot_vin_vcon_of_read_array(vcon, "gpio_oth", &info->gpios[VGPIO_OTH_BASE],
			(uint32_t)VGPIO_OTH_NUM, VCON_ATTR_INVGPIO, VCON_ATTR_V_GPIO_OTH);
	valid |= hobot_vin_vcon_of_read_array(vcon, "sensor_err", info->sensor_err,
			VCON_SENSOR_ERR_MAX, VCON_ATTR_INVALID, VCON_ATTR_V_SENSOR_ERR);
	valid |= hobot_vin_vcon_of_read_array(vcon, "lpwm_chn", info->lpwm_chn,
			VCON_LPWM_CHN_MAX, VCON_ATTR_INVALID, VCON_ATTR_V_LPWM);

	return valid;
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief vin vcon device attr init from dts
 *
 * @param[in] vcon: vin vcon device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t hobot_vin_vcon_probe_attr_init(struct vcon_device_s *vcon)
{
	uint32_t ret, valid = 0U;
	int32_t tmp[3];
	struct vcon_attr_s *info = &vcon->info;
	struct vin_vcon_os_dev *dev = &vcon->osdev;

	(void)hobot_vin_vcon_of_read_array(vcon, "type", &info->vcon_type, 1U, (int32_t)VCON_SELF, 0U);
	if ((info->vcon_type == (int32_t)VCON_MAIN) || (info->vcon_type == (int32_t)VCON_FOLLOW)) {
		ret = hobot_vin_vcon_of_read_array(vcon, "link", &info->vcon_link, 1U, VCON_ATTR_INVALID, 0U);
		if (ret == 0U) {
			vcon_err(dev, "no link config for type %d error\n",
				info->vcon_type);
		} else if (info->vcon_link == vcon->index) {
			vcon_err(dev, "link %d self for type %d error\n",
				info->vcon_link, info->vcon_type);
		} else if (info->vcon_link > (int32_t)VCON_DEV_MAX_NUM) {
			vcon_err(dev, "link %d over max %d for type %d error\n",
				info->vcon_link, VCON_DEV_MAX_NUM, info->vcon_type);
		} else {
			valid |= VCON_ATTR_V_TYPE;
		}
	} else if (info->vcon_type != (int32_t)VCON_SELF) {
		vcon_info(dev, "type %d invalid force to self\n",
			info->vcon_type);
		info->vcon_type = (int32_t)VCON_SELF;
		valid |= VCON_ATTR_V_TYPE;
	} else {
		valid |= VCON_ATTR_V_TYPE;
	}
	/* bus */
	valid |= hobot_vin_vcon_of_read_array(vcon, "bus", tmp,
			2U, VCON_ATTR_INVALID, VCON_ATTR_V_BUS_MAIN);
	info->bus_main = tmp[0];
	info->bus_second = tmp[1];
	if (info->bus_second != VCON_ATTR_INVALID)
		valid |= VCON_ATTR_V_BUS_SEC;

	/* mipi */
	valid |= hobot_vin_vcon_of_read_array(vcon, "rx_phy", tmp,
			3U, VCON_ATTR_INVALID, VCON_ATTR_V_MIPI_RX);
	info->rx_phy_mode = tmp[0];
	info->rx_phy_index = tmp[1];
	info->rx_phy_link = tmp[2];
	valid |= hobot_vin_vcon_of_read_array(vcon, "tx_phy", tmp,
			3U, VCON_ATTR_INVALID, VCON_ATTR_V_MIPI_TX);
	info->tx_phy_mode = tmp[0];
	info->tx_phy_index = tmp[1];
	info->tx_phy_link = tmp[2];

	/* gpio */
	valid |= hobot_vin_vcon_probe_attr_init_gpio(vcon);

	info->attr_valid = (int32_t)valid;
	return 0;
}

