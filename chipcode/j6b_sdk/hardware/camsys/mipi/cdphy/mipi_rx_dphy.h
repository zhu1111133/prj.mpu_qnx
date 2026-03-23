/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */
#ifndef __MIPI_RX_DPHY_H__
#define __MIPI_RX_DPHY_H__

#include "mipi_rx_dphy_reg_v7.04a.h"

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS] ## violation reason SYSSW_V_5.6_01
typedef void (*set_test_code)(uint8_t id, void *regbase, uint16_t testcode, uint8_t testdata);
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS] ## violation reason SYSSW_V_5.6_01
typedef uint32_t (*get_test_code)(uint8_t id, void *regbase, uint16_t testcode);

uint32_t mipi_rx_dphy_clk_range(uint8_t id, uint32_t mipiclk, uint32_t *oscfreq_target, uint32_t *hsfreq_range);
int32_t  mipi_rx_dphy_initialize(uint8_t port, void *regbase, uint16_t mipiclk, uint16_t lane, uint16_t settle,
				 set_test_code set_cb);
extern void  mipi_rx_dphy_force_rx_mode(uint8_t id, bool enable);
#endif//_MIPI_RX_DPHY_H__

