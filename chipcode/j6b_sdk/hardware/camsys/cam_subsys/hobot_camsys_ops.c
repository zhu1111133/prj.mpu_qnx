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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_fusa_passwd(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_passwd(map, cfg);
			break;
		case CPEL_TOP_REG:
		case CPEL_1_TOP_REG:
			cpel_set_passwd(map, cfg);
			break;
		case CAM_CMM_REG:
			cam_cmm_set_passwd(map, cfg);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_fusa_passwd);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_ipi_mission_mask(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_mission_mask(map, cfg);
			break;
		case CPEL_TOP_REG:
			cpel_set_mission1_mask(map, cfg);
			break;
		case CPEL_1_TOP_REG:
			cpel_set_mission2_mask(map, cfg);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_ipi_mission_mask);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_ipi_mission_set(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_mission_set(map, cfg);
			break;
		case CPEL_TOP_REG:
			cpel_set_mission1_set(map, cfg);
			break;
		case CPEL_1_TOP_REG:
			cpel_set_mission2_set(map, cfg);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_ipi_mission_set);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 camsys_get_ipi_mission_status(u32 hw_id, u8 clear)
{
	u32 status = 0;
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return status;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			status = cpe_get_mission_status(map, clear);
			break;
		case CPEL_TOP_REG:
			status = cpel_get_mission1_status(map, clear);
			break;
		case CPEL_1_TOP_REG:
			status = cpel_get_mission2_status(map, clear);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}

	return status;
}
EXPORT_SYMBOL(camsys_get_ipi_mission_status);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_rx_diag_mask(u32 hw_id, u32 mask)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_rx_diag_mask(map, mask);
			break;
		case CPEL_TOP_REG:
			cpel_set_rx0_diag_mask(map, mask);
			break;
		case CPEL_1_TOP_REG:
			cpel_set_rx1_diag_mask(map, mask);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_rx_diag_mask);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_tx_fun(u32 tx_index, u32 cfg)
{
	struct regmap *map;

	if (tx_index >= MAX_TX_NUM) {
		vio_err("%s: tx_index %d is beyond [0, %d)\n", __func__, tx_index, MAX_TX_NUM);
		return;
	}

	map = camsys_get_regmap(CAM_SYS_REG);
	if (map == NULL) {
		vio_err("%s: cam sys regmap is NULL\n", __func__);
		return;
	}

	if (tx_index == 0u)
		tx0_set_fun_sel(map, cfg);
	else
		tx1_set_fun_sel(map, cfg);
}
EXPORT_SYMBOL(camsys_set_tx_fun);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_wt_ctrl(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_wt_ctrl(map, cfg);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_wt_ctrl);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_wt_thres(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_wt_thres(map, cfg);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_wt_thres);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_wt_reset(u32 hw_id, u32 cfg)
{
	struct regmap *map;

	map = camsys_get_regmap(hw_id);
	if (map == NULL) {
		vio_err("%s: cpe%d regmap is NULL\n", __func__, hw_id);
		return;
	}

	switch (hw_id) {
		case CPE0_TOP_REG:
		case CPE1_TOP_REG:
		case CPE2_TOP_REG:
		case CPE3_TOP_REG:
			cpe_set_wt_rst(map, cfg);
			osal_udelay(10);
			cpe_set_wt_rst(map, 0u);
			break;
		default:
			vio_err("%s: hw_id %d is invalid\n", __func__, hw_id);
			break;
	}
}
EXPORT_SYMBOL(camsys_set_wt_reset);

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static u32 g_alias_id[] = {0, 1, 2, 3};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 camsys_get_alias_id(u32 hw_id)
{
	u32 alias_id;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (hw_id > CPE3_TOP_REG)
		alias_id = hw_id;
	else
		alias_id = g_alias_id[hw_id];
#else
	alias_id = hw_id;
#endif
	vio_dbg("%s: hw_id %d -> alias_id %d\n", __func__, hw_id, alias_id);

	return alias_id;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 camsys_get_hw_id(u32 alias_id)
{
	u32 hw_id = 0u;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (alias_id > CPE3_TOP_REG) {
		hw_id = alias_id;
	} else {
		for (u32 i = 0u; i <= CPE3_TOP_REG; i++) {
			if (alias_id == g_alias_id[i]) {
				hw_id = i;
				break;
			}
		}
	}
#else
	hw_id = alias_id;
#endif
	vio_info("%s: alias_id %d -> hw_id %d\n", __func__, alias_id, hw_id);

	return hw_id;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void camsys_set_alias_id(u32 pg_map)
{
	if ((pg_map & CPE2_PG) != 0u) {
		g_alias_id[2] = INVALID_ALIAS_ID;
		vio_info("%s: CPE2 is disable\n", __func__);
	}
	if ((pg_map & CPE1_PG) != 0u) {
		g_alias_id[1] = INVALID_ALIAS_ID;
		g_alias_id[2] = 1;
		vio_info("%s: CPE1 is disable\n", __func__);
	}

	if ((pg_map & CPE0_PG) != 0u) {
		g_alias_id[0] = INVALID_ALIAS_ID;
		g_alias_id[1] = 0;
		g_alias_id[2] = 1;
		vio_info("%s: CPE0 is disable\n", __func__);
	}
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
void camsys_mutex_lock()
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	if (camsys_dev == NULL) {
		vio_err("%s: camsys_dev is NULL\n", __func__);
		return;
	}
	osal_mutex_lock(&camsys_dev->dphy_mutex_lock);
	return;
}

void camsys_mutex_unlock()
{
	struct j6_camsys_dev *camsys_dev;

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	if (camsys_dev == NULL) {
		vio_err("%s: camsys_dev is NULL\n", __func__);
		return;
	}

	osal_mutex_unlock(&camsys_dev->dphy_mutex_lock);
	return;
}
#endif


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_cmm_txpll_mission2_mask(u32 tx_index, uint32_t enable)
{
	struct regmap *map;
	struct j6_camsys_dev *camsys_dev;
	u32 mask = 0;

	if (tx_index >= MAX_TX_NUM) {
		vio_err("%s: tx_index %d is beyond [0, %d)\n", __func__, tx_index, MAX_TX_NUM);
		return;
	}

	camsys_dev = camsys_get_drvdata(CAM_HW_ID);
	if (camsys_dev == NULL) {
		vio_err("%s: camsys_dev is NULL\n", __func__);
		return;
	}

	map = camsys_get_regmap(CAM_CMM_REG);
	if (map == NULL) {
		vio_err("%s: cam cmm regmap is NULL\n", __func__);
		return;
	}

	cam_cmm_set_passwd(map, CAM_CMM_PASSWD);

	osal_spin_lock(&camsys_dev->slock);
	mask = cam_cmm_get_mission2_mask(map);
	if (enable) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
		mask &= ~BIT(tx_index);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
		mask |= BIT(tx_index);
	}
	cam_cmm_set_mission2_mask(map, mask);
	osal_spin_unlock(&camsys_dev->slock);
}
EXPORT_SYMBOL(camsys_set_cmm_txpll_mission2_mask);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void camsys_set_cmm_txpll_mission2_set(u32 tx_index)
{
	struct regmap *map;

	if (tx_index >= MAX_TX_NUM) {
		vio_err("%s: tx_index %d is beyond [0, %d)\n", __func__, tx_index, MAX_TX_NUM);
		return;
	}

	map = camsys_get_regmap(CAM_CMM_REG);
	if (map == NULL) {
		vio_err("%s: cam cmm regmap is NULL\n", __func__);
		return;
	}

	cam_cmm_set_passwd(map, CAM_CMM_PASSWD);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason  SYSSW_V_10.3_01
	cam_cmm_set_mission2_set(map, BIT(tx_index));
}
EXPORT_SYMBOL(camsys_set_cmm_txpll_mission2_set);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 camsys_get_cmm_txpll_mission2_stats(u8 clear)
{
	u32 status = 0;
	struct regmap *map;

	map = camsys_get_regmap(CAM_CMM_REG);
	if (map == NULL) {
		vio_err("%s: cam cmm regmap is NULL\n", __func__);
		return status;
	}

	cam_cmm_set_passwd(map, CAM_CMM_PASSWD);
	status = cam_cmm_get_mission2_status(map, clear);

	return status;
}
EXPORT_SYMBOL(camsys_get_cmm_txpll_mission2_stats);