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

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddr_check_pattern[] = {
	0x00000000,
	0xFFFFFFFF,
	0x11111111,
	0xEEEEEEEE,
	0x22222222,
	0xDDDDDDDD,
	0x33333333,
	0xCCCCCCCC,
	0x44444444,
	0xBBBBBBBB,
	0x55555555,
	0xAAAAAAAA,
	0x66666666,
	0x99999999,
	0x77777777,
	0x88888888,
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

int32_t
sys_get_ddr_check_config(uint32_t* max_fail_cnt, uint32_t* check_range_num,
			 uint32_t** offset_array, uint32_t* array_size)
{
	if (max_fail_cnt == NULL || offset_array == NULL
		|| array_size == NULL) {
		return -1;
	}

#if defined(CONFIG_DDR_CHECK)
	*max_fail_cnt = CONFIG_DDR_CHECK_MAX_FAIL_CNT;
	*check_range_num = CONFIG_DDR_CHECK_RANGE_NUM;
	*offset_array = ddr_check_pattern;
	*array_size = ARRAY_SIZE(ddr_check_pattern);
#else
	*max_fail_cnt = 0;
	*offset_array = NULL;
	*array_size = 0;
#endif

	return 0;
}

int32_t sys_ddr_check_max_fail_callback(uint32_t fail_cnt)
{
#if defined(CONFIG_DDR_CHECK)
	if (fail_cnt == 0) {
		return 0;
	}

	if (fail_cnt > CONFIG_DDR_CHECK_MAX_FAIL_CNT) {
		DDR_LOG(DDR_LOG_ERR,
			"DDR check fail cnt %d exceed max fail cnt %d.\n",
			fail_cnt, CONFIG_DDR_CHECK_MAX_FAIL_CNT);
	}

	/* Return non-zero means system refuse to boot */
	return 0;
#else
	return 0;
#endif
}


