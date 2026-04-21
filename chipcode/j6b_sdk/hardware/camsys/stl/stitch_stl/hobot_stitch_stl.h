/**
 * @file: hobot_stitch_stl.h
 * @
 * @NO{S09E04C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_STH_STL_H
#define HOBOT_STH_STL_H
#include "vio_hw_common_api.h"
#include "hobot_dev_stitch.h"

/**
 * The MASK value of MISSION0
 */
#define STH_MISSION0_MASK (0xfffff)
/**
 * The MASK value of MISSION1
 */
#define STH_MISSION1_MASK (0xfc)
/**
 * The MASK value of MISSION2
 */
#define STH_MISSION2_MASK (0x3)

/**
 * The error code of SRAM MISSION ERROR
 */
#define STH_SRAM_MISSION_ERROR 3u
/**
 * The error code of SRAM LATENT ERROR
 */
#define STH_SRAM_LATENT_ERROR 4u
/**
 * The error code of DUAL CORE COMPARISION ERROR
 */
#define STH_DUAL_CORE_COMPARISION_ERROR 5u
/**
 * The error code of WDMA CRC ERROR
 */
#define STH_WDMA_CRC_ERROR 6u
/**
 * The error code of PARITY ERROR
 */
#define STH_PARITY_ERROR 7u
/**
 * The error code of RDMA CRC ERROR
 */
#define STH_RDMA_CRC_ERROR 8u



//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_stl_err(fmt, ...)	(void)osal_pr_err("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_stl_warn(fmt, ...)	(void)osal_pr_warn("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_stl_info(fmt, ...)	(void)osal_pr_info("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_stl_dbg(fmt, ...)	osal_pr_debug("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)

/**
 * @enum sth_stl_reg
 * Describe stitch fusa regs
 */
enum sth_stl_reg {
	STH_DEBUG,
	STH_PASSWORD,
	STH_FUSA_CTRL,
	STH_INT_MISSION0_MASK,
	STH_INT_MISSION0_SET,
	STH_INT_MISSION0_STATUS,

	STH_INT_MISSION1_MASK,
	STH_INT_MISSION1_SET,
	STH_INT_MISSION1_STATUS,

	STH_INT_MISSION2_MASK,
	STH_INT_MISSION2_SET,
	STH_INT_MISSION2_STATUS,
	NUM_OF_STH_STL_REG,
};
enum sth_stl_reg_field {
	STH_MEM_ECC_ENCODER_PARITY_IN,
	STH_MEM_FAULT_INJECTION_VALUE,
	STH_MEM_FAULT_INJECTION_ENABLE,
	STH_PARITY_INVERT,
	STH_PARITY_FAULT_INJECTION,
	STH_CRC_FAULT_INJECTION,
	STH_LOCKSTEP_FAULT_INJECTION,
	STH_SRAM_DEC_EN,
	STH_SRAM_ENC_EN,
	STH_FAULT_INJECTION_EN,
	STH_PARITY_DECODER_ENABLE,

//mission 0
	SRAMECC_ERR5_SET,
	SRAMECC_ERR4_SET,
	SRAMECC_ERR3_SET,
	SRAMECC_ERR2_SET,
	SRAMECC_ERR1_SET,
	SRAMECC_ERR0_SET,
	LOCKSTEP_ERR_SET,
	PARITY_ERR_SET,
	// SRAMECC_ERR5_TYPE_STATUS,
	// SRAMECC_ERR4_TYPE_STATUS,
	// SRAMECC_ERR3_TYPE_STATUS,
	// SRAMECC_ERR2_TYPE_STATUS,
	// SRAMECC_ERR1_TYPE_STATUS,
	// SRAMECC_ERR0_TYPE_STATUS,
	SRAMECC_ERR5_STATUS,
	SRAMECC_ERR4_STATUS,
	SRAMECC_ERR3_STATUS,
	SRAMECC_ERR2_STATUS,
	SRAMECC_ERR1_STATUS,
	SRAMECC_ERR0_STATUS,
	LOCKSTEP_ERR_STATUS,
	PARITY_ERR_STATUS,
//mission 1
	SRAMECC_COR5_SET,
	SRAMECC_COR4_SET,
	SRAMECC_COR3_SET,
	SRAMECC_COR2_SET,
	SRAMECC_COR1_SET,
	SRAMECC_COR0_SET,
	SRAMECC_COR5_STATUS,
	SRAMECC_COR4_STATUS,
	SRAMECC_COR3_STATUS,
	SRAMECC_COR2_STATUS,
	SRAMECC_COR1_STATUS,
	SRAMECC_COR0_STATUS,
//mission 2
	RDMA_CRC_MISSION_SET,
	WDMA_CRC_MISSION_SET,
	RDMA_CRC_MISSION_STATUS,
	WDMA_CRC_MISSION_STATUS,

	NUM_OF_STH_STL_FIELD,
};


/**
 * @struct hobot_stitch_stl
 * @brief stitch stl Abstract Data Structure
 * @NO{S09E04C04}
 */
struct hobot_stitch_stl {
	struct sth_stl_ops *ops;
	osal_atomic_t enable_cnt;
	void __iomem *base_reg;
	struct hobot_stitch_dev *sth;
	osal_mutex_t mlock;
	u32 fusa_err;
	struct vio_stl vstl;
};

#endif
