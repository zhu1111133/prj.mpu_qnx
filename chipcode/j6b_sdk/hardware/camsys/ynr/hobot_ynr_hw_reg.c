/**
 * @file: hobot_ynr_hw_reg.c
 * @
 * @NO{S09E04C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 -2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_ynr_hw_reg.h"
#include "hobot_dev_ynr.h"

#define YNR_FIFO_DMA_CMN_BASE_OFFSET 0x1000
#define YNR_FIFO_DMA_CH_BASE_OFFSET 0x1800
#define YNR_FIFO_DMA_R_CH_BASE_OFFSET (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x400)
#define YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET 0x10
#define YNR_CHANNEL_STEP_VALUE 0x100u
#define YNR_FIFO_DMA_CHANNEL_STEP_VALUE 0x40
#define YNR_DMA_READ_CH_NUM 5
#define YNR_DMA_WRITE_CH_NUM 3
#define FIFO_DMA_CH_BUSCTRL_HW_CFG_EN 0x20000u

static struct vio_reg_def g_ynr_com_regs[NUM_OF_YNR_COM_REG]={
	{"YNR_CTRL",			0x800,		WO,				0x0},
	{"YNR_FRAME_TAG",		0x804,		RO,				0x0},
	{"YNR_INT_CTRL",		0x808,		RW,				0x0},
	{"YNR_INT",				0x80C,		W1C,			0x0},
	{"YNR_FRAME_END_CFG",	0x810,		RW,				0x0},
	{"YNR_TIME_OUT",		0x814,		RW,				0x0},
	{"YNR_CRC_CTRL",		0x818,		RW,				0x0},
	{"YNR_CRC_INIT_VAL0",	0x81c,		RW,				0xFFFFFFFF},
	{"YNR_CRC_INIT_VAL1",	0x820,		RW,				0xFFFFFFFF},
	{"YNR_CRC_INIT_VAL2",	0x824,		RW,				0xFFFFFFFF},
	{"YNR_CRC_XOR_VAL",		0x828,		RW,				0x0},
	{"YNR_CRC_RESULT0",		0x82C,		RO,				0xFFFFFFFF},
	{"YNR_CRC_RESULT1",		0x830,		RO,				0xFFFFFFFF},
	{"YNR_CRC_RESULT2",		0x834,		RO,				0xFFFFFFFF},
	{"YNR_CRC_RESULT3",		0x838,		RO,				0xFFFFFFFF},
	{"YNR_CRC_RESULT4",		0x83C,		RO,				0xFFFFFFFF},
	{"YNR_CRC_RESULT5",		0x840,		RO,				0xFFFFFFFF},
	{"YNR_CRC_IN_VAL0",		0x844,		RW,				0x0},
	{"YNR_CRC_IN_VAL1",		0x848,		RW,				0x0},
	{"YNR_CRC_IN_VAL2",		0x84C,		RW,				0x0},
	{"YNR_CRC_IN_VAL3",		0x850,		RW,				0x0},
};

static const struct vio_field_def g_ynr_com_fields[NUM_OF_YNR_COM_FIELD] = {
	{(u32)YNR_CTRL,				(u32)YNR_VBNK_MIN,				24, 8, 0},
	{(u32)YNR_CTRL,				(u32)YNR_HBNK_MIN,				16, 8, 0},
	{(u32)YNR_CTRL,				(u32)YNR_FRAME_TAG_CTRL,		9, 3, 0},
	{(u32)YNR_CTRL,				(u32)YNR_FRAME_TAG_CTRL_EN,		8, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_OFFLINE_MODE_TRIG,		5, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_FORCE_FRAME_DROP,		4, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_SHD_REG_READY,			3, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_HW_FRAME_DROP_EN,		2, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_ALL_CG_EN,				1, 1, 0},
	{(u32)YNR_CTRL,				(u32)YNR_OFFLINE_MODE,			0, 1, 0},

	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_7_INT_EN,			23, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_6_INT_EN,			22, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_5_INT_EN,			21, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_4_INT_EN,			20, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_3_INT_EN,			19, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_2_INT_EN,			18, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_1_INT_EN,			17, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_FRAME_DROP_DONE_0_INT_EN,			16, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_RCH_FRAME_DONE_4_INT_EN,			15, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_RCH_FRAME_DONE_3_INT_EN,			14, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_RCH_FRAME_DONE_2_INT_EN,			13, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_RCH_FRAME_DONE_1_INT_EN,			12, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_RCH_FRAME_DONE_0_INT_EN,			11, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_WCH_FRAME_DONE_2_INT_EN,			10, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_WCH_FRAME_DONE_1_INT_EN,			9, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_DMA_WCH_FRAME_DONE_0_INT_EN,			8, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_NR3D_HEIGHT_ERR_INT_EN,					7, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_NR3D_WIDTH_ERR_INT_EN,					6, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_NR2D_HEIGHT_ERR_INT_EN,					5, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_NR2D_WIDTH_ERR_INT_EN,					4, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_TIME_OUT_INT_EN,						3, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_FRAME_DROP_INT_EN,					2, 1, 1},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_FRAME_END_INT_EN,						1, 1, 0},
	{(u32)YNR_INT_CTRL,			(u32)CTRL_YNR_FRAME_START_INT_EN,					0, 1, 0},


	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_7_INT,		23, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_6_INT,		22, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_5_INT,		21, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_4_INT,		20, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_3_INT,		19, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_2_INT,		18, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_1_INT,		17, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_FRAME_DROP_DONE_0_INT,		16, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_RCH_FRAME_DONE_4_INT,		15, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_RCH_FRAME_DONE_3_INT,		14, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_RCH_FRAME_DONE_2_INT,		13, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_RCH_FRAME_DONE_1_INT,		12, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_RCH_FRAME_DONE_0_INT,		11, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_WCH_FRAME_DONE_2_INT,		10, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_WCH_FRAME_DONE_1_INT,		9, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_DMA_WCH_FRAME_DONE_0_INT,		8, 1, 0},
	{(u32)YNR_INT,				(u32)NR3D_HEIGHT_ERR_INT,				7, 1, 0},
	{(u32)YNR_INT,				(u32)NR3D_WIDTH_ERR_INT,				6, 1, 0},
	{(u32)YNR_INT,				(u32)NR2D_HEIGHT_ERR_INT,				5, 1, 0},
	{(u32)YNR_INT,				(u32)NR2D_WIDTH_ERR_INT,				4, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_TIME_OUT_INT,					3, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_FRAME_DROP_INT,				2, 1, 1},
	{(u32)YNR_INT,				(u32)YNR_FRAME_END_INT,					1, 1, 0},
	{(u32)YNR_INT,				(u32)YNR_FRAME_START_INT,				0, 1, 0},


	{(u32)YNR_FRAME_END_CFG,	(u32)YNR_FRAME_END_INT_LINE_CFG,		0, 16, 0},


	{(u32)YNR_CRC_CTRL,			(u32)YNR_CRC_INTERLEAVE_SEL_BLK,		9, 3, 0},
	{(u32)YNR_CRC_CTRL,			(u32)YNR_CRC_INTERLEAVE_SEL_UV,			6, 3, 0},
	{(u32)YNR_CRC_CTRL,			(u32)YNR_CRC_INTERLEAVE_SEL_Y,			3, 3, 0},
	{(u32)YNR_CRC_CTRL,			(u32)YNR_CRC_INIT_SEL,					1, 2, 0},
	{(u32)YNR_CRC_CTRL,			(u32)YNR_CRC_OUT_XOR_EN,				0, 1, 0},
};

static struct vio_reg_def g_ynr_shd_regs[NUM_OF_YNR_SHD_REG]={
	{"CH_IMG_SIZE",					0x000,			RW,			0x0},
	{"CH_NR2D_EN_CTRL",				0x004,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL0",			0x008,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL1",			0x00c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL2",			0x010,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL3",			0x014,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL4",			0x018,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL5",			0x01c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL6",			0x020,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL7",			0x024,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL8",			0x028,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL9",			0x02c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL10",			0x030,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL11",			0x034,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL12",			0x038,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL13",			0x03c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL14",			0x040,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL15",			0x044,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL16",			0x048,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL17",			0x04c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL18",			0x050,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL19",			0x054,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL20",			0x058,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL21",			0x05c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL22",			0x060,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL23",			0x064,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL24",			0x068,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL25",			0x06c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL26",			0x070,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL27",			0x074,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL28",			0x078,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL29",			0x07c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL30",			0x080,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL31",			0x084,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL32",			0x088,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL33",			0x08c,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL34",			0x090,			RW,			0x0},
	{"CH_NR2D_LUT_CTRL35",			0x094,			RW,			0x0},
	{"CH_NR2D_DIST_THD",			0x098,			RW,			0x0},
	{"CH_NR3D_EN_CTRL",				0x09c,			RW,			0x0},
	{"CH_NR3D_MD_CTRL",				0x0a0,			RW,			0x0},
	{"CH_NR3D_MR_CTRL",				0x0a4,			RW,			0x0},
	{"CH_NR3D_LUT_CTRL0",			0x0a8,			RW,			0x0},
	{"CH_NR3D_LUT_CTRL1",			0x0ac,			RW,			0x0},
	{"CH_NR3D_LUT_CTRL2",			0x0b0,			RW,			0x0},
	{"CH_NR3D_LUT_CTRL3",			0x0b4,			RW,			0x0},
	{"CH_NR3D_LUT_CTRL4",			0x0b8,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_0",			0x0bc,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_1",			0x0c0,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_2",			0x0c4,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_3",			0x0c8,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_4",			0x0cc,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_5",			0x0d0,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_6",			0x0d4,			RW,			0x0},
	{"CH_YNR_BASE_ADDR_7",			0x0d8,			RW,			0x0},
	{"CH_YNR_STRIDE_LEN_0",			0x0dc,			RW,			0x0},
	{"CH_YNR_STRIDE_LEN_1",			0x0e0,			RW,			0x0},
	{"CH_YNR_STRIDE_LEN_2",			0x0e4,			RW,			0x0},
	{"CH_YNR_STRIDE_LEN_3",			0x0e8,			RW,			0x0},

};

static const struct vio_field_def g_ynr_shd_fields[NUM_OF_YNR_SHD_FIELD] = {
	{(u32)CH_IMG_SIZE,					(u32)CH_IMG_WIDTH,					16, 16, 0x140},
	{(u32)CH_IMG_SIZE,					(u32)CH_IMG_HEIGHT,					0, 16, 0x10},
	{(u32)CH_NR2D_EN_CTRL,				(u32)NR2D_EN,					0, 1, 0},

	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_FIRST_FRAME,			9, 1, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_PIX_OUT_DMA_BYPS,		8, 1, 0},	//1 ynr下ddr, 0不下ddr
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_DEBUG_MODE,			5, 3, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_DEBUG_EN,				4, 1, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_FORCE_EN,				3, 1, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_BLK_UVD_EN,			2, 1, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_PIX_BLK_EN,			1, 1, 0},
	{(u32)CH_NR3D_EN_CTRL,				(u32)NR3D_EN,					0, 1, 0},


	{(u32)CH_YNR_STRIDE_LEN_0,			(u32)NR3D_DMA_WCH_STRIDE_LEN_0,			16, 16, 0},
	{(u32)CH_YNR_STRIDE_LEN_0,			(u32)NR3D_DMA_WCH_STRIDE_LEN_1,			0, 16, 0},

	{(u32)CH_YNR_STRIDE_LEN_1,			(u32)NR3D_DMA_WCH_STRIDE_LEN_2,			16, 16, 0},
	{(u32)CH_YNR_STRIDE_LEN_1,			(u32)NR3D_DMA_RCH_STRIDE_LEN_0,			0, 16, 0},

	{(u32)CH_YNR_STRIDE_LEN_2,			(u32)NR3D_DMA_RCH_STRIDE_LEN_1,			16, 16, 0},
	{(u32)CH_YNR_STRIDE_LEN_2,			(u32)NR3D_DMA_RCH_STRIDE_LEN_2,			0, 16, 0},

	{(u32)CH_YNR_STRIDE_LEN_3,			(u32)NR3D_DMA_RCH_STRIDE_LEN_3,			16, 16, 0},
	{(u32)CH_YNR_STRIDE_LEN_3,			(u32)NR3D_DMA_RCH_STRIDE_LEN_4,			0, 16, 0},
};

static u32 g_shd_base[8] = {0x0,  0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700};

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Shadow mode configuration
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] nr2d_en: 2d switch
 * @param[in] nr3d_en: 3d switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_mod_en(void __iomem *base_addr, u32 shd_idx, u32 nr2d_en, u32 nr3d_en)
{
	//switch 2d
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR2D_EN_CTRL], &g_ynr_shd_fields[NR2D_EN], nr2d_en);
	//switch 3d
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR3D_EN_CTRL], &g_ynr_shd_fields[NR3D_EN], nr3d_en);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief 3d status
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 ynr_hw_get_shd_nr3d_status(void __iomem *base_addr, u32 shd_idx)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	return vio_hw_get_field(base_addr + g_shd_base[shd_idx],
						&g_ynr_shd_regs[CH_NR3D_EN_CTRL], &g_ynr_shd_fields[NR3D_EN]);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the image size
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] width: Image width
 * @param[in] height: Image height
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_img_size(void __iomem *base_addr, u32 shd_idx, u32 width, u32 height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_IMG_SIZE], &g_ynr_shd_fields[CH_IMG_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_IMG_SIZE], &g_ynr_shd_fields[CH_IMG_HEIGHT], height);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the reference frame buffer
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] y_addr: y ddress
 * @param[in] uv_addr: uv Address
 * @param[in] y_stride: stride of y
 * @param[in] uv_stride: stride of uv
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_cfg_refbuf(void __iomem *base_addr, u32 shd_idx, u32 y_addr, u32 uv_addr, u32 y_stride, u32 uv_stride)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR3D_EN_CTRL],
					&g_ynr_shd_fields[NR3D_FIRST_FRAME], 0);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_3], y_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_4], uv_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_0],
					&g_ynr_shd_fields[NR3D_DMA_RCH_STRIDE_LEN_0], y_stride);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_0],
					&g_ynr_shd_fields[NR3D_DMA_RCH_STRIDE_LEN_1], uv_stride);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the image size
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] y_addr: y ddress
 * @param[in] uv_addr: uv Address
 * @param[in] y_stride: stride of y
 * @param[in] uv_stride: stride of uv
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_cfg_inbuf(void __iomem *base_addr, u32 shd_idx, u32 y_addr, u32 uv_addr, u32 y_stride, u32 uv_stride)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR3D_EN_CTRL],
					&g_ynr_shd_fields[NR3D_PIX_OUT_DMA_BYPS], 1);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_6], y_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_7], uv_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_3],
					&g_ynr_shd_fields[NR3D_DMA_RCH_STRIDE_LEN_3], y_stride);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_3],
					&g_ynr_shd_fields[NR3D_DMA_RCH_STRIDE_LEN_4], uv_stride);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Configure the block device buffer
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] addr: Block device memory
 * @param[in] stride: The stride of the block device memory
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_cfg_outblkbuf(void __iomem *base_addr, u32 shd_idx, u32 addr, u32 stride)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_2], addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_1],
					&g_ynr_shd_fields[NR3D_DMA_WCH_STRIDE_LEN_2], stride);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Input block device buffer
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] addr: Block device memory
 * @param[in] stride: The stride of the block device memory
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_cfg_inblkbuf(void __iomem *base_addr, u32 shd_idx, u32 addr, u32 stride)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_5], addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_2],
					&g_ynr_shd_fields[NR3D_DMA_RCH_STRIDE_LEN_2], stride);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the output buffer address
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] y_addr: y ddress
 * @param[in] uv_addr: uv Address
 * @param[in] y_stride: stride of y
 * @param[in] uv_stride: stride of uv
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_cfg_outbuf(void __iomem *base_addr, u32 shd_idx, u32 y_addr, u32 uv_addr, u32 y_stride, u32 uv_stride)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR3D_EN_CTRL],
					&g_ynr_shd_fields[NR3D_PIX_OUT_DMA_BYPS], 0);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_0], y_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_BASE_ADDR_1], uv_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_0],
					&g_ynr_shd_fields[NR3D_DMA_WCH_STRIDE_LEN_0], y_stride);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_YNR_STRIDE_LEN_0],
					&g_ynr_shd_fields[NR3D_DMA_WCH_STRIDE_LEN_1], uv_stride);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Write to lut table
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[in] *data: lut data
 * @param[in] m_choose: Select Configuration Mode
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_flush_lut(void __iomem *base_addr, u32 shd_idx, u32 *data, u32 m_choose)
{
	u32 i;
	if (m_choose & 0x1u) {
		for (i = (u32)CH_NR2D_EN_CTRL; i <= (u32)CH_NR2D_DIST_THD; i++)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[i], data[i]);
	}
	if (m_choose & 0x2u) {
		for (i = (u32)CH_NR3D_EN_CTRL; i <= (u32)CH_NR3D_LUT_CTRL4; i++)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			vio_hw_set_reg(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[i], data[i]);
	}
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the first frame mode
 * @param[in] *base_addr: Base address register
 * @param[in] shd_idx: Shadow register group number
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_shd_first_frame(void __iomem *base_addr, u32 shd_idx)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	vio_hw_set_field(base_addr + g_shd_base[shd_idx], &g_ynr_shd_regs[CH_NR3D_EN_CTRL],
					&g_ynr_shd_fields[NR3D_FIRST_FRAME], 1);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR basic configuration
 * @param[in] *base_addr: Base address register
 * @param[in] mode: Shadow register group number
 * @param[in] vbnk: SVertical Blanking Interval
 * @param[in] hbnk: Horizontal Blanking Interval
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_base_ctrl(void __iomem *base_addr, u32 mode, u32 vbnk, u32 hbnk)
{
	//vbnk  32
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_VBNK_MIN], vbnk);
	//hbnk  32
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_HBNK_MIN], hbnk);

	//YNR_HW_FRAME_DROP_EN 1
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_HW_FRAME_DROP_EN], 0);
	if (mode == (u32)YNR_MODE_OFFLINE)
		vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
						&g_ynr_com_fields[YNR_OFFLINE_MODE], 1);
	else
		vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
						&g_ynr_com_fields[YNR_OFFLINE_MODE], 0);

	if (mode == (u32)YNR_MODE_TDMF)
		vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
						 &g_ynr_com_fields[YNR_FRAME_TAG_CTRL_EN], 0);
	else
		vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_FRAME_TAG_CTRL_EN], 1);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Trigger IP Job
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_triger_start(void __iomem *base_addr)
{
	//ynr_offline_mode_trig
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_OFFLINE_MODE_TRIG], 1);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Forced frame drop
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_force_drop(void __iomem *base_addr)
{
	//ynr_force_frame_drop
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_FORCE_FRAME_DROP], 1);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the frame tag register
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 ynr_hw_get_src_tag(void __iomem *base_addr)	//isp 的slot id
{
	return vio_hw_get_reg(base_addr, &g_ynr_com_regs[YNR_FRAME_TAG]);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Switch shadow register set
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_shd_idx(void __iomem *base_addr, u32 shd_idx)
{
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_FRAME_TAG_CTRL], shd_idx);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ip is ready to start working
 * @param[in] *base_addr: Base address register
 * @param[in] ready: Prepared switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_shd_ready(void __iomem *base_addr, u32 ready)
{
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_CTRL],
					&g_ynr_com_fields[YNR_SHD_REG_READY], ready);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Interrupt enable switch
 * @param[in] *base_addr: Base address register
 * @param[in] en_val: switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_irq_en(void __iomem *base_addr, u32 en_val)
{
	vio_hw_set_reg(base_addr, &g_ynr_com_regs[YNR_INT_CTRL], en_val);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the frame tag register
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 ynr_hw_get_int_ctrl_status(void __iomem *base_addr)
{
	return vio_hw_get_reg(base_addr, &g_ynr_com_regs[YNR_INT_CTRL]);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Get interrupt status register
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 ynr_hw_get_irq_status(void __iomem *base_addr)
{
	return vio_hw_get_reg(base_addr, &g_ynr_com_regs[YNR_INT]);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Clear interrupt status register
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_clear_irq_status(void __iomem *base_addr, u32 status)
{
	vio_hw_set_reg(base_addr, &g_ynr_com_regs[YNR_INT], status);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set timeout
 * @param[in] *base_addr: Base address register
 * @param[in] timeout: overtime time
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_timeout(void __iomem *base_addr, u32 timeout)
{
	vio_hw_set_reg(base_addr, &g_ynr_com_regs[YNR_TIME_OUT], timeout);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set the interrupt mask when reset
 * @param[in] *base_addr: Base address register
 * @param[in] enable: Interrupt enable switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_reset_mask_irq(void __iomem *base_addr, u32 enable)
{
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_INT_CTRL],
					&g_ynr_com_fields[CTRL_YNR_FRAME_START_INT_EN], enable);
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_INT_CTRL],
					&g_ynr_com_fields[CTRL_YNR_FRAME_END_INT_EN], enable);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Timeout interrupt function enable
 * @param[in] *base_addr: Base address register
 * @param[in] enable: Interrupt enable switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_set_timeout_irq_en(void __iomem *base_addr, u32 enable)
{
	vio_hw_set_field(base_addr, &g_ynr_com_regs[YNR_INT_CTRL],
					&g_ynr_com_fields[CTRL_YNR_TIME_OUT_INT_EN], enable);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Hardware register dump
 * @param[in] *base_addr: Base address register
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_hw_dump(void __iomem *base_addr)
{
	u32 shd_idx;
	vio_hw_dump_regs(base_addr, g_ynr_com_regs, (u32)NUM_OF_YNR_COM_REG);
	for (shd_idx = 0u; shd_idx < MAX_YNR_SHD_IDX; shd_idx++) {
		ynr_info("#################### shd_idx[%d]####################", shd_idx);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		vio_hw_dump_regs(base_addr + g_shd_base[shd_idx], g_ynr_shd_regs, (u32)NUM_OF_YNR_SHD_REG);
	}
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Channel fifo dma function switch
 * @param[in] *base_addr: Base address register
 * @param[in] enable: enable switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_fifo_dma_ch_en(void __iomem *base_addr, uint32_t enable)
{
	uint32_t value;
	int32_t i;
	void *addr = NULL;
	for (i = 0; i < YNR_DMA_WRITE_CH_NUM; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		addr = base_addr + YNR_FIFO_DMA_CH_BASE_OFFSET + i * YNR_FIFO_DMA_CHANNEL_STEP_VALUE;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		value = readl(addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		if (0u == enable) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			writel(value & ~(uint32_t)FIFO_DMA_CH_BUSCTRL_HW_CFG_EN, addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			writel(value | (uint32_t)FIFO_DMA_CH_BUSCTRL_HW_CFG_EN, addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		}
	}
	for (i = 0; i < YNR_DMA_READ_CH_NUM; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		addr = base_addr + YNR_FIFO_DMA_R_CH_BASE_OFFSET + i * YNR_FIFO_DMA_CHANNEL_STEP_VALUE;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		value = readl(addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		if (0u == enable) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			writel(value & ~(uint32_t)FIFO_DMA_CH_BUSCTRL_HW_CFG_EN, addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			writel(value | (uint32_t)FIFO_DMA_CH_BUSCTRL_HW_CFG_EN, addr + YNR_FIFO_DMA_CH_HW_CFG_EN_OFFSET);
		}
	}
}