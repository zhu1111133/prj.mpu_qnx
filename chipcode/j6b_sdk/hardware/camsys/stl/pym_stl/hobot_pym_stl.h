/**
 * @file: hobot_pym_stl.h
 * @
 * @NO{S09E02C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef HOBOT_PYM_JPLUS_STL_H
#define HOBOT_PYM_JPLUS_STL_H

#include "vio_hw_common_api.h"

#define PYM0_FCHM_ID (12u)
#define PYM1_FCHM_ID (13u)
#define PYM4_FCHM_ID (14u)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CPE_PYM_LATENT_WDMA (82u)
#define CPE_PYM_LATENT_RDMA (83u)
#define CPE_PYM_LATENT_LBUF (84u)
#define CPE_PYM_LATENT_BL_LBUF (85u)
#define CPE_PYM_MISSION_WDMA (86u)
#define CPE_PYM_MISSION_RDMA (87u)
#define CPE_PYM_MISSION_LBUF (88u)
#define CPE_PYM_MISSION_BL_LBUF (89u)
#define CPE_PYM_MISSION_CRC_DMA (90u)
#define CPE_PYM_MISSION_CRC_FRAME (91u)
#define CPE_PYM_MISSION_DATA_PARITY (92u)
#define CPE_PYM_MISSION_REG_PARITY (93u)
#define CPE_PYM_MISSION_DUAL_LOCK (94u)
#else
#define CPE_PYM_LATENT_WDMA (97u)
#define CPE_PYM_LATENT_RDMA (98u)
#define CPE_PYM_LATENT_LBUF (99u)
#define CPE_PYM_LATENT_BL_LBUF (100u)
#define CPE_PYM_MISSION_WDMA (101u)
#define CPE_PYM_MISSION_RDMA (102u)
#define CPE_PYM_MISSION_LBUF (103u)
#define CPE_PYM_MISSION_BL_LBUF (104u)
#define CPE_PYM_MISSION_CRC_DMA (105u)
#define CPE_PYM_MISSION_CRC_FRAME (106u)
#define CPE_PYM_MISSION_DATA_PARITY (107u)
#define CPE_PYM_MISSION_REG_PARITY (108u)
#define CPE_PYM_MISSION_DUAL_LOCK (109u)
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CPEL_PYM_MISSION_WDMA (92u)
#define CPEL_PYM_MISSION_REG_PARITY (93u)
#define CPEL_PYM_MISSION_RDMA (94u)
#define CPEL_PYM_MISSION_LBUF (95u)
#define CPEL_PYM_MISSION_DUAL_LOCK (96u)
#define CPEL_PYM_MISSION_DATA_PARITY (97u)
#define CPEL_PYM_MISSION_CRC_FRAME (98u)
#define CPEL_PYM_MISSION_CRC_DMA (99u)
#define CPEL_PYM_MISSION_BL_LBUF (100u)
#define CPEL_PYM_LATENT_WDMA (101u)
#define CPEL_PYM_LATENT_RDMA (102u)
#define CPEL_PYM_LATENT_LBUF (103u)
#define CPEL_PYM_LATENT_BL_LBUF (104u)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CPEL_PYM_MISSION_WDMA (119u)
#define CPEL_PYM_MISSION_REG_PARITY (120u)
#define CPEL_PYM_MISSION_RDMA (121u)
#define CPEL_PYM_MISSION_LBUF (122u)
#define CPEL_PYM_MISSION_DUAL_LOCK (123u)
#define CPEL_PYM_MISSION_DATA_PARITY (124u)
#define CPEL_PYM_MISSION_CRC_FRAME (125u)
#define CPEL_PYM_MISSION_CRC_DMA (126u)
#define CPEL_PYM_MISSION_BL_LBUF (127u)
#define CPEL_PYM_LATENT_WDMA (128u)
#define CPEL_PYM_LATENT_RDMA (129u)
#define CPEL_PYM_LATENT_LBUF (130u)
#define CPEL_PYM_LATENT_BL_LBUF (131u)
#else
#define CPEL_PYM_MISSION_WDMA (9u)
#define CPEL_PYM_MISSION_REG_PARITY (10u)
#define CPEL_PYM_MISSION_RDMA (11u)
#define CPEL_PYM_MISSION_LBUF (12u)
#define CPEL_PYM_MISSION_DUAL_LOCK (13u)
#define CPEL_PYM_MISSION_DATA_PARITY (14u)
#define CPEL_PYM_MISSION_CRC_FRAME (15u)
#define CPEL_PYM_MISSION_CRC_DMA (16u)
#define CPEL_PYM_MISSION_BL_LBUF (17u)
#define CPEL_PYM_LATENT_WDMA (18u)
#define CPEL_PYM_LATENT_RDMA (19u)
#define CPEL_PYM_LATENT_LBUF (20u)
#define CPEL_PYM_LATENT_BL_LBUF (21u)
#endif

#define PYM_SW_ERR_CODE (0xFFFF)

/* The Special value to enable the fusa register */
#define PASSWD_KEY		(0x95F2D303u)
#define DEFAULT_PASSWD_KEY	(0x0badbeefu)

#define PARITY_BIT	(32u)

#define LATENT_INT_MASK0 0xfffffffu
#define MISSION_INT_MASK0 0xfffffffu
#define MISSION_INT_MASK1 0xffffu

#define DATA_PARITY_MASK 0x1800000u
#define CRC_IN_MASK 0x6000000u

enum pym_latent0 {
	bl_y_mem0_latent,
	bl_y_mem1_latent,
	bl_y_mem2_latent,
	bl_y_mem3_latent,
	bl_uv_mem0_latent,
	bl_uv_mem1_latent,
	bl_uv_mem2_latent,
	bl_uv_mem3_latent,
	src_y_lbuf_latent,
	src_c_lbuf_latent,
	disp_y_latent,
	disp_c_latent,
	format_mem_latent,
	rdma_ch0_latent,
	rdma_ch1_latent,
	wdma_ch0_latent,
	wdma_ch1_latent,
	wdma_ch2_latent,
	wdma_ch3_latent,
	wdma_ch4_latent,
	wdma_ch5_latent,
	wdma_ch16_latent,
	wdma_ch17_latent,
	wdma_ch18_latent,
	wdma_ch19_latent,
	wdma_ch20_latent,
	wdma_ch21_latent,
};

enum pym_mission0 {
	dual_core_mission,
	apb_shd_mission,
	apb_common_mission,
	apb_cam0_mission,
	apb_cam1_mission,
	apb_cam2_mission,
	apb_cam3_mission,
	apb_cam4_mission,
	apb_cam5_mission,
	apb_cam6_mission,
	apb_cam7_mission,
	bl_y_mem0_mission,
	bl_y_mem1_mission,
	bl_y_mem2_mission,
	bl_y_mem3_mission,
	bl_uv_mem0_mission,
	bl_uv_mem1_mission,
	bl_uv_mem2_mission,
	bl_uv_mem3_mission,
	src_y_lbuf_mission,
	src_c_lbuf_mission,
	disp_y_mission,
	parity_err,
	data_in_y_parity_err,
	data_in_uv_parity_err,
	crc_frame_in_y_err,
	crc_frame_in_uv_err,
	crc_dma_err,
};

enum pym_mission1 {
	disp_c_mission,
	format_mem_mission,
	rdma_ch0_mission,
	rdma_ch1_mission,
	wdma_ch0_mission,
	wdma_ch1_mission,
	wdma_ch2_mission,
	wdma_ch3_mission,
	wdma_ch4_mission,
	wdma_ch5_mission,
	wdma_ch16_mission,
	wdma_ch17_mission,
	wdma_ch18_mission,
	wdma_ch19_mission,
	wdma_ch20_mission,
	wdma_ch21_mission,
};

/**
 * @enum pym_cmn_stl_reg
 * Describe pym common stl register table
 * @NO{S09E02C04}
 */
enum pym_cmn_stl_reg {
	FUSA_PWD,
	FUSA_CTRL,
	LATENT_INT_0_MASK,
	LATENT_INT_0_SET,
	LATENT_INT_0_ST,
	MISSION_INT_0_MASK,
	MISSION_INT_0_SET,
	MISSION_INT_0_ST,
	MISSION_INT_1_MASK,
	MISSION_INT_1_SET,
	MISSION_INT_1_ST,
	ECC_TYPE_0_MASK,
	ECC_TYPE_0_SET,
	ECC_TYPE_0_ST,
	ECC_TYPE_1_MASK,
	ECC_TYPE_1_SET,
	ECC_TYPE_1_ST,
	NUM_OF_PYM_CMN_STL_REG,
};

/**
 * @enum pym_shd_stl_reg
 * Describe pym shadow stl register table
 * @NO{S09E02C04}
 */
enum pym_shd_stl_reg {
	SHD_FUSA_PWD,
	SHD_FUSA_CTRL,
	SHD_MISSION_INT_MASK,
	SHD_MISSION_INT_SET,
	SHD_MISSION_INT_ST,
	NUM_OF_PYM_SHD_STL_REG
};

/**
 * @enum pym_stl_reg_field
 * Describe pym shadow stl register field table
 * @NO{S09E02C04}
 */
enum pym_stl_reg_field {
	DUAL_LOCK_FAULT_EN,
	TIMEOUT_FAULT_EN,
	SIZE_ERR_FAULT_EN,
	DMA_CRC_FAULT_EN,
	FRAME_OUT_CRC_FAULT_EN,
	FRAME_IN_CRC_FAULT_EN,
	DATA_IN_PARITY_FAULT_EN,
	SRAM_FAULT_EN,
	SRAM_FAULT_INJECT,
	DUAL_LOCK_EN,
	SRAM_ECC_BYPASS,
	PARITY_INVERT,
	PARITY_FAULT_INJECTION,
	FAULT_INJECTION_EN,
	PARITY_DECODER_EN,
	NUM_OF_PYM_STL_FIELD,
};

/**
 * @struct pym_fusa_reg_map
 * Describe pym fusa register map
 * @NO{S09E02C04}
 */
struct pym_fusa_reg_map {
	u32 err_code;
	u32 reg_set;
	u32 reg_status;
	u32 bit_start;
	u32 bit_width;
	u16 event_id;
};
#endif //HOBOT_PYM_STL_H
