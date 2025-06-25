/**
 * @file: hobot_stitch_hw_reg.h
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
#ifndef HOBOT_STITCH_HW_REG_H
#define HOBOT_STITCH_HW_REG_H
#include "vio_hw_common_api.h"
#include "hobot_dev_stitch.h"


#define STH_HW_DEBUG_FRAME_CNT_MASK_LOW 0xffffu
#define STH_HW_DEBUG_FRAME_CNT_MASK_HIGH 0xffff0000u
#define STH_HW_DEBUG_FRAME_CNT_SHIFT 16u
/**
 * @enum stitch_reg
 * Describe stitch regs
 */

enum stitch_reg
{
	STITCH_START,
	STITCH_ROI_NUM,
	STITCH_CONFIG_BADDR,
	STITCH_SRC0_BADDR,
	STITCH_SRC1_BADDR,
	STITCH_SRC2_BADDR,
	STITCH_SRC3_BADDR,
	STITCH_LUT_BADDR,
	STITCH_DST_BADDR,
	STITCH_FUNC_INT_MASK,
	STITCH_FUNC_INT,
	STITCH_FUNC_ERR_STATUS,
	STITCH_TIME_LIMIT,
	STITCH_TIME,
	STITCH_DMA_RST,
	STITCH_DEBUG0,
	NUM_OF_STITCH_REG,
};
enum stitch_reg_field{
	STITCH_F_START,
	STITCH_F_ROI_NUM,

	STITCH_F_DONE_MASK,
	STITCH_F_DMARST_DONE_MASK,
	STITCH_F_DMARESP_ERR_MASK,
	STITCH_F_MULTISTART_ERR_MASK,
	STITCH_F_ROINUM_ERR_MASK,
	STITCH_F_TIMEOUT_ERR_MASK,
	STITCH_F_CONFIG_ERR_MASK,
	STITCH_F_ROIWH_ERR_MASK,
	STITCH_F_ROIMOD_ERR_MASK,

	STITCH_F_DONE_INT,
	STITCH_F_DMARST_DONE_INT,
	STITCH_F_DMARESP_ERR_INT,
	STITCH_F_MULTISTART_ERR_INT,
	STITCH_F_ROINUM_ERR_INT,
	STITCH_F_TIMEOUT_ERR_INT,
	STITCH_F_CONFIG_ERR_INT,
	STITCH_F_ROIWH_ERR_INT,
	STITCH_F_ROIMOD_ERR_INT,

	STITCH_F_DET_ROIERR_IDX,

	STITCH_F_DMA_CONNECT,
	STITCH_F_DMA_RST,

	NUM_OF_STITCH_FIELD,
};

s32 sth_hw_set_src_addr(void __iomem *base_addr, u32 addr0, u32 addr1, u32 addr2, u32 addr3);
s32 sth_hw_set_dst_addr(void __iomem *base_addr, u32 addr);
s32 sth_hw_set_lut_addr(void __iomem *base_addr, u32 addr);
s32 sth_hw_set_roi_nums(void __iomem *base_addr, u32 rois);
u32 sth_hw_get_irq_state(void __iomem *base_addr);
void sth_hw_rest_dma(void __iomem *base_addr);
void sth_hw_triger_start(void __iomem *base_addr);
void sth_hw_set_irq_mask(void __iomem *base_addr, u32 mask);
s32 sth_hw_set_cfg_addr(void __iomem *base_addr, u32 addr);
s32 sth_hw_set_timeout(void __iomem *base_addr, u32 timeout);
u32 sth_hw_get_runtime(void __iomem *base_addr);
void sth_hw_dump(const void __iomem *base_reg);
s32 sth_judge_done(void __iomem *base_addr, u32 *frame_cnt);
s32 sth_hw_judge_irq_state(void __iomem *base_addr);
u32  sth_get_framedone_cnt(void __iomem *base_addr);
#endif