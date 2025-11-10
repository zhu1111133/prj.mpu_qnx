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
#ifdef __QNX__
#include "osal.h"
#endif
#include "hobot_camsys_hw_reg.h"
#include "camsys_hw_api.h"

/**
 * Purpose: camsys register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_camsys_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def cam_subsys_regs[NUM_OF_CAM_REG] = {
	{"TX0_FUN_SEL",             0x0004, RW, 0x0},
	{"TX1_FUN_SEL",             0x0008, RW, 0x0},
	{"NOC_IDLE_STATUS",         0x0040, RW, 0x0},
};

/**
 * Purpose: camsys register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_camsys_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def cpe_top_regs[NUM_OF_CPE_TOP_REG] = {
	{"NOC_CTRL",         0x0040, RW, 0x0},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	{"MNR_ISP_WT_CTRL",  0x0070, RW, 0xE400},
	{"MNR_ISP_WT_THRES", 0x0074, RW, 0x0},
#else
	{"MNR_ISP_WT_CTRL",  0x004C, RW, 0xE400},
	{"MNR_ISP_WT_THRES", 0x0050, RW, 0x0},
#endif
	{"PASSWD",  		 0x0100, RW, 0xBADBEEF},

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	{"RX_DIAG_MASK",     0x0108, RW, 0x3FFFF},
	{"MISSION_9_MASK",   0x01A8, RW, 0xF},
	{"MISSION_9_SET",    0x01AC, RW, 0x0},
	{"MISSION_9_ST",     0x01B0, RW, 0x0},
#else
	{"RX_DIAG_MASK",     0x013c, RW, 0x3FFFF},
	{"MISSION_9_MASK",   0x01F4, RW, 0xF},
	{"MISSION_9_SET",    0x01F8, RW, 0x0},
	{"MISSION_9_ST",     0x01FC, RW, 0x0},
#endif
};

/**
 * Purpose: camsys register bit field
 * Value: fixed bit attributes
 * Range: hobot_camsys_hw_reg.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct vio_field_def cpe_top_reg_fields[NUM_OF_CPE_FIELD] = {
	{(u32)NOC_CTRL, (u32)YNR_NOC_IDLE,	  15, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)YNR_NOC_IDLEACK, 14, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)PYM_NOC_IDLE,	  13, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)PYM_NOC_IDLEACK, 12, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)ISP_NOC_IDLE,	  11, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)ISP_NOC_IDLEACK, 10, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)CIM_NOC_IDLE,	  9, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)CIM_NOC_IDLEACK, 8, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)YNR_NOC_IDLEREQ,	  3, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)PYM_NOC_IDLEREQ,	  2, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)ISP_NOC_IDLEREQ,	  1, 1 , 0x0},
	{(u32)NOC_CTRL, (u32)CIM_NOC_IDLEREQ,	  0, 1 , 0x0},
	{(u32)MNR_ISP_WT_CTRL, (u32)MNR_ISP_SW_RST,	  4, 4 , 0x0},
};

/**
 * Purpose: camsys register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_camsys_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def cpe_lite_regs[NUM_OF_CPEL_REG] = {
	{"CPEL_NOC_CTRL",         0x0100, RW, 0x0},
	{"CPEL_PASSWD",  		  0x0300, RW, 0xBADBEEF},
	{"CPEL_RX_DIAG_MASK",     0x0308, RW, 0x3FFFF},
	{"CPEL_RX1_DIAG_MASK",     0x030C, RW, 0x3FFFF},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	{"CPEL_MISSION_1_MASK",   0x0334, RW, 0xF},
	{"CPEL_MISSION_1_SET",    0x0338, RW, 0x0},
	{"CPEL_MISSION_1_ST",     0x033C, RW, 0x0},
#else
	{"CPEL_MISSION_1_MASK",   0x03EC, RW, 0xF},
	{"CPEL_MISSION_1_SET",    0x03F0, RW, 0x0},
	{"CPEL_MISSION_1_ST",     0x03F4, RW, 0x0},
#endif
	{"CPEL_MISSION_2_MASK",   0x03F8, RW, 0xF},
	{"CPEL_MISSION_2_SET",    0x03FC, RW, 0x0},
	{"CPEL_MISSION_2_ST",     0x0400, RW, 0x0},

};

/**
 * Purpose: camsys register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_camsys_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def cam_cmm_regs[NUM_OF_CAM_CMM_REG] = {
	{"CAM_CMM_PASSWD", 0x0300, RW, 0xBADBEEF},
	{"CAM_CMM_MISSION_0_MASK", 0x0308, RW, 0xC00000FF},
	{"CAM_CMM_MISSION_0_SET", 0x030C, RW, 0x0},
	{"CAM_CMM_MISSION_0_ST", 0x0310, RW, 0x0},
	{"CAM_CMM_MISSION_1_MASK", 0x0314, RW, 0x400000FF},
	{"CAM_CMM_MISSION_1_SET", 0x0318, RW, 0x0},
	{"CAM_CMM_MISSION_1_ST", 0x031C, RW, 0x0},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{"CAM_CMM_MISSION_2_MASK", 0x0320, RW, 0x1},
#else
	{"CAM_CMM_MISSION_2_MASK", 0x0320, RW, 0x3},
#endif
	{"CAM_CMM_MISSION_2_SET", 0x0324, RW, 0x0},
	{"CAM_CMM_MISSION_2_ST", 0x0328, RW, 0x0},
	{"CAM_CMM_MISSION_2_MASK", 0x032C, RW, 0x1},
	{"CAM_CMM_MISSION_2_SET", 0x0330, RW, 0x0},
	{"CAM_CMM_MISSION_2_ST", 0x0334, RW, 0x0},
};

static u32 vio_hw_set_field_value(u32 reg_value, const struct vio_field_def *field,
		u32 val)
{
	u32 vio_field_mask;
	u32 field_value;

	if (field->bit_width >= REG_BIT_LENGTH)
		vio_field_mask = REG_MASK;
	else
		vio_field_mask = ((u32)1u << field->bit_width) - 1u;

	/* bit clear */
	field_value = reg_value & ~(vio_field_mask << field->bit_start);

	/* setting value */
	field_value |= (val & vio_field_mask) << (field->bit_start);

	return field_value;
}

static void vio_regmap_write(struct regmap *map,
		const struct vio_reg_def *reg, u32 val)
{
	s32 ret;
	/* store reg value */
	ret = regmap_write(map, reg->sfr_offset, val);/*PRQA S 0497*/
	if (ret < 0)
		vio_err("%s: regmap_read failed(%d)\n", __func__, ret);
}

static u32 vio_regmap_read(struct regmap *map,
		const struct vio_reg_def *reg)
{
	s32 ret;
	u32 reg_value;

	ret = regmap_read(map, reg->sfr_offset, &reg_value);/*PRQA S 0497*/
	if (ret < 0)
		vio_err("%s: regmap_read failed(%d)\n", __func__, ret);

	return reg_value;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void vio_regmap_set_field(struct regmap *map,
		const struct vio_reg_def *reg,
		const struct vio_field_def *field, u32 val)
{
	s32 ret;
	u32 reg_value;

	/* previous value reading */
	ret = regmap_read(map, reg->sfr_offset, &reg_value);/*PRQA S 0497*/
	if (ret < 0) {
		vio_err("%s: regmap_read failed(%d)\n", __func__, ret);
		return;
	}
	reg_value = vio_hw_set_field_value(reg_value, field, val);

	vio_dbg("%s: reg:[%s][0x%04X], field:[%d~%d], reg_value(W):[0x%08X] val(W):[%d]\n",
		__func__, reg->reg_name, reg->sfr_offset, field->bit_start,
		field->bit_start + field->bit_width, reg_value, val);

	/* store reg value */
	ret = regmap_write(map, reg->sfr_offset, reg_value);/*PRQA S 0497*/
	if (ret < 0)
		vio_err("%s: regmap_read failed(%d)\n", __func__, ret);
}

void tx0_set_fun_sel(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cam_subsys_regs[TX0_FUN_SEL], cfg);
}

void tx1_set_fun_sel(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cam_subsys_regs[TX1_FUN_SEL], cfg);
}

void cpe_set_mission_mask(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_top_regs[MISSION_9_MASK], cfg);
}

void cpe_set_mission_set(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_top_regs[MISSION_9_SET], cfg);
}

u32 cpe_get_mission_status(struct regmap *map, u8 clear)
{
	u32 status = 0;

	status = vio_regmap_read(map, &cpe_top_regs[MISSION_9_ST]);
	if (clear == 1u)
		vio_regmap_write(map, &cpe_top_regs[MISSION_9_ST], status);

	return status;
}

void cpe_set_rx_diag_mask(struct regmap *map, u32 mask)
{
	vio_regmap_write(map, &cpe_top_regs[RX_DIAG_MASK], mask);
}

#if defined __QNX__
u32 cpe_get_mission_mask(struct regmap *map)
{
	u32 mask = 0;
	mask = vio_regmap_read(map, &cpe_top_regs[MISSION_9_MASK]);
	return mask;
}

u32 cpel_get_mission1_mask(struct regmap *map)
{
    u32 mask = 0;
    mask = vio_regmap_read(map, &cpe_lite_regs[CPEL_MISSION_1_MASK]);
    return mask;
}

u32 cpe_get_rx_diag_mask(struct regmap *map)
{
	u32 mask = 0;
	mask = vio_regmap_read(map, &cpe_top_regs[RX_DIAG_MASK]);
	return mask;
}

u32 cpel_get_rx0_diag_mask(struct regmap *map)
{
    u32 mask = 0;
    mask = vio_regmap_read(map, &cpe_lite_regs[CPEL_RX_DIAG_MASK]);
    return mask;
}
#endif

void cpe_set_passwd(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_top_regs[PASSWD], cfg);
}

void cpel_set_mission1_mask(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_1_MASK], cfg);
}

void cpel_set_mission1_set(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_1_SET], cfg);
}

u32 cpel_get_mission1_status(struct regmap *map, u8 clear)
{
	u32 status = 0;

	status = vio_regmap_read(map, &cpe_lite_regs[CPEL_MISSION_1_ST]);
	if (clear == 1u)
		vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_1_ST], status);

	return status;
}

void cpel_set_rx0_diag_mask(struct regmap *map, u32 mask)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_RX_DIAG_MASK], mask);
}

void cpel_set_mission2_mask(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_2_MASK], cfg);
}

void cpel_set_mission2_set(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_2_SET], cfg);
}

u32 cpel_get_mission2_status(struct regmap *map, u8 clear)
{
	u32 status = 0;

	status = vio_regmap_read(map, &cpe_lite_regs[CPEL_MISSION_2_ST]);
	if (clear == 1u)
		vio_regmap_write(map, &cpe_lite_regs[CPEL_MISSION_2_ST], status);

	return status;
}

void cpel_set_rx1_diag_mask(struct regmap *map, u32 mask)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_RX1_DIAG_MASK], mask);
}

void cpel_set_passwd(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_lite_regs[CPEL_PASSWD], cfg);
}

void cpe_set_wt_ctrl(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_top_regs[MNR_ISP_WT_CTRL], cfg);
}

void cpe_set_wt_thres(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cpe_top_regs[MNR_ISP_WT_THRES], cfg);
}

void cpe_set_wt_rst(struct regmap *map, u32 cfg)
{
	vio_regmap_set_field(map, &cpe_top_regs[MNR_ISP_WT_CTRL],
		&cpe_top_reg_fields[MNR_ISP_SW_RST], cfg);
}

void cam_cmm_set_passwd(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cam_cmm_regs[CAM_CMM_PASSWD], cfg);
}

void cam_cmm_set_mission2_mask(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cam_cmm_regs[CAM_CMM_MISSION_2_MASK], cfg);
}

u32 cam_cmm_get_mission2_mask(struct regmap *map)
{
	u32 mask = 0;

	mask = vio_regmap_read(map, &cam_cmm_regs[CAM_CMM_MISSION_2_MASK]);

	return mask;
}

void cam_cmm_set_mission2_set(struct regmap *map, u32 cfg)
{
	vio_regmap_write(map, &cam_cmm_regs[CAM_CMM_MISSION_2_SET], cfg);
}

u32 cam_cmm_get_mission2_status(struct regmap *map, u8 clear)
{
	u32 status = 0;

	status = vio_regmap_read(map, &cam_cmm_regs[CAM_CMM_MISSION_2_ST]);
	if (clear == 1u)
		vio_regmap_write(map, &cam_cmm_regs[CAM_CMM_MISSION_2_ST], status);

	return status;
}
