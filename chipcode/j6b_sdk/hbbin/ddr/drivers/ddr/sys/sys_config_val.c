/**
 * @file        sys_user_config.c
 * @brief       ddr user config
 * @details     Provides config of ddr user
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-12-26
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
#include "ddrp_api.h"
#include "snps_sys_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct ddr_config_val_t g_config_val = {
	.asild_region_size_low = (CONFIG_ASILD_REGION_SIZE & 0xFFFFFFFF),
	.asild_region_size_high = 0,
	.skip_inline_ecc_size_low = (CONFIG_SKIP_INLINE_ECC_SIZE & 0xFFFFFFFF),
	.skip_inline_ecc_size_high = 0,
};

int32_t sys_get_config_val_func(struct ddr_config_val_t** config_val)
{
	if (config_val == NULL) {
		DDR_LOG(DDR_LOG_ERR, "sys_get_config_val_func: size is NULL\n");
		return -1;
	}

	*config_val = &g_config_val;

	return 0;
}
