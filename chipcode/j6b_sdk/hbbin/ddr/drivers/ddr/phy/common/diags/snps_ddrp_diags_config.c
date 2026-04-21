/**
 * @file        snps_ddrp_training_imem.c
 * @brief       Provide imem parameters used by ddr training
 * @details     Provide imem parameters used by ddr training, include LPDDR4/4x and LPDDR5
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <common/sys_common.h>
#include "drivers/ddr/ddr_para.h"
#include "snps_ddr.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @enum diag_case
 * Diagnostic test case
 * @NO{S03E04C02}
 */
enum diag_case {
	BURST_WRITES = 0x2,	/**< Burst write case */
	BURST_READS,		/**< Burst read case */
	WRITE_READ,		/**< Burst write read case */
	TX_EYE,			/**< Tx 2D eye case */
	RX_EYE,			/**< Rx 2D eye case */
	MR_WRITE = 0x9,		/**< Mode register write case */
	MR_READ			/**< Mode register read case */
};
/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
struct ddr_phy_diag_test_config diags_config_array[] = {
#if defined(CONFIG_BURST_WRITES)
	{
		.test_id 	= BURST_WRITES,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.repeatcount 	= 0xf,
		.loopcount	= 0xff,
		.rank		= 0x3,	/* test all rank(if exist)*/
	},
#endif
#if defined(CONFIG_BURST_READS)
	{
		.test_id 	= BURST_READS,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.repeatcount 	= 0xf,
		.loopcount	= 0xff,
		.rank		= 0x3,	/* test all rank(if exist)*/
	},
#endif
#if defined(CONFIG_WRITE_READ)
	{
		.test_id 	= WRITE_READ,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.loopcount	= 0xff,
		.rank		= 0x3,	/* test all rank(if exist)*/
	},
#endif
#if defined(CONFIG_TX_EYE)
	{
		.test_id 	= TX_EYE,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.repeatcount 	= 0x1f,
		.loopcount	= 0x1f,
		.rank		= 0x3,	 /* test all rank(if exist) */
		.byte		= 0xf,	 /* test all byte */
		.lane		= 0x1ff, /* test all lane */
	},
#endif
#if defined(CONFIG_RX_EYE)
	{
		.test_id 	= RX_EYE,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.repeatcount 	= 0x1f,
		.loopcount	= 0x1f,
		.rank		= 0x3,	 /* test all rank(if exist) */
		.byte		= 0xf,	 /* test all byte */
		.lane		= 0x1ff, /* test all lane */
	},
#endif
#if defined(CONFIG_MR_WRITE)
	{
		.test_id 	= MR_WRITE,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.rank		= 0x3,	 /* test all rank(if exist) */
		.mr_addr	= 40,
		.mr_data	= 1,
	},
#endif
#if defined(CONFIG_MR_READ)
	{
		.test_id 	= MR_READ,
		.test_sys	= BIT(DDR_SYS_MAX) - 1,	/* test all sys */
		.is_infinite 	= 0,
		.rank		= 0x3,	 /* test all rank(if exist) */
		.mr_addr	= 8,
	},
#endif
};

const struct ddr_phy_offset_value diags_config = {
	.offset_array = NULL,
	.value_array = (void*)diags_config_array,
	.array_size = (uint32_t)ARRAY_SIZE(diags_config_array),
	.config_offset = 0,
	.total_size = 0,
};