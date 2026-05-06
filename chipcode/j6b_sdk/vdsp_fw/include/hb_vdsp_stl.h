/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2026-2026, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_stl.h
 *
 * @NO{S05E02C06}
 * @ASIL{B}
 */
#ifndef HB_VDSP_STL_H
#define HB_VDSP_STL_H

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define XTSTL_DRAM0_BUF_BYTES			128
#define XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES	128
#define XTSTL_IDMA_DRAM_BUF_BYTES		1056
#define STL_MAX_REGFILE_WIDTH			256
#else
#define XTSTL_DRAM0_BUF_BYTES			256
#define XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES	256
#define XTSTL_IDMA_DRAM_BUF_BYTES		2080
#define STL_MAX_REGFILE_WIDTH			512
#endif

/**
 * @struct stl_dram_layout_s
 * @brief Define the descriptor of stl dram layout information.
 * @NO{S05E02C06}
 */
typedef struct stl_dram_layout_s {
	uint32_t dram_test_buf[(XTSTL_DRAM0_BUF_BYTES / 4)]
		__attribute__((aligned(XTSTL_DRAM0_BUF_BYTES)));/**< dram test buf*/
	uint32_t idma_ecc_enc_dram_test_buf[(XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES / 4)]
		__attribute__((aligned(XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES)));/**< idma ecc enc dram test buf*/
	uint32_t idma_dram_buf[XTSTL_IDMA_DRAM_BUF_BYTES / 4]
		__attribute__((aligned(XCHAL_DATA_WIDTH)));/**< idma dram buf*/
	uint32_t regfile_ls_buf_dram[STL_MAX_REGFILE_WIDTH / 4]
		__attribute__((aligned(STL_MAX_REGFILE_WIDTH)));/**< regfile ls buf dram*/
} stl_dram_layout_t;

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * @NO{S05E02C06I}
 * @ASIL{B}
 * @brief Stl idma checking.
 *
 * @param[in] stl_dram0_p: stl dram0 layout ptr
 * @param[in] stl_dram1_p: stl dram1 layout ptr
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_vdsp_stl_idma_check(stl_dram_layout_t *stl_dram0_p, stl_dram_layout_t *stl_dram1_p);
#endif

#endif //HB_VDSP_STL_H
