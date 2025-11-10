/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */

#ifdef __QNX__
#include "camsys.h"
#endif
#include "mipi_phy_wrap.h"
#include "../hobot_mipi_phy_ops.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct reg_def_s mipi_phy_wrap_regs[MIPI_PHY_WRAP_REG_CNT] = MIPI_PHY_WRAP_REGS_ARRAYS;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static const struct reg_field_def_s mipi_phy_wrap_fields[MIPI_PHY_WRAP_REG_FIELD_CNT] = MIPI_PHY_WRAP_FIELDS_ARRAYS;
/************************************************
 * Utility
 ************************************************/
/************************************************
 * Functions
 ************************************************/
/*
 * description: reg field write function for mipi_phy_wrap
 * param {void} *reg_base, reg base pointer
 * param {enum mipi_phy_wrap_field_name} field, enum of mipi phy wrap field
 * param {uint32_t} field value
 * return {*}
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_phy_wrap_write_field(void *reg_base, enum mipi_phy_wrap_field_name field, uint32_t field_value)
{
#ifndef DEBUG_ONLY
	uint32_t						val = 0;
#endif
	const struct reg_field_def_s	*info = NULL;

	if (reg_base == NULL) {
		mipi_phy_wrap_err("reg_base is NULL");
		return;
	}
	if (field >= MIPI_PHY_WRAP_REG_FIELD_CNT) {
		mipi_phy_wrap_err("Unsupported field enum: %d", field);
		return;
	}

	info = &mipi_phy_wrap_fields[field];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	mipi_write_field(reg_base, info->reg, info->offset, (uint32_t)info->length, field_value);
}

#if 0
/*
 * description: read reg field function for mipi_phy_wrap
 * param {void} *reg_base, reg base pointer
 * param {enum mipi_phy_wrap_field_name} field, enum of mipi phy wrap field
 * return {uint32_t} field value
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
uint32_t mipi_phy_wrap_read_field(void *reg_base, enum mipi_phy_wrap_field_name field)
{
	uint32_t 						val = 0;
	const struct reg_field_def_s	*info = NULL;

	if (reg_base == NULL) {
		mipi_phy_wrap_err("reg_base is NULL");
		return 0;
	}
	if (field >= MIPI_PHY_WRAP_REG_FIELD_CNT) {
		mipi_phy_wrap_err("Unsupported field enum: %d", field);
		return 0;
	}

	info = &mipi_phy_wrap_fields[field];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	mipi_read_field(reg_base, info->reg, info->offset, (uint32_t)info->length);
	return val;
}
#endif
/*
 * description: reg write function for mipi_phy_wrap
 * param {void} *reg_base, reg base pointer
 * param {enum mipi_phy_wrap_reg_name} reg, enum of mipi phy wrap reg
 * param {uint32_t} value, register value
 * return {*}
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_phy_wrap_write_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg, uint32_t value)
{

	if (reg_base == NULL) {
		mipi_phy_wrap_err("reg_base is NULL");
		return;
	}
	if (reg >= MIPI_PHY_WRAP_REG_CNT) {
		mipi_phy_wrap_err("Unsupported reg enum: %d", reg);
		return;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	mipi_write_reg(reg_base, mipi_phy_wrap_regs[reg].offset, value);
}

#if 0
/*
 * description:
 * param {void} *reg_base
 * param {enum mipi_phy_wrap_reg_name} reg, enum of mipi phy wrap reg
 * return {uint32_t} reg value
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
uint32_t mipi_phy_wrap_read_reg(void *reg_base, enum mipi_phy_wrap_reg_name reg)
{
	uint32_t      val = 0;

	if (reg_base == NULL) {
		mipi_phy_wrap_err("reg_base is NULL");
		return 0;
	}
	if (reg >= MIPI_PHY_WRAP_REG_CNT) {
		mipi_phy_wrap_err("Unsupported reg enum: %d", reg);
		return 0;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	val = mipi_read_reg(reg_base, mipi_phy_wrap_regs[reg].offset);
	return val;
}
#endif

/*
 * description: get phy wrapper register virtual address
 * return {void __iomem *} phy wrapper register virtual address
 */
void __iomem *mipi_phy_wrap_get_phy_base(void)
{
	struct mipi_pdev_s *pdev = hobot_mipi_phy_pdev();

	if (pdev != NULL)
		return pdev->dphy.iomem;
	return NULL;
}

/*
 * description: get phy wrapper register virtual address
 * return {void __iomem *} phy wrapper register virtual address
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_phy_wrap_idi_enable(int32_t rx_id, int32_t enable)
{
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	void __iomem *phy_base = mipi_phy_wrap_get_phy_base;
	int8_t phy_id = mipi_phy_wrap_id_get((uint32_t)rx_id);

	if (phy_base == NULL) {
		mipi_phy_wrap_err("mipi phy wrap base NULL");
		return -1;
	}
	if (phy_id < 0) {
		mipi_phy_wrap_err("mipi rx%d phy invalid", rx_id);
		return -1;
	}

	if (enable == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		mipi_phy_wrap_write_field(mipi_phy_wrap_get_phy_base(),
			(uint32_t)MIPI_PHY_WRAP_R_RX_IDI_CLOCK_ENABLE_F_REG_MIPI_RX0_IDI_CLK_EN - (uint32_t)phy_id, DISABLE);
	else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		mipi_phy_wrap_write_field(mipi_phy_wrap_get_phy_base(),
			(uint32_t)MIPI_PHY_WRAP_R_RX_IDI_CLOCK_ENABLE_F_REG_MIPI_RX0_IDI_CLK_EN - (uint32_t)phy_id, ENABLE);
#endif
	return 0;
}

/*
 * mipi phy wrap id exchange from rx_id:
 * j6e: rx_id 0 1 4 -> phy_id 0 1 2;
 * j6p: rx_id 0 1 2 3 4 5 -> phy_id 0 1 2 3 4 5;
 * j6b: rx_id 0 4 -> phy_id 0 1;
 */
int8_t mipi_phy_wrap_id_get(uint32_t rx_id)
{
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	int8_t phy_ids[MAX_MIPI_RX] = { 0, 1, -1, -1, 2, -1 };
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	int8_t phy_ids[MAX_MIPI_RX] = { 0, 1, 2, 3, 4, 5 };
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	int8_t phy_ids[MAX_MIPI_RX] = { 0, -1, -1, -1, 1, -1 };
#endif
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (rx_id >= ARRAY_SIZE(phy_ids))
		return (int8_t)-1;
	else
		return phy_ids[rx_id];
}

/*
 * mipi phy wrap rx_id exchange from phy id:
 * j6e: rx_id 0 1 4 <- phy_id 0 1 2;
 * j6p: rx_id 0 1 2 3 4 5 <- phy_id 0 1 2 3 4 5;
 * j6b: rx_id 0 4  <- phy_id 0 1;
 */
int8_t mipi_phy_wrap_rxid_get(uint8_t phy_id)
{
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	int8_t rx_ids[MAX_MIPI_RX] = { 0, 1, 4, -1, -1, -1 };
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	int8_t rx_ids[MAX_MIPI_RX] = { 0, 1, 2, 3, 4, 5 };
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	int8_t rx_ids[MAX_MIPI_RX] = { 0, 4, -1, -1, -1, -1};
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	if (phy_id <= PARTIAL_GOOD_MAX_MIPI_RX) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
			if (((phy_id == PARTIAL_GOOD_MAX_MIPI_RX) && (mipi_partial_good_rx1 == 1u)) || (mipi_partial_good_rx0 == 1u))
					phy_id = phy_id - 1u;
	}
#endif

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (phy_id >= ARRAY_SIZE(rx_ids))
		return (int8_t)-1;
	else
		return rx_ids[phy_id];
}

