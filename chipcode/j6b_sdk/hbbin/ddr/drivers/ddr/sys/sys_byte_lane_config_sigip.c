/**
 * @file        snps_ddrp_ctl_freq.c
 * @brief       ddr parameters related to per pstate
 * @details     Provides pstate parameters related to DDR initialization parameters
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
#include <assert.h>
#include <snps_ddr.h>
#include "drivers/ddr/ddr_para.h"
#include "interface/sys_console.h"
#include "snps_sys_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define LANE_NUM (46)
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrphy_dqsel_reg_offset[] = {
	DWC_DDRPHYA_AC0_p0_MapCA0toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA1toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA2toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA3toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA4toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA5toDfi_OFFSET,
	DWC_DDRPHYA_AC0_p0_MapCA6toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA0toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA1toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA2toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA3toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA4toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA5toDfi_OFFSET,
	DWC_DDRPHYA_AC1_p0_MapCA6toDfi_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq0LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq1LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq2LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq3LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq4LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq5LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq6LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_Dq7LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq0LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq1LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq2LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq3LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq4LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq5LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq6LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_Dq7LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq0LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq1LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq2LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq3LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq4LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq5LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq6LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_Dq7LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq0LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq1LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq2LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq3LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq4LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq5LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq6LnSel_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_Dq7LnSel_OFFSET,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t dqsel_type0[][LANE_NUM] = {
	/* 0 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		6, 1, 4, 7, 3, 2, 5, 0,
		6, 7, 0, 3, 4, 5, 1, 2,
		0, 1, 4, 3, 6, 5, 2, 7,
		2, 7, 1, 6, 0, 5, 3, 4,
	},
	/* 1 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		4, 0, 5, 6, 3, 2, 1, 7,
		7, 6, 4, 5, 0, 1, 3, 2,
		3, 0, 6, 7, 2, 1, 5, 4,
		6, 0, 3, 2, 1, 7, 4, 5,
	},
	/* 2 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		3, 6, 4, 7, 1, 5, 2, 0,
		4, 7, 0, 5, 3, 1, 6, 2,
		0, 2, 4, 3, 1, 6, 5, 7,
		2, 7, 1, 6, 0, 3, 4, 5,
	},
	/* 3 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		0, 5, 6, 4, 3, 1, 7, 2,
		6, 7, 0, 4, 5, 3, 1, 2,
		2, 3, 6, 7, 5, 1, 0, 4,
		6, 3, 2, 0, 4, 7, 1, 5,
	},
	/* 4 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		3, 6, 4, 7, 1, 5, 2, 0,
		4, 7, 0, 5, 3, 1, 6, 2,
		0, 2, 4, 3, 1, 6, 5, 7,
		2, 7, 1, 6, 0, 3, 4, 5,
	},
	/* 5 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		0, 5, 6, 4, 3, 1, 7, 2,
		6, 7, 0, 4, 5, 3, 1, 2,
		2, 3, 6, 7, 5, 1, 0, 4,
		6, 3, 2, 0, 4, 7, 1, 5,
	},
	/* 6 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		6, 1, 4, 7, 3, 2, 5, 0,
		6, 7, 0, 3, 4, 5, 1, 2,
		0, 1, 4, 3, 6, 5, 2, 7,
		2, 7, 1, 6, 0, 5, 3, 4,
	},
	/* 7 */
	{
		0, 1, 2, 3, 4, 5, 6,
		0, 1, 2, 3, 4, 5, 6,
		4, 0, 5, 6, 3, 2, 1, 7,
		7, 6, 4, 5, 0, 1, 3, 2,
		3, 0, 6, 7, 2, 1, 5, 4,
		6, 0, 3, 2, 1, 7, 4, 5,
	},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t byte_swap_type0[DDR_SYS_MAX][BYTES_LANE] = {
	{
		(uint8_t)BYTE0, (uint8_t)BYTE1, (uint8_t)BYTE2, (uint8_t)BYTE3,
	},
	{
		(uint8_t)BYTE1, (uint8_t)BYTE0, (uint8_t)BYTE3, (uint8_t)BYTE2,
	},
	{
		(uint8_t)BYTE1, (uint8_t)BYTE0, (uint8_t)BYTE3, (uint8_t)BYTE2,
	},
	{
		(uint8_t)BYTE0, (uint8_t)BYTE1, (uint8_t)BYTE2, (uint8_t)BYTE3,
	},
	{
		(uint8_t)BYTE1, (uint8_t)BYTE0, (uint8_t)BYTE3, (uint8_t)BYTE2,
	},
	{
		(uint8_t)BYTE0, (uint8_t)BYTE1, (uint8_t)BYTE2, (uint8_t)BYTE3,
	},
	{
		(uint8_t)BYTE0, (uint8_t)BYTE1, (uint8_t)BYTE2, (uint8_t)BYTE3,
	},
	{
		(uint8_t)BYTE1, (uint8_t)BYTE0, (uint8_t)BYTE3, (uint8_t)BYTE2,
	},
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

uint8_t* sys_get_byte_swap_config(uint8_t sys, uint8_t swap_type)
{
	if (swap_type != (uint8_t)SWAP_TYPE0) {
		DDR_LOG(DDR_LOG_WARNING, "swap type %d is not supported\n", swap_type);
		return NULL;
	}

	if (sys >= (uint8_t)DDR_SYS_MAX) {
		DDR_LOG(DDR_LOG_WARNING, "sys %u exceed max\n", sys);
		return NULL;
	}

	return byte_swap_type0[sys];
}

int8_t sys_get_dqsel_config(uint8_t sys, uint8_t swap_type, uint8_t** val_array, uint32_t** offset_array, uint32_t* array_size)
{
	if (swap_type != (uint8_t)SWAP_TYPE0) {
		DDR_LOG(DDR_LOG_WARNING, "swap type %d is not supported\n", swap_type);
		return -1;
	}

	if (sys >= ARRAY_SIZE(dqsel_type0)) {
		DDR_LOG(DDR_LOG_WARNING, "sys %d is out of range\n", sys);
		return -1;
	}

	*val_array = (uint8_t*)dqsel_type0[sys];
	*offset_array = ddrphy_dqsel_reg_offset;
	*array_size = LANE_NUM;

	return 0;
}



