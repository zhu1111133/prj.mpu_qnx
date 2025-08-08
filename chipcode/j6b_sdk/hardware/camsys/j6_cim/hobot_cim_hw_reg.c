/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_cim_hw_reg.h"
#include "hobot_dev_cim.h"
#include "cim_hw_api.h"
#include "hobot_dev_cim_os.h"

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t g_cim_tp_blank;

/**
 * Purpose: cimregister attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_hw_reg.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def cim_regs[NUM_OF_CIM_REG]={
	{"CIM_CTRL",                 0x0000, RW, 0x700},
	{"CIM_ISP_OUT_CH_EN",        0x0004, RW, 0x0},
	{"CIM_IPI_CH_SW_RST",        0x0008, RW, 0x0},
	{"CIM_IPI_STATUS0",          0x000C, RO, 0x0},
	{"CIM_IPI_STATUS1",          0x0010, W1C, 0x0},
	{"CIM_IPI_STATUS2",          0x0014, W1C, 0x0},
	{"FIFO_DMA_STATUS0",         0x0018, RO, 0x0},
	{"FIFO_DMA_STATUS1",         0x001C, RO, 0x0},
	{"FIFO_DMA_STATUS2",         0x0020, W1C, 0x0},
	{"FIFO_DMA_STATUS3",         0x0024, RO, 0x0},
	{"FIFO_DMA_STATUS4",         0x0028, RO, 0x0},
	{"FIFO_DMA_STATUS5",         0x002C, RO, 0x0},
	{"FIFO_DMA_STATUS6",         0x0030, RO, 0x0},
	{"FIFO_DMA_STATUS7",         0x0034, RO, 0x0},
	{"FIFO_DMA_STATUS8",         0x0038, RO, 0x0},
	{"FIFO_DMA_STATUS9",         0x003C, RO, 0x0},
	{"FIFO_DMA_STATUS10",        0x0040, RO, 0x0},
	{"FIFO_DMA_WCH_DONE_EN0",    0x0048, RW, 0x0},
	{"FIFO_DMA_WCH_DONE_EN1",    0x004C, RW, 0x0},
	{"CIM_DROP_EN",              0x0050, RW, 0xF00},
	{"FRAME_EXTRACT_EN",         0x0054, RW, 0x0},
};

static struct vio_reg_def cim_ipi_regs[NUM_OF_CIM_IPI_REG]={
	{"ENABLE_CTRL",                    0x0000, RW, 0x24},
	{"IPI_IMG_SIZE",                   0x0004, RW, 0x1400010},
	{"IPI_DATA_CTRL",                  0x0008, RW, 0x12C},
	{"IPI_FS_INT_EN",                  0x000C, RW, 0x0},
	{"IPI_FE_INT_EN",                  0x0010, RW, 0x0},
	{"IPI_WERR_INT_EN",                0x0014, RW, 0x0},
	{"IPI_HERR_INT_EN",                0x0018, RW, 0x0},
	{"IPI_FS_INT_ST",                  0x001C, W1C, 0x0},
	{"IPI_FE_INT_ST",                  0x0020, W1C, 0x0},
	{"IPI_WERR_INT_ST",                0x0024, W1C, 0x0},
	{"IPI_HERR_INT_ST",                0x0028, W1C, 0x0},
	{"FRAME_ID_CFG_IPI0",              0x002C, RW, 0x10000},
	{"FRAME_ID_RPT0",                  0x0030, RO, 0x0},
	{"TIMESTAMP_EN_CFG",               0x0034, RW, 0x0},
	{"TIMESTAMP_RPT_IPI0_LSB",         0x0038, RO, 0x0},
	{"TIMESTAMP_RPT_IPI0_MSB",         0x003C, RO, 0x0},
	{"TIMESTAMP_RPT_LPWM0_LSB",        0x0040, RO, 0x0},
	{"TIMESTAMP_RPT_LPWM0_MSB",        0x0044, RO, 0x0},
	{"IPI_FRAME_CTRL",                 0x004C, RW, 0x0},
	{"DMA_WR0_DATA_CTRL",              0x0050, WO, 0x2C},
	{"DMA_WR1_DATA_CTRL",              0x0054, WO, 0x0},
	{"DMA_WR2_DATA_CTRL",              0x0058, WO, 0x2C},
	{"DMA_RD0_DATA_CTRL0",             0x0060, WO, 0x0},
	{"DMA_RD0_DATA_CTRL1",             0x0064, WO, 0xF00},
	{"DATA_MNR_EN_CFG",                0x006C, RW, 0x0},
	{"IPI0_DATA_MNR_THR",              0x0070, RW, 0x0},
	{"IPI_CRC_LINE_ERR_CNT0",          0x0074, RO, 0x0},
	{"IPI_DBG",                        0x0078, RW, 0x0},
	{"TPG_CTRL0",                      0x007C, RW, 0x0},
	{"TPG_CTRL1",                      0x0080, RW, 0x0},
	{"TPG_CTRL2",                      0x0084, RW, 0x0},
	{"TPG_CTRL3",                      0x0088, RW, 0x0},
	{"TPG_CTRL4",                      0x008C, RW, 0x0},
	{"TPG_CTRL5",                      0x0090, RW, 0x0},
	{"CRC_CTRL",                       0x0094, RW, 0x0},
	{"CRC_LOAD_VAL_WR0",               0x0098, RW, 0xFFFFFFFF},
	{"CRC_XOR_VAL_WR0",                0x009C, RW, 0x0},
	{"CRC_RESULT_WR0",                 0x00A0, RO, 0xFFFFFFFF},
	{"CRC_LOAD_VAL_WR1",               0x00A4, RW, 0xFFFFFFFF},
	{"CRC_XOR_VAL_WR1",                0x00A8, RW, 0x0},
	{"CRC_RESULT_WR1",                 0x00AC, RO, 0xFFFFFFFF},
	{"CRC_LOAD_VAL_WR2",               0x00B0, RW, 0xFFFFFFFF},
	{"CRC_XOR_VAL_WR2",                0x00B4, RW, 0x0},
	{"CRC_RESULT_WR2",                 0x00B8, RO, 0xFFFFFFFF},
	{"IPI_SIZE_ERR",                   0x00BC, RO, 0x0},
	{"ISP_CRC_CTRL",                   0x00C0, RW, 0x0},
	{"ISP_CRC_RESULT_WR0",             0x00C4, RO, 0xFFFFFFFF},
	{"ISP_CRC_RESULT_WR1",             0x00C8, RO, 0xFFFFFFFF},
	{"RX_FIFO_DMA_DROP_TIMEOUT_CTRL",  0x00CC, RW, 0x0},
	{"ENABLE_CTRL_SHD",                0x00D0, RW, 0x0},
	{"SHD_DMA_WR0_DATA_CTRL",          0x00E0, RW, 0x0},
	{"SHD_MNR_EN_CFG",                 0x00f4, RW, 0x0},
	{"PASSWD",                         0x0110, FUSA_RW, 0x0},
	{"FUSA_CTRL",                      0x0114, FUSA_RW, 0x0},
};

static struct vio_reg_def cim_roi_regs[NUM_OF_CIM_ROI_REG]={
	{"CIM_ROI_ON",               0x0000, RW, 0x0},
	{"CIM_ROI_START",                0x0004, RW, 0x0},
	{"CIM_ROI_OUTPUT_SIZE",          0x0008, RW, 0x0},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def cim_isp_roi_regs[NUM_OF_CIM_ISP_ROI_REG]={
	{"CIM_ISP_ROI_ON",               0x0000, RW, 0x0},
	{"CIM_ISP_ROI_START",                0x0004, RW, 0x0},
	{"CIM_ISP_ROI_OUTPUT_SIZE",          0x0008, RW, 0x0},
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def raws_regs[NUM_OF_RAWS_REG]={
	{"RAWS_CTRL",               0x0000, RW, 0x0},
	{"RAWS_SIZE",               0x0004, RW, 0x0},
	{"RAWS_WEIGHT01",           0x0008, RW, 0x31931339},
	{"RAWS_WEIGHT23",		    0x000C, RW, 0x93313913},
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def fifo_dma_cmn_regs[NUM_OF_FIFO_DMA_CMN_REG]={
	{"DMA_CMN_STATUS",                   0x0000, RO, 0x0},
	{"SIZE_ERR",                 0x0004, RO, 0x0},
	{"DATA_MNR0",                0x0008, RW, 0x0},
	{"DATA_MNR1",                0x000C, RW, 0x0},
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def fifo_dma_ch_regs[NUM_OF_FIFO_DMA_CH_REG]={
	{"DMA_CH_STATUS",                            0x0000, RW, 0x0},
	{"INT_EN",                            0x0004, RW, 0x0},
	{"BASE_ADDR",                         0x0008, RW, 0x0},
	{"STRIDE_LEN",                        0x000C, RW, 0x0},
	{"BUSCTRL",                           0x0010, RW, 0x0},
	{"IMG_WIDTH",                         0x0014, RW, 0x0},
	{"IMG_HEIGHT",                        0x0018, RW, 0x0},
	{"GEN_INT_LINE_NUM01",                0x001C, RW, 0x0},
	{"GEN_INT_LINE_NUM23",                0x0020, RW, 0x0},
	{"GEN_INT_LINE_NUM45",                0x0024, RW, 0x0},
	{"GEN_INT_LINE_NUM67",                0x0028, RW, 0x0},
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def dec_regs[NUM_OF_DEC_REG]={
	{"DEC_ON",                              0x0000, RW, 0x0},
	{"DEC_VALID_IDX",                       0x0004, RW, 0x0},
	{"DEC_SHIFT_BIT",                       0x0008, RW, 0x0},
	{"DEC_CLIP_L",                          0x000C, RW, 0x0},
	{"DEC_CLIP_H",                          0x0010, RW, 0x0},
	{"DEC_LUT_IN_0",                        0x0100, RW, 0x0},
	{"DEC_LUT_IN_1",                        0x0104, RW, 0x0},
	{"DEC_LUT_IN_2",                        0x0108, RW, 0x0},
	{"DEC_LUT_IN_3",                        0x010C, RW, 0x0},
	{"DEC_LUT_IN_4",                        0x0110, RW, 0x0},
	{"DEC_LUT_IN_5",                        0x0114, RW, 0x0},
	{"DEC_LUT_IN_6",                        0x0118, RW, 0x0},
	{"DEC_LUT_IN_7",                        0x011C, RW, 0x0},
	{"DEC_LUT_IN_8",                        0x0120, RW, 0x0},
	{"DEC_LUT_IN_9",                        0x0124, RW, 0x0},
	{"DEC_LUT_IN_10",                       0x0128, RW, 0x0},
	{"DEC_LUT_IN_11",                       0x012C, RW, 0x0},
	{"DEC_LUT_IN_12",                       0x0130, RW, 0x0},
	{"DEC_LUT_IN_13",                       0x0134, RW, 0x0},
	{"DEC_LUT_IN_14",                       0x0138, RW, 0x0},
	{"DEC_LUT_IN_15",                       0x013C, RW, 0x0},
	{"DEC_LUT_IN_16",                       0x0140, RW, 0x0},
	{"DEC_LUT_IN_17",                       0x0144, RW, 0x0},
	{"DEC_LUT_IN_18",                       0x0148, RW, 0x0},
	{"DEC_LUT_IN_19",                       0x014C, RW, 0x0},
	{"DEC_LUT_IN_20",                       0x0150, RW, 0x0},
	{"DEC_LUT_IN_21",                       0x0154, RW, 0x0},
	{"DEC_LUT_IN_22",                       0x0158, RW, 0x0},
	{"DEC_LUT_IN_23",                       0x015C, RW, 0x0},
	{"DEC_LUT_IN_24",                       0x0160, RW, 0x0},
	{"DEC_LUT_IN_25",                       0x0164, RW, 0x0},
	{"DEC_LUT_IN_26",                       0x0168, RW, 0x0},
	{"DEC_LUT_IN_27",                       0x016C, RW, 0x0},
	{"DEC_LUT_IN_28",                       0x0170, RW, 0x0},
	{"DEC_LUT_IN_29",                       0x0174, RW, 0x0},
	{"DEC_LUT_IN_30",                       0x0178, RW, 0x0},
	{"DEC_LUT_IN_31",                       0x017C, RW, 0x0},
	{"DEC_LUT_IN_32",                       0x0180, RW, 0x0},
	{"DEC_LUT_IN_33",                       0x0184, RW, 0x0},
	{"DEC_LUT_OUT_0",                       0x0400, RW, 0x0},
	{"DEC_LUT_OUT_1",                       0x0404, RW, 0x0},
	{"DEC_LUT_OUT_2",                       0x0408, RW, 0x0},
	{"DEC_LUT_OUT_3",                       0x040C, RW, 0x0},
	{"DEC_LUT_OUT_4",                       0x0410, RW, 0x0},
	{"DEC_LUT_OUT_5",                       0x0414, RW, 0x0},
	{"DEC_LUT_OUT_6",                       0x0418, RW, 0x0},
	{"DEC_LUT_OUT_7",                       0x041C, RW, 0x0},
	{"DEC_LUT_OUT_8",                       0x0420, RW, 0x0},
	{"DEC_LUT_OUT_9",                       0x0424, RW, 0x0},
	{"DEC_LUT_OUT_10",                      0x0428, RW, 0x0},
	{"DEC_LUT_OUT_11",                      0x042C, RW, 0x0},
	{"DEC_LUT_OUT_12",                      0x0430, RW, 0x0},
	{"DEC_LUT_OUT_13",                      0x0434, RW, 0x0},
	{"DEC_LUT_OUT_14",                      0x0438, RW, 0x0},
	{"DEC_LUT_OUT_15",                      0x043C, RW, 0x0},
	{"DEC_LUT_OUT_16",                      0x0440, RW, 0x0},
	{"DEC_LUT_OUT_17",                       0x0444, RW, 0x0},
	{"DEC_LUT_OUT_18",                       0x0448, RW, 0x0},
	{"DEC_LUT_OUT_19",                       0x044C, RW, 0x0},
	{"DEC_LUT_OUT_20",                       0x0450, RW, 0x0},
	{"DEC_LUT_OUT_21",                       0x0454, RW, 0x0},
	{"DEC_LUT_OUT_22",                       0x0458, RW, 0x0},
	{"DEC_LUT_OUT_23",                       0x045C, RW, 0x0},
	{"DEC_LUT_OUT_24",                       0x0460, RW, 0x0},
	{"DEC_LUT_OUT_25",                       0x0464, RW, 0x0},
	{"DEC_LUT_OUT_26",                       0x0468, RW, 0x0},
	{"DEC_LUT_OUT_27",                       0x046C, RW, 0x0},
	{"DEC_LUT_OUT_28",                       0x0470, RW, 0x0},
	{"DEC_LUT_OUT_29",                       0x0474, RW, 0x0},
	{"DEC_LUT_OUT_30",                       0x0478, RW, 0x0},
	{"DEC_LUT_OUT_31",                       0x047C, RW, 0x0},
	{"DEC_LUT_OUT_32",                       0x0480, RW, 0x0},
	{"DEC_LUT_OUT_33",                       0x0484, RW, 0x0},
	{"DEC_LUT_SLOPE_0",                       0x0600, RW, 0x0},
	{"DEC_LUT_SLOPE_1",                       0x0604, RW, 0x0},
	{"DEC_LUT_SLOPE_2",                       0x0608, RW, 0x0},
	{"DEC_LUT_SLOPE_3",                       0x060C, RW, 0x0},
	{"DEC_LUT_SLOPE_4",                       0x0610, RW, 0x0},
	{"DEC_LUT_SLOPE_5",                       0x0614, RW, 0x0},
	{"DEC_LUT_SLOPE_6",                       0x0618, RW, 0x0},
	{"DEC_LUT_SLOPE_7",                       0x061C, RW, 0x0},
	{"DEC_LUT_SLOPE_8",                       0x0620, RW, 0x0},
	{"DEC_LUT_SLOPE_9",                       0x0624, RW, 0x0},
	{"DEC_LUT_SLOPE_10",                      0x0628, RW, 0x0},
	{"DEC_LUT_SLOPE_11",                      0x062C, RW, 0x0},
	{"DEC_LUT_SLOPE_12",                      0x0630, RW, 0x0},
	{"DEC_LUT_SLOPE_13",                      0x0634, RW, 0x0},
	{"DEC_LUT_SLOPE_14",                      0x0638, RW, 0x0},
	{"DEC_LUT_SLOPE_15",                      0x063C, RW, 0x0},
	{"DEC_LUT_SLOPE_16",                      0x0640, RW, 0x0},
	{"DEC_LUT_SLOPE_17",                       0x0644, RW, 0x0},
	{"DEC_LUT_SLOPE_18",                       0x0648, RW, 0x0},
	{"DEC_LUT_SLOPE_19",                       0x064C, RW, 0x0},
	{"DEC_LUT_SLOPE_20",                       0x0650, RW, 0x0},
	{"DEC_LUT_SLOPE_21",                       0x0654, RW, 0x0},
	{"DEC_LUT_SLOPE_22",                       0x0658, RW, 0x0},
	{"DEC_LUT_SLOPE_23",                       0x065C, RW, 0x0},
	{"DEC_LUT_SLOPE_24",                       0x0660, RW, 0x0},
	{"DEC_LUT_SLOPE_25",                       0x0664, RW, 0x0},
	{"DEC_LUT_SLOPE_26",                       0x0668, RW, 0x0},
	{"DEC_LUT_SLOPE_27",                       0x066C, RW, 0x0},
	{"DEC_LUT_SLOPE_28",                       0x0670, RW, 0x0},
	{"DEC_LUT_SLOPE_29",                       0x0674, RW, 0x0},
	{"DEC_LUT_SLOPE_30",                       0x0678, RW, 0x0},
	{"DEC_LUT_SLOPE_31",                       0x067C, RW, 0x0},
	{"DEC_LUT_SLOPE_32",                       0x0680, RW, 0x0},
};
#if 0
static struct vio_field_def dec_fields[NUM_OF_DEC_FIELD] = {
	{(u32)DEC_ON, (u32)DEC_F_ON,                  0,  1 ,   0x0},
	{(u32)DEC_VALID_IDX, (u32)DEC_F_VALID_IDX,        0,  7 ,   0x0},
	{(u32)DEC_SHIFT_BIT, (u32)DEC_F_SHIFT_BIT,         0,  5 ,  0x0},
	{(u32)DEC_CLIP_L, (u32)DEC_F_CLIP_L,            0,  20 ,  0x0},
	{(u32)DEC_CLIP_H, (u32)DEC_F_CLIP_H,            0,  24 ,  0x0},
	{(u32)DEC_LUT_IN_0, (u32)DEC_F_LUT_IN_0,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_1, (u32)DEC_F_LUT_IN_1,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_2, (u32)DEC_F_LUT_IN_2,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_3, (u32)DEC_F_LUT_IN_3,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_4, (u32)DEC_F_LUT_IN_4,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_5, (u32)DEC_F_LUT_IN_5,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_6, (u32)DEC_F_LUT_IN_6,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_7, (u32)DEC_F_LUT_IN_7,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_8, (u32)DEC_F_LUT_IN_8,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_9, (u32)DEC_F_LUT_IN_9,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_10, (u32)DEC_F_LUT_IN_10,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_11, (u32)DEC_F_LUT_IN_11,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_12, (u32)DEC_F_LUT_IN_12,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_13, (u32)DEC_F_LUT_IN_13,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_14, (u32)DEC_F_LUT_IN_14,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_15, (u32)DEC_F_LUT_IN_15,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_16, (u32)DEC_F_LUT_IN_16,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_17, (u32)DEC_F_LUT_IN_17,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_18, (u32)DEC_F_LUT_IN_18,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_19, (u32)DEC_F_LUT_IN_19,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_20, (u32)DEC_F_LUT_IN_20,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_21, (u32)DEC_F_LUT_IN_21,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_22, (u32)DEC_F_LUT_IN_22,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_23, (u32)DEC_F_LUT_IN_23,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_24, (u32)DEC_F_LUT_IN_24,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_25, (u32)DEC_F_LUT_IN_25,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_26, (u32)DEC_F_LUT_IN_26,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_27, (u32)DEC_F_LUT_IN_27,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_28, (u32)DEC_F_LUT_IN_28,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_29, (u32)DEC_F_LUT_IN_29,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_30, (u32)DEC_F_LUT_IN_30,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_31, (u32)DEC_F_LUT_IN_31,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_32, (u32)DEC_F_LUT_IN_32,         0,  20 ,  0x0},
	{(u32)DEC_LUT_IN_33, (u32)DEC_F_LUT_IN_33,         0,  20 ,  0x0},
	{(u32)DEC_LUT_OUT_0, (u32)DEC_F_LUT_OUT_0,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_1, (u32)DEC_F_LUT_OUT_1,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_2, (u32)DEC_F_LUT_OUT_2,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_3, (u32)DEC_F_LUT_OUT_3,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_4, (u32)DEC_F_LUT_OUT_4,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_5, (u32)DEC_F_LUT_OUT_5,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_6, (u32)DEC_F_LUT_OUT_6,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_7, (u32)DEC_F_LUT_OUT_7,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_8, (u32)DEC_F_LUT_OUT_8,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_9, (u32)DEC_F_LUT_OUT_9,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_10, (u32)DEC_F_LUT_OUT_10,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_11, (u32)DEC_F_LUT_OUT_11,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_12, (u32)DEC_F_LUT_OUT_12,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_13, (u32)DEC_F_LUT_OUT_13,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_14, (u32)DEC_F_LUT_OUT_14,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_15, (u32)DEC_F_LUT_OUT_15,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_16, (u32)DEC_F_LUT_OUT_16,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_17, (u32)DEC_F_LUT_OUT_17,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_18, (u32)DEC_F_LUT_OUT_18,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_19, (u32)DEC_F_LUT_OUT_19,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_20, (u32)DEC_F_LUT_OUT_20,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_21, (u32)DEC_F_LUT_OUT_21,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_22, (u32)DEC_F_LUT_OUT_22,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_23, (u32)DEC_F_LUT_OUT_23,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_24, (u32)DEC_F_LUT_OUT_24,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_25, (u32)DEC_F_LUT_OUT_25,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_26, (u32)DEC_F_LUT_OUT_26,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_27, (u32)DEC_F_LUT_OUT_27,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_28, (u32)DEC_F_LUT_OUT_28,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_29, (u32)DEC_F_LUT_OUT_29,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_30, (u32)DEC_F_LUT_OUT_30,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_31, (u32)DEC_F_LUT_OUT_31,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_32, (u32)DEC_F_LUT_OUT_32,         0,  24 ,  0x0},
	{(u32)DEC_LUT_OUT_33, (u32)DEC_F_LUT_OUT_33,         0,  24 ,  0x0},
	{(u32)DEC_LUT_SLOPE_0, (u32)DEC_F_SLOPE_SHIFT_0,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_0, (u32)DEC_F_LUT_SLOPE_0,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_1, (u32)DEC_F_SLOPE_SHIFT_1,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_1, (u32)DEC_F_LUT_SLOPE_1,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_2, (u32)DEC_F_SLOPE_SHIFT_2,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_2, (u32)DEC_F_LUT_SLOPE_2,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_3, (u32)DEC_F_SLOPE_SHIFT_3,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_3, (u32)DEC_F_LUT_SLOPE_3,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_4, (u32)DEC_F_SLOPE_SHIFT_4,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_4, (u32)DEC_F_LUT_SLOPE_4,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_5, (u32)DEC_F_SLOPE_SHIFT_5,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_5, (u32)DEC_F_LUT_SLOPE_5,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_6, (u32)DEC_F_SLOPE_SHIFT_6,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_6, (u32)DEC_F_LUT_SLOPE_6,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_7, (u32)DEC_F_SLOPE_SHIFT_7,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_7, (u32)DEC_F_LUT_SLOPE_7,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_8, (u32)DEC_F_SLOPE_SHIFT_8,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_8, (u32)DEC_F_LUT_SLOPE_8,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_9, (u32)DEC_F_SLOPE_SHIFT_9,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_9, (u32)DEC_F_LUT_SLOPE_9,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_10, (u32)DEC_F_SLOPE_SHIFT_10,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_10, (u32)DEC_F_LUT_SLOPE_10,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_11, (u32)DEC_F_SLOPE_SHIFT_11,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_11, (u32)DEC_F_LUT_SLOPE_11,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_12, (u32)DEC_F_SLOPE_SHIFT_12,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_12, (u32)DEC_F_LUT_SLOPE_12,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_13, (u32)DEC_F_SLOPE_SHIFT_13,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_13, (u32)DEC_F_LUT_SLOPE_13,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_14, (u32)DEC_F_SLOPE_SHIFT_14,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_14, (u32)DEC_F_LUT_SLOPE_14,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_15, (u32)DEC_F_SLOPE_SHIFT_15,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_15, (u32)DEC_F_LUT_SLOPE_15,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_16, (u32)DEC_F_SLOPE_SHIFT_16,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_16, (u32)DEC_F_LUT_SLOPE_16,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_17, (u32)DEC_F_SLOPE_SHIFT_17,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_17, (u32)DEC_F_LUT_SLOPE_17,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_18, (u32)DEC_F_SLOPE_SHIFT_18,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_18, (u32)DEC_F_LUT_SLOPE_18,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_19, (u32)DEC_F_SLOPE_SHIFT_19,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_19, (u32)DEC_F_LUT_SLOPE_19,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_20, (u32)DEC_F_SLOPE_SHIFT_20,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_20, (u32)DEC_F_LUT_SLOPE_20,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_21, (u32)DEC_F_SLOPE_SHIFT_21,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_21, (u32)DEC_F_LUT_SLOPE_21,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_22, (u32)DEC_F_SLOPE_SHIFT_22,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_22, (u32)DEC_F_LUT_SLOPE_22,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_23, (u32)DEC_F_SLOPE_SHIFT_23,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_23, (u32)DEC_F_LUT_SLOPE_23,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_24, (u32)DEC_F_SLOPE_SHIFT_24,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_24, (u32)DEC_F_LUT_SLOPE_24,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_24, (u32)DEC_F_SLOPE_SHIFT_24,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_25, (u32)DEC_F_LUT_SLOPE_25,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_24, (u32)DEC_F_SLOPE_SHIFT_24,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_26, (u32)DEC_F_LUT_SLOPE_26,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_27, (u32)DEC_F_SLOPE_SHIFT_27,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_27, (u32)DEC_F_LUT_SLOPE_27,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_28, (u32)DEC_F_SLOPE_SHIFT_28,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_28, (u32)DEC_F_LUT_SLOPE_28,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_29, (u32)DEC_F_SLOPE_SHIFT_29,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_29, (u32)DEC_F_LUT_SLOPE_29,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_30, (u32)DEC_F_SLOPE_SHIFT_30,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_30, (u32)DEC_F_LUT_SLOPE_30,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_31, (u32)DEC_F_SLOPE_SHIFT_31,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_31, (u32)DEC_F_LUT_SLOPE_31,         0,  26 ,  0x0},
	{(u32)DEC_LUT_SLOPE_32, (u32)DEC_F_SLOPE_SHIFT_32,       26,  5 ,  0x0},
	{(u32)DEC_LUT_SLOPE_32, (u32)DEC_F_LUT_SLOPE_32,         0,  26 ,  0x0},
};
#endif
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def cpd_regs[NUM_OF_CPD_REG]={
	{"CPD_ON",                              0x0000, RW, 0x0},
	{"CPD_VALID_IDX",                       0x0004, RW, 0x0},
	{"CPD_SHIFT_BIT",                       0x0008, RW, 0x0},
	{"CPD_CLIP_L",                          0x000C, RW, 0x0},
	{"CPD_CLIP_H",                          0x0010, RW, 0x0},
	{"CPD_LUT_IN_0",                        0x0100, RW, 0x0},
	{"CPD_LUT_IN_1",                        0x0104, RW, 0x0},
	{"CPD_LUT_IN_2",                        0x0108, RW, 0x0},
	{"CPD_LUT_IN_3",                        0x010C, RW, 0x0},
	{"CPD_LUT_IN_4",                        0x0110, RW, 0x0},
	{"CPD_LUT_IN_5",                        0x0114, RW, 0x0},
	{"CPD_LUT_IN_6",                        0x0118, RW, 0x0},
	{"CPD_LUT_IN_7",                        0x011C, RW, 0x0},
	{"CPD_LUT_IN_8",                        0x0120, RW, 0x0},
	{"CPD_LUT_IN_9",                        0x0124, RW, 0x0},
	{"CPD_LUT_IN_10",                       0x0128, RW, 0x0},
	{"CPD_LUT_IN_11",                       0x012C, RW, 0x0},
	{"CPD_LUT_IN_12",                       0x0130, RW, 0x0},
	{"CPD_LUT_IN_13",                       0x0134, RW, 0x0},
	{"CPD_LUT_IN_14",                       0x0138, RW, 0x0},
	{"CPD_LUT_IN_15",                       0x013C, RW, 0x0},
	{"CPD_LUT_IN_16",                       0x0140, RW, 0x0},
	{"CPD_LUT_IN_17",                       0x0144, RW, 0x0},
	{"CPD_LUT_IN_18",                       0x0148, RW, 0x0},
	{"CPD_LUT_IN_19",                       0x014C, RW, 0x0},
	{"CPD_LUT_IN_20",                       0x0150, RW, 0x0},
	{"CPD_LUT_IN_21",                       0x0154, RW, 0x0},
	{"CPD_LUT_IN_22",                       0x0158, RW, 0x0},
	{"CPD_LUT_IN_23",                       0x015C, RW, 0x0},
	{"CPD_LUT_IN_24",                       0x0160, RW, 0x0},
	{"CPD_LUT_IN_25",                       0x0164, RW, 0x0},
	{"CPD_LUT_IN_26",                       0x0168, RW, 0x0},
	{"CPD_LUT_IN_27",                       0x016C, RW, 0x0},
	{"CPD_LUT_IN_28",                       0x0170, RW, 0x0},
	{"CPD_LUT_IN_29",                       0x0174, RW, 0x0},
	{"CPD_LUT_IN_30",                       0x0178, RW, 0x0},
	{"CPD_LUT_IN_31",                       0x017C, RW, 0x0},
	{"CPD_LUT_IN_32",                       0x0180, RW, 0x0},
	{"CPD_LUT_IN_33",                       0x0184, RW, 0x0},
	{"CPD_LUT_OUT_0",                       0x0400, RW, 0x0},
	{"CPD_LUT_OUT_1",                       0x0404, RW, 0x0},
	{"CPD_LUT_OUT_2",                       0x0408, RW, 0x0},
	{"CPD_LUT_OUT_3",                       0x040C, RW, 0x0},
	{"CPD_LUT_OUT_4",                       0x0410, RW, 0x0},
	{"CPD_LUT_OUT_5",                       0x0414, RW, 0x0},
	{"CPD_LUT_OUT_6",                       0x0418, RW, 0x0},
	{"CPD_LUT_OUT_7",                       0x041C, RW, 0x0},
	{"CPD_LUT_OUT_8",                       0x0420, RW, 0x0},
	{"CPD_LUT_OUT_9",                       0x0424, RW, 0x0},
	{"CPD_LUT_OUT_10",                      0x0428, RW, 0x0},
	{"CPD_LUT_OUT_11",                      0x042C, RW, 0x0},
	{"CPD_LUT_OUT_12",                      0x0430, RW, 0x0},
	{"CPD_LUT_OUT_13",                      0x0434, RW, 0x0},
	{"CPD_LUT_OUT_14",                      0x0438, RW, 0x0},
	{"CPD_LUT_OUT_15",                      0x043C, RW, 0x0},
	{"CPD_LUT_OUT_16",                      0x0440, RW, 0x0},
	{"CPD_LUT_OUT_17",                       0x0444, RW, 0x0},
	{"CPD_LUT_OUT_18",                       0x0448, RW, 0x0},
	{"CPD_LUT_OUT_19",                       0x044C, RW, 0x0},
	{"CPD_LUT_OUT_20",                       0x0450, RW, 0x0},
	{"CPD_LUT_OUT_21",                       0x0454, RW, 0x0},
	{"CPD_LUT_OUT_22",                       0x0458, RW, 0x0},
	{"CPD_LUT_OUT_23",                       0x045C, RW, 0x0},
	{"CPD_LUT_OUT_24",                       0x0460, RW, 0x0},
	{"CPD_LUT_OUT_25",                       0x0464, RW, 0x0},
	{"CPD_LUT_OUT_26",                       0x0468, RW, 0x0},
	{"CPD_LUT_OUT_27",                       0x046C, RW, 0x0},
	{"CPD_LUT_OUT_28",                       0x0470, RW, 0x0},
	{"CPD_LUT_OUT_29",                       0x0474, RW, 0x0},
	{"CPD_LUT_OUT_30",                       0x0478, RW, 0x0},
	{"CPD_LUT_OUT_31",                       0x047C, RW, 0x0},
	{"CPD_LUT_OUT_32",                       0x0480, RW, 0x0},
	{"CPD_LUT_OUT_33",                       0x0484, RW, 0x0},
	{"CPD_LUT_SLOPE_0",                       0x0600, RW, 0x0},
	{"CPD_LUT_SLOPE_1",                       0x0604, RW, 0x0},
	{"CPD_LUT_SLOPE_2",                       0x0608, RW, 0x0},
	{"CPD_LUT_SLOPE_3",                       0x060C, RW, 0x0},
	{"CPD_LUT_SLOPE_4",                       0x0610, RW, 0x0},
	{"CPD_LUT_SLOPE_5",                       0x0614, RW, 0x0},
	{"CPD_LUT_SLOPE_6",                       0x0618, RW, 0x0},
	{"CPD_LUT_SLOPE_7",                       0x061C, RW, 0x0},
	{"CPD_LUT_SLOPE_8",                       0x0620, RW, 0x0},
	{"CPD_LUT_SLOPE_9",                       0x0624, RW, 0x0},
	{"CPD_LUT_SLOPE_10",                      0x0628, RW, 0x0},
	{"CPD_LUT_SLOPE_11",                      0x062C, RW, 0x0},
	{"CPD_LUT_SLOPE_12",                      0x0630, RW, 0x0},
	{"CPD_LUT_SLOPE_13",                      0x0634, RW, 0x0},
	{"CPD_LUT_SLOPE_14",                      0x0638, RW, 0x0},
	{"CPD_LUT_SLOPE_15",                      0x063C, RW, 0x0},
	{"CPD_LUT_SLOPE_16",                      0x0640, RW, 0x0},
	{"CPD_LUT_SLOPE_17",                       0x0644, RW, 0x0},
	{"CPD_LUT_SLOPE_18",                       0x0648, RW, 0x0},
	{"CPD_LUT_SLOPE_19",                       0x064C, RW, 0x0},
	{"CPD_LUT_SLOPE_20",                       0x0650, RW, 0x0},
	{"CPD_LUT_SLOPE_21",                       0x0654, RW, 0x0},
	{"CPD_LUT_SLOPE_22",                       0x0658, RW, 0x0},
	{"CPD_LUT_SLOPE_23",                       0x065C, RW, 0x0},
	{"CPD_LUT_SLOPE_24",                       0x0660, RW, 0x0},
	{"CPD_LUT_SLOPE_25",                       0x0664, RW, 0x0},
	{"CPD_LUT_SLOPE_26",                       0x0668, RW, 0x0},
	{"CPD_LUT_SLOPE_27",                       0x066C, RW, 0x0},
	{"CPD_LUT_SLOPE_28",                       0x0670, RW, 0x0},
	{"CPD_LUT_SLOPE_29",                       0x0674, RW, 0x0},
	{"CPD_LUT_SLOPE_30",                       0x0678, RW, 0x0},
	{"CPD_LUT_SLOPE_31",                       0x067C, RW, 0x0},
	{"CPD_LUT_SLOPE_32",                       0x0680, RW, 0x0},
};
#if 0
static struct vio_field_def cpd_fields[NUM_OF_CPD_FIELD] = {
	{(u32)CPD_ON, (u32)CPD_ON,                  0,  1 ,   0x0},
	{(u32)CPD_VALID_IDX, (u32)CPD_VALID_IDX,        0,  7 ,   0x0},
	{(u32)CPD_SHIFT_BIT, (u32)CPD_SHIFT_BIT,         0,  5 ,  0x0},
	{(u32)CPD_CLIP_L, (u32)CPD_CLIP_L,            0,  20 ,  0x0},
	{(u32)CPD_CLIP_H, (u32)CPD_CLIP_H,            0,  20 ,  0x0},
	{(u32)CPD_LUT_IN_0, (u32)CPD_F_LUT_IN_0,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_1, (u32)CPD_F_LUT_IN_1,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_2, (u32)CPD_F_LUT_IN_2,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_3, (u32)CPD_F_LUT_IN_3,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_4, (u32)CPD_F_LUT_IN_4,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_5, (u32)CPD_F_LUT_IN_5,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_6, (u32)CPD_F_LUT_IN_6,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_7, (u32)CPD_F_LUT_IN_7,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_8, (u32)CPD_F_LUT_IN_8,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_9, (u32)CPD_F_LUT_IN_9,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_10, (u32)CPD_F_LUT_IN_10,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_11, (u32)CPD_F_LUT_IN_11,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_12, (u32)CPD_F_LUT_IN_12,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_13, (u32)CPD_F_LUT_IN_13,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_14, (u32)CPD_F_LUT_IN_14,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_15, (u32)CPD_F_LUT_IN_15,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_16, (u32)CPD_F_LUT_IN_16,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_17, (u32)CPD_F_LUT_IN_17,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_18, (u32)CPD_F_LUT_IN_18,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_19, (u32)CPD_F_LUT_IN_19,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_20, (u32)CPD_F_LUT_IN_20,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_21, (u32)CPD_F_LUT_IN_21,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_22, (u32)CPD_F_LUT_IN_22,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_23, (u32)CPD_F_LUT_IN_23,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_24, (u32)CPD_F_LUT_IN_24,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_25, (u32)CPD_F_LUT_IN_25,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_26, (u32)CPD_F_LUT_IN_26,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_27, (u32)CPD_F_LUT_IN_27,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_28, (u32)CPD_F_LUT_IN_28,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_29, (u32)CPD_F_LUT_IN_29,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_30, (u32)CPD_F_LUT_IN_30,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_31, (u32)CPD_F_LUT_IN_31,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_32, (u32)CPD_F_LUT_IN_32,         0,  24 ,  0x0},
	{(u32)CPD_LUT_IN_33, (u32)CPD_F_LUT_IN_33,         0,  24 ,  0x0},

	{(u32)CPD_LUT_OUT_0, (u32)CPD_F_LUT_OUT_0,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_1, (u32)CPD_F_LUT_OUT_1,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_2, (u32)CPD_F_LUT_OUT_2,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_3, (u32)CPD_F_LUT_OUT_3,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_4, (u32)CPD_F_LUT_OUT_4,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_5, (u32)CPD_F_LUT_OUT_5,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_6, (u32)CPD_F_LUT_OUT_6,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_7, (u32)CPD_F_LUT_OUT_7,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_8, (u32)CPD_F_LUT_OUT_8,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_9, (u32)CPD_F_LUT_OUT_9,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_10, (u32)CPD_F_LUT_OUT_10,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_11, (u32)CPD_F_LUT_OUT_11,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_12, (u32)CPD_F_LUT_OUT_12,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_13, (u32)CPD_F_LUT_OUT_13,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_14, (u32)CPD_F_LUT_OUT_14,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_15, (u32)CPD_F_LUT_OUT_15,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_16, (u32)CPD_F_LUT_OUT_16,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_17, (u32)CPD_F_LUT_OUT_17,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_18, (u32)CPD_F_LUT_OUT_18,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_19, (u32)CPD_F_LUT_OUT_19,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_20, (u32)CPD_F_LUT_OUT_20,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_21, (u32)CPD_F_LUT_OUT_21,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_22, (u32)CPD_F_LUT_OUT_22,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_23, (u32)CPD_F_LUT_OUT_23,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_24, (u32)CPD_F_LUT_OUT_24,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_25, (u32)CPD_F_LUT_OUT_25,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_26, (u32)CPD_F_LUT_OUT_26,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_27, (u32)CPD_F_LUT_OUT_27,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_28, (u32)CPD_F_LUT_OUT_28,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_29, (u32)CPD_F_LUT_OUT_29,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_30, (u32)CPD_F_LUT_OUT_30,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_31, (u32)CPD_F_LUT_OUT_31,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_32, (u32)CPD_F_LUT_OUT_32,         0,  20 ,  0x0},
	{(u32)CPD_LUT_OUT_33, (u32)CPD_F_LUT_OUT_33,         0,  20 ,  0x0},

	{(u32)CPD_LUT_SLOPE_0, (u32)CPD_F_LUT_SLOPE_0,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_1, (u32)CPD_F_LUT_SLOPE_1,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_2, (u32)CPD_F_LUT_SLOPE_2,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_3, (u32)CPD_F_LUT_SLOPE_3,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_4, (u32)CPD_F_LUT_SLOPE_4,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_5, (u32)CPD_F_LUT_SLOPE_5,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_6, (u32)CPD_F_LUT_SLOPE_6,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_7, (u32)CPD_F_LUT_SLOPE_7,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_8, (u32)CPD_F_LUT_SLOPE_8,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_9, (u32)CPD_F_LUT_SLOPE_9,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_10, (u32)CPD_F_LUT_SLOPE_10,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_11, (u32)CPD_F_LUT_SLOPE_11,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_12, (u32)CPD_F_LUT_SLOPE_12,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_13, (u32)CPD_F_LUT_SLOPE_13,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_14, (u32)CPD_F_LUT_SLOPE_14,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_15, (u32)CPD_F_LUT_SLOPE_15,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_16, (u32)CPD_F_LUT_SLOPE_16,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_17, (u32)CPD_F_LUT_SLOPE_17,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_18, (u32)CPD_F_LUT_SLOPE_18,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_19, (u32)CPD_F_LUT_SLOPE_19,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_20, (u32)CPD_F_LUT_SLOPE_20,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_21, (u32)CPD_F_LUT_SLOPE_21,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_22, (u32)CPD_F_LUT_SLOPE_22,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_23, (u32)CPD_F_LUT_SLOPE_23,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_24, (u32)CPD_F_LUT_SLOPE_24,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_25, (u32)CPD_F_LUT_SLOPE_25,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_26, (u32)CPD_F_LUT_SLOPE_26,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_27, (u32)CPD_F_LUT_SLOPE_27,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_28, (u32)CPD_F_LUT_SLOPE_28,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_29, (u32)CPD_F_LUT_SLOPE_29,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_30, (u32)CPD_F_LUT_SLOPE_30,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_31, (u32)CPD_F_LUT_SLOPE_31,         0,  25 ,  0x0},
	{(u32)CPD_LUT_SLOPE_32, (u32)CPD_F_LUT_SLOPE_32,         0,  25 ,  0x0},
};
#endif
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def dpc_regs[NUM_OF_DPC_REG]={
	{"DPC_ON",                                       0x0000, RW, 0x0},
	{"DPC_SETTING",                                  0x0004, RW, 0x0},
	{"DPC_PRED_HOT_PIXEL_THR",                       0x0008, RW, 0x0},
	{"DPC_PRED_COLD_PIXEL_THR",                      0x000C, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_G_L",                     0x0010, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_G_H",                     0x0014, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_IR_L",                    0x0018, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_IR_H",                    0x001C, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_RB_L",                    0x0020, RW, 0x0},
	{"DPC_PRED_RANGE_G_FOR_RB_H",                    0x0024, RW, 0x0},
	{"DPC_PRED_DIFF_RB_HIGH_THR",                    0x0028, RW, 0x0},
	{"DPC_PRED_DIFF_RB_LOW_THR",                     0x002C, RW, 0x0},
	{"DPC_PRED_DIFF_COEF_RB",                        0x0030, RW, 0x0},
	{"DPC_PRED_DIFF_G_HIGH_THR",                     0x0034, RW, 0x0},
	{"DPC_PRED_DIFF_G_LOW_THR",                      0x0038, RW, 0x0},
	{"DPC_PRED_DIFF_COEF_G",                         0x003C, RW, 0x0},
	{"DPC_PRED_DIFF_IR_HIGH_THR",                    0x0040, RW, 0x0},
	{"DPC_PRED_DIFF_IR_LOW_THR",                     0x0044, RW, 0x0},
	{"DPC_PRED_DIFF_COEF_IR",                        0x0048, RW, 0x0},
	{"DPC_PRED_G_RANGE_LEN",                         0x004C, RW, 0x0},
	{"DPC_PRED_G_AVG_MAX",                           0x0050, RW, 0x0},
	{"DPC_PRED_INTERP_DIFF_THRES_G",                 0x0054, RW, 0x0},
	{"DPC_PRED_INTERP_DIFF_THRES_RB",                0x0058, RW, 0x0},
	{"DPC_PRED_DIFF_RB_THRES",                       0x005C, RW, 0x0},
	{"DPC_PRED_DIFF_SIDE_THRES",                     0x0060, RW, 0x0},
	{"DPC_DIRECTION_DIFF_THR",                       0x0064, RW, 0x0},
	{"DPC_ALPHA_BLENDING_MANUAL_VALUE",              0x0068, RW, 0x0},
	{"DPC_SHOW_DP_ENABLE",                           0x006C, RW, 0x0},
};
#if 0
static struct vio_field_def dpc_fields[NUM_OF_DPC_FIELD] = {  // FIXME  default value
	{(u32)DPC_ON, (u32)DPC_F_ON,       0,  1 ,   0x0},
	{(u32)DPC_SETTING, (u32)MAX_NUM,        0,  1 ,   0x1},
	{(u32)DPC_PRED_HOT_PIXEL_THR, (u32)PRED_HOT_PIXEL_THR,         0,  13 ,  0x330},
	{(u32)DPC_PRED_COLD_PIXEL_THR, (u32)PRED_CODE_PIXEL_THR,           0,  13 ,  0x400},
	{(u32)DPC_PRED_RANGE_G_FOR_G_L, (u32)PRED_RANGE_G_FOR_G_L,          0,  20 ,  0x23500},
	{(u32)DPC_PRED_RANGE_G_FOR_G_H, (u32)PRED_RANGE_G_FOR_G_H,          0,  20 ,  0x94000},
	{(u32)DPC_PRED_RANGE_G_FOR_IR_L, (u32)PRED_RANGE_G_FOR_IR_L,         0,  20 ,  0x2000},
	{(u32)DPC_PRED_RANGE_G_FOR_IR_H, (u32)PRED_RANGE_G_FOR_IR_H,         0,  20 ,  0x5000},
	{(u32)DPC_PRED_RANGE_G_FOR_RB_L, (u32)PRED_RANGE_G_FOR_RB_L,         0,  20 ,  0x15000},
	{(u32)DPC_PRED_RANGE_G_FOR_RB_H, (u32)PRED_RANGE_G_FOR_RB_H,         0,  20 ,  0x258080},
	{(u32)DPC_PRED_DIFF_RB_HIGH_THR, (u32)PRED_DIFF_RB_HIGH_THR,         0,  20 ,  0x21000},
	{(u32)DPC_PRED_DIFF_RB_LOW_THR, (u32)PRED_DIFF_RB_LOW_THR,          0,  20 ,  0x2200},
	{(u32)DPC_PRED_DIFF_COEF_RB, (u32)PRED_DIFF_COEF_RB,         0,  28 ,   0x19},
	{(u32)DPC_PRED_DIFF_G_HIGH_THR, (u32)PRED_DIFF_G_HIGH_THR,     0,  20 ,  0x18000},
	{(u32)DPC_PRED_DIFF_G_LOW_THR, (u32)PRED_DIFF_G_LOW_THR,       0,  20 ,  0x2100},
	{(u32)DPC_PRED_DIFF_COEF_G, (u32)PRED_DIFF_COEF_G,              0,  20 ,  0x57},
	{(u32)DPC_PRED_DIFF_IR_HIGH_THR, (u32)PRED_DIFF_IR_HIGH_THR,          0,  20 ,  0x2600},
	{(u32)DPC_PRED_DIFF_IR_LOW_THR, (u32)PRED_DIFF_IR_LOW_THR,          0, 20 ,  0x700},
	{(u32)DPC_PRED_DIFF_COEF_IR, (u32)PRED_DIFF_COEF_IR,            0,  28 ,  0x16},
	{(u32)DPC_PRED_G_RANGE_LEN, (u32)PRED_G_RANGE_LEN,             0,  2 ,  0x2},
	{(u32)DPC_PRED_G_AVG_MAX, (u32)PRED_G_AVG_MAX,          0,  20 ,  0x1048575},
	{(u32)DPC_PRED_INTERP_DIFF_THRES_G, (u32)PRED_INTERP_DIFF_THRES_G,     0, 20 ,  0x12799},
	{(u32)DPC_PRED_INTERP_DIFF_THRES_RB, (u32)PRED_INTERP_DIFF_THRES_RB,   0, 22 ,  0x12799},
	{(u32)DPC_PRED_DIFF_RB_THRES, (u32)PRED_DIFF_RB_THRES,                 0,  20 ,  0x10000},
	{(u32)DPC_PRED_DIFF_SIDE_THRES, (u32)PRED_DIFF_SIDE_THRES,             0,  20 ,  0x25600},
	{(u32)DPC_DIRECTION_DIFF_THR, (u32)DIRECTION_DIFF_THR,                 0,  20 ,  0x204800},
	{(u32)DPC_ALPHA_BLENDING_MANUAL_VALUE, (u32)ALPHA_BLENDING_MANUAL_VALUE,    0,  17 ,  0x65536},
	{(u32)DPC_SHOW_DP_ENABLE, (u32)DPC_F_SHOW_DP_ENABLE,                    0,  1 ,  0x0},
};
#endif
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def rgbir_regs[NUM_OF_RGBIR_REG]={
	{"RGBIR_CTRL",                            0x0000, RW, 0x0},
	{"RGBIR_MAX_VAL",                         0x0004, RW, 0x0},
	{"RGBIR_CLIP",                            0x0008, RW, 0x0},
	{"RGBIR_GRAD_G_THRES",                    0x0010, RW, 0x0},
	{"RGBIR_BLENDING_THRES_CFG0",             0x0014, RW, 0x0},
	{"RGBIR_BLENDING_THRES_CFG1",             0x0018, RW, 0x0},
	{"RGBIR_IRREMOVE_RATE_CFG0",              0x001C, RW, 0x0},
	{"RGBIR_IRREMOVE_RATE_CFG1",              0x0020, RW, 0x0},
	{"RGBIR_SCALE_RATE",                      0x0024, RW, 0x0},
	{"RGBIR_IRREMOVE_HL_MAX_CFG0",            0x0028, RW, 0x0},
	{"RGBIR_IRREMOVE_HL_MAX_CFG1",            0x002C, RW, 0x0},
	{"RGBIR_IRREMOVE_HL_MAX_CFG2",            0x0030, RW, 0x0},
	{"RGBIR_COEF_CFG0",                       0x0034, RW, 0x0},
	{"RGBIR_COEF_CFG1",                       0x0038, RW, 0x0},
	{"RGBIR_COEF_CFG2",                       0x003C, RW, 0x0},
	{"RGBIR_COEF_CFG3",                       0x0040, RW, 0x0},
	{"RGBIR_R_BLK_LVL",                       0x0044, RW, 0x0},
	{"RGBIR_GR_BLK_LVL",                      0x0048, RW, 0x0},
	{"RGBIR_GB_BLK_LVL",                      0x004C, RW, 0x0},
	{"RGBIR_B_BLK_LVL",                       0x0050, RW, 0x0},
	{"RGBIR_IR_BLK_LVL",                      0x0054, RW, 0x0},
	{"RGBIR_BLENDING_RATE",                   0x0058, RW, 0x0},
	{"RGBIR_BLENDING_RECP_L",                 0x005C, RW, 0x0},
	{"RGBIR_BLENDING_RECP_H",                 0x0060, RW, 0x0},
	{"RGBIR_IR_MODE_CFG",                     0x0064, RW, 0x0},
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],	## violation reason 9_3_01
static struct vio_reg_def cim_emb_regs[NUM_OF_CIM_EMB_REG]={
	{"CIM_EMB_EN",                            0x0000, RW, 0x0},
	{"EMB_ROI_START",                         0x0004, RW, 0x0},
	{"EMB_IMG_SIZE",                          0x0008, RW, 0x14010},
	{"EMB_DATA_CTRL",                         0x000C, RW, 0x0},
	{"EMB_DBG",                               0x0010, RO, 0x0},
	{"EMB_SIZE_ERR",                          0x0014, RO, 0x0},
	{"EMB_WERR_INT_EN",                       0x0018, RW, 0x0},
	{"EMB_HERR_INT_EN",                       0x001C, RW, 0x0},
	{"EMB_WERR_INT",                          0x0020, W1C, 0x0},
	{"EMB_HERR_INT",                          0x0024, W1C, 0x0},
};

static struct vio_field_def cim_emb_fields[NUM_OF_CIM_EMB_FIELD] = {
	{(u32)CIM_EMB_EN, (u32)CIM_EMB_ROI_EN,           0,  1 ,   0x0},
	{(u32)EMB_ROI_START, (u32)EMB_START_Y,           16, 16 ,  0x0},
	{(u32)EMB_ROI_START, (u32)EMB_START_X,           0,  16 ,  0x0},
	{(u32)EMB_IMG_SIZE, (u32)EMB_IMG_WIDTH,          16, 16 ,  0x140},
	{(u32)EMB_IMG_SIZE, (u32)EMB_IMG_HEIGHT,         0,  16 , 0x10},
	{(u32)EMB_DATA_CTRL, (u32)EMB_DATA_TYPE,         12, 6 ,   0x0},
	{(u32)EMB_DATA_CTRL, (u32)EMB_SHIFT,             4,  5 ,   0x0},
	{(u32)EMB_DATA_CTRL, (u32)EMB_DBG_CLEAR,         0,  1 ,   0x0},
	{(u32)EMB_DBG, (u32)DBG_EMB0_HCNT,               0,  16 ,  0x0},
	{(u32)EMB_DBG, (u32)DBG_EMB0_VCNT,               16, 16 ,  0x0},
	{(u32)EMB_SIZE_ERR, (u32)ERR_EMB0_HCNT,          0,  16 , 0x0},
	{(u32)EMB_SIZE_ERR, (u32)ERR_EMB0_VCNT,          0,  16 , 0x0},
	{(u32)EMB_WERR_INT_EN, (u32)INT_EMB_WIDTH_ERR_EN,   0,  1 , 0x0},
	{(u32)EMB_HERR_INT_EN, (u32)INT_EMB_HEIGHT_ERR_EN,  0, 1 ,  0x0},
	{(u32)EMB_WERR_INT, (u32)INT_EMB_WIDTH_ERR,         0,  1 ,  0x0},
	{(u32)EMB_HERR_INT, (u32)INT_EMB_HEIGHT_ERR,        0,  1 ,  0x0},
};

static struct vio_field_def raws_fields[NUM_OF_RAWS_FIELD] = {
	{(u32)RAWS_CTRL, (u32)RAW_SCALER_EN,          0,  1 ,   0x0},
	{(u32)RAWS_SIZE, (u32)SRC_IMG_HEIGHT,         16, 13 ,  0x0},
	{(u32)RAWS_SIZE, (u32)SRC_IMG_WIDTH,          0,  13 ,  0x0},
	{(u32)RAWS_WEIGHT01, (u32)WEIGHT_G1,          16, 16 ,  0x3193},
	{(u32)RAWS_WEIGHT01, (u32)WEIGHT_G0,          0,  16 ,  0x1339},
	{(u32)RAWS_WEIGHT23, (u32)WEIGHT_G3,          16, 16 ,  0x9331},
	{(u32)RAWS_WEIGHT23, (u32)WEIGHT_G2,          0,  16 ,  0x3913},
};

static struct vio_field_def rgbir_fields[NUM_OF_RGBIR_FIELD] = {
	{(u32)RGBIR_CTRL, (u32)RGBIR_BLENDING_RGB_CAL_MODE,  6, 1 , 0x0},
	{(u32)RGBIR_CTRL, (u32)RGBIR_SWITCH_MODE,            4, 2 , 0x0},
	{(u32)RGBIR_CTRL, (u32)RGBIR_BLC_ADD_BACK_ON,        3, 1 , 0x0},
	{(u32)RGBIR_CTRL, (u32)RGBIR_BLC_ON,                 2, 1 , 0x0},
	{(u32)RGBIR_CTRL, (u32)RGBIR_RGB_MODE_IRREMOVE_ON,   1, 1 , 0x0},
	{(u32)RGBIR_CTRL, (u32)RGBIR_REMOSAIC_ON,            0, 1 , 0x0},
	{(u32)RGBIR_MAX_VAL, (u32)RGBIR_F_MAX_VAL,             0, 20 , 0x0},
	{(u32)RGBIR_CLIP, (u32)RGBIR_CLIP_VAL_DIFF_BLC,      0, 20 , 0x0},
	{(u32)RGBIR_GRAD_G_THRES, (u32)RGBIR_GRAD_G_DIFF_THRES, 0, 20 , 0x0},
	{(u32)RGBIR_BLENDING_THRES_CFG0, (u32)RGBIR_BLENDING_THRES_L,  0, 20 , 0x0},
	{(u32)RGBIR_BLENDING_THRES_CFG1, (u32)RGBIR_BLENDING_THRES_H,  0, 20 , 0x0},
	{(u32)RGBIR_IRREMOVE_RATE_CFG0, (u32)RGBIR_IRREMOVE_GLOBAL_RATE,  16, 9 , 0x0},
	{(u32)RGBIR_IRREMOVE_RATE_CFG0, (u32)RGBIR_IRREMOVE_R_RATE_L,     0, 9 , 0x0},
	{(u32)RGBIR_IRREMOVE_RATE_CFG1, (u32)RGBIR_IRREMOVE_B_RATE_L,     16, 9 , 0x0},
	{(u32)RGBIR_IRREMOVE_RATE_CFG1, (u32)RGBIR_IRREMOVE_G_RATE_L,     0, 9 , 0x0},
	{(u32)RGBIR_SCALE_RATE, (u32)RGBIR_SCALE_RATE_MIN,  16, 11 , 0x0},
	{(u32)RGBIR_SCALE_RATE, (u32)RGBIR_SCALE_RATE_MAX,   0, 11 , 0x0},
	{(u32)RGBIR_IRREMOVE_HL_MAX_CFG0, (u32)RGBIR_IRREMOVE_HIGHLIGHT_R_MAX,  0, 20 , 0x0},
	{(u32)RGBIR_IRREMOVE_HL_MAX_CFG1, (u32)RGBIR_IRREMOVE_HIGHLIGHT_G_MAX,  0, 20 , 0x0},
	{(u32)RGBIR_IRREMOVE_HL_MAX_CFG2, (u32)RGBIR_IRREMOVE_HIGHLIGHT_B_MAX,  0, 20 , 0x0},
	{(u32)RGBIR_COEF_CFG0, (u32)RGBIR_COEF_R_L,  0, 32 , 0x0},
	{(u32)RGBIR_COEF_CFG1, (u32)RGBIR_COEF_G_L,  0, 32 , 0x0},
	{(u32)RGBIR_COEF_CFG2, (u32)RGBIR_COEF_B_L,  0, 32 , 0x0},
	{(u32)RGBIR_COEF_CFG3, (u32)RGBIR_COEF_R_H,  16, 6 , 0x0},
	{(u32)RGBIR_COEF_CFG3, (u32)RGBIR_COEF_G_H,  8, 6 , 0x0},
	{(u32)RGBIR_COEF_CFG3, (u32)RGBIR_COEF_B_H,  0, 6 , 0x0},
	{(u32)RGBIR_R_BLK_LVL, (u32)RGBIR_R_CH_BLACK_LEVEL,  0, 20 , 0x0},
	{(u32)RGBIR_GR_BLK_LVL, (u32)RGBIR_GR_CH_BLACK_LEVEL,  0, 20 , 0x0},
	{(u32)RGBIR_GB_BLK_LVL, (u32)RGBIR_GB_CH_BLACK_LEVEL,  0, 20 , 0x0},
	{(u32)RGBIR_B_BLK_LVL, (u32)RGBIR_B_CH_BLACK_LEVEL,  0, 20 , 0x0},
	{(u32)RGBIR_IR_BLK_LVL, (u32)RGBIR_IR_CH_BLACK_LEVEL,  0, 20 , 0x0},
	{(u32)RGBIR_BLENDING_RATE, (u32)RGBIR_BLENDING_RGB_RATE,  0, 9 , 0x0},
	{(u32)RGBIR_BLENDING_RECP_L, (u32)RGBIR_BLENDING_THRES_GAP_RECP_L,  0, 32 , 0x0},
	{(u32)RGBIR_BLENDING_RECP_H, (u32)RGBIR_BLENDING_THRES_GAP_RECP_H,  0, 5 , 0x0},
	{(u32)RGBIR_IR_MODE_CFG, (u32)RGBIR_IR_MODE_BLENDING_WEIGHT,  0, 9 , 0x0},
};

static struct vio_field_def fifo_dma_ch_fields[NUM_OF_FIFO_DMA_CH_FIELD] = {
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS8,  8, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS7,  7, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS6,  6, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS5,  5, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS4,  4, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS3,  3, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS2,  2, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS1,  1, 1 , 0x0},
	{(u32)DMA_CH_STATUS, (u32)IMG_INT_STATUS0,  0, 1 , 0x0},
	{(u32)INT_EN, (u32)SW_IMG_INT_EN,    0, 9 , 0x0},
	{(u32)BASE_ADDR, (u32)SW_BASE_ADDR,  2, 30 , 0x0},
	{(u32)BASE_ADDR, (u32)SW_MAX_BLEN,   0, 2 , 0x0},
	{(u32)STRIDE_LEN, (u32)SW_STRIDE_LEN,  0, 16 , 0x0},
	{(u32)BUSCTRL, (u32)HW_CFG_EN,       17, 1 , 0x0},
	{(u32)BUSCTRL, (u32)SW_MEM_MAX_DEPTH, 9, 8 , 0x0},
	{(u32)BUSCTRL, (u32)SW_WORD_DROP_CNT, 8, 1 , 0x0},
	{(u32)BUSCTRL, (u32)SW_BUSCTRL,       0, 8 , 0x0},
	{(u32)IMG_WIDTH, (u32)SW_IMG_WIDTH,   0, 15 , 0x0},
	{(u32)IMG_HEIGHT, (u32)SW_IMG_HEIGHT, 0, 12 , 0x0},
	{(u32)GEN_INT_LINE_NUM01, (u32)GEN_INT_LINE_NUM1,   16, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM01, (u32)GEN_INT_LINE_NUM0,   0, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM23, (u32)GEN_INT_LINE_NUM3,   16, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM23, (u32)GEN_INT_LINE_NUM2,   0, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM45, (u32)GEN_INT_LINE_NUM5,   16, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM45, (u32)GEN_INT_LINE_NUM4,   0, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM67, (u32)GEN_INT_LINE_NUM7,   16, 13 , 0x0},
	{(u32)GEN_INT_LINE_NUM67, (u32)GEN_INT_LINE_NUM6,   0, 13 , 0x0},
};

#if 0
static struct vio_field_def fifo_dma_cmn_fields[NUM_OF_FIFO_DMA_CMN_FIELD] = {
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS15,  31, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS14,  30, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS13,  29, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS12,  28, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS11,  27, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS10,  26, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS9,   25, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS8,   24, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS7,   23, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS6,   22, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS5,   21, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS4,   20, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS3,   19, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS2,   18, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS1,   17, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS0,   16, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_RCH_STATUS15,  15, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS14,  14, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS13,  13, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS12,  12, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS11,  11, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_RCH_STATUS10,  10, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS9,   9, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS8,   8, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS7,   7, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS6,   6, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS5,   5, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS4,   4, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS3,   3, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS2,   2, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS1,   1, 1 , 0x0},
	{(u32)DMA_CMN_STATUS, (u32)INT_WCH_STATUS0,   0, 1 , 0x0},
	{(u32)SIZE_ERR, (u32)WQ_SIZE_ERR,     31, 1 , 0x0},
	{(u32)SIZE_ERR, (u32)RQ_SIZE_ERR,     15, 1 , 0x0},
	{(u32)DATA_MNR0, (u32)FIFO_MNR_EN,    0, 1 , 0x0},
	{(u32)DATA_MNR1, (u32)FIFO_MNR_THR,   0, 32 , 0x0},
};
static struct vio_field_def cim_isp_roi_fields[NUM_OF_CIM_ISP_ROI_FIELD] = {
	{(u32)CIM_ISP_ROI_ON, (u32)CIM_F_ISP_ROI_ON,  0, 1 , 0x0},
	{(u32)CIM_ISP_ROI_START,  (u32)CIM_ISP_ROI_START_Y, 16, 16 , 0x0},
	{(u32)CIM_ISP_ROI_START,  (u32)CIM_ISP_ROI_START_X, 0, 16 , 0x0},
	{(u32)CIM_ISP_ROI_OUTPUT_SIZE, (u32)CIM_ISP_ROI_OUTPUT_HEIGHT, 16, 16 , 0x0},
	{(u32)CIM_ISP_ROI_OUTPUT_SIZE, (u32)CIM_ISP_ROI_OUTPUT_WIDTH,  0, 16 , 0x0},
};
#endif
static struct vio_field_def cim_roi_fields[NUM_OF_CIM_ROI_FIELD] = {
	{(u32)CIM_ROI_ON, (u32)CIM_F_ROI_ON,  0, 1 , 0x0},
	{(u32)CIM_ROI_START,  (u32)CIM_ROI_START_Y, 16, 16 , 0x0},
	{(u32)CIM_ROI_START,  (u32)CIM_ROI_START_X, 0, 16 , 0x0},
	{(u32)CIM_ROI_OUTPUT_SIZE, (u32)CIM_ROI_OUTPUT_HEIGHT, 16, 16 , 0x0},
	{(u32)CIM_ROI_OUTPUT_SIZE, (u32)CIM_ROI_OUTPUT_WIDTH,  0, 16 , 0x0},
};

/**
 * Purpose: cim register bit field
 * Value: fixed bit attributes
 * Range: hobot_cim_hw_reg.c
 * Attention: NA
 */
static struct vio_field_def cim_fields[NUM_OF_CIM_FIELD] = {
	{(u32)CIM_CTRL, (u32)CIM_MSG_INT_BLK_IPI_DROP,	10, 1 , 0x1},
	{(u32)CIM_CTRL, (u32)CIM_MSG_INT_BLK_DONE, 9, 1 , 0x1},
	{(u32)CIM_CTRL, (u32)CIM_MSG_INT_BLK_FS, 8, 1 , 0x1},
	{(u32)CIM_CTRL, (u32)CIM_ISP_24B_MODE, 4, 1 , 0x0},
	{(u32)CIM_CTRL, (u32)PYM_SEL, 0, 4 , 0x0},
	{(u32)CIM_ISP_OUT_CH_EN,  (u32)PYM_CH_EN,	4, 1, 0x0},
	{(u32)CIM_ISP_OUT_CH_EN,  (u32)ISP_CH3_EN,	3 , 1, 0x0},
	{(u32)CIM_ISP_OUT_CH_EN,  (u32)ISP_CH2_EN,	2, 1 , 0x0},
	{(u32)CIM_ISP_OUT_CH_EN,  (u32)ISP_CH1_EN,	1 , 1, 0x0},
	{(u32)CIM_ISP_OUT_CH_EN,  (u32)ISP_CH0_EN,	0, 1 , 0x0},
	{(u32)CIM_IPI_CH_SW_RST, (u32)CIM_IPI_CH3_SRST,	3, 1 , 0x0},
	{(u32)CIM_IPI_CH_SW_RST, (u32)CIM_IPI_CH2_SRST,	2, 1 , 0x0},
	{(u32)CIM_IPI_CH_SW_RST, (u32)CIM_IPI_CH1_SRST,	1, 1 , 0x0},
	{(u32)CIM_IPI_CH_SW_RST, (u32)CIM_IPI_CH0_SRST,	0, 1 , 0x0},
	{(u32)CIM_IPI_STATUS0, (u32)CIM_IPI_CH_DROP_FLAG,	0 , 4 , 0x0},
	{(u32)CIM_IPI_STATUS1, (u32)CIM_IPI_CH_DROP3,	3 , 1 , 0x0},
	{(u32)CIM_IPI_STATUS1, (u32)CIM_IPI_CH_DROP2,	2 , 1 , 0x0},
	{(u32)CIM_IPI_STATUS1, (u32)CIM_IPI_CH_DROP1,	1 , 1 , 0x0},
	{(u32)CIM_IPI_STATUS1, (u32)CIM_IPI_CH_DROP0,	0 , 1 , 0x0},
	{(u32)CIM_IPI_STATUS2, (u32)CIM_IPI_CH_DROP_DONE3,	3, 1 , 0x0},
	{(u32)CIM_IPI_STATUS2, (u32)CIM_IPI_CH_DROP_DONE2,	2, 1 , 0x0},
	{(u32)CIM_IPI_STATUS2, (u32)CIM_IPI_CH_DROP_DONE1,  1, 1 , 0x0},
	{(u32)CIM_IPI_STATUS2, (u32)CIM_IPI_CH_DROP_DONE0,  0, 1 , 0x0},
	{(u32)FIFO_DMA_STATUS0, (u32)RCH_BUSIF_IS_BUSY,    12 , 4 , 0x0},
	{(u32)FIFO_DMA_STATUS0, (u32)WCH_FRAME_DROP_FLAG,   0 , 12 , 0x0},
	{(u32)FIFO_DMA_STATUS1, (u32)RCH_FRAME_DROP_FLAG,	12 , 4 , 0x0},
	{(u32)FIFO_DMA_STATUS1, (u32)WCH_FRAME_DROP_FLAG,   0, 12 ,  0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DROP_DONE3,      6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DROP_DONE2,      5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DROP_DONE1,      4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DROP_DONE0,      3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE11,      2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE10,      1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE9,      0 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE8,         7 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE7,         6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE6,         5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE5,         4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE4,         3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE3,         2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE2,         1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE1,         0 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DROP_DONE0,         7 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DONE3,         6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DONE2,         5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DONE1,         4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)RCH_FRAME_DONE0,         3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE11,         2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE10,         1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE9,         0 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE8,    7 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE7,    6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE6,    5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE5,    4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE4,    3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE3,    2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE2,    1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE1,    0 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS2, (u32)WCH_FRAME_DONE0,      7 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS3, (u32)WCH0_SEND_LINE_NUM,      6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS3, (u32)WCH1_SEND_LINE_NUM,      5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS4, (u32)WCH2_SEND_LINE_NUM,      4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS4, (u32)WCH3_SEND_LINE_NUM,      3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS5, (u32)WCH4_SEND_LINE_NUM,      2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS5, (u32)WCH5_SEND_LINE_NUM,      1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS6, (u32)WCH6_SEND_LINE_NUM,      0 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS6, (u32)WCH7_SEND_LINE_NUM,         7 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS7, (u32)WCH8_SEND_LINE_NUM,         6 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS7, (u32)WCH9_SEND_LINE_NUM,         5 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS8, (u32)WCH10_SEND_LINE_NUM,         4 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS8, (u32)WCH11_SEND_LINE_NUM,         3 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS9, (u32)RCH0_SEND_LINE_NUM,         2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS9, (u32)RCH1_SEND_LINE_NUM,         1 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS10, (u32)RCH2_SEND_LINE_NUM,		 2 , 1 , 0x0},
	{(u32)FIFO_DMA_STATUS10, (u32)RCH3_SEND_LINE_NUM,		 1 , 1 , 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN0, (u32)RCH_FRAME_DROP_DONE_EN,    28, 4, 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN0, (u32)WCH_FRAME_DROP_DONE_EN,    16, 12, 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN0, (u32)RCH_FRAME_DONE_EN,    12, 4, 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN0, (u32)WCH_FRAME_DONE_EN,    0 , 12, 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN1, (u32)RCH_HW_DROP_EN,    16, 12, 0x0},
	{(u32)FIFO_DMA_WCH_DONE_EN1, (u32)WCH_HW_DROP_EN,    0 , 12, 0x0},
	{(u32)CIM_DROP_EN, (u32)CIM_IPI_CH_HW_DROP_EN,    8, 4, 0x0},
	{(u32)CIM_DROP_EN, (u32)CIM_IPI_CH_FRAME_DROP_DONE_EN,    4 , 4, 0x0},
	{(u32)CIM_DROP_EN, (u32)CIM_IPI_CH_FRAME_DROP_EN,    0 , 4, 0x0},
	{(u32)FRAME_EXTRACT_EN, (u32)IPI3_FRAME_EXTRACT_EN,    3, 1, 0x0},
	{(u32)FRAME_EXTRACT_EN, (u32)IPI2_FRAME_EXTRACT_EN,    2, 1, 0x0},
	{(u32)FRAME_EXTRACT_EN, (u32)IPI1_FRAME_EXTRACT_EN,    1, 1, 0x0},
	{(u32)FRAME_EXTRACT_EN, (u32)IPI0_FRAME_EXTRACT_EN,    0, 1, 0x0},
};

static struct vio_field_def cim_ipi_fields[NUM_OF_CIM_IPI_FIELD] = {
	{(u32)ENABLE_CTRL, (u32)IPI_RX_VBLANKING,    24, 8 , 0x24},
	{(u32)ENABLE_CTRL, (u32)IPI_RX_HBLANKING,    16, 8 , 0x24},
	{(u32)ENABLE_CTRL, (u32)CIM_EMB_SRC,         8, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_SRC,             6, 2 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_PYM_EN,          5, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_ISP_EN,          4, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_EMB_DMA_EN,      3, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_ROI_DMA_EN,      2, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_ISP_DMA_EN,      1, 1 , 0x0},
	{(u32)ENABLE_CTRL, (u32)CIM_RX_EN,           0, 1 , 0x0},
	{(u32)IPI_IMG_SIZE, (u32)IPI_IMG_WIDTH,      16, 16 , 0x140},
	{(u32)IPI_IMG_SIZE, (u32)IPI_IMG_HEIGHT,     0, 16 , 0x10},
	{(u32)IPI_DATA_CTRL, (u32)IPI_OVERWRITE,      20, 1 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_RGBIR_PAT_MODE, 17, 3 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_SHD_READY,      15, 1 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_HDR_MODE,       9, 2 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_OUTPUT_MODE,    8, 1 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_DBG_CLEAR,      7, 1 , 0x10},
	{(u32)IPI_DATA_CTRL, (u32)IPI_Y_UV_SWAP,      6, 1 , 0x0},
	{(u32)IPI_DATA_CTRL, (u32)IPI_DATA_TYPE,      0, 6 , 0x2C},
	{(u32)IPI_FS_INT_EN, (u32)INT_IPI_FS_EN,      0, 1 , 0x0},
	{(u32)IPI_FE_INT_EN, (u32)INT_IPI_FE_EN,      0, 1 , 0x0},
	{(u32)IPI_WERR_INT_EN, (u32)INT_IPI_WIDTH_ERR_EN,   0, 1 , 0x0},
	{(u32)IPI_HERR_INT_EN, (u32)INT_IPI_HEIGHT_ERR_EN,  0, 1 , 0x0},
	{(u32)IPI_FS_INT_ST, (u32)INT_IPI_FS,      0, 1 , 0x0},
	{(u32)IPI_FE_INT_ST, (u32)INT_IPI_FE,      0, 1 , 0x0},
	{(u32)IPI_WERR_INT_ST, (u32)INT_IPI_WERR,  0, 1 , 0x0},
	{(u32)IPI_HERR_INT_ST, (u32)INT_IPI_HERR,  0, 1 , 0x0},
	{(u32)FRAME_ID_CFG_IPI0, (u32)IPI_FRAME_ID_SET,   17, 1 , 0x0},
	{(u32)FRAME_ID_CFG_IPI0, (u32)IPI_FRAME_ID_EN,    16, 1 , 0x1},
	{(u32)FRAME_ID_CFG_IPI0, (u32)IPI_FRAME_ID_INIT,  0, 16 , 0x0},
	{(u32)FRAME_ID_RPT0, (u32)FRAME_ID_RPT_IPI,  0, 16 , 0x0},
	{(u32)TIMESTAMP_EN_CFG, (u32)LPWM_TRIG_SEL,  4, 4, 0x0},
	{(u32)TIMESTAMP_EN_CFG, (u32)LPWM_TIMESTAMP_EN, 1, 1 , 0x0},
	{(u32)TIMESTAMP_EN_CFG, (u32)IPI_TIMESTAMP_EN,	0, 1 , 0x0},
	{(u32)TIMESTAMP_RPT_IPI0_LSB, (u32)TIMESTAMP_RPT_IPI_LSB,  0, 32 , 0x0},
	{(u32)TIMESTAMP_RPT_IPI0_MSB, (u32)TIMESTAMP_RPT_IPI_MSB,  0, 32 , 0x0},
	{(u32)TIMESTAMP_RPT_LPWM0_LSB, (u32)TIMESTAMP_RPT_LPWM_LSB, 0, 32 , 0x0},
	{(u32)TIMESTAMP_RPT_LPWM0_MSB, (u32)TIMESTAMP_RPT_LPWM_MSB, 0, 32 , 0x0},
	{(u32)IPI_FRAME_CTRL, (u32)FRAME_EXTRACT_RELOAD,  12, 1 , 0x0},
	{(u32)IPI_FRAME_CTRL, (u32)FRAME_EXTRACT_N,        6, 6 , 0x0},
	{(u32)IPI_FRAME_CTRL, (u32)FRAME_EXTRACT_M,        0, 6 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_DATA_TYPE_DEC,  12, 6 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_LSB_ALIGN,      10, 1 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_PACK_MODE,      9,  1 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_EN,             8,  1 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_FORCE_DROP,     7,  1 , 0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_YUV422,         6, 1 ,  0x0},
	{(u32)DMA_WR0_DATA_CTRL, (u32)DMA_WR0_DATA_TYPE,      0, 6 ,  0x2C},
	{(u32)DMA_WR1_DATA_CTRL, (u32)DMA_WR1_LSB_ALIGN,      10, 1 , 0x0},
	{(u32)DMA_WR1_DATA_CTRL, (u32)DMA_WR1_PACK_MODE,      9,  1 , 0x0},
	{(u32)DMA_WR1_DATA_CTRL, (u32)DMA_WR1_EN,             8,  1 , 0x0},
	{(u32)DMA_WR1_DATA_CTRL, (u32)DMA_WR1_FORCE_DROP,     7,  1 , 0x0},
	{(u32)DMA_WR1_DATA_CTRL, (u32)DMA_WR1_DATA_TYPE,      0, 6 ,  0x2C},
	{(u32)DMA_WR2_DATA_CTRL, (u32)DMA_WR2_LSB_ALIGN,      10, 1 , 0x0},
	{(u32)DMA_WR2_DATA_CTRL, (u32)DMA_WR2_PACK_MODE,      9,  1 , 0x0},
	{(u32)DMA_WR2_DATA_CTRL, (u32)DMA_WR2_EN,             8,  1 , 0x0},
	{(u32)DMA_WR2_DATA_CTRL, (u32)DMA_WR2_FORCE_DROP,     7,  1 , 0x0},
	{(u32)DMA_WR2_DATA_CTRL, (u32)DMA_WR2_DATA_TYPE,      0, 6 ,  0x2C},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_LSB_ALIGN,      10, 1 , 0x0},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_DEPACK_MODE,     9, 1 , 0x0},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_EN,              8,  1 , 0x0},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_FORCE_DROP,      7,  1 , 0x0},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_FORCE_NO_REQ,    6,  1 , 0x0},
	{(u32)DMA_RD0_DATA_CTRL0, (u32)DMA_RD0_DATA_TYPE,       0, 6 ,  0x2C},
	{(u32)DMA_RD0_DATA_CTRL1, (u32)DMA_RD_WORD_OFFSET,      16, 6 , 0x0},
	{(u32)DATA_MNR_EN_CFG, (u32)IPI_DATA_MNR_EN,            0, 1 , 0x0},
	{(u32)IPI0_DATA_MNR_THR, (u32)IPI_DATA_MNR_THR,         0, 32 ,0x2C},
	{(u32)IPI_CRC_LINE_ERR_CNT0, (u32)IPI_CRC_LINE_ERR_CNT, 0, 16 , 0x0},
	{(u32)IPI_DBG, (u32)DBG_IPI_HCNT,        16, 16 , 0x0},
	{(u32)IPI_DBG, (u32)DBG_IPI_VCNT,         0,  16 , 0x0},
	{(u32)TPG_CTRL0, (u32)TPG_VBP,            16, 16 , 0x0},
	{(u32)TPG_CTRL0, (u32)TPG_RST,            5, 1 ,  0x0},
	{(u32)TPG_CTRL0, (u32)TPG_MODE,           2, 3 ,  0x0},
	{(u32)TPG_CTRL0, (u32)TPG_YUV_OUT,        1, 1 , 0x0},
	{(u32)TPG_CTRL0, (u32)TPG_ENABLE,         0, 1, 0x0},
	{(u32)TPG_CTRL1, (u32)TPG_VACTIVE_LINE,   16, 16 , 0x0},
	{(u32)TPG_CTRL1, (u32)TPG_HACTIVE_PIX,    0,  16 , 0x0},
	{(u32)TPG_CTRL2, (u32)TPG_VTOTAL_LINE,    16, 16 , 0x0},
	{(u32)TPG_CTRL2, (u32)TPG_HLINE_TIME,	  0,  16 , 0x0},
	{(u32)TPG_CTRL3, (u32)TPG_R_VAL,          0,  24 , 0x0},
	{(u32)TPG_CTRL4, (u32)TPG_G_VAL,          0, 24 , 0x0},
	{(u32)TPG_CTRL5, (u32)TPG_B_VAL,          0, 24 , 0x0},
	{(u32)CRC_CTRL, (u32)CRC_INIT_SEL,		  1, 2 , 0x0},
	{(u32)CRC_CTRL, (u32)CRC_RESULT_SEL,	  0, 1 , 0x0},
	{(u32)CRC_LOAD_VAL_WR0, (u32)CRC_F_LOAD_VAL_WR0,      0, 32 , 0xFFFFFFFF},
	{(u32)CRC_XOR_VAL_WR0, (u32)CRC_F_XOR_VAL_WR0,        0, 32 , 0x0},
	{(u32)CRC_RESULT_WR0, (u32)CRC_F_RESULT_WR0,          0, 32 , 0xFFFFFFFF},
	{(u32)CRC_LOAD_VAL_WR1, (u32)CRC_F_LOAD_VAL_WR1,      0, 32 , 0xFFFFFFFF},
	{(u32)CRC_XOR_VAL_WR1, (u32)CRC_F_XOR_VAL_WR1,        0, 32 , 0x0},
	{(u32)CRC_RESULT_WR1, (u32)CRC_F_RESULT_WR1,          0, 32 , 0xFFFFFFFF},
	{(u32)CRC_LOAD_VAL_WR2, (u32)CRC_F_LOAD_VAL_WR2,      0, 32 , 0xFFFFFFFF},
	{(u32)CRC_XOR_VAL_WR2, (u32)CRC_F_XOR_VAL_WR2,        0, 32 , 0x0},
	{(u32)CRC_RESULT_WR2, (u32)CRC_F_RESULT_WR2,          0, 32 , 0xFFFFFFFF},
	{(u32)IPI_SIZE_ERR, (u32)ERR_IPI_HCNT,              16, 16 , 0x0},
	{(u32)IPI_SIZE_ERR, (u32)ERR_IPI_VCNT,               0,  16 , 0x0},
	{(u32)ISP_CRC_CTRL, (u32)ISP_CRC_RESULT_SEL,         0, 1 , 0x0},
	{(u32)ISP_CRC_RESULT_WR0, (u32)ISP_CRC_F_RESULT_WR0,     0, 32 , 0xFFFFFFFF},
	{(u32)ISP_CRC_RESULT_WR1, (u32)ISP_CRC_F_RESULT_WR1,     0, 32 , 0xFFFFFFFF},
	{(u32)RX_FIFO_DMA_DROP_TIMEOUT_CTRL, (u32)FIFO_DMA_DROP_TIMEOUT,       5, 1 , 0x0},
	{(u32)RX_FIFO_DMA_DROP_TIMEOUT_CTRL, (u32)FIFO_DMA_TIMEOUT_MNR_THR,    1, 4 , 0x0},
	{(u32)RX_FIFO_DMA_DROP_TIMEOUT_CTRL, (u32)FIFO_DMA_TIMEOUT_MNR_EN,     0, 1 , 0x0},
	{(u32)CIM_IPI_PASSWORD, (u32)IPI_PASSWD,     0, 32 , 0x0},
	{(u32)IPI_FUSA_CTRL, (u32)IPI_OVERFLOW_INJECT_EN,     17, 1 , 0x0},
};

static void __iomem* chn_to_dma_ch_base(void __iomem *base_addr, u8 ipi_chn, u8 wr_chn)
{
	if (wr_chn == MAIN_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		return (base_addr + FIFO_DMA0_REG_OFFSET + FIFO_DMA_WCHN0_OFFSET +
				ipi_chn * FIFO_DMA_CHN_REG_SIZE);

	if (wr_chn == ROI_WR_CH) {
		if (ipi_chn < 2u)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			return (base_addr + FIFO_DMA0_REG_OFFSET + FIFO_DMA_WCHN0_OFFSET +
					(ipi_chn + 4u) * FIFO_DMA_CHN_REG_SIZE);
		else
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			return (base_addr + FIFO_DMA1_REG_OFFSET + FIFO_DMA_WCHN0_OFFSET +
					(ipi_chn - 2u) * FIFO_DMA_CHN_REG_SIZE);
	}

	if (wr_chn == EMB_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		return (base_addr + FIFO_DMA1_REG_OFFSET + FIFO_DMA_WCHN0_OFFSET +
				(ipi_chn + 2u) * FIFO_DMA_CHN_REG_SIZE);

	if (wr_chn == DDRIN_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		return (base_addr + FIFO_DMA0_REG_OFFSET + FIFO_DMA_RCHN0_OFFSET);

	return NULL;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Write cim control register interface
 * @retval None
 * @param[in] base_addr: Cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_ipi_enable(void __iomem *base_addr, u8 ipi_chn, u32 enable)
{
	u32 field_offset;

	field_offset = (u32)CIM_RX_EN;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL],
			&cim_ipi_fields[field_offset], enable);
}

u32 cim_get_ipi_enable(void __iomem *base_addr, u8 ipi_chn)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL_SHD],
			&cim_ipi_fields[CIM_RX_EN]);
}

u32 cim_get_ipi_data_mnr_shd(void __iomem *base_reg, u8 ipi_chn)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[SHD_MNR_EN_CFG]);
}

void cim_set_ipi_hw_drop(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)CIM_IPI_CH_HW_DROP_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset]);

	if (enable)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value |= (u32)(1u << (u32)ipi_chn);
	else
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value &= ~(u32)(1u << (u32)ipi_chn);

	vio_hw_set_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset], reg_value);
}

void cim_set_ipi_drop(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)CIM_IPI_CH_FRAME_DROP_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset]);

	if (enable)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value |= (u32)(1u << (u32)ipi_chn);
	else
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value &= ~(u32)(1u << (u32)ipi_chn);

	vio_hw_set_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset], reg_value);
}

void cim_set_ipi_drop_done(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)CIM_IPI_CH_FRAME_DROP_DONE_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset]);

	if (enable)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value |= (u32)(1u << (u32)ipi_chn);
	else
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
		reg_value &= ~(u32)(1u << (u32)ipi_chn);

	vio_hw_set_field(base_reg, &cim_regs[CIM_DROP_EN],
			&cim_fields[field_offset], reg_value);
}

void cim_set_ipi_soft_reset(void __iomem *base_reg, u8 ipi_chn)
{
	osal_udelay(25);
	vio_hw_set_field(base_reg, &cim_regs[CIM_IPI_CH_SW_RST],
			&cim_fields[(u32)CIM_IPI_CH0_SRST - ipi_chn], 1u);
	osal_udelay(2);
	vio_hw_set_field(base_reg, &cim_regs[CIM_IPI_CH_SW_RST],
			&cim_fields[(u32)CIM_IPI_CH0_SRST - ipi_chn], 0u);
	vio_info("%s ipi%d reset done\n", __func__, ipi_chn);
}

void cim_set_ipi_data_mnr(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[DATA_MNR_EN_CFG],
			&cim_ipi_fields[IPI_DATA_MNR_EN], enable);
}

void cim_set_ipi_mnr_threshold(void __iomem *base_reg, u8 ipi_chn, u32 threshold)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI0_DATA_MNR_THR], threshold);
}

void cim_set_ipi_frame_ctrl(void __iomem *base_reg, u8 ipi_chn, u32 m, u32 n)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FRAME_CTRL],
			&cim_ipi_fields[FRAME_EXTRACT_M], m);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FRAME_CTRL],
			&cim_ipi_fields[FRAME_EXTRACT_N], n);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FRAME_CTRL],
			&cim_ipi_fields[FRAME_EXTRACT_RELOAD], 1u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FRAME_CTRL],
			&cim_ipi_fields[FRAME_EXTRACT_RELOAD], 0u);
}

u32 cim_get_ipi_size_err(void __iomem *base_reg, u8 ipi_chn)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_SIZE_ERR]);
}

void cim_set_frame_extract_en(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	vio_hw_set_field(base_reg, &cim_regs[FRAME_EXTRACT_EN],
			&cim_fields[(u8)IPI0_FRAME_EXTRACT_EN - ipi_chn], enable);
}

#if 0
void cim_set_fifo_dma_data_mnr(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + FIFO_DMA0_REG_OFFSET,
			&fifo_dma_cmn_regs[DATA_MNR0],
			&fifo_dma_cmn_fields[FIFO_MNR_EN], 1u);  // TODO

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + FIFO_DMA1_REG_OFFSET,
			&fifo_dma_cmn_regs[DATA_MNR0],
			&fifo_dma_cmn_fields[FIFO_MNR_EN], 1u);  // TODO
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Write cim control register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_ipis_enable(void __iomem *base_addr, u32 enable)
{
	/* vio_hw_set_reg(base_addr, &cim_regs[CIM_ENABLE_CTRL], enable); */
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi size register interface
 * @retval None
 * @param[in] base_addr: Cim base address
 * @param[in] channel: ipi channel
 * @param[in] width: width
 * @param[in] height: height
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_image_size(void __iomem *base_addr, u8 channel,
		u32 width, u32 height)
{
	u32 offset;

	offset = (u32)IPI_IMG_SIZE;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_IMG_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_IMG_HEIGHT], height);
}

void cim_get_image_size(void __iomem *base_addr, u8 channel, u32 *width, u32 *height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	*width = vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_IMG_SIZE],
			&cim_ipi_fields[IPI_IMG_WIDTH]);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	*height = vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_IMG_SIZE],
			&cim_ipi_fields[IPI_IMG_HEIGHT]);
}

#if 0
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi size register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] width: width
 * @param[in] height: height
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_halt_disable(void __iomem *base_addr, u8 channel, u8 enable)
{
	u32 offset;

	offset = (u32)CIM_IPI0_DATA_CTRL + ((u32)channel * REG_STEP);
	vio_hw_set_field(base_addr, &cim_regs[offset],
			&cim_fields[CIM_F_IPI_HALT_DISABLE], enable);
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config shadow ready register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_shd_rdy(void __iomem *base_addr, u8 channel, u8 enable)
{
	u32 offset;

	offset = (u32)IPI_DATA_CTRL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_SHD_READY], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi datetype register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] type: ipi datatype
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_data_type(void __iomem *base_addr, u8 channel, u32 type)
{
	u32 offset;

	offset = (u32)IPI_DATA_CTRL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_DATA_TYPE], type);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config yuv swap register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_yuv_swap(void __iomem *base_addr, u8 channel, u32 enable)
{
	u32 offset;

	offset = (u32)IPI_DATA_CTRL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_Y_UV_SWAP], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi debug clear register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
void cim_set_debug_clear(void __iomem *base_addr, u8 channel, u32 enable)
{
	u32 offset;

	offset = (u32)IPI_DATA_CTRL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_DBG_CLEAR], enable);
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi fs_int_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_fs_mask(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	u32 field_offset;

	field_offset = (u32)INT_IPI_FS_EN;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FS_INT_EN],
			&cim_ipi_fields[field_offset], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi fe_int_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_fe_mask(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	u32 field_offset;

	field_offset = (u32)INT_IPI_FE_EN;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FE_INT_EN],
			&cim_ipi_fields[field_offset], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi werr_int_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_werr_mask(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	u32 field_offset;

	field_offset = (u32)INT_IPI_WIDTH_ERR_EN;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_WERR_INT_EN],
			&cim_ipi_fields[field_offset], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi herr_int_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_herr_mask(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	u32 field_offset;

	field_offset = (u32)INT_IPI_HEIGHT_ERR_EN;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_HERR_INT_EN],
			&cim_ipi_fields[field_offset], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config frameid register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_frame_id_set(void __iomem *base_addr, u8 channel, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[FRAME_ID_CFG_IPI0],
			&cim_ipi_fields[IPI_FRAME_ID_SET], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config frameid initial value register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[in] init_frame_id: frameid initial value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_frame_id(void __iomem *base_addr, u8 channel, u32 enable,
		u32 init_frame_id)
{
	u32 offset;
	u32 frameid_en, frameid_init;

	offset = (u32)FRAME_ID_CFG_IPI0;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_FRAME_ID_EN], enable);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_FRAME_ID_SET], 1u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_FRAME_ID_INIT], init_frame_id);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	frameid_en = vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_FRAME_ID_EN]);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	frameid_init = vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[offset],
			&cim_ipi_fields[IPI_FRAME_ID_INIT]);

	vio_info("ipi%d init_frame_id %d frameid_en %d frameid_init %d \n",
			channel,init_frame_id, frameid_en, frameid_init);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Get ipi frameid register interface
 * @retval frame_id
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 cim_get_frame_id(void __iomem *base_addr, u8 channel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[FRAME_ID_RPT0],
			&cim_ipi_fields[FRAME_ID_RPT_IPI]);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config timestamp_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_timestamp_en(void __iomem *base_addr, u8 channel,
		u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[TIMESTAMP_EN_CFG],
			&cim_ipi_fields[IPI_TIMESTAMP_EN],
			enable);
}

u32 cim_get_lpwm_timestamp_en(void __iomem *base_addr, u8 channel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[TIMESTAMP_EN_CFG],
			&cim_ipi_fields[LPWM_TIMESTAMP_EN]);
}

u32 cim_get_lpwm_timestamp_sel(void __iomem *base_addr, u8 channel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[TIMESTAMP_EN_CFG],
			&cim_ipi_fields[LPWM_TRIG_SEL]);
}

void cim_set_lpwm_timestamp_en(void __iomem *base_addr, u8 channel,
		u8 sel, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[TIMESTAMP_EN_CFG],
			&cim_ipi_fields[LPWM_TRIG_SEL],
			sel);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[TIMESTAMP_EN_CFG],
			&cim_ipi_fields[LPWM_TIMESTAMP_EN],
			enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Get timestamp register interface
 * @retval timestamp
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u64 cim_get_timestamp(void __iomem *base_addr, u8 channel)
{
	u64 timestamp_l, timestamp_m;
	u64 timestamp;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	timestamp_l = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[TIMESTAMP_RPT_IPI0_LSB]);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	timestamp_m = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[TIMESTAMP_RPT_IPI0_MSB]);
	timestamp = (timestamp_m << SHIFT_32) | timestamp_l;

	return timestamp & CIM_RTC_TIMESTAMP_MASK;
}

u64 cim_get_lpwm_timestamp(void __iomem *base_addr, u8 channel)
{
	u64 timestamp_l, timestamp_m;
	u64 timestamp;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	timestamp_l = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[TIMESTAMP_RPT_LPWM0_LSB]);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	timestamp_m = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[TIMESTAMP_RPT_LPWM0_MSB]);
	timestamp = (timestamp_m << SHIFT_32) | timestamp_l;

	return timestamp & CIM_RTC_TIMESTAMP_MASK;
}

u32 cim_get_crc_result(void __iomem *base_addr, u8 channel, u8 wr_chn)
{
	u32 crc_value = 0;

	if (wr_chn == MAIN_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		crc_value = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[CRC_RESULT_WR0]);

	if (wr_chn == ROI_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		crc_value = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[CRC_RESULT_WR1]);

	if (wr_chn == EMB_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		crc_value = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[CRC_RESULT_WR2]);

	return crc_value;
}

u32 cim_get_isp_crc_result(void __iomem *base_addr, u8 channel, u8 wr_chn)
{
	u32 crc_value = 0;

	if (wr_chn == MAIN_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		crc_value = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[ISP_CRC_RESULT_WR0]);

	if (wr_chn == ROI_WR_CH)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		crc_value = vio_hw_get_reg(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
				&cim_ipi_regs[ISP_CRC_RESULT_WR1]);

	return crc_value;
}

void cim_set_isp_crc_ctrl(void __iomem *base_addr, u8 channel, u8 result_sel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[ISP_CRC_CTRL],
			&cim_ipi_fields[ISP_CRC_RESULT_SEL], result_sel);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Enable test_pattern register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_enable_test_pattern(void __iomem *base_addr, u8 ipi_chn, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[TPG_CTRL0],
			&cim_ipi_fields[TPG_ENABLE], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config tpg attributes register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] p_data: Structure for storing attributes
 * @param[in] fps: Frame rate of tpg
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_test_pattern(void __iomem *base_reg, u8 ipi_chn,
		const vin_ichn_attr_t *p_data, u32 fps)
{
	u32 is_raw;
	u32 padding = 8;
	u32 h_time = 0;
	u32 v_line = 0;
	u32 clk_hz;
	u32 y, cb, cr;
	void __iomem *base_addr;

	if (cim_clk_freq() == 0)
		/* clock TODO */
		/* clk_hz = (u32)vio_get_clk_rate("cam_dma"); */
		clk_hz = (u32)(12000000u);  /* FPGA 12M */
	else
		clk_hz = (u32)cim_clk_freq();

	v_line = p_data->height * 3u / 2u;
	if (fps != 0u && v_line != 0u)
		h_time = clk_hz / fps / v_line;

	while (h_time >= 0x10000u) {
		v_line = v_line << 1u;
		h_time = h_time >> 1u;
	}
	if (h_time <= p_data->width) {
		vio_info("fps%d, h_time(%d) <= width(%d), force set h_time\n",
				fps, h_time, p_data->width);
		h_time = p_data->width * 3u / 2u;
	}

	if ((p_data->format & 0x10u) != 0u)
		is_raw = 0u;
	else
		is_raw = 1u;

	y = 128u;
	cr = 160u;
	cb = 192u;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE;

	vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL0],
			&cim_ipi_fields[TPG_VBP], padding);
	vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL1],
			&cim_ipi_fields[TPG_VACTIVE_LINE], p_data->height);
	vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL1],
			&cim_ipi_fields[TPG_HACTIVE_PIX], p_data->width);
	if (g_cim_tp_blank) {
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL2], g_cim_tp_blank);
	} else {
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL2],
				&cim_ipi_fields[TPG_VTOTAL_LINE], v_line);
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL2],
				&cim_ipi_fields[TPG_HLINE_TIME], h_time);
	}
	vio_info("ipi %d set blank 0x%x\n", ipi_chn, vio_hw_get_reg(base_addr, &cim_ipi_regs[TPG_CTRL2]));
	if (is_raw == 1u) {
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL0],
				&cim_ipi_fields[TPG_MODE], 4u);
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL0],
				&cim_ipi_fields[TPG_YUV_OUT], 0u);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL3], 0u);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL4], 0u);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL5], 0u);
	} else {
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL0],
				&cim_ipi_fields[TPG_MODE], 0u);
		vio_hw_set_field(base_addr, &cim_ipi_regs[TPG_CTRL0],
				&cim_ipi_fields[TPG_YUV_OUT], 1u);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL3], y);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL4], cr);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[TPG_CTRL5], cb);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Get interrupt status register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] src: Structure for storing interrupt status
 * @param[in] clear: clear interrupt status
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void cim_get_irq_src(void __iomem *base_reg, struct cim_irq_src_s *src)
{
	u8 ipi_chn;
	void __iomem *base_addr;
	struct ipi_intr_s *ipi_int = NULL;

	for (ipi_chn = 0; ipi_chn < CIM_IPI_MAX_NUM; ipi_chn++) {
		ipi_int = &src->ipi_intr[ipi_chn];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE;
		ipi_int->cim_ipi_fs = vio_hw_get_reg(base_addr,
					&cim_ipi_regs[IPI_FS_INT_ST]);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[IPI_FS_INT_ST],
				ipi_int->cim_ipi_fs);
		ipi_int->cim_ipi_fe = vio_hw_get_reg(base_addr,
					&cim_ipi_regs[IPI_FE_INT_ST]);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[IPI_FE_INT_ST],
				ipi_int->cim_ipi_fe);

		ipi_int->cim_ipi_werr = vio_hw_get_reg(base_addr,
					&cim_ipi_regs[IPI_WERR_INT_ST]);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[IPI_WERR_INT_ST],
				ipi_int->cim_ipi_werr);
		ipi_int->cim_ipi_herr = vio_hw_get_reg(base_addr,
					&cim_ipi_regs[IPI_HERR_INT_ST]);
		vio_hw_set_reg(base_addr, &cim_ipi_regs[IPI_HERR_INT_ST],
				ipi_int->cim_ipi_herr);

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		ipi_int->cim_emb_werr = vio_hw_get_reg(base_addr + EMB_OFFSET,
					&cim_emb_regs[EMB_WERR_INT]);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(base_addr + EMB_OFFSET, &cim_emb_regs[EMB_WERR_INT],
				ipi_int->cim_emb_werr);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		ipi_int->cim_emb_herr = vio_hw_get_reg(base_addr + EMB_OFFSET,
					&cim_emb_regs[EMB_HERR_INT]);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(base_addr + EMB_OFFSET, &cim_emb_regs[EMB_HERR_INT],
				ipi_int->cim_emb_herr);
	}

	src->ipi_drop_status = vio_hw_get_reg(base_reg, &cim_regs[CIM_IPI_STATUS1]);
	vio_hw_set_reg(base_reg, &cim_regs[CIM_IPI_STATUS1], src->ipi_drop_status);

	src->ipi_drop_done_status = vio_hw_get_reg(base_reg, &cim_regs[CIM_IPI_STATUS2]);
	vio_hw_set_reg(base_reg, &cim_regs[CIM_IPI_STATUS2], src->ipi_drop_done_status);

	src->dma_status = vio_hw_get_reg(base_reg, &cim_regs[FIFO_DMA_STATUS2]);
	vio_hw_set_reg(base_reg, &cim_regs[FIFO_DMA_STATUS2], src->dma_status);
}

#if 0
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config ipi herr_int_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 cim_dma_get_ch_lines(void __iomem *base_reg, u8 channel)
{
	u32 lines;
	u32 offset;

	offset = (u32)CIM_FIFO_DMA_STATUS2 + ((u32)channel / REG_STEP);
	if ((channel % REG_STEP) == 0u)
		lines = vio_hw_get_field(base_reg,
				&cim_regs[offset],
				&cim_fields[DMA_CH_EVEN_SEND_LINE_NUM]);
	else
		lines = vio_hw_get_field(base_reg,
				&cim_regs[offset],
				&cim_fields[DMA_CH_ODD_SEND_LINE_NUM]);
	return lines;
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config wr_pack_mode register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_wr_pack_mode(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u32 enable)
{
	u32 offset;

	offset = (u32)DMA_WR0_DATA_CTRL + wr_chn;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[offset], &cim_ipi_fields[DMA_WR0_PACK_MODE], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config wr_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_wr_en(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u8 enable)
{
	u32 offset;

	offset = (u32)DMA_WR0_DATA_CTRL + wr_chn;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[offset], &cim_ipi_fields[DMA_WR0_EN], enable);
}

void cim_set_rd_en(void __iomem *base_reg, u8 ipi_chn, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[DMA_RD0_DATA_CTRL0], &cim_ipi_fields[DMA_RD0_EN], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config wr_force_drop register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_wr_force_drop(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u8 enable)
{
	u32 offset;

	offset = (u32)DMA_WR0_DATA_CTRL + wr_chn;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[offset], &cim_ipi_fields[DMA_WR0_FORCE_DROP], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config wr_data_type register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] cfg: data_type
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_wr_data_type(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u32 cfg)
{
	u32 offset;

	offset = (u32)DMA_WR0_DATA_CTRL + wr_chn;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[offset], &cim_ipi_fields[DMA_WR0_DATA_TYPE], cfg);
}

u32 cim_get_wr0_data_type(void __iomem *base_reg, u8 ipi_chn)
{
	u32 offset;

	offset = (u32)SHD_DMA_WR0_DATA_CTRL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[offset], &cim_ipi_fields[DMA_WR0_DATA_TYPE]);
}
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Get dma_cmn_status and dma_cmn_size register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] src: store cmn status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_get_cmn_status(void __iomem *base_reg, struct fifo_dma_intr_s *src)
{
	src->dma_cmn_status = vio_hw_get_reg(base_reg, &fifo_dma_cmn_regs[DMA_CMN_STATUS]);
	src->dma_cmn_size_err = vio_hw_get_reg(base_reg, &fifo_dma_cmn_regs[SIZE_ERR]);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Get dma_chn status register interface
 * @retval ch_status
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 dma_get_ch_status(void __iomem *base_reg, u8 channel)
{
	u32 offset;
	u32 status;
	void __iomem *base_addr;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	base_addr = base_reg + channel * FIFO_DMA_CHN_REG_SIZE;
	offset = (u32)DMA_CH_STATUS;
	status = vio_hw_get_reg(base_reg, &fifo_dma_ch_regs[offset]);
	vio_hw_set_reg(base_reg, &fifo_dma_ch_regs[offset], 0);

	return status;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config emb_size register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] width: width of emb data
 * @param[in] height: height of emb data
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_emb_size(void __iomem *base_reg, u8 channel, u32 width, u32 height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_IMG_SIZE], &cim_emb_fields[EMB_IMG_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_IMG_SIZE], &cim_emb_fields[EMB_IMG_HEIGHT], height);
}

void cim_set_emb_src(void __iomem *base_reg, u8 channel, u8 src)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL],
			&cim_ipi_fields[CIM_EMB_SRC], src);
}

void cim_set_emb_roi_en(void __iomem *base_reg, u8 channel, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[CIM_EMB_EN], enable);
}

void cim_set_emb_roi_start(void __iomem *base_reg, u8 channel, u32 start_x, u32 start_y)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_ROI_START], &cim_emb_fields[EMB_START_X], start_x);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_ROI_START], &cim_emb_fields[EMB_START_Y], start_y);
}

void cim_set_emb_werr_intr(void __iomem *base_reg, u8 channel, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_WERR_INT_EN], enable & 1u);
}

void cim_set_emb_herr_intr(void __iomem *base_reg, u8 channel, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_HERR_INT_EN], enable & 1u);
}

u32 cim_get_emb_size_err(void __iomem *base_reg, u8 channel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_reg(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_SIZE_ERR]);
}

u32 cim_get_emb_debug(void __iomem *base_reg, u8 channel)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return vio_hw_get_reg(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_DBG]);
}

void cim_emb_debug_clear(void __iomem *base_reg, u8 channel, u8 clear)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + EMB_OFFSET,
			&cim_emb_regs[EMB_DATA_CTRL], &cim_emb_fields[EMB_DBG_CLEAR], clear);
}

void rdma_frame_done_en(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	vio_hw_set_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN0],
			&cim_fields[RCH_FRAME_DONE_EN], enable);
	/* TODO use ipi_chn */
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config frame_done_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] ch: dma ch
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void dma_frame_done_en(void __iomem *base_reg, u8 ipi_chn, u8 wr_ch, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)WCH_FRAME_DONE_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN0],
			&cim_fields[field_offset]);

	if (enable)
		reg_value |= (u32)((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch));
	else
		reg_value &= ~(u32)(((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch)));

	vio_hw_set_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN0],
			&cim_fields[field_offset], reg_value);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config frame_drop_done_en register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] ch: dma ch
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_frame_drop_done_en(void __iomem *base_reg, u8 ipi_chn, u8 wr_ch, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)WCH_FRAME_DROP_DONE_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN0],
			&cim_fields[field_offset]);

	if (enable)
		reg_value |= (u32)((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch));
	else
		reg_value &= ~(u32)((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch));

	vio_hw_set_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN0],
			&cim_fields[field_offset], reg_value);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void dma_frame_drop_en(void __iomem *base_reg, u8 ipi_chn, u8 wr_ch, u8 enable)
{
	u32 field_offset;
	u32 reg_value;

	field_offset = (u32)WCH_HW_DROP_EN;

	reg_value = vio_hw_get_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN1],
			&cim_fields[field_offset]);

	if (enable)
		reg_value |= (u32)((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch));
	else
		reg_value &= ~(u32)((u32)1u << (u32)((u32)ipi_chn + (u32)CIM_IPI_MAX_NUM * (u32)wr_ch));

	vio_hw_set_field(base_reg, &cim_regs[FIFO_DMA_WCH_DONE_EN1],
			&cim_fields[field_offset], reg_value);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config fdma_intr_linenum register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] index: 0~7 linenum
 * @param[in] lines: Scale of one frame
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_set_intr_linenum(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u8 index, u32 lines)
{
	u32 offset;
	u32 field_offset;
	void __iomem* base_addr;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)GEN_INT_LINE_NUM01 + ((u32)index / REG_STEP);
	field_offset = (u32)GEN_INT_LINE_NUM0 - ((u32)index % REG_STEP);
	vio_hw_set_field(base_addr, &fifo_dma_ch_regs[offset],
			&fifo_dma_ch_fields[field_offset], lines);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config dma_intr_mask register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] cfg: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_set_intr_mask(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u8 cfg)
{
	u32 offset;
	u32 field_offset;
	void __iomem* base_addr;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)INT_EN;
	field_offset = (u32)SW_IMG_INT_EN;
	vio_hw_set_field(base_addr, &fifo_dma_ch_regs[offset],
			&fifo_dma_ch_fields[field_offset], cfg);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config dma_base_addr register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] addr: buffer address
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_set_base_addr(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u32 addr)
{
	void __iomem* base_addr;
	u32 offset;
	u32 field_offset;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)BASE_ADDR;
	field_offset = (u32)SW_BASE_ADDR;
	vio_hw_set_field(base_addr, &fifo_dma_ch_regs[offset],
			&fifo_dma_ch_fields[field_offset], addr >> 2);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config dma burst length register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] cfg: burst length value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
void dma_set_max_blen(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u8 cfg)
{
	void __iomem* base_addr;
	u32 offset;
	u32 field_offset;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)BASE_ADDR;
	field_offset = (u32)SW_MAX_BLEN;
	vio_hw_set_field(base_addr, &fifo_dma_ch_regs[offset],
			&fifo_dma_ch_fields[field_offset], cfg);
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config dma stride_len register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] len: stride_len value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_set_stride_len(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn, u32 len)
{
	void __iomem* base_addr;
	u32 offset;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)STRIDE_LEN;
	vio_hw_set_reg(base_addr, &fifo_dma_ch_regs[offset], len);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Config dma width and height register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[in] channel: ipi channel
 * @param[in] width: width
 * @param[in] height: height
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void dma_set_res_size(void __iomem *base_reg, u8 ipi_chn, u8 wr_chn,
			u32 width, u32 height)
{
	void __iomem* base_addr;
	u32 offset;

	base_addr = chn_to_dma_ch_base(base_reg, ipi_chn, wr_chn);

	offset = (u32)IMG_WIDTH;
	vio_hw_set_reg(base_addr, &fifo_dma_ch_regs[offset], width);

	offset = (u32)IMG_HEIGHT;
	vio_hw_set_reg(base_addr, &fifo_dma_ch_regs[offset], height);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief dump cim register interface
 * @retval None
 * @param[in] base_addr: cim base address
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void cim_hw_dump(void __iomem *base_reg)
{
	u8 ipi_chn;
	u8 dma, chn;
	void __iomem *base_addr;

	vio_info("---------------CIM REG-------------\n");
	vio_hw_dump_regs(base_reg, cim_regs, (u32)NUM_OF_CIM_REG);

	for (dma = 0; dma < FIFO_DMA_NUM; dma ++) {
		vio_info("---------------CIM FIFO DMA%d REG-------------\n", dma);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		base_addr = base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE;
		vio_hw_dump_regs(base_addr, fifo_dma_cmn_regs, (u32)NUM_OF_FIFO_DMA_CMN_REG);

		for (chn = 0; chn < FIFO_W_CHN_MAX; chn++) {
			vio_info("---------------CIM FIFO DMA%d wchn%d REG-------------\n", dma, chn);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_dump_regs(base_addr + FIFO_DMA_WCHN0_OFFSET + chn * FIFO_DMA_CHN_REG_SIZE,
					fifo_dma_ch_regs, (u32)NUM_OF_FIFO_DMA_CH_REG);
		}

		for (chn = 0; chn < FIFO_R_CHN_MAX; chn++) {
			vio_info("---------------CIM FIFO DMA%d rchn%d REG-------------\n", dma, chn);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_dump_regs(base_addr + FIFO_DMA_RCHN0_OFFSET + chn * FIFO_DMA_CHN_REG_SIZE,
					fifo_dma_ch_regs, (u32)NUM_OF_FIFO_DMA_CH_REG);
		}
	}

	for (ipi_chn = 0; ipi_chn < CIM_IPI_MAX_NUM; ipi_chn++) {
		vio_info("---------------CIM IPI%d REG-------------\n", ipi_chn);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE;
		vio_hw_dump_regs(base_addr, cim_ipi_regs, (u32)NUM_OF_CIM_IPI_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + DPC_OFFSET, dpc_regs, (u32)NUM_OF_DPC_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + RGBIR_OFFSET, rgbir_regs, (u32)NUM_OF_RGBIR_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + RAWS_OFFSET, raws_regs, (u32)NUM_OF_RAWS_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + ISP_ROI_OFFSET, cim_isp_roi_regs, (u32)NUM_OF_CIM_ISP_ROI_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + ROI_OFFSET, cim_roi_regs, (u32)NUM_OF_CIM_ROI_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + EMB_OFFSET, cim_emb_regs, (u32)NUM_OF_CIM_EMB_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + DEC_OFFSET, dec_regs, (u32)NUM_OF_DEC_REG);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_dump_regs(base_addr + CPD_OFFSET, cpd_regs, (u32)NUM_OF_CPD_REG);
	}
}

void cim_isp_set_cpd_shift_bit(void __iomem *base_reg, u8 ipi_chn, u8 shift_bit)
{
	void __iomem *base_addr;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + CPD_OFFSET;
	vio_hw_set_reg(base_addr, &cpd_regs[CPD_SHIFT_BIT], shift_bit);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update cpd parameters
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] *rgbir_param: parameter information
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_isp_set_cpd_param(void __iomem *base_reg, u8 ipi_chn, cim_isp_cpd_param_t *cpd_param)
{
	u8 i;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + CPD_OFFSET;

	vio_hw_set_reg(base_addr, &cpd_regs[CPD_ON], cpd_param->cpd_on);
	vio_hw_set_reg(base_addr, &cpd_regs[CPD_VALID_IDX], cpd_param->cpd_valid_idx);
	vio_hw_set_reg(base_addr, &cpd_regs[CPD_CLIP_L], cpd_param->cpd_clip_l);
	vio_hw_set_reg(base_addr, &cpd_regs[CPD_CLIP_H], cpd_param->cpd_clip_h);

	for (i = 0; i < NUM_OF_LUT_IN; i++) {
		vio_hw_set_reg(base_addr, &cpd_regs[(u8)CPD_LUT_IN_0 + i], cpd_param->cpd_lut_in[i]);
	}

	for (i = 0; i < NUM_OF_LUT_OUT; i++) {
		vio_hw_set_reg(base_addr, &cpd_regs[(u8)CPD_LUT_OUT_0 + i], cpd_param->cpd_lut_out[i]);
	}

	for (i = 0; i < NUM_OF_LUT_SLOPE; i++) {
		vio_hw_set_reg(base_addr, &cpd_regs[(u8)CPD_LUT_SLOPE_0 + i], cpd_param->cpd_lut_slope[i]);
	}
}

void cim_isp_set_dec_shift_bit(void __iomem *base_reg, u8 ipi_chn, u8 shift_bit)
{
	void __iomem *base_addr;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + DEC_OFFSET;
	vio_hw_set_reg(base_addr, &dec_regs[DEC_SHIFT_BIT], shift_bit);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update DEC parameters
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] *rgbir_param: parameter information
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_isp_set_dec_param(void __iomem *base_reg, u8 ipi_chn, cim_isp_dec_param_t *dec_param)
{
	u8 i;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + DEC_OFFSET;

	vio_hw_set_reg(base_addr, &dec_regs[DEC_ON], dec_param->dec_on);
	vio_hw_set_reg(base_addr, &dec_regs[DEC_VALID_IDX], dec_param->dec_valid_idx);
	vio_hw_set_reg(base_addr, &dec_regs[DEC_CLIP_L], dec_param->dec_clip_l);
	vio_hw_set_reg(base_addr, &dec_regs[DEC_CLIP_H], dec_param->dec_clip_h);

	for (i = 0; i < NUM_OF_LUT_IN; i++) {
		vio_hw_set_reg(base_addr, &dec_regs[(u8)DEC_LUT_IN_0 + i], dec_param->dec_lut_in[i]);
	}

	for (i = 0; i < NUM_OF_LUT_OUT; i++) {
		vio_hw_set_reg(base_addr, &dec_regs[(u8)DEC_LUT_OUT_0 + i], dec_param->dec_lut_out[i]);
	}

	for (i = 0; i < NUM_OF_LUT_SLOPE; i++) {
		vio_hw_set_reg(base_addr, &dec_regs[(u8)DEC_LUT_SLOPE_0 + i], dec_param->dec_lut_slope[i]);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update blc parameters
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] *rgbir_param: parameter information
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_isp_set_blc_param(void __iomem *base_reg, u8 ipi_chn, cim_isp_blc_param_t *blc_param)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RGBIR_OFFSET;

	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CLIP], &rgbir_fields[RGBIR_CLIP_VAL_DIFF_BLC],
			blc_param->clip_val_diff_blc);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_R_BLK_LVL], &rgbir_fields[RGBIR_R_CH_BLACK_LEVEL],
			blc_param->blc_r);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_GR_BLK_LVL], &rgbir_fields[RGBIR_GR_CH_BLACK_LEVEL],
			blc_param->blc_gr);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_GB_BLK_LVL], &rgbir_fields[RGBIR_GB_CH_BLACK_LEVEL],
			blc_param->blc_gb);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_B_BLK_LVL], &rgbir_fields[RGBIR_B_CH_BLACK_LEVEL],
			blc_param->blc_b);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_IR_BLK_LVL], &rgbir_fields[RGBIR_IR_CH_BLACK_LEVEL],
			blc_param->blc_ir);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_BLC_ON],
			blc_param->blc_on);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_BLC_ADD_BACK_ON],
			blc_param->blc_add_back_on);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update dpc parameters
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] *rgbir_param: parameter information
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_isp_set_dpc_param(void __iomem *base_reg, u8 ipi_chn, cim_isp_dpc_param_t *dpc_param)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + DPC_OFFSET;

	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_SETTING], dpc_param->cluster_num_max);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_HOT_PIXEL_THR], dpc_param->pred_hot_pixel_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_COLD_PIXEL_THR], dpc_param->pred_cold_pixel_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_G_L], dpc_param->pred_range_g_for_g_l);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_G_H], dpc_param->pred_range_g_for_g_h);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_IR_L], dpc_param->pred_range_g_for_ir_l);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_IR_H], dpc_param->pred_range_g_for_ir_h);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_RB_L], dpc_param->pred_range_g_for_rb_l);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_RANGE_G_FOR_RB_H], dpc_param->pred_range_g_for_rb_h);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_RB_HIGH_THR], dpc_param->pred_diff_rb_high_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_RB_LOW_THR], dpc_param->pred_diff_rb_low_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_COEF_RB], dpc_param->pred_diff_coef_rb);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_G_HIGH_THR], dpc_param->pred_diff_g_high_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_G_LOW_THR], dpc_param->pred_diff_g_low_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_COEF_G], dpc_param->pred_diff_coef_g);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_IR_HIGH_THR], dpc_param->pred_diff_ir_high_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_IR_LOW_THR], dpc_param->pred_diff_ir_low_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_COEF_IR], dpc_param->pred_diff_coef_ir);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_G_RANGE_LEN], dpc_param->pred_g_range_len);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_G_AVG_MAX], dpc_param->pred_g_avg_max);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_INTERP_DIFF_THRES_G], dpc_param->pred_interp_diff_thres_g);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_INTERP_DIFF_THRES_RB], dpc_param->pred_interp_diff_thres_rb);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_RB_THRES], dpc_param->pred_diff_rb_thres);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_PRED_DIFF_SIDE_THRES], dpc_param->pred_diff_side_thres);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_DIRECTION_DIFF_THR], dpc_param->pred_direction_diff_thr);
	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_ALPHA_BLENDING_MANUAL_VALUE], dpc_param->alpha_blending_manual_value);

	vio_hw_set_reg(base_addr,
			&dpc_regs[DPC_ON], dpc_param->dpc_on);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update rgbir parameters
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] *rgbir_param: parameter information
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void cim_isp_set_rgbir_param(void __iomem *base_reg, u8 ipi_chn, cim_isp_rgbir_param_t *rgbir_param)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RGBIR_OFFSET;

	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_GRAD_G_THRES], rgbir_param->green_grad_thre);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_MAX_VAL], rgbir_param->max_value);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_IR_MODE_CFG], rgbir_param->ir_mode_blending_weight);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_BLENDING_RATE], rgbir_param->blending_rgb_rate);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_RATE_CFG0], &rgbir_fields[RGBIR_IRREMOVE_GLOBAL_RATE],
			rgbir_param->irremove_global_rate);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_RATE_CFG0], &rgbir_fields[RGBIR_IRREMOVE_R_RATE_L],
			rgbir_param->irremove_r_rate_l);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_RATE_CFG1], &rgbir_fields[RGBIR_IRREMOVE_G_RATE_L],
			rgbir_param->irremove_g_rate_l);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_RATE_CFG1], &rgbir_fields[RGBIR_IRREMOVE_B_RATE_L],
			rgbir_param->irremove_b_rate_l);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_BLENDING_THRES_CFG0], rgbir_param->blending_thres_l);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_BLENDING_THRES_CFG1], rgbir_param->blending_thres_h);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_BLENDING_RECP_L], (u32)rgbir_param->thres_gap_reciprocal);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_BLENDING_RECP_H], (u32)(rgbir_param->thres_gap_reciprocal >> 32u));
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_SCALE_RATE], &rgbir_fields[RGBIR_SCALE_RATE_MIN],
			rgbir_param->scale_rate_min);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_SCALE_RATE], &rgbir_fields[RGBIR_SCALE_RATE_MAX],
			rgbir_param->scale_rate_max);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG0], (u32)rgbir_param->coef_r);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG3], &rgbir_fields[RGBIR_COEF_R_H],
			(u32)(rgbir_param->coef_r >> 32u));
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG1], (u32)rgbir_param->coef_g);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG3], &rgbir_fields[RGBIR_COEF_G_H],
			(u32)(rgbir_param->coef_g >> 32u));
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG2], (u32)rgbir_param->coef_b);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_COEF_CFG3], &rgbir_fields[RGBIR_COEF_B_H],
			(u32)(rgbir_param->coef_b >> 32u));
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_HL_MAX_CFG0], rgbir_param->irremove_highlight_r_max);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_HL_MAX_CFG1], rgbir_param->irremove_highlight_g_max);
	vio_hw_set_reg(base_addr,
			&rgbir_regs[RGBIR_IRREMOVE_HL_MAX_CFG2], rgbir_param->irremove_highlight_b_max);

	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_SWITCH_MODE],
			rgbir_param->switch_mode);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_RGB_MODE_IRREMOVE_ON],
			rgbir_param->rgb_mode_irremove_on);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_REMOSAIC_ON],
			rgbir_param->rgbir_remosaic_on);
	vio_hw_set_field(base_addr,
			&rgbir_regs[RGBIR_CTRL], &rgbir_fields[RGBIR_BLENDING_RGB_CAL_MODE],
			rgbir_param->blending_rgb_cal_mode);
}

void cim_set_rgbir_pattern(void __iomem *base_reg, u8 ipi_chn, u8 pattern)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_DATA_CTRL],
			&cim_ipi_fields[IPI_RGBIR_PAT_MODE], pattern);
}

void cim_disable_all_isp_param(void __iomem *base_reg, u8 ipi_chn)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + DPC_OFFSET,
			&dpc_regs[0], 0u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RGBIR_OFFSET,
			&rgbir_regs[0], 0u);
	cim_isp_set_dec_shift_bit(base_reg, ipi_chn, 0u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + DEC_OFFSET,
			&dec_regs[0], 0u);
	cim_isp_set_cpd_shift_bit(base_reg, ipi_chn, 0u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + CPD_OFFSET,
			&cpd_regs[0], 0u);
}

void cim_set_raws_en(void __iomem *base_reg, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RAWS_OFFSET,
			&raws_regs[RAWS_CTRL], enable);
}

void cim_set_raws_size(void __iomem *base_reg, u8 ipi_chn, u32 width, u32 height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RAWS_OFFSET,
			&raws_regs[RAWS_SIZE], &raws_fields[SRC_IMG_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RAWS_OFFSET,
			&raws_regs[RAWS_SIZE], &raws_fields[SRC_IMG_HEIGHT], height);
}

void cim_set_raws_weight(void __iomem *base_reg, u8 ipi_chn, u32 g0, u32 g1, u32 g2, u32 g3)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	void __iomem *base_addr = base_reg + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + RAWS_OFFSET;

	vio_hw_set_field(base_addr, &raws_regs[RAWS_WEIGHT01], &raws_fields[WEIGHT_G0], g0);
	vio_hw_set_field(base_addr, &raws_regs[RAWS_WEIGHT01], &raws_fields[WEIGHT_G1], g1);
	vio_hw_set_field(base_addr, &raws_regs[RAWS_WEIGHT23], &raws_fields[WEIGHT_G2], g2);
	vio_hw_set_field(base_addr, &raws_regs[RAWS_WEIGHT23], &raws_fields[WEIGHT_G3], g3);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: enbale roi function
 * @retval None
 * @param[in] base_reg: cim base addres
 * @param[in] roi_en: enbale roi or disable
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_roi_en(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + ROI_OFFSET,
			&cim_roi_regs[CIM_ROI_ON], enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: set roi param
 * @retval None
 * @param[in] base_reg: cim base address
 * @param[in] channel: Indicate which ipi_rx
 * @param[in] start_x: Starting point X coordinate
 * @param[in] start_y: Starting point Y coordinate
 * @param[in] width: Width of output
 * @param[in] height: High output
 * @param[out] bytesPerLine
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_roi_size(void __iomem *base_reg, u8 channel, u32 width, u32 height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ROI_OFFSET,
			&cim_roi_regs[CIM_ROI_OUTPUT_SIZE], &cim_roi_fields[CIM_ROI_OUTPUT_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ROI_OFFSET,
			&cim_roi_regs[CIM_ROI_OUTPUT_SIZE], &cim_roi_fields[CIM_ROI_OUTPUT_HEIGHT], height);
}

void cim_set_roi_start(void __iomem *base_reg, u8 channel, u32 start_x, u32 start_y)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ROI_OFFSET,
			&cim_roi_regs[CIM_ROI_START], &cim_roi_fields[CIM_ROI_START_X], start_x);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ROI_OFFSET,
			&cim_roi_regs[CIM_ROI_START], &cim_roi_fields[CIM_ROI_START_Y], start_y);
}

void cim_set_isp_roi_en(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE + ISP_ROI_OFFSET,
			&cim_roi_regs[CIM_ISP_ROI_ON], enable);
}

void cim_set_isp_roi_size(void __iomem *base_reg, u8 channel, u32 width, u32 height)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ISP_ROI_OFFSET,
			&cim_roi_regs[CIM_ISP_ROI_OUTPUT_SIZE],
			&cim_roi_fields[CIM_ISP_ROI_OUTPUT_WIDTH], width);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ISP_ROI_OFFSET,
			&cim_roi_regs[CIM_ISP_ROI_OUTPUT_SIZE],
			&cim_roi_fields[CIM_ISP_ROI_OUTPUT_HEIGHT], height);
}

void cim_set_isp_roi_start(void __iomem *base_reg, u8 channel, u32 start_x, u32 start_y)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ISP_ROI_OFFSET,
			&cim_roi_regs[CIM_ISP_ROI_START],
			&cim_roi_fields[CIM_ISP_ROI_START_X], start_x);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_reg + IPI0_REG_OFFSET + channel * IPI_REG_SIZE + ISP_ROI_OFFSET,
			&cim_roi_regs[CIM_ISP_ROI_START],
			&cim_roi_fields[CIM_ISP_ROI_START_Y], start_y);
}


void cim_set_online_isp(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	vio_hw_set_field(base_addr, &cim_regs[CIM_ISP_OUT_CH_EN],
			&cim_fields[(u8)ISP_CH0_EN - ipi_chn], enable);
}

void cim_enable_online_isp(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL],
			&cim_ipi_fields[CIM_ISP_EN], enable);
}

void cim_set_online_pym(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	vio_hw_set_field(base_addr, &cim_regs[CIM_ISP_OUT_CH_EN],
			&cim_fields[PYM_CH_EN], enable);

	vio_hw_set_field(base_addr, &cim_regs[CIM_CTRL],
			&cim_fields[PYM_SEL], ipi_chn);
}

void cim_enable_online_pym(void __iomem *base_addr, u8 ipi_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL],
			&cim_ipi_fields[CIM_PYM_EN], enable);
}

void cim_set_data_src(void __iomem *base_addr, u8 ipi_chn, u8 src)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[ENABLE_CTRL],
			&cim_ipi_fields[CIM_SRC], src);
}

void cim_set_dma_en(void __iomem *base_addr, u8 ipi_chn, u8 wr_chn, u8 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
		&cim_ipi_regs[ENABLE_CTRL],
		&cim_ipi_fields[(u8)CIM_ISP_DMA_EN - wr_chn], enable);
}

void cim_clear_int_block(void __iomem *base_addr)
{
	vio_hw_set_field(base_addr, &cim_regs[CIM_CTRL],
			&cim_fields[CIM_MSG_INT_BLK_FS], 0);
	vio_hw_set_field(base_addr, &cim_regs[CIM_CTRL],
			&cim_fields[CIM_MSG_INT_BLK_DONE], 0);
	vio_hw_set_field(base_addr, &cim_regs[CIM_CTRL],
			&cim_fields[CIM_MSG_INT_BLK_IPI_DROP], 0);
}

void cim_overflow_inject(void __iomem *base_addr, u8 ipi_chn)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[CIM_IPI_PASSWORD], CIM_IPI_STL_PASSWD);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FUSA_CTRL],
			&cim_ipi_fields[IPI_OVERFLOW_INJECT_EN], 1u);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(base_addr + IPI0_REG_OFFSET + ipi_chn * IPI_REG_SIZE,
			&cim_ipi_regs[IPI_FUSA_CTRL],
			&cim_ipi_fields[IPI_OVERFLOW_INJECT_EN], 0u);
}

