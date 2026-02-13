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

int32_t sys_get_asild_region_size(uint64_t *size)
{
	if (size != NULL) {
		*size = CONFIG_ASILD_REGION_SIZE;
	} else {
		DDR_LOG(DDR_LOG_ERR, "sys_get_asild_region_size: size is NULL\n");
		return -1;
	}
	return 0;
}
