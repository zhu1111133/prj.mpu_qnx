/**
 * @file: hobot_cim_stl.c
 * @
 * @NO{S10E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#define pr_fmt(fmt)    "[CIM stl]:" fmt

#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/module.h>
#include <linux/init.h>
#else
#include "hobot_diag.h"
#endif

#include "hobot_cim_stl.h"
#include "hobot_dev_cim.h"

/**
 * Purpose: cim stl register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_stl.c
 * Attention: NA
 */
static const struct vio_reg_def cim_stl_regs[CIM_STL_REG_NUM] = {
	{"FUSA_PASSWORD",		0x00,	FUSA_RW},
	{"FUSA_CTRL",			0x04,	FUSA_RW},
	{"MISSION_INT_MASK_0",		0x08,	FUSA_RW},
	{"MISSION_INT_SET_0",		0x0c,	FUSA_WO},
	{"MISSION_INT_STATUS_0",	0x10,	FUSA_W1C},
	{"MISSION_INT_MASK_1",		0x14,	FUSA_RW},
	{"MISSION_INT_SET_1",		0x18,	FUSA_WO},
	{"MISSION_INT_STATUS_1",	0x1c,	FUSA_W1C},
	{"MISSION_INT_MASK_2",		0x20,	FUSA_RW},
	{"MISSION_INT_SET_2",		0x24,	FUSA_WO},
	{"MISSION_INT_STATUS_2",	0x28,	FUSA_W1C},

	// FIFO DMA
	{"FIFO_MISSION_INT_MASK_0",		0x10,	FUSA_RW},
	{"FIFO_MISSION_INT_SET_0",		0x20,	FUSA_WO},
	{"FIFO_MISSION_INT_STATUS_0",	0x30,	FUSA_W1C},

	{"FIFO_MISSION_INT_MASK_1",		0x40,	FUSA_RW},
	{"FIFO_MISSION_INT_SET_1",		0x50,	FUSA_WO},
	{"FIFO_MISSION_INT_STATUS_1",	0x60,	FUSA_W1C},

	{"FIFO_MISSION_INT_MASK_2",		0x70,	FUSA_RW},
	{"FIFO_MISSION_INT_SET_2",		0x80,	FUSA_WO},
	{"FIFO_MISSION_INT_STATUS_2",	0x90,	FUSA_W1C},
};

/**
 * Purpose: cim stl register attribute fields
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_stl.c
 * Attention: NA
 */
static const struct vio_field_def cim_stl_fields[NUM_OF_CIM_FUSA_CTRL] = {
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_YUV_INJECT_EN,			22, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)TIMESTAMP_ERR_INJECT_EN,		21, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_SEL_MUX_ERR_INJECT_EN,		20, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_PARITY_ERR_INJECT_EN,	19, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_CTRL_WR_ERR_INJECT_EN,	18, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_CTRL_RD_ERR_INJECT_EN,	17, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA1_READ_ERR_INJECT_EN,	16, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA1_WRITE_ERR_INJECT_EN,	15, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA0_READ_ERR_INJECT_EN,	14, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA0_WRITE_ERR_INJECT_EN,	13, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)RAWS_MEM_CRC_FAULT_INJECTION_EN,	13, 1, 0}, // for raws mem crc
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_INVERT,			12, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_FAULT_INJECTION,		8, 4, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)MEM_CRC_FAULT_INJECTION_EN,	4, 1, 0},  // for dpc/rgbir mem crc
	{(u32)CIM_FUSA_CTRL,	(u32)LOCKSTEP_FAULT_INJECTION,		2, 2, 0},  // for other reg
	{(u32)CIM_FUSA_CTRL,	(u32)FAULT_INJECTION_EN,		1, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_DECODER_ENABLE,		0, 1, 0},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct cim_fusa_reg_map cpe_inject_map[] = {
	// CIM_MISSION_INT
	{CIM_MISSION_INT, 0, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 5, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 5, 3, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 8, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 8, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 9, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 19, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 10, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 2, 15, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 73, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 19, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 74, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 2, 15, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 137, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 19, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 138, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 2, 15, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 201, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 19, 1, (u16)EventId_DataErr},
	{CIM_MISSION_INT, 202, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 2, 15, (u16)EventId_DataErr},

	// CIM_IPI_MISSION_INT
	{CIM_IPI_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 21, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 21, 4, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 85, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 21, 4, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 149, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 21, 4, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_MISSION_INT, 213, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 21, 4, (u16)EventId_DataErr},

	//ISP_ROI_MISSION_INT
	{ISP_ROI_MISSION_INT, 0, IPI0_DROP, ISP_ROI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ISP_ROI_MISSION_INT, 64, IPI1_DROP, ISP_ROI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ISP_ROI_MISSION_INT, 128, IPI2_DROP, ISP_ROI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ISP_ROI_MISSION_INT, 192, IPI3_DROP, ISP_ROI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//ROI_MISSION_INT
	{ROI_MISSION_INT, 0, IPI0_DROP, ROI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ROI_MISSION_INT, 64, IPI1_DROP, ROI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ROI_MISSION_INT, 128, IPI2_DROP, ROI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{ROI_MISSION_INT, 192, IPI3_DROP, ROI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//EMB_MISSION_INT
	{EMB_MISSION_INT, 0, IPI0_DROP, EMB_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{EMB_MISSION_INT, 64, IPI1_DROP, EMB_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{EMB_MISSION_INT, 128, IPI2_DROP, EMB_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{EMB_MISSION_INT, 192, IPI3_DROP, EMB_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//DEC_MISSION_INT
	{DEC_MISSION_INT, 0, IPI0_DROP, DEC_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{DEC_MISSION_INT, 64, IPI1_DROP, DEC_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{DEC_MISSION_INT, 128, IPI2_DROP, DEC_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{DEC_MISSION_INT, 192, IPI3_DROP, DEC_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//DPC_MISSION_INT
	{DPC_MISSION_INT, 128, IPI2_DROP, DPC_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{DPC_MISSION_INT, 192, IPI3_DROP, DPC_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//RGBIR_MISSION_INT
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{RGBIR_MISSION_INT, 0, IPI0_DROP, RGBIR_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
#endif
	{RGBIR_MISSION_INT, 128, IPI2_DROP, RGBIR_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{RGBIR_MISSION_INT, 192, IPI3_DROP, RGBIR_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//RAWS_MISSION_INT
	{RAWS_MISSION_INT, 0, IPI0_DROP, RAWS_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{RAWS_MISSION_INT, 64, IPI1_DROP, RAWS_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{RAWS_MISSION_INT, 128, IPI2_DROP, RAWS_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{RAWS_MISSION_INT, 192, IPI3_DROP, RAWS_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//CPD_MISSION_INT
	{CPD_MISSION_INT, 0, IPI0_DROP, CPD_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{CPD_MISSION_INT, 64, IPI1_DROP, CPD_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{CPD_MISSION_INT, 128, IPI2_DROP, CPD_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},
	{CPD_MISSION_INT, 192, IPI3_DROP, CPD_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 0, 1, (u16)EventId_ParityErr},

	//CPD_DCLS_MISSION_INT
	{CPD_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 11, 1, (u16)EventId_LockstepErr},
	{CPD_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 11, 1, (u16)EventId_LockstepErr},
	{CPD_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 11, 1, (u16)EventId_LockstepErr},
	{CPD_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 11, 1, (u16)EventId_LockstepErr},

	//DEC_DCLS_MISSION_INT
	{DEC_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 7, 1, (u16)EventId_LockstepErr},
	{DEC_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 7, 1, (u16)EventId_LockstepErr},
	{DEC_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 7, 1, (u16)EventId_LockstepErr},
	{DEC_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 7, 1, (u16)EventId_LockstepErr},

	//RAWS_DCLS_MISSION_INT
	{RAWS_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 10, 1, (u16)EventId_LockstepErr},
	{RAWS_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 10, 1, (u16)EventId_LockstepErr},
	{RAWS_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 10, 1, (u16)EventId_LockstepErr},
	{RAWS_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 10, 1, (u16)EventId_LockstepErr},

	//RGBIR_DCLS_MISSION_INT
	{RGBIR_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 9, 1, (u16)EventId_LockstepErr},
	{RGBIR_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 9, 1, (u16)EventId_LockstepErr},

	//DPC_DCLS_MISSION_INT
	{DPC_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 8, 1, (u16)EventId_LockstepErr},
	{DPC_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 8, 1, (u16)EventId_LockstepErr},

	//EMB_DCLS_MISSION_INT
	{EMB_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 14, 1, (u16)EventId_LockstepErr},
	{EMB_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 14, 1, (u16)EventId_LockstepErr},
	{EMB_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 14, 1, (u16)EventId_LockstepErr},
	{EMB_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 14, 1, (u16)EventId_LockstepErr},

	//ISP_ROI_DCLS_MISSION_INT
	{ISP_ROI_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 13, 1, (u16)EventId_LockstepErr},
	{ISP_ROI_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 13, 1, (u16)EventId_LockstepErr},
	{ISP_ROI_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 13, 1, (u16)EventId_LockstepErr},
	{ISP_ROI_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 13, 1, (u16)EventId_LockstepErr},

	//ROI_DCLS_MISSION_INT
	{ROI_DCLS_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 12, 1, (u16)EventId_LockstepErr},
	{ROI_DCLS_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 12, 1, (u16)EventId_LockstepErr},
	{ROI_DCLS_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 12, 1, (u16)EventId_LockstepErr},
	{ROI_DCLS_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 12, 1, (u16)EventId_LockstepErr},

	//RAWS_MEM_CRC_MISSION_INT
	{RAWS_MEM_CRC_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 18, 1, (u16)EventId_DataErr},
	{RAWS_MEM_CRC_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 18, 1, (u16)EventId_DataErr},
	{RAWS_MEM_CRC_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 18, 1, (u16)EventId_DataErr},
	{RAWS_MEM_CRC_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 18, 1, (u16)EventId_DataErr},

	//RGBIR_MEM_CRC_MISSION_INT
	{RGBIR_MEM_CRC_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 17, 1, (u16)EventId_DataErr},
	{RGBIR_MEM_CRC_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 17, 1, (u16)EventId_DataErr},

	//IPI_MEM_CRC_MISSION_INT
	{IPI_MEM_CRC_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 15, 1, (u16)EventId_DataErr},
	{IPI_MEM_CRC_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 15, 1, (u16)EventId_DataErr},
	{IPI_MEM_CRC_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 15, 1, (u16)EventId_DataErr},
	{IPI_MEM_CRC_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 15, 1, (u16)EventId_DataErr},

	//DPC_MEM_CRC_MISSION_INT
	{DPC_MEM_CRC_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 16, 1, (u16)EventId_DataErr},
	{DPC_MEM_CRC_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 16, 1, (u16)EventId_DataErr},

	//CIM_TIMESTAMP_PARITY_MISSION_INT
	{CIM_TIMESTAMP_PARITY_MISSION_INT, 0, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 9, 1, (u16)EventId_ParityErr},

	//CIM_IPI_DATA_STUCK_MISSION_INT
	{CIM_IPI_DATA_STUCK_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 3, 3, (u16)EventId_TimeoutErr},
	{CIM_IPI_DATA_STUCK_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 3, 3, (u16)EventId_TimeoutErr},
	{CIM_IPI_DATA_STUCK_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 3, 3, (u16)EventId_TimeoutErr},
	{CIM_IPI_DATA_STUCK_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 3, 3, (u16)EventId_TimeoutErr},

	//CIM_IPI_REGPARITY_MISSION_INT
	{CIM_IPI_REGPARITY_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_ParityErr},
	{CIM_IPI_REGPARITY_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_ParityErr},
	{CIM_IPI_REGPARITY_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_ParityErr},
	{CIM_IPI_REGPARITY_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_ParityErr},

	//CIM_IPI_INPUT_PARITY_MISSION_INT
	{CIM_IPI_INPUT_PARITY_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_ParityErr},
	{CIM_IPI_INPUT_PARITY_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_ParityErr},
	{CIM_IPI_INPUT_PARITY_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_ParityErr},
	{CIM_IPI_INPUT_PARITY_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_ParityErr},

	//CIM_IPI_HERR_MISSION_INT
	{CIM_IPI_HERR_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 1, IPI0_DROP, EMB_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 65, IPI1_DROP, EMB_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 129, IPI2_DROP, EMB_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_IPI_HERR_MISSION_INT, 193, IPI3_DROP, EMB_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 1, (u16)EventId_DataErr},

	// CIM_IPI_WERR_MISSION_INT
	{CIM_IPI_WERR_MISSION_INT, 0, IPI0_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 1, IPI0_DROP, EMB_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 64, IPI1_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 65, IPI1_DROP, EMB_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 128, IPI2_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 129, IPI2_DROP, EMB_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 192, IPI3_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_1, (u32)CIM_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_IPI_WERR_MISSION_INT, 193, IPI3_DROP, EMB_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 2, 1, (u16)EventId_DataErr},

	//CIM_FIFO_DMA_0_MISSION_INT
	{CIM_FIFO_DMA_0_MISSION_INT, 0, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_0, (u32)FIFO_MISSION_INT_STATUS_0, 0, 5, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 5, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 1, 2, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 32, IPI0_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 33, IPI1_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 34, IPI2_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 2, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 35, IPI3_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 3, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 36, IPI0_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 4, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 37, IPI1_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 5, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 38, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 6, 26, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_0_MISSION_INT, 64, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI0_INDEX,
			(u32)FIFO_MISSION_INT_SET_2, (u32)FIFO_MISSION_INT_STATUS_2, 0, 32, (u16)EventId_DataErr},

	//CIM_FIFO_DMA_1_MISSION_INT
	{CIM_FIFO_DMA_1_MISSION_INT, 0, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_0, (u32)FIFO_MISSION_INT_STATUS_0, 0, 5, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 5, ALL_IPIS_DROP, CIM_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 3, 2, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 32, IPI2_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 0, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 33, IPI3_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 1, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 34, IPI0_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 2, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 35, IPI1_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 3, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 36, IPI2_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 4, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 37, IPI3_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 5, 1, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 38, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_1, (u32)FIFO_MISSION_INT_STATUS_1, 6, 26, (u16)EventId_DataErr},
	{CIM_FIFO_DMA_1_MISSION_INT, 64, ALL_IPIS_DROP, FIFO_DMA_DOMAIN, IPI1_INDEX,
			(u32)FIFO_MISSION_INT_SET_2, (u32)FIFO_MISSION_INT_STATUS_2, 0, 32, (u16)EventId_DataErr},

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//YUV422TO420_MEM_CRC_MISSION_INT
	{YUV422TO420_MEM_CRC_MISSION_INT, 0, ALL_IPIS_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 27, 1, (u16)EventId_DataErr},
	{YUV422TO420_MEM_CRC_MISSION_INT, 1, ALL_IPIS_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 27, 1, (u16)EventId_DataErr},
	{YUV422TO420_MEM_CRC_MISSION_INT, 2, ALL_IPIS_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 27, 1, (u16)EventId_DataErr},
	{YUV422TO420_MEM_CRC_MISSION_INT, 3, ALL_IPIS_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 27, 1, (u16)EventId_DataErr},

	// YUV422TO420_MISSION_INT
	{YUV422TO420_MISSION_INT, 0, ALL_IPIS_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 25, 2, (u16)EventId_DataErr},
	{YUV422TO420_MISSION_INT, 2, ALL_IPIS_DROP, IPI_DOMAIN, IPI0_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 28, 1, (u16)EventId_DataErr},

	{YUV422TO420_MISSION_INT, 3, ALL_IPIS_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 25, 2, (u16)EventId_DataErr},
	{YUV422TO420_MISSION_INT, 5, ALL_IPIS_DROP, IPI_DOMAIN, IPI1_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 28, 1, (u16)EventId_DataErr},

	{YUV422TO420_MISSION_INT, 6, ALL_IPIS_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 25, 2, (u16)EventId_DataErr},
	{YUV422TO420_MISSION_INT, 8, ALL_IPIS_DROP, IPI_DOMAIN, IPI2_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 28, 1, (u16)EventId_DataErr},

	{YUV422TO420_MISSION_INT, 9, ALL_IPIS_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 25, 2, (u16)EventId_DataErr},
	{YUV422TO420_MISSION_INT, 10, ALL_IPIS_DROP, IPI_DOMAIN, IPI3_INDEX,
			(u32)CIM_MISSION_INT_SET_0, (u32)CIM_MISSION_INT_STATUS_0, 28, 1, (u16)EventId_DataErr},
#endif
};

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl get module id by hw id
 * @retval module id;
 * @param[in] hw_id: hardware id;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 cim_stl_get_module_id(u32 hw_id)
{
	Hobot_ModuleId module_id;

	switch (vio_get_hw_id(hw_id)) {
	case CIM0_HW_ID:
		module_id = ModuleId_Cim0;
		break;
	case CIM1_HW_ID:
		module_id = ModuleId_Cim1;
		break;
	case CIM2_HW_ID:
		module_id = ModuleId_Cim2;
		break;
	case CIM3_HW_ID:
		module_id = ModuleId_Cim3;
		break;
	case CIM4_HW_ID:
		module_id = ModuleId_Cim4;
		break;
	case CIM5_HW_ID:
		module_id = ModuleId_Cim5;
		break;
	default:
		module_id = ModuleId_Cim0;
		vio_err("%s wrong hw_id %d\n", __func__, hw_id);
		break;
	}

	return (u16)module_id;
}

/**
 * @NO{S09E03C04}
 * @ASIL{B}
 * @brief GDC stl get error code id by hw id
 * @param[in] hw_id: hardware id;
 * @retval error code;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 cim_stl_cov_ecode(struct j6_cim_dev *cim, u16 err_code)
{
	u16 ecode;

	switch (cim->hw_id) {
	case CIM0_HW_ID:
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		ecode = err_code + CIM0_ERR_CODE_DIF;
		break;
	#endif
	case CIM1_HW_ID:
	case CIM2_HW_ID:
	case CIM3_HW_ID:
		ecode = err_code;
		break;
	case CIM4_HW_ID:
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		ecode = err_code + CIM4_ERR_CODE_DIF;
	#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
		ecode = err_code - CIM4_ERR_CODE_DIF;
		if (ecode == YUV422TO420_MEM_CRC_MISSION_INT) {
			ecode = YUV422TO420_MISSION_INT;
		} else if (ecode == YUV422TO420_MISSION_INT) {
			ecode = YUV422TO420_MEM_CRC_MISSION_INT;
		} else {
			/* Do Nothing */
		}
	#else
		ecode = err_code - CIM4_ERR_CODE_DIF;
	#endif
		break;
	case CIM5_HW_ID:
		ecode = err_code - CIM5_ERR_CODE_DIF;
		break;
	default:
		ecode = err_code;
		vio_err("%s wrong hw_id %d\n", __func__, cim->hw_id);
		break;
	}

	return ecode;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl get base fusa register offset
 * @retval base offset point
 * @param[in] cim: cim device struct
 * @param[in] domain_id: domain id
 * @param[in] index: index id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __iomem *cim_get_stl_base(struct j6_cim_dev *cim, u32 domain_id, u32 index)
{
	u32 offset = 0u;

	switch (domain_id) {
		case CIM_DOMAIN:
			offset = CIM_OFFSET + CIM_STL_OFFSET;
			break;
		case IPI_DOMAIN:
			offset = CIM_IPI_OFFSET + CIM_IPI_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case DPC_DOMAIN:
			offset = CIM_DPC_OFFSET + CIM_DPC_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case RGBIR_DOMAIN:
			offset = CIM_RGBIR_OFFSET + CIM_RGBIR_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case RAWS_DOMAIN:
			offset = CIM_RAWS_OFFSET + CIM_RAWS_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case ISP_ROI_DOMAIN:
			offset = CIM_ISP_ROI_OFFSET + CIM_ISP_ROI_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case ROI_DOMAIN:
			offset = CIM_ROI_OFFSET + CIM_ROI_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case EMB_DOMAIN:
			offset = CIM_EMB_OFFSET + CIM_EMB_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case DEC_DOMAIN:
			offset = CIM_DEC_OFFSET + CIM_DEC_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case CPD_DOMAIN:
			offset = CIM_CPD_OFFSET + CIM_CPD_STL_OFFSET + index * IPI_REG_SIZE;
			break;
		case FIFO_DMA_DOMAIN:
			offset = CIM_FIFO_DMA_OFFSET + CIM_FIFO_DMA_STL_OFFSET + index * FIFO_DMA_REG_SIZE;
			break;
		default:
			vio_err("%s wrong domain_id %d\n", __func__, domain_id);
			break;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return cim->base_reg + offset;
}

static void __iomem *cim_get_dma_ch_stl_base(struct j6_cim_dev *cim, u32 dma_num, u32 dma_ch)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return cim->base_reg + CIM_FIFO_DMA_OFFSET + FIFO_DMA_WCHN0_OFFSET + dma_num * FIFO_DMA_REG_SIZE +
			dma_ch * FIFO_DMA_CHN_REG_SIZE + CIM_FIFO_CH_STL_OFFSET;
}
/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl set drop flag
 * @param[in] cim: cim device struct
 * @param[in] value: drop flag
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_set_drop_flag(struct j6_cim_dev *cim, u32 value)
{
	cim->stl_drop_flag |= value;
	vio_info("%s: value 0x%x, stl_drop_flag = 0x%x\n", __func__, value, cim->stl_drop_flag);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl get module id by hw id
 * @param[in] hw_id: hardware id;
 * @param[out] **inject_map: point to injection mapping;
 * @retval injection mapping size;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 cim_stl_get_inject_map(u32 hw_id, const struct cim_fusa_reg_map **inject_map)
{
	u32 size;

	switch (hw_id) {
	case CIM0_HW_ID:
	case CIM1_HW_ID:
	case CIM2_HW_ID:
	case CIM3_HW_ID:
	case CIM4_HW_ID:
	case CIM5_HW_ID:
		*inject_map = cpe_inject_map;
		size = (u32)(sizeof(cpe_inject_map) / sizeof(struct cim_fusa_reg_map));
		break;
	default:
		*inject_map = cpe_inject_map;
		size = (u32)(sizeof(cpe_inject_map) / sizeof(struct cim_fusa_reg_map));
		vio_err("%s invalid hw_id %d\n", __func__, hw_id);
		break;
	}

	return size;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl hw fault injection function;
 * @param[in] *cim: point to struct j6_cim_dev instance;
 * @param[in] err_code: error code;
 * @param[in] source_id: source id;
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
static s32 cim_hw_injection(struct j6_cim_dev *cim, u16 err_code, u16 source_id)
{
	s32 ret = 0;
	u32 i;
	u32 size;
	u32 reg_bit;
	const struct cim_fusa_reg_map *inject_map;

	size = cim_stl_get_inject_map(cim->hw_id, &inject_map);
	for (i = 0; i < size; i++) {
		if (inject_map[i].err_code == err_code) {
			if (inject_map[i].map_id <= source_id &&
				(inject_map[i].map_id + inject_map[i].bit_width) > source_id)
				break;
		}
	}

	if (i < size) {
		reg_bit = source_id - inject_map[i].map_id + inject_map[i].bit_start;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim_get_stl_base(cim, inject_map[i].domain_id, inject_map[i].ipi_index),
			&cim_stl_regs[inject_map[i].reg_set], (u32)1u << reg_bit);
		vio_dbg("%s: i = %d, reg_bit %d\n", __func__, i, reg_bit);
	} else {
		ret = -EFAULT;
		vio_err("%s wrong err_code %d, source_id %d\n", __func__, err_code, source_id);
	}

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl hw fault injection function;
 * @param[in] *cim: point to struct j6_cim_dev instance;
 * @param[in] err_code: error code;
 * @param[in] payload: store private error information;
 * @retval event id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 cim_hw_stl_check(struct j6_cim_dev *cim, u16 err_code, u8 *payload)
{
	u16 event_id;
	u32 i, size;
	u32 status, tmp_status = 0;
	u32 match_bit = 0, map_index = 0;
	u32 field_mask;
	const struct cim_fusa_reg_map *inject_map;

	size = cim_stl_get_inject_map(cim->hw_id, &inject_map);
	for (i = 0; i < size; i++) {
		if (inject_map[i].err_code == err_code) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		if (cim->hw_id == CIM0_HW_ID && inject_map[i].ipi_index > IPI1_INDEX) {
			continue;
		}
#endif
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim_get_stl_base(cim, inject_map[i].domain_id, inject_map[i].ipi_index),
						&cim_stl_regs[inject_map[i].reg_status]);

			if (inject_map[i].bit_width >= REG_BIT_LENGTH)
				field_mask = REG_MASK;
			else
				field_mask = (((u32)1u << inject_map[i].bit_width) - 1u) << inject_map[i].bit_start;;
			status &= field_mask;

			if (status != 0u) {
				if (err_code == CIM_TIMESTAMP_PARITY_MISSION_INT) //W/A:SIGIP-5886
					osal_udelay(50);
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
				vio_hw_set_reg(cim_get_stl_base(cim, inject_map[i].domain_id, inject_map[i].ipi_index),
						&cim_stl_regs[inject_map[i].reg_status], status);
				event_id = inject_map[i].event_id;
				cim_stl_set_drop_flag(cim, inject_map[i].drop_flag);
				match_bit |= (u32)1u << map_index;
			}
			map_index++;
			tmp_status |= status;
		}
	}

	if (map_index == 0u) {
		event_id = (u16)EventId_IrqErr;
	} else {
		if (match_bit == 0u)
			event_id = (u16)EventId_IntMisinfoErr;
	}

	(void)memcpy(payload, (u8 *)&tmp_status, sizeof(tmp_status));
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	(void)memcpy(payload + sizeof(tmp_status), (u8 *)&match_bit, sizeof(match_bit));
	vio_info("%s: tmp_status = 0x%x, match_bit = 0x%x\n", __func__, tmp_status, match_bit);

	return event_id;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl password enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_passwd_enable(struct j6_cim_dev *cim, u32 enable)
{
	u8 i, j, domain_id;
	u32 passwd;

	if (enable == 1u)
		passwd = CIM_STL_PASSWD;
	else
		passwd = CIM_STL_DEF_PASSWD;

	vio_hw_set_reg(cim_get_stl_base(cim, CIM_DOMAIN, 0), &cim_stl_regs[CIM_PASSWORD], passwd);

	for (i = 0; i < FIFO_DMA_NUM; i++) {
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[CIM_PASSWORD], passwd);
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_reg(cim_get_dma_ch_stl_base(cim, i, j), &cim_stl_regs[CIM_PASSWORD], passwd);
	}

	for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
		for (domain_id = IPI_DOMAIN; domain_id <= CPD_DOMAIN; domain_id++)
			vio_hw_set_reg(cim_get_stl_base(cim, domain_id, i),
						&cim_stl_regs[CIM_PASSWORD], passwd);
	}
	vio_dbg("%s: cim%d done\n", __func__, cim->hw_id);

	return;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl irq mask enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_irq_enable(struct j6_cim_dev *cim, u32 enable)
{
	u32 mask, i, j;

	if (enable == 1u)
		mask = 0u;
	else
		mask = 0xffffffffu;

	if (cim->stl_selfcheck == 1u)
		vio_hw_set_reg(cim_get_stl_base(cim, CIM_DOMAIN, 0),
			&cim_stl_regs[CIM_MISSION_INT_MASK_0], mask | CIM_REG_MISSION_MASK | CIM_TIMESTAMP_PARITY_MASK);
	else
		vio_hw_set_reg(cim_get_stl_base(cim, CIM_DOMAIN, 0),
			&cim_stl_regs[CIM_MISSION_INT_MASK_0], mask | CIM_REG_MISSION_MASK);
	for (i = 0; i < FIFO_DMA_NUM; i++) {
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_MASK_0], mask);
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_MASK_1], mask);
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_MASK_2], mask);
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_reg(cim_get_dma_ch_stl_base(cim, i, j), &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	}
	vio_dbg("%s: done hw_id %d\n", __func__, cim->hw_id);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq mask enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_irq_enable(struct j6_cim_dev *cim, u32 ipi_index, u32 enable)
{
	u32 i;
	u32 mask;

	if (enable == 1u)
		mask = 0u;
	else
		mask = 0xffffffffu;

	vio_hw_set_reg(cim_get_stl_base(cim, IPI_DOMAIN, ipi_index),
			&cim_stl_regs[CIM_MISSION_INT_MASK_1], mask);
	for (i = IPI_DOMAIN; i <= CPD_DOMAIN; i++)
		vio_hw_set_reg(cim_get_stl_base(cim, i, ipi_index),
				&cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);

	vio_dbg("%s: cim%d ipi%d done\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq clear function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_irq_clear(struct j6_cim_dev *cim)
{
	u32 i;
	u32 status = 0xffffffff;

	vio_hw_set_reg(cim_get_stl_base(cim, CIM_DOMAIN, 0), &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	for (i = 0; i < FIFO_DMA_NUM; i++) {
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_STATUS_0], status);
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_STATUS_1], status);
		vio_hw_set_reg(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[FIFO_MISSION_INT_STATUS_2], status);
	}

	vio_dbg("%s: cim%d done\n", __func__, cim->hw_id);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq clear function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_irq_clear(struct j6_cim_dev *cim, u32 ipi_index)
{
	u32 i;
	u32 status = 0xffffffff;

	vio_hw_set_reg(cim_get_stl_base(cim, IPI_DOMAIN, ipi_index),
			&cim_stl_regs[CIM_MISSION_INT_STATUS_1], status);

	for (i = IPI_DOMAIN; i <= CPD_DOMAIN; i++)
		vio_hw_set_reg(cim_get_stl_base(cim, i, ipi_index),
				&cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);

	vio_dbg("%s: cim%d ipi%d done\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl parity decoder enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_parity_decoder_enable(struct j6_cim_dev *cim, u32 enable)
{
	u32 i, j;

	vio_hw_set_field(cim_get_stl_base(cim, CIM_DOMAIN, 0), &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	for (i = 0; i < FIFO_DMA_NUM; i++) {
		vio_hw_set_field(cim_get_stl_base(cim, FIFO_DMA_DOMAIN, i), &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_field(cim_get_dma_ch_stl_base(cim, i, j),
				&cim_stl_regs[CIM_FUSA_CTRL],
				&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	}

	vio_dbg("%s: cim%d done\n", __func__, cim->hw_id);

	return;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl parity decoder enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_parity_decoder_enable(struct j6_cim_dev *cim, u32 ipi_index, u32 enable)
{
	u32 domain_id;

	for (domain_id = IPI_DOMAIN; domain_id <= CPD_DOMAIN; domain_id++)
		vio_hw_set_field(cim_get_stl_base(cim, domain_id, ipi_index), &cim_stl_regs[CIM_FUSA_CTRL],
				&cim_stl_fields[PARITY_DECODER_ENABLE], enable);

	vio_dbg("%s: cim%d ipi%d done\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl enable function
 * @retval None
 * @param[in] dev: device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_enable(void *dev)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	if (osal_atomic_inc_return(&cim->stl.stl_enable) == 1) {
		cim->stl_drop_flag = 0;
		cim_set_clk_enable(cim, 1u);
		cim_stl_passwd_enable(cim, 1u);
		cim_stl_parity_decoder_enable(cim, 1u);
		cim_stl_irq_clear(cim);
		cim_stl_irq_enable(cim, 1u);
	}
	vio_dbg("%s: cim%d stl_enable %d done\n", __func__, cim->hw_id, osal_atomic_read(&cim->stl.stl_enable));
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl disable function
 * @retval None
 * @param[in] dev: device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_disable(void *dev)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_dec_return(&cim->stl.stl_enable) == 0) {
		cim_stl_parity_decoder_enable(cim, 0u);
		cim_stl_irq_enable(cim, 0u);
		cim_stl_irq_clear(cim);
		cim_stl_passwd_enable(cim, 0u);
		cim_set_clk_enable(cim, 0u);
	}
	vio_dbg("%s: cim%d stl_enable %d done\n", __func__, cim->hw_id, osal_atomic_read(&cim->stl.stl_enable));
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl enable function
 * @retval None
 * @param[in] dev: device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_enable(void *dev, u32 ipi_index)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_read(&cim->stl.stl_enable) > 0) {
		cim_ipi_stl_parity_decoder_enable(cim, ipi_index, 1u);
		cim_ipi_stl_irq_clear(cim, ipi_index);
		cim_ipi_stl_irq_enable(cim, ipi_index, 1u);
	}
	vio_dbg("%s: cim%d ipi%d done\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl disable function
 * @retval None
 * @param[in] dev: device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_disable(void *dev, u32 ipi_index)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_read(&cim->stl.stl_enable) > 0) {
		cim_ipi_stl_irq_enable(cim, ipi_index, 0u);
		cim_ipi_stl_irq_clear(cim, ipi_index);
		cim_ipi_stl_parity_decoder_enable(cim, ipi_index, 0u);
	}
	vio_dbg("%s: cim%d ipi%d done\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM enable disable 4 ipi stl
 * @retval None
 * @param[in] dev: device struct
 * @param[in] enable: enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_enable_all(struct j6_cim_dev *cim, u8 enable)
{
	u32 ipi_index;

	for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
		if (enable == 1u)
			cim_ipi_stl_enable((void *)cim, ipi_index);
		else
			cim_ipi_stl_disable((void *)cim, ipi_index);
	}
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl handler callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_stl_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 event_id = 0u, err_code = 0u;
	uint8_t payload[MAX_PAYLOAD_SIZE] = { 0 };
	struct j6_cim_dev *cim = NULL;
	struct fchm_info info = {0};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	vio_info("%s: cim%d ecode%d begin\n", __func__, cim->hw_id, info.fchm_err_code);

	err_code = cim_stl_cov_ecode(cim, info.fchm_err_code);
	event_id = cim_hw_stl_check(cim, err_code, payload);
	ret = diag_send_event_hardware_payload(cim_stl_get_module_id(cim->hw_id),
			event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
	if (ret < 0)
		vio_err("%s: send event fail\n", __func__);

	ret = diag_send_event_hardware(cim_stl_get_module_id(cim->hw_id),
				event_id, (u8)NCF_LEVEL, (u8)EventStaSuccess, &info);

	vio_info("%s: cim%d ecode%d done\n", __func__, cim->hw_id, info.fchm_err_code);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl inject callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 err_source_id;
	u16 fchm_err_code;
	struct j6_cim_dev *cim = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	err_source_id = cb_info->err_source_id;
	fchm_err_code = cb_info->fchm_err.fchm_err_code;

	vio_info("%s: cim%d ecode%d start\n", __func__, cim->hw_id, cb_info->fchm_err.fchm_err_code);

	cim_stl_enable(cim);
	cim_ipi_stl_enable_all(cim, 1u);

	fchm_err_code = cim_stl_cov_ecode(cim, fchm_err_code);
	ret = cim_hw_injection(cim, fchm_err_code, err_source_id);

	osal_msleep(2);
	cim_ipi_stl_enable_all(cim, 0u);
	cim_stl_disable(cim);

	vio_info("%s: cim%d ecode%d done\n", __func__, cim->hw_id, cb_info->fchm_err.fchm_err_code);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl selfcheck support function
 * @retval "= 0": not support
 * @retval "= 1": support
 * @param[in] cim_cap: point to struct cim_capacity
 * @param[in] ecode: error code
 * @param[out] source_id: source id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 cim_stl_check_selfcheck(struct j6_cim_dev *cim, struct cim_capacity *cim_cap, u16 ecode, u16 *source_id)
{
	u16 i;
	s32 support = 0;

	switch (ecode) {
		case DPC_MISSION_INT:
		case DPC_DCLS_MISSION_INT:
		case DPC_MEM_CRC_MISSION_INT:
			for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
				if (cim_cap->dpc_support[i] == 1u) {
					*source_id = 128u;
					support = 1;
					break;
				}
			}
			break;
		case RGBIR_MISSION_INT:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
				if (cim_cap->rgbir_support[i] == 1u) {
					*source_id = 0u;
					support = 1;
					break;
				}
			}
			break;
#endif
		case RGBIR_DCLS_MISSION_INT:
		case RGBIR_MEM_CRC_MISSION_INT:
			for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
				if (cim_cap->rgbir_support[i] == 1u) {
					*source_id = 128u;
					support = 1;
					break;
				}
			}
			break;
		case DEC_MISSION_INT:
		case DEC_DCLS_MISSION_INT:
			for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
				if (cim_cap->dec_support[i] == 1u) {
					*source_id = 0u;
					support = 1;
					break;
				}
			}
			break;
		case CPD_MISSION_INT:
		case CPD_DCLS_MISSION_INT:
			for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
				if (cim_cap->cpd_support[i] == 1u) {
					*source_id = 0u;
					support = 1;
					break;
				}
			}
			break;
		case CIM_TIMESTAMP_PARITY_MISSION_INT:
			break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case RAWS_MISSION_INT:
		case RAWS_DCLS_MISSION_INT:
			break;
		case CIM_FIFO_DMA_1_MISSION_INT:
			if (cim->hw_id != CIM0_HW_ID) {
				*source_id = 0u;
				support = 1;
			}
			break;
#endif
		default:
			*source_id = 0u;
			support = 1;
			break;
	}

	return support;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl selfcheck callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 cim_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	u16 i, source_id;
	s32 ret = 0;
	struct j6_cim_dev *cim = NULL;
	struct cim_capacity *cim_cap = NULL;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	u16 selfcheck_num = YUV422TO420_MISSION_INT;
#else
	u16 selfcheck_num = CIM_FIFO_DMA_1_MISSION_INT;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	cim_cap = &cim->cim_cap;

	vio_info("%s: start\n", __func__);
	cim->stl_selfcheck = 1u;
	cim_stl_enable(cim);
	cim_ipi_stl_enable_all(cim, 1u);
	for (i = CIM_MISSION_INT; i <= selfcheck_num; i++) {
		ret = cim_stl_check_selfcheck(cim, cim_cap, i, &source_id);
		if (ret == 0)
			continue;

		vio_selfcheck_init(&cim->stl, i);
		cim_hw_injection(cim, i, source_id);
		ret = vio_selfcheck_wait(&cim->stl, i);
		if (ret < 0)
			vio_err("%s: cim%d ecode %d selfcheck failed\n", __func__, cim->hw_id, i);
	}
	osal_msleep(5);
	cim_ipi_stl_enable_all(cim, 0u);
	cim_stl_disable(cim);
	cim->stl_selfcheck = 0u;
	vio_info("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl clear callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 event_id = 0u, err_code = 0;
	u64 status;
	struct j6_cim_dev *cim = NULL;
	struct fchm_info info = {0};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	err_code = cim_stl_cov_ecode(cim, info.fchm_err_code);
	event_id = cim_hw_stl_check(cim, err_code, (u8 *)&status);
	if (event_id == (u16)EventId_IntMisinfoErr || event_id == (u16)EventId_IrqErr)
		ret = diag_send_event_hardware(cim_stl_get_module_id(cim->hw_id),
			(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);

	event_id = cim_hw_stl_check(cim, err_code, (u8 *)&status);
	if (status != 0u) {
		vio_err("%s: clear irq status(0x%llx) failed", __func__, status);
		return -EFAULT;
	}

	vio_selfcheck_complete(&cim->stl, err_code);
	vio_info("%s: cim%d ecode%d done\n", __func__, cim->hw_id, info.fchm_err_code);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl periodic check callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	u32 value;
	s32 ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	osal_mutex_lock(&cim->mlock);
	if (osal_atomic_read(&cim->open_cnt) > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		value = vio_hw_get_reg(cim_get_stl_base(cim, CIM_DOMAIN, 0), &cim_stl_regs[CIM_PASSWORD]);
		if (value != CIM_STL_DEF_PASSWD) {
			vio_err("cim%d %s fail\n", cim->hw_id, __func__);
			ret = -EFAULT;
		}
	}
	osal_mutex_unlock(&cim->mlock);
	vio_dbg("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl ops init function
 * @retval None
 * @param[in] vstl: vio stl callback function
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_ops_init(struct vio_stl *vstl)
{
	osal_atomic_set(&vstl->stl_enable, 0);
	vstl->stl_ops.stl_enable = cim_stl_enable;
	vstl->stl_ops.stl_disable = cim_stl_disable;
	vstl->stl_ops.stl_enable_with_index = cim_ipi_stl_enable;
	vstl->stl_ops.stl_disable_with_index = cim_ipi_stl_disable;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl ops deinit function
 * @retval None
 * @param[in] vstl: vio stl callback function
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_ops_deinit(struct vio_stl *vstl)
{
	vstl->stl_ops.stl_enable = NULL;
	vstl->stl_ops.stl_disable = NULL;
	vstl->stl_ops.stl_enable_with_index = NULL;
	vstl->stl_ops.stl_disable_with_index = NULL;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl register function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_register(u32 hw_id)
{
	s32 ret = 0;
	struct diag_fusa_register diag_info = {0};
	struct j6_cim_dev *cim = NULL;

	cim = cim_get_dev(hw_id);
	if (cim != NULL) {
		diag_info.module_id = cim_stl_get_module_id(cim->hw_id);
		diag_info.fusa_handler_cb = cim_stl_handler_cb;
		diag_info.inject_cb = cim_stl_inject_cb;
		diag_info.selfcheck_cb = cim_stl_selfcheck_cb;
		diag_info.clear_cb = cim_stl_clear_cb;
		diag_info.periodic_check_cb = cim_stl_periodic_check_cb;
		diag_info.data = (void *)cim;

		(void)diag_set_stl_location(diag_info.module_id, (s8)KERNEL_SPACE_STL);
		ret = diag_fusa_func_register(&diag_info);
		if (ret < 0) {
			vio_err("%s: diag_fusa_func_register fail, ret(%d)\n", __func__, ret);
			return -EFAULT;
		}

		cim_stl_ops_init(&cim->stl);
		vio_info("%s: cim%d done\n", __func__, cim->hw_id);
	}

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl unregister function
 * @retval None
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_unregister(u32 hw_id)
{
	struct j6_cim_dev *cim = NULL;

	cim = cim_get_dev(hw_id);
	if (cim != NULL) {
		diag_fusa_func_unregister(cim_stl_get_module_id(cim->hw_id));
		cim_stl_ops_deinit(&cim->stl);
		vio_info("%s: cim%d done\n", __func__, cim->hw_id);
	}
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl init function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int __init hobot_cim_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0; i < CIM_MAX_HW_ID; i++) {
		ret = cim_stl_register(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++)
				cim_stl_unregister(j);
			vio_err("%s: failed(%d)\n", __func__, ret);
			break;
		}
	}
	vio_info("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl init function
 * @retval None
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void __exit hobot_cim_stl_exit(void)
{
	u32 i;

	for (i = 0; i < CIM_MAX_HW_ID; i++)
		cim_stl_unregister(i);

	vio_info("%s: done\n", __func__);
}

#ifdef __linux__
module_init(hobot_cim_stl_init);
module_exit(hobot_cim_stl_exit);

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.auto>");
MODULE_DESCRIPTION("CIM STL driver");
MODULE_LICENSE("GPL v2");
#endif