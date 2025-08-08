/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "hobot_dev_camsys.h"
#include "hobot_camsys_ops.h"
#include "camsys_hw_api.h"
#include "vio_config.h"

#define CPE0_ID 0u
#define CPE1_ID 1u
#define CPEL_ID 4u

/**
 * Purpose: point to camsys device struct, for extern interface
 * Range: hobot_dev_camsys.c
 * Attention: NA
 */
static struct j6_camsys_dev *g_camsys_dev;

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct j6_camsys_dev *camsys_get_drvdata(u32 hw_id)
{
	if (hw_id >= CAM_MAX_HW_ID)
		return NULL;

	return g_camsys_dev;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief save camsys device piont;
 * @param[in] *camsys: piont to struct j6_camsys_dev;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void camsys_set_drvdata(struct j6_camsys_dev *camsys)
{
	g_camsys_dev = camsys;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_fusa_passwd(u32 rx_index, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		cpe_set_passwd(camsys_dev->map[CPE0_TOP_REG], cfg);
		break;
	case CPE1_ID:
		cpe_set_passwd(camsys_dev->map[CPE1_TOP_REG], cfg);
		break;
	case CPEL_ID:
		cpel_set_passwd(camsys_dev->map[CPEL_TOP_REG], cfg);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
}
EXPORT_SYMBOL(camsys_set_fusa_passwd);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_ipi_mission_mask(u32 rx_index, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		cpe_set_mission_mask(camsys_dev->map[CPE0_TOP_REG], cfg);
		break;
	case CPE1_ID:
		cpe_set_mission_mask(camsys_dev->map[CPE1_TOP_REG], cfg);
		break;
	case CPEL_ID:
		cpel_set_mission_mask(camsys_dev->map[CPEL_TOP_REG], cfg);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
}
EXPORT_SYMBOL(camsys_set_ipi_mission_mask);

u32 camsys_get_ipi_mission_mask(u32 rx_index)
{
	struct j6_camsys_dev *camsys_dev;
	u32 mask = 0U;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		mask = cpe_get_mission_mask(camsys_dev->map[CPE0_TOP_REG]);
		break;
	case CPE1_ID:
		mask = cpe_get_mission_mask(camsys_dev->map[CPE1_TOP_REG]);
		break;
	case CPEL_ID:
		mask = cpel_get_mission_mask(camsys_dev->map[CPEL_TOP_REG]);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
	return mask;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_ipi_mission_set(u32 rx_index, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		cpe_set_mission_set(camsys_dev->map[CPE0_TOP_REG], cfg);
		break;
	case CPE1_ID:
		cpe_set_mission_set(camsys_dev->map[CPE1_TOP_REG], cfg);
		break;
	case CPEL_ID:
		cpel_set_mission_set(camsys_dev->map[CPEL_TOP_REG], cfg);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
}
EXPORT_SYMBOL(camsys_set_ipi_mission_set);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 camsys_get_ipi_mission_status(u32 rx_index, u8 clear)
{
	u32 status = 0;
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		status = cpe_get_mission_status(camsys_dev->map[CPE0_TOP_REG], clear);
		break;
	case CPE1_ID:
		status = cpe_get_mission_status(camsys_dev->map[CPE1_TOP_REG], clear);
		break;
	case CPEL_ID:
		status = cpel_get_mission_status(camsys_dev->map[CPEL_TOP_REG], clear);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}

	return status;
}
EXPORT_SYMBOL(camsys_get_ipi_mission_status);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_rx_diag_mask(u32 rx_index, u32 mask)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		cpe_set_rx_diag_mask(camsys_dev->map[CPE0_TOP_REG], mask);
		break;
	case CPE1_ID:
		cpe_set_rx_diag_mask(camsys_dev->map[CPE1_TOP_REG], mask);
		break;
	case CPEL_ID:
		cpel_set_rx_diag_mask(camsys_dev->map[CPEL_TOP_REG], mask);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
}
EXPORT_SYMBOL(camsys_set_rx_diag_mask);

u32 camsys_get_rx_diag_mask(u32 rx_index)
{
	struct j6_camsys_dev *camsys_dev;
	u32 mask = 0U;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	switch (rx_index) {
	case CPE0_ID:
		mask = cpe_get_rx_diag_mask(camsys_dev->map[CPE0_TOP_REG]);
		break;
	case CPE1_ID:
		mask = cpe_get_rx_diag_mask(camsys_dev->map[CPE1_TOP_REG]);
		break;
	case CPEL_ID:
		mask = cpel_get_rx_diag_mask(camsys_dev->map[CPEL_TOP_REG]);
		break;
	default:
		vio_err("%s: rx_index %d is invalid\n", __func__, rx_index);
		break;
	}
	return mask;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_tx_fun(u32 tx_index, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	if (tx_index == 0u)
		tx0_set_fun_sel(camsys_dev->map[CAM_SYS_REG], cfg);
	else if (tx_index == 1u)
		tx1_set_fun_sel(camsys_dev->map[CAM_SYS_REG], cfg);
	else
	 	vio_err("%s: rx_index %d is invalid\n", __func__, tx_index);
}
EXPORT_SYMBOL(camsys_set_tx_fun);

void camsys_set_wt_ctrl(u32 hw_id, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	cpe_set_wt_ctrl(camsys_dev->map[CPE0_TOP_REG + hw_id], cfg);
}
EXPORT_SYMBOL(camsys_set_wt_ctrl);

void camsys_set_wt_thres(u32 hw_id, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	cpe_set_wt_thres(camsys_dev->map[CPE0_TOP_REG + hw_id], cfg);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_wt_reset(u32 hw_id, u32 cfg)
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	cpe_set_wt_rst(camsys_dev->map[CPE0_TOP_REG + hw_id], cfg);
	osal_udelay(10);
	cpe_set_wt_rst(camsys_dev->map[CPE0_TOP_REG + hw_id], 0u);
}
EXPORT_SYMBOL(camsys_set_wt_reset);