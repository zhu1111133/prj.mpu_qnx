/**
 * @file: hobot_gdc_stl.h
 * @
 * @NO{S09E03C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef HOBOT_GDC_STL_H
#define HOBOT_GDC_STL_H

#include "vio_hw_common_api.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define GDC0_MISSION0_ERR_CODE (9u)
#define GDC0_LATENT0_ERR_CODE (10u)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define GDC0_MISSION0_ERR_CODE (22u)
#define GDC0_LATENT0_ERR_CODE (23u)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define GDC0_MISSION0_ERR_CODE (51u)
#define GDC0_LATENT0_ERR_CODE (52u)
#endif

#define GDC_ECODE_NUM 2U

#define GDC1_MISSION0_ERR_CODE (24u)
#define GDC1_LATENT0_ERR_CODE (25u)

#define GDC_SW_ERR_CODE (0xFFFF)

/* The Special value to enable the fusa register */
#define PASSWD_KEY		(0x95F2D303u)
#define DEFAULT_PASSWD_KEY	(0x0badbeefu)

#define MISSION0_BITS	(27u)
#define MISSION1_BITS	(24u)

#define MISSION_INT_MASK0 0x7ffffffu
#define MISSION_INT_MASK1 0x1ffffffu

#define FAULT_INJECT_EN 0xfu
#define FAULT_INJECT_VALUE 0x1234u

#define LIMIT_CNT 20u

enum gdc_mission0 {
	mem_pim_1_mission,
	mem_pim_2_mission,
	mem_pim_3_mission,
	mem_pim_4_mission,
	mem_pim_5_mission,
	mem_pim_6_mission,
	mem_pim_7_mission,
	mem_pim_8_mission,
	mem_pim_9_mission,
	mem_pim_10_mission,
	mem_pim_11_mission,
	mem_pim_12_mission,
	mem_pim_13_mission,
	mem_pim_14_mission,
	mem_pim_15_mission,
	mem_pim_16_mission,
	mem_filt_1_mission,
	mem_filt_2_mission,
	mem_filt_3_mission,
	mem_filt_4_mission,
	mem_wcache_mission,
	mem_spline_mission,
	tr_fifo_mission,
	tw_fifo_mission,
	cfg_fifo_mission,
	parity_err,
	lockstep_err,
};

/**
 * @enum gdc_stl_reg
 * Describe gdc stl register table
 * @NO{S09E03C04}
 */
enum gdc_stl_reg {
	GDC_MEM_INIT,
	FUSA_PWD,
	FUSA_CTRL,
	MISSION_INT_0_MASK,
	MISSION_INT_0_SET,
	MISSION_INT_0_ST,
	MISSION_INT_1_MASK,
	MISSION_INT_1_SET,
	MISSION_INT_1_ST,
	NUM_OF_GDC_STL_REG,
};

/**
 * @enum gdc_stl_reg_field
 * Describe gdc stl register field table
 * @NO{S09E03C04}
 */
enum gdc_stl_reg_field {
	ECC_ENCODER_PARITY_IN,
	ECC_ENCODER_BYPASS,
	SRAM_FAULT_INJECT,
	SRAM_FAULT_EN,
	PARITY_INVERT,
	PARITY_FAULT_INJECTION,
	DUAL_LOCK_EN,
	FAULT_INJECTION_EN,
	PARITY_DECODER_EN,
    MEM_INIT_DONE,
    MEM_INIT,
	NUM_OF_GDC_STL_FIELD,
};
#endif //HOBOT_PYM_STL_H
