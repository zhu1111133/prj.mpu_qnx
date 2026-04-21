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

int8_t sys_get_ssmod_config(union ddr_ssmod_cfg *ssmod_cfg_para)
{
#if defined(CONFIG_SSMOD)
	ssmod_cfg_para->bits.status = DDR_SSMOD_CFG_ON;
	ssmod_cfg_para->bits.downspread = CONFIG_SSMOD_DOWNSPREAD;
	ssmod_cfg_para->bits.divval = CONFIG_SSMOD_DIV;
	ssmod_cfg_para->bits.spread = CONFIG_SSMOD_SPREAD;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ssmod_cfg_para->bits.status = DDR_SSMOD_CFG_OFF;
#endif
	return 0;
}
