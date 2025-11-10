/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __MIPI_PHY_WRAP_H__
#define __MIPI_PHY_WRAP_H__

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#include "mipi_phy_wrap_reg_j6e.h"
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "mipi_phy_wrap_reg_j6p.h"
#else
#include "mipi_phy_wrap_reg_j6b.h"
#endif

#ifndef osdev_pre
#define osdev_pre	"[PHY][WRAP]"
#endif
#include "../hobot_mipi_osal.h"

/*phy wrapper register value definition*/
#define RX_FORCE_MODE_EN    0x1F
#define RX_FORCE_MODE_DIS   0x0

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_phy_wrap_inf(format, ...) \
		mipi_info(NULL, format "\n", ##__VA_ARGS__)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_phy_wrap_err(format, ...) \
		mipi_err(NULL, format "\n", ##__VA_ARGS__)

/* phy wrap apis */
void mipi_phy_wrap_write_field(void *reg_base, enum mipi_phy_wrap_field_name field, uint32_t field_value);
void mipi_phy_wrap_write_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg, uint32_t value);
void __iomem * mipi_phy_wrap_get_phy_base(void);
int32_t mipi_phy_wrap_idi_enable(int32_t rx_id, int32_t enable);
int8_t mipi_phy_wrap_id_get(uint32_t rx_id);
int8_t mipi_phy_wrap_rxid_get(uint8_t phy_id);

#endif /*__MIPI_PHY_WRAP_H__*/
