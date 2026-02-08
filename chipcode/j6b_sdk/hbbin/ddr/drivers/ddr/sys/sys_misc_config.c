/**
 * @file        sys_user_config.c
 * @brief       ddr user config
 * @details     Provides config of ddr user
 * @author      zhipeng.shi@horizon.cc
 * @date        2025-05-14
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

int8_t sys_get_misc_config(uint32_t *p_misc_flag)
{
	if (p_misc_flag == NULL) {
		return -1;
	}
	*p_misc_flag = 0;

#if defined(CONFIG_REWRITE_MICRON_DRAM_MEM_SPACE)
	if (CONFIG_REWRITE_MICRON_DRAM_MEM_SPACE)
		*p_misc_flag |=
			DDR_USER_CONFIG_MISC_CFG_REWRITE_MICRON_DRAM_MEM_SPACE_BIT;
	else
		*p_misc_flag &=
			~DDR_USER_CONFIG_MISC_CFG_REWRITE_MICRON_DRAM_MEM_SPACE_BIT;
#endif

	return 0;
}
