/**
 * @file: hobot_stitch_hw_reg.c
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
#include "hobot_stitch_hw_reg.h"

static struct vio_reg_def g_stitch_regs[NUM_OF_STITCH_REG]={
	{"STITCH_START",				0x0000,		WO,		0x0},
	{"STITCH_ROI_NUM",				0x0004,		RW,		0x0},
	{"STITCH_CONFIG_BADDR",			0x0008,		RW,		0x0},
	{"STITCH_SRC0_BADDR",			0x000c,		RW,		0x0},
	{"STITCH_SRC1_BADDR",			0x0010,		RW,		0x0},
	{"STITCH_SRC2_BADDR",			0x0014,		RW,		0x0},
	{"STITCH_SRC3_BADDR",			0x0018,		RW,		0x0},
	{"STITCH_LUT_BADDR",			0x001c,		RW,		0x0},
	{"STITCH_DST_BADDR",			0x0020,		RW,		0x0},
	{"STITCH_FUNC_INT_MASK",		0x0024,		RW,		0x1ff},
	{"STITCH_FUNC_INT",				0x0028,		W1C,	0x0},
	{"STITCH_FUNC_ERR_STATUS",		0x002c,		RO,		0x0},
	{"STITCH_TIME_LIMIT",			0x0030,		RW,		0x0},
	{"STITCH_TIME",					0x0034,		RO,		0x0},
	{"STITCH_DMA_RST",				0x0038,		WO,		0x0},
	{"STITCH_DEBUG0",				0x003c,		RO,		0x0},
};

static const struct vio_field_def g_stitch_fields[NUM_OF_STITCH_FIELD] = {
	{(u32)STITCH_START,				(u32)STITCH_F_START,				0, 1, 0},
	{(u32)STITCH_ROI_NUM,			(u32)STITCH_F_ROI_NUM,				0, 8, 0},

	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_DONE_MASK,			8, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_DMARST_DONE_MASK,		7, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_DMARESP_ERR_MASK,		6, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_MULTISTART_ERR_MASK,	5, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_ROINUM_ERR_MASK,		4, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_TIMEOUT_ERR_MASK,		3, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_CONFIG_ERR_MASK,		2, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_ROIWH_ERR_MASK,		1, 1, 1},
	{(u32)STITCH_FUNC_INT_MASK,		(u32)STITCH_F_ROIMOD_ERR_MASK,		0, 1, 1},

	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_DONE_INT,				8, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_DMARST_DONE_INT,		7, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_DMARESP_ERR_INT,		6, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_MULTISTART_ERR_INT,	5, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_ROINUM_ERR_INT,		4, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_TIMEOUT_ERR_INT,		3, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_CONFIG_ERR_INT,		2, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_ROIWH_ERR_INT,		1, 1, 0},
	{(u32)STITCH_FUNC_INT,			(u32)STITCH_F_ROIMOD_ERR_INT,		0, 1, 0},

	{(u32)STITCH_FUNC_ERR_STATUS,	(u32)STITCH_F_DET_ROIERR_IDX,		0, 8, 0},
	{(u32)STITCH_DMA_RST,			(u32)STITCH_F_DMA_CONNECT,			1, 1, 0},
	{(u32)STITCH_DMA_RST,			(u32)STITCH_F_DMA_RST,				0, 1, 0},
};


/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set stitch src image base addr
 * @param[in] *base_addr :  stitch register base address
 * @param[in] addr : target register offset address
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */

s32 sth_hw_set_src_addr(void __iomem *base_addr, u32 addr0, u32 addr1, u32 addr2, u32 addr3)
{
	s32 ret = 0;
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_SRC0_BADDR], addr0);
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_SRC1_BADDR], addr1);
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_SRC2_BADDR], addr2);
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_SRC3_BADDR], addr3);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set stitch cfg word base addr
 * @param[in] *base_addr :  stitch register base address
 * @param[in] addr : target register offset address
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_hw_set_cfg_addr(void __iomem *base_addr, u32 addr)
{
	s32 ret = 0;
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_CONFIG_BADDR], addr);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set stitch dst image base addr
 * @param[in] *base_addr :  stitch register base address
 * @param[in] addr : target register offset address
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_hw_set_dst_addr(void __iomem *base_addr, u32 addr)
{
	s32 ret = 0;
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_DST_BADDR], addr);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set stitch lut bin base addr
 * @param[in] *base_addr :  stitch register base address
 * @param[in] addr : target register offset address
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_hw_set_lut_addr(void __iomem *base_addr, u32 addr)
{
	s32 ret = 0;
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_LUT_BADDR], addr);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set stitch roi nums
 * @param[in] *base_addr :  stitch register base address
 * @param[in] rois : number of roi
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_hw_set_roi_nums(void __iomem *base_addr, u32 rois)
{
	s32 ret = 0;
	// vio_hw_set_field(base_addr, &g_stitch_regs[STITCH_ROI_NUM], &g_stitch_fields[STITCH_F_ROI_NUM], rois);
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_ROI_NUM], rois);
	return ret;
}

u32 sth_hw_get_irq_state(void __iomem *base_addr)
{
	u32 state;
	state = vio_hw_get_reg(base_addr,  &g_stitch_regs[STITCH_FUNC_INT]);
	if ((state & (u32)1u << g_stitch_fields[STITCH_F_DMARESP_ERR_MASK].bit_start) != 0u) {
		vio_hw_set_field(base_addr, &g_stitch_regs[STITCH_FUNC_INT_MASK], &g_stitch_fields[STITCH_F_DMARESP_ERR_MASK], 1);
	}
	vio_hw_set_reg(base_addr,  &g_stitch_regs[STITCH_FUNC_INT], state);
	return state;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief mask stitch err irq
 * @param[in] *base_addr :  stitch register base address
 * @param[in] mask
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_hw_set_irq_mask(void __iomem *base_addr, u32 mask)
{
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_FUNC_INT_MASK], mask);
}


/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief rest stitch input dma
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_hw_rest_dma(void __iomem *base_addr)
{
	vio_hw_set_field(base_addr, &g_stitch_regs[STITCH_DMA_RST], &g_stitch_fields[STITCH_F_DMA_RST], 1);
}


s32 sth_hw_set_timeout(void __iomem *base_addr, u32 timeout)
{
	s32 ret = 0;
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_TIME_LIMIT], timeout);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief get the time spent on blending
 * @param[in] *base_addr : stitch register base address
 * @retval "time": the time spent on blending
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
u32 sth_hw_get_runtime(void __iomem *base_addr)
{
	return vio_hw_get_reg(base_addr, &g_stitch_regs[STITCH_TIME]);
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief triger ip start working by write reg
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_hw_triger_start(void __iomem *base_addr)
{
	vio_hw_set_reg(base_addr, &g_stitch_regs[STITCH_START], 1);
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief judge whether have blending done
 * @param[in] *base_addr :  stitch register base address
 * @retval "= 0": no done
 * @retval "> 0": done
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_judge_done(void __iomem *base_addr, u32 *frame_cnt)
{
	u32 status = 0;

	status = vio_hw_get_reg(base_addr, &g_stitch_regs[STITCH_DEBUG0]);
	*frame_cnt = status & STH_HW_DEBUG_FRAME_CNT_MASK_LOW;
	if ((status & STH_HW_DEBUG_FRAME_CNT_MASK_HIGH) >> STH_HW_DEBUG_FRAME_CNT_SHIFT !=
		(status & STH_HW_DEBUG_FRAME_CNT_MASK_LOW))
		return -1;

	return 0;
}


u32  sth_get_framedone_cnt(void __iomem *base_addr)
{
	u32 status = 0;
	status = vio_hw_get_reg(base_addr, &g_stitch_regs[STITCH_DEBUG0]);
	return status & STH_HW_DEBUG_FRAME_CNT_MASK_LOW;
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief judge irq states
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_hw_judge_irq_state(void __iomem *base_addr)
{
	u32 status;

	status = vio_hw_get_reg(base_addr,  &g_stitch_regs[STITCH_FUNC_INT]);
	if (status != 0u)
		return -1;

	return 0;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief dump all reg value
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_hw_dump(const void __iomem *base_reg)
{
	vio_hw_dump_regs(base_reg, g_stitch_regs, (u32)NUM_OF_STITCH_REG);
}