/**
 * @file: hobot_pym_hw_reg.c
 * @
 * @NO{S09E02C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_dev_pym.h"
#include "hobot_pym_hw_reg.h"
#include "pym_hw_api.h"
#include "vio_hw_common_api.h"

/**
 * Purpose: pym common register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_pym_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def pym_cmn_regs[NUM_OF_PYM_CMN_REG] = {
	{"PYM_CTRL",                 0x0000, RW, 0xC5C},
	{"PYM_INT_MASK",             0x0004, RW, 0x3807},
	{"PYM_INT_STATUS",           0x0008, W1C, 0x0},
	{"PYM_DMA_CTRL",             0x000C, WO, 0x0},
	{"PYM_DDR_START",            0x00BC, WO, 0x0},
	{"PYM_COMMON_CFG_RDY",       0x00D0, RW, 0x0},
	{"PYM_CAMERA0_CFG_RDY",      0x00D4, RW, 0x0},
	{"PYM_CAMERA1_CFG_RDY",      0x00D8, RW, 0x0},
	{"PYM_CAMERA2_CFG_RDY",      0x00DC, RW, 0x0},
	{"PYM_CAMERA3_CFG_RDY",      0x00E0, RW, 0x0},
	{"PYM_CAMERA4_CFG_RDY",      0x00E4, RW, 0x0},
	{"PYM_CAMERA5_CFG_RDY",      0x00E8, RW, 0x0},
	{"PYM_CAMERA6_CFG_RDY",      0x00EC, RW, 0x0},
	{"PYM_CAMERA7_CFG_RDY",      0x00F0, RW, 0x0},
	{"PYM_ALL_CLK_GATE_EN",      0x00F4, RW, 0x1},
	{"PYM_CAMERA_ID",            0x00F8, WO, 0x0},
	{"PYM_TIMEOUT_GRP",          0x00FC, RW, 0xfffffff0},
	{"PYM_ERR_CLEAR",            0x0100, WO, 0x0},
	{"PYM_STATUS0",              0x0104, RO, 0x0},
	{"PYM_STATUS1",              0x0108, RO, 0x9400000},
	{"PYM_STATUS2",              0x010C, RO, 0x0},
	{"PYM_STATUS3",              0x0110, RO, 0x0},
	{"PYM_STATUS4",              0x0114, RO, 0xE0010000},
	{"PYM_STATUS5",              0x0118, RO, 0x0},
	{"PYM_STATUS6",              0x011C, RO, 0xE0010000},
	{"PYM_STATUS7",              0x0120, RO, 0x0},
	//j6
	{"PEND_IN_BY_INT",           0x0124, RW, 0x0},
	{"PYM_PRE_MASK",             0x0128, RW, 0x0},
	{"PYM_PRE_INT_ST",           0x012C, W1C, 0x0},
	{"CRC_CTRL",           		 0x0130, RW, 0x0},
	{"CRC_LOAD_VAL_Y",           0x0134, RW, 0x0},
	{"CRC_LOAD_VAL_UV",          0x0138, RW, 0x0},
	{"CRC_XOR_VAL",              0x013C, RW, 0x0},
	{"CRC_RESULT_ROI0_Y0",       0x0140, RO, 0x0},
	{"CRC_RESULT_ROI0_Y1",       0x0144, RO, 0x0},
	{"CRC_RESULT_ROI1_Y0",       0x0148, RO, 0x0},
	{"CRC_RESULT_ROI1_Y1",       0x014C, RO, 0x0},
	{"CRC_RESULT_ROI2_Y0",       0x0150, RO, 0x0},
	{"CRC_RESULT_ROI2_Y1",       0x0154, RO, 0x0},
	{"CRC_RESULT_ROI3_Y0",       0x0158, RO, 0x0},
	{"CRC_RESULT_ROI3_Y1",       0x015C, RO, 0x0},
	{"CRC_RESULT_ROI4_Y0",       0x0160, RO, 0x0},
	{"CRC_RESULT_ROI4_Y1",       0x0164, RO, 0x0},
	{"CRC_RESULT_ROI5_Y0",       0x0168, RO, 0x0},
	{"CRC_RESULT_ROI5_Y1",       0x016C, RO, 0x0},
	{"CRC_RESULT_ROI0_UV0",      0x0170, RO, 0x0},
	{"CRC_RESULT_ROI0_UV1",      0x0174, RO, 0x0},
	{"CRC_RESULT_ROI1_UV0",      0x0178, RO, 0x0},
	{"CRC_RESULT_ROI1_UV1",      0x017C, RO, 0x0},
	{"CRC_RESULT_ROI2_UV0",      0x0180, RO, 0x0},
	{"CRC_RESULT_ROI2_UV1",      0x0184, RO, 0x0},
	{"CRC_RESULT_ROI3_UV0",      0x0188, RO, 0x0},
	{"CRC_RESULT_ROI3_UV1",      0x018C, RO, 0x0},
	{"CRC_RESULT_ROI4_UV0",      0x0190, RO, 0x0},
	{"CRC_RESULT_ROI4_UV1",      0x0194, RO, 0x0},
	{"CRC_RESULT_ROI5_UV0",      0x0198, RO, 0x0},
	{"CRC_RESULT_ROI5_UV1",      0x019C, RO, 0x0},
	{"CRC_FRAME_IN_Y",      	 0x01A0, RW, 0x0},
	{"CRC_FRAME_IN_UV",      	 0x01A4, RW, 0x0},
	{"PYM_QEMU_FRAME_ID",    	 0x0200, RW, 0x0},
	{"PYM_QEMU_TIMESTAMP_H",     0x0204, RW, 0x0},
	{"PYM_QEMU_TIMESTAMP_L",     0x0208, RW, 0x0},
};

/**
 * Purpose: pym shadow register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_pym_hw_reg.c
 * Attention: NA
 */
static struct vio_reg_def pym_shd_regs[NUM_OF_PYM_SHD_REG] = {
	{"PYM_S_DISP_PARAM",           0x0000, RW, 0x1F40000},
	{"PYM_S_DISP_PIC_PARAM0",      0x0004, RW, 0x8700F00},
	{"PYM_S_DISP_PIC_PARAM1",      0x0008, RW, 0x640002},
	{"PYM_S_DISP_PIC_PARAM2",      0x000C, RW, 0x120000},
	{"PYM_S_SRC_IN_STRIDE",        0x0064, RW, 0xF000F00},
	{"PYM_S_BL_LAYER_EN",    	   0x0068, RW, 0x0},
	{"PYM_S_ROI_DS_CTRL",  		   0x00C4, RW, 0x0},
	{"PYM_S_ROI_DS_BASIC_SELECT",  0x00C8, RW, 0x0},
	{"PYM_S_ROI_0_START",          0x00CC, RW, 0x0},
	{"PYM_S_ROI_0_STRIDE",         0x00D0, RW, 0x0},
	{"PYM_S_ROI_0_STEP",           0x00D4, RW, 0x0},
	{"PYM_S_ROI_0_OUT",            0x00D8, RW, 0x0},
	{"PYM_S_ROI_0_PHASE",          0x00DC, RW, 0x0},
	{"PYM_S_ROI_1_START",          0x00E0, RW, 0x0},
	{"PYM_S_ROI_1_STRIDE",         0x00E4, RW, 0x0},
	{"PYM_S_ROI_1_STEP",           0x00E8, RW, 0x0},
	{"PYM_S_ROI_1_OUT",            0x00EC, RW, 0x0},
	{"PYM_S_ROI_1_PHASE",          0x00F0, RW, 0x0},
	{"PYM_S_ROI_2_START",          0x00F4, RW, 0x0},
	{"PYM_S_ROI_2_STRIDE",         0x00F8, RW, 0x0},
	{"PYM_S_ROI_2_STEP",           0x00FC, RW, 0x0},
	{"PYM_S_ROI_2_OUT",            0x0100, RW, 0x0},
	{"PYM_S_ROI_2_PHASE",          0x0104, RW, 0x0},
	{"PYM_S_ROI_3_START",          0x0108, RW, 0x0},
	{"PYM_S_ROI_3_STRIDE",         0x010C, RW, 0x0},
	{"PYM_S_ROI_3_STEP",           0x0110, RW, 0x0},
	{"PYM_S_ROI_3_OUT",            0x0114, RW, 0x0},
	{"PYM_S_ROI_3_PHASE",          0x0118, RW, 0x0},
	{"PYM_S_ROI_4_START",          0x011C, RW, 0x0},
	{"PYM_S_ROI_4_STRIDE",         0x0120, RW, 0x0},
	{"PYM_S_ROI_4_STEP",           0x0124, RW, 0x0},
	{"PYM_S_ROI_4_OUT",            0x0128, RW, 0x0},
	{"PYM_S_ROI_4_PHASE",          0x012C, RW, 0x0},
	{"PYM_S_ROI_5_START",          0x0130, RW, 0x0},
	{"PYM_S_ROI_5_STRIDE",         0x0134, RW, 0x0},
	{"PYM_S_ROI_5_STEP",           0x0138, RW, 0x0},
	{"PYM_S_ROI_5_OUT",            0x013C, RW, 0x0},
	{"PYM_S_ROI_5_PHASE",          0x0140, RW, 0x0},
	{"PYM_S_IN_WATERMARK_0",       0x0144, RW, 0x0},
	{"PYM_S_IN_WATERMARK_1",       0x0148, RW, 0x0},
	{"PYM_S_IN_WATERMARK_2",       0x014C, RW, 0x0},
	{"PYM_S_IN_WATERMARK_3",       0x0150, RW, 0x0},
	{"PYM_S_ROI_US_Y_PHASE_V",     0x0154, RW, 0x0},
	{"PYM_S_ROI_US_Y_PHASE_H",     0x0158, RW, 0x0},
	{"PYM_S_IN_Y_ADDR",     	   0x0160, RW, 0x0},
	{"PYM_S_IN_UV_ADDR",     	   0x0164, RW, 0x0},
	{"PYM_S_ROI_DS_0_Y_ADDR",      0x0170, RW, 0x0},
	{"PYM_S_ROI_DS_0_UV_ADDR",     0x0174, RW, 0x0},
	{"PYM_S_ROI_DS_1_Y_ADDR",      0x0178, RW, 0x0},
	{"PYM_S_ROI_DS_1_UV_ADDR",     0x017C, RW, 0x0},
	{"PYM_S_ROI_DS_2_Y_ADDR",      0x0180, RW, 0x0},
	{"PYM_S_ROI_DS_2_UV_ADDR",     0x0184, RW, 0x0},
	{"PYM_S_ROI_DS_3_Y_ADDR",      0x0188, RW, 0x0},
	{"PYM_S_ROI_DS_3_UV_ADDR",     0x018C, RW, 0x0},
	{"PYM_S_ROI_DS_4_Y_ADDR",      0x0190, RW, 0x0},
	{"PYM_S_ROI_DS_4_UV_ADDR",     0x0194, RW, 0x0},
	{"PYM_S_ROI_DS_5_Y_ADDR",      0x0198, RW, 0x0},
	{"PYM_S_ROI_DS_5_UV_ADDR",     0x019C, RW, 0x0},
	{"PYM_S_IN_UV_WATERMARK_0",    0x01A0, RW, 0x0},
	{"PYM_S_IN_UV_WATERMARK_1",    0x01A4, RW, 0x0},
	{"PYM_S_IN_UV_WATERMARK_2",    0x01A8, RW, 0x0},
	{"PYM_S_IN_UV_WATERMARK_3",    0x01AC, RW, 0x0},
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{"PYM_S_ORIGIN_DATA_TYPE",     0x01B0, RW, 0x0},
	{"PYM_S_ROI_WRITE_8BIT_EN",    0x01B4, RW, 0xFFF},
#endif
};

/**
 * Purpose: pym register bit field
 * Value: fixed bit attributes
 * Range: hobot_pym_hw_reg.c
 * Attention: NA
 */
static const struct vio_field_def pym_fields[NUM_OF_PYM_FIELD] = {
	{(u32)PYM_CTRL, (u32)PYM_F_IN_LINEBUF_WATERMARK,  8,  4, 10},
	{(u32)PYM_CTRL, (u32)PYM_F_ONLINE_SRC,  7,  1, 0x1},
	{(u32)PYM_CTRL, (u32)PYM_F_ONLINE_EN,  6,  1, 0x1},
	{(u32)PYM_CTRL, (u32)PYM_F_AXI_BURST_LEN,  2,  4, 7},
	{(u32)PYM_CTRL, (u32)PYM_F_DATA_FORMAT,  1,  1, 0},
	{(u32)PYM_CTRL, (u32)PYM_F_INPUT_MODE,  0,  1, 0},
	{(u32)PYM_DMA_CTRL, (u32)PYM_F_DROP_DMA_RESET,  0,  2, 0},
	{(u32)PYM_S_DISP_PARAM,	 (u32)PYM_F_PIXEL_NUM,	16, 13, 0x500},
	{(u32)PYM_S_DISP_PIC_PARAM0, (u32)PYM_F_PIC_HEIGHT, 16, 13, 0x870},
	{(u32)PYM_S_DISP_PIC_PARAM0, (u32)PYM_F_PIC_WIDTH,  0, 13, 0xF00},
	{(u32)PYM_S_DISP_PIC_PARAM1, (u32)PYM_F_SUFFIX_HB_VAL, 16, 13, 100},
	{(u32)PYM_S_DISP_PIC_PARAM1, (u32)PYM_F_PREFIX_HB_VAL,  0, 13, 0},
	{(u32)PYM_S_DISP_PIC_PARAM2, (u32)PYM_F_SUFFIX_VB_VAL, 16, 13, 18},
	{(u32)PYM_S_DISP_PIC_PARAM2, (u32)PYM_F_PREFIX_VB_VAL,  0, 13, 2},
	{(u32)PYM_S_SRC_IN_STRIDE, (u32)PYM_F_SRC_IN_Y_STRIDE, 16, 16, 0xF00},
	{(u32)PYM_S_SRC_IN_STRIDE, (u32)PYM_F_SRC_IN_UV_STRIDE, 0, 16, 0xF00},
	{(u32)PYM_S_ROI_DS_CTRL, (u32)PYM_F_ROI_DS_UV_BYPASS,  8,  6, 0},
	{(u32)PYM_S_ROI_DS_CTRL, (u32)PYM_F_ROI_DS_EN,  0,  6, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_5_BASIC_LAYER, 27,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_5_BASIC_SEL, 25,  2, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_4_BASIC_LAYER, 22,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_4_BASIC_SEL, 20,  2, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_3_BASIC_LAYER, 17,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_3_BASIC_SEL, 15,  2, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_2_BASIC_LAYER, 12,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_2_BASIC_SEL, 10,  2, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_1_BASIC_LAYER,  7,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_1_BASIC_SEL,  5,  2, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_0_BASIC_LAYER,  2,  3, 0},
	{(u32)PYM_S_ROI_DS_BASIC_SELECT, (u32)PYM_F_ROI_0_BASIC_SEL,  0,  2, 0},
	{(u32)PYM_S_ROI_0_START, (u32)PYM_F_ROI_DS_LEFT, 16, 12, 0},
	{(u32)PYM_S_ROI_0_START, (u32)PYM_F_ROI_DS_TOP,   0, 12, 0},
	{(u32)PYM_S_ROI_0_STRIDE, (u32)PYM_F_ROI_DS_Y_STRIDE, 16, 16, 0},
	{(u32)PYM_S_ROI_0_STRIDE, (u32)PYM_F_ROI_DS_UV_STRIDE, 0, 16, 0},
	{(u32)PYM_S_ROI_0_STEP, (u32)PYM_F_ROI_DS_STEP_H,  16, 16, 0},
	{(u32)PYM_S_ROI_0_STEP, (u32)PYM_F_ROI_DS_STEP_V,  0,  16, 0},
	{(u32)PYM_S_ROI_0_OUT, (u32)PYM_F_ROI_DS_OUT_HEIGHT, 16, 13, 0},
	{(u32)PYM_S_ROI_0_OUT, (u32)PYM_F_ROI_DS_OUT_WIDTH,   0, 13, 0},
	{(u32)PYM_S_ROI_0_PHASE, (u32)PYM_F_ROI_DS_Y_PHASE_H, 16, 16, 0},
	{(u32)PYM_S_ROI_0_PHASE, (u32)PYM_F_ROI_DS_Y_PHASE_V, 0,  16, 0},
	{(u32)PYM_S_IN_WATERMARK_0, (u32)PYM_F_PRE_1_INT_WATERMARK, 16, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_0, (u32)PYM_F_PRE_0_INT_WATERMARK,  0, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_1, (u32)PYM_F_PRE_3_INT_WATERMARK, 16, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_1, (u32)PYM_F_PRE_2_INT_WATERMARK,  0, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_2, (u32)PYM_F_PRE_5_INT_WATERMARK, 16, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_2, (u32)PYM_F_PRE_4_INT_WATERMARK,  0, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_3, (u32)PYM_F_PRE_7_INT_WATERMARK, 16, 13, 0},
	{(u32)PYM_S_IN_WATERMARK_3, (u32)PYM_F_PRE_6_INT_WATERMARK,  0, 13, 0},
	{(u32)PYM_CAMERA_ID, (u32)PYM_F_CAM_ID_TAG,  	4, 3, 0},
	{(u32)PYM_CAMERA_ID, (u32)PYM_F_CAM_ID_MODE,  	3, 1, 0},
	{(u32)PYM_CAMERA_ID, (u32)PYM_F_CAM_MANUAL_ID,  0, 3, 0},
};

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the water mark value of input line buffer register;
 * @param[in] *base_reg: IO base address;
 * @param[in] water_mark: the water mark value of input line buffer;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_linebuf_watermark(void __iomem *base_reg, u8 water_mark)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
			 &pym_fields[PYM_F_IN_LINEBUF_WATERMARK], water_mark);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set source cfg for online mode;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_online_src(void __iomem *base_reg, u8 cfg)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
			 &pym_fields[PYM_F_ONLINE_SRC], cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set Y crc value;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_crc_y_value(void __iomem *base_reg, u32 value)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[CRC_FRAME_IN_Y], value);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set UV crc value;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_crc_uv_value(void __iomem *base_reg, u32 value)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[CRC_FRAME_IN_UV], value);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable online input mode;
 * @param[in] *base_reg: IO base address;
 * @param[in] en: 1 means enable, 0 means disable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_online_en(void __iomem *base_reg, u32 en)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
			 &pym_fields[PYM_F_ONLINE_EN], en);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set input date format;
 * @param[in] *base_reg: IO base address;
 * @param[in] fmt: data format;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_data_fmt(void __iomem *base_reg, u8 fmt)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
			 &pym_fields[PYM_F_DATA_FORMAT], fmt);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set input path mode: online or offline;
 * @param[in] *base_reg: IO base address;
 * @param[in] mode
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_select_input_path(void __iomem *base_reg, u8 mode)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
			 &pym_fields[PYM_F_INPUT_MODE], mode);
}

void pym_set_burst_len(void __iomem *base_reg, u8 burst_len)
{
    vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CTRL],
                &pym_fields[PYM_F_AXI_BURST_LEN], burst_len);
}
/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set dma reset mode;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_dma_reset(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_DMA_CTRL],
			 &pym_fields[PYM_F_DROP_DMA_RESET], 0x1);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set force drop bit;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_force_drop(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_DMA_CTRL],
			 &pym_fields[PYM_F_DROP_DMA_RESET], 0x2);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Read interrupt status register value;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] *status: interrupt status value;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_get_intr_status(void __iomem *base_reg, u32 *status)
{
	*status = vio_hw_get_reg(base_reg, &pym_cmn_regs[PYM_INT_STATUS]);
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_INT_STATUS], *status);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the interrupt mask value;
 * @param[in] *base_reg: IO base address;
 * @param[in] intr_mask: interrupt mask value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_intr_mask(void __iomem *base_reg, u32 intr_mask)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_INT_MASK], intr_mask);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get pre interrupt status;
 * @param[in] *base_reg: IO base address;
 * @retval None;
 * @param[out] *status: pre interrupt status;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_get_pre_intr_status(void __iomem *base_reg, u32 *status)
{
	*status = vio_hw_get_reg(base_reg, &pym_cmn_regs[PYM_PRE_INT_ST]);
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_PRE_INT_ST], *status);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Read the interrupt mask register value;
 * @param[in] *base_reg: IO base address;
 * @retval interrupt mask value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_pre_intr_mask(void __iomem *base_reg, u32 intr_mask)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_PRE_MASK], intr_mask);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Trigger dma read mode;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_rdma_start(void __iomem *base_reg)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_DDR_START], 1);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the common shadow registers on ready/standby state;
 * @param[in] *base_reg: IO base address;
 * @param[in] enable: 0 means standby state, 1 means ready state;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_common_rdy(void __iomem *base_reg, u8 enable)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_COMMON_CFG_RDY], enable);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the shadow group registers on ready/standby state;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow number of shadow group;
 * @param[in] enable: 0 means standby state, 1 means ready state;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_shd_rdy(void __iomem *base_reg, u8 shadow_index, u8 enable)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[(u32)PYM_CAMERA0_CFG_RDY + shadow_index], enable);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable/disable clock gate;
 * @param[in] *base_reg: IO base address;
 * @param[in] enable: 0 means disable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_clk_gate(void __iomem *base_reg, u32 enable)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_ALL_CLK_GATE_EN], enable);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Select shadow group to apply;;
 * @param[in] *base_reg: IO base address;
 * @param[in] cfg: shadow index;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_shd_select(void __iomem *base_reg, u8 cfg)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CAMERA_ID],
		&pym_fields[PYM_F_CAM_MANUAL_ID], cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set tag mode;
 * @param[in] *base_reg: IO base address;
 * @param[in] *cfg: 0 means manual mode and 1 means auto mode;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_shd_mode(void __iomem *base_reg, u8 cfg)
{
	vio_hw_set_field(base_reg, &pym_cmn_regs[PYM_CAMERA_ID],
		&pym_fields[PYM_F_CAM_ID_MODE], cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set tag id;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 pym_get_shd_tag(void __iomem *base_reg)
{
	return vio_hw_get_field(base_reg, &pym_cmn_regs[PYM_CAMERA_ID],
		&pym_fields[PYM_F_CAM_ID_TAG]);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set hardware timeout value;
 * @param[in] *base_reg: IO base address;
 * @param[in] timeout: timeout value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_timeout_grp(void __iomem *base_reg, u32 timeout)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_TIMEOUT_GRP], timeout);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Clear roi error status;
 * @param[in] *base_reg: IO base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_roi_err_clr(void __iomem *base_reg)
{
	vio_hw_set_reg(base_reg, &pym_cmn_regs[PYM_ERR_CLEAR], 1);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Read debug status register value;
 * @param[in] *base_reg: IO base address;
 * @param[in] index: index number of status registers;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 pym_get_status(const void __iomem *base_reg, u8 index)
{
	u32 offset;

	offset = (u32)PYM_STATUS0 + index;
	return vio_hw_get_reg(base_reg, &pym_cmn_regs[offset]);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set register field value in shadow group;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow numbers of shadow group;
 * @param[in] shd_reg: reg index;
 * @param[in] reg_field_id: field index;
 * @param[in] cfg: cfg value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_shd_set_field(void __iomem *base_reg, u8 shadow_index,
	u32 shd_reg, u32 reg_field_id, u32 cfg)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[shd_reg],
			&pym_fields[reg_field_id],
			cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the number of pixels required for startup
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow numbers of shadow group;
 * @param[in] cfg: pixels number;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_disp_param(void __iomem *base_reg, u8 shadow_index, u32 cfg)
{
	pym_shd_set_field(base_reg, shadow_index, (u32)PYM_S_DISP_PARAM, (u32)PYM_F_PIXEL_NUM, cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the input picture resolution;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] pic_width: input picture width;
 * @param[in] pic_height: input picture height;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_src_resolution(void __iomem *base_reg, u8 shadow_index,
		u32 pic_width, u32 pic_height)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM0, (u32)PYM_F_PIC_HEIGHT, pic_height);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM0, (u32)PYM_F_PIC_WIDTH, pic_width);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set horizontal blank value;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] suffix_hb_val: horizontal suffix blank value;
 * @param[in] prefix_hb_val: horizontal prefix blank value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_hblank(void __iomem *base_reg, u8 shadow_index,
		u32 suffix_hb_val, u32 prefix_hb_val)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM1, (u32)PYM_F_SUFFIX_HB_VAL, suffix_hb_val);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM1, (u32)PYM_F_PREFIX_HB_VAL, prefix_hb_val);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set vertical blank value;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] suffix_vb_val: vertical suffix blank value;
 * @param[in] prefix_vb_val: vertical prefix blank value;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_vblank(void __iomem *base_reg, u8 shadow_index,
	u32 suffix_vb_val, u32 prefix_vb_val)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM2, (u32)PYM_F_SUFFIX_VB_VAL, suffix_vb_val);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_DISP_PIC_PARAM2, (u32)PYM_F_PREFIX_VB_VAL, prefix_vb_val);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set bl max enable;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] y_stride: Y stride value;
 * @param[in] uv_stride: UV stride value;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */ 
void pym_shd_src_input_stride(void __iomem *base_reg, u8 shadow_index,
		u32 y_stride, u32 uv_stride)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_SRC_IN_STRIDE, (u32)PYM_F_SRC_IN_Y_STRIDE, y_stride);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_SRC_IN_STRIDE, (u32)PYM_F_SRC_IN_UV_STRIDE, uv_stride);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set bl max enable;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] en: 0 means disable and 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */ 
void pym_shd_set_bl_max_en(void __iomem *base_reg, u8 shadow_index, u8 en)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
		&pym_shd_regs[PYM_S_BL_LAYER_EN], en);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set UV bypass mode of downscaler layers;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] cfg: UV bypass cfg of multi layers 
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */ 
void pym_shd_ds_enable_uv_bypass(void __iomem *base_reg, u8 shadow_index, u8 cfg)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_ROI_DS_CTRL, (u32)PYM_F_ROI_DS_UV_BYPASS, cfg);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable/disable dma output of downscaler layers;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] enable: 0 means disable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_enable_layer(void __iomem *base_reg, u8 shadow_index, u8 enable)
{
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_ROI_DS_CTRL, (u32)PYM_F_ROI_DS_EN, enable);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Select the data source layer of downscaler layer;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] port_num: layer number of downscaler layer;
 * @param[in] layer_index: layer number of gs/bl layer;
 * @param[in] basic_sel: 0 means that select source layer, 1 means that select bl layers;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_basic_select(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u8 layer_index, u8 basic_sel)
{
	u32 field_offset;

	field_offset = (u32)PYM_F_ROI_0_BASIC_SEL - (port_num * REG_STEP_2);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_ROI_DS_BASIC_SELECT, field_offset, basic_sel);

	field_offset = (u32)PYM_F_ROI_0_BASIC_LAYER - (port_num * REG_STEP_2);
	pym_shd_set_field(base_reg, shadow_index,
		(u32)PYM_S_ROI_DS_BASIC_SELECT, field_offset, layer_index);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the ROI coordinate point value of downscaler layer;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] port_num: layer number of downscaler layer; 
 * @param[in] *rect: rectangle description;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_config_roi(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, const struct roi_rect *rect)
{
	u32 offset;

	offset = (u32)PYM_S_ROI_0_START + (REG_STEP_5 * port_num);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_TOP, rect->roi_y);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_LEFT, rect->roi_x);

	offset = (u32)PYM_S_ROI_0_OUT + (REG_STEP_5 * port_num);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_OUT_HEIGHT, rect->roi_height);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_OUT_WIDTH, rect->roi_width);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set Y/UV stride value of downscaler layer;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] port_num: layer number of downscaler layer; 
 * @param[in] y_stride: Y plane stride value; 
 * @param[in] uv_stride: UV plane stride value; 
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_config_stride(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u32 y_stride, u32 uv_stride)
{
	u32 offset;

	offset = (u32)PYM_S_ROI_0_STRIDE + (port_num * REG_STEP_5);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_Y_STRIDE, y_stride);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_UV_STRIDE, uv_stride);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the step value of horizontal sampling and vertical sampling;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] port_num: layer number of downscaler layer; 
 * @param[in] step_w: step value of horizontal sampling; 
 * @param[in] step_h: step value of vertical sampling; 
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_set_step(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u32 step_w, u32 step_h)
{
	u32 offset;

	offset = (u32)PYM_S_ROI_0_STEP + (port_num * REG_STEP_5);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_STEP_H, step_w);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_STEP_V, step_h);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the phase value of horizontal sampling and vertical sampling;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] port_num: layer number of downscaler layer; 
 * @param[in] step_w: phase value of horizontal sampling; 
 * @param[in] step_h: phase value of vertical sampling; 
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_ds_set_phase(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u32 phase_w, u32 phase_h)
{
	u32 offset;

	offset = (u32)PYM_S_ROI_0_PHASE + (port_num * REG_STEP_5);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_Y_PHASE_H, phase_w);
	pym_shd_set_field(base_reg, shadow_index, offset,
		(u32)PYM_F_ROI_DS_Y_PHASE_V, phase_h);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the line numbers of water level interrupt;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] index: water level interrupt number;
 * @param[in] value: line numbers;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_watermark(void __iomem *base_reg, u8 shadow_index,
		u32 index, u32 value)
{
	u32 offset;

	offset = (u32)PYM_S_IN_WATERMARK_0 + (index / REG_STEP_2);
	if ((index % REG_STEP_2) == 0u)
		pym_shd_set_field(base_reg, shadow_index, offset,
			(u32)PYM_F_PRE_0_INT_WATERMARK, value);
	else
		pym_shd_set_field(base_reg, shadow_index, offset,
			(u32)PYM_F_PRE_1_INT_WATERMARK, value);

}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the line numbers of water level interrupt;
 * @param[in] *base_reg: IO base address;
 * @param[in] shadow_index: shadow index;
 * @param[in] index: water level interrupt number;
 * @param[in] value: line numbers;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_rdma_addr(void __iomem *base_reg, u8 shadow_index,
		u32 y_addr, u32 uv_addr)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[PYM_S_IN_Y_ADDR], y_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[PYM_S_IN_UV_ADDR], uv_addr);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set the buffer address of downscaler layer;
 * @param[in] *base_reg: IO base address;
 * @param[in] port_num: layer number;
 * @param[in] y_addr: Y plane base address;
 * @param[in] uv_addr: UV plane base address;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_shd_set_ds_wdma_addr(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u32 y_addr, u32 uv_addr)
{
	u32 y_offset, uv_offset;

	y_offset = (u32)PYM_S_ROI_DS_0_Y_ADDR + port_num * REG_STEP_2;
	uv_offset = (u32)PYM_S_ROI_DS_0_UV_ADDR + port_num * REG_STEP_2;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[y_offset], y_addr);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[uv_offset], uv_addr);
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
//0x0 or 0x3 8bit
//0x1 10bit
//0x2 12bit
void pym_shd_set_indata_type(void __iomem *base_reg, u8 shadow_index, u32 type)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[PYM_S_ORIGIN_DATA_TYPE], type);
}


void pym_shd_set_outdata_type(void __iomem *base_reg, u8 shadow_index, u32 type)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	vio_hw_set_reg(base_reg + SHD_OFFSET(shadow_index),
			&pym_shd_regs[PYM_S_ROI_WRITE_8BIT_EN], type);
}
#endif

#ifdef CONFIG_HOBOT_PYM_QEMU
/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get frame id in qemu system;
 * @param[in] *base_reg: IO base address;
 * @retval frame id value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 pym_get_qemu_frame_id(void __iomem *base_reg)
{
	return vio_hw_get_reg(base_reg,
				&pym_cmn_regs[PYM_QEMU_FRAME_ID]);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get high 32bits timestamp in qemu system;
 * @param[in] *base_reg: IO base address;
 * @retval timestamp value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 pym_get_qemu_timestamp_h(void __iomem *base_reg)
{
	return vio_hw_get_reg(base_reg,
				&pym_cmn_regs[PYM_QEMU_TIMESTAMP_H]);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get low 32bits timestamp in qemu system;
 * @param[in] *base_reg: IO base address;
 * @retval timestamp value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 pym_get_qemu_timestamp_l(void __iomem *base_reg)
{
	return vio_hw_get_reg(base_reg,
				&pym_cmn_regs[PYM_QEMU_TIMESTAMP_L]);
}
#endif

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Print all registers value of pym hardware;
 * @param[in] *base_reg: IO base address;
 * @param[in] hw_id: PYM hardware number;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_hw_dump(const void __iomem *base_reg)
{
	u32 i;

	vio_hw_dump_regs(base_reg, pym_cmn_regs, (u32)NUM_OF_PYM_CMN_REG);
	for (i = 0; i < SHADOW_MAX_NUM; i++) {
		vio_info("=====================shadow %d====================\n", i);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		vio_hw_dump_regs(base_reg + SHD_OFFSET(i),
			&pym_shd_regs[PYM_S_DISP_PARAM], (u32)NUM_OF_PYM_SHD_REG);
	}
}
