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
#include "snps_ctl_api.h"
#include "snps_phy_api.h"
#include "snps_sys_api.h"
#include "ddrp_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddr_config_para ddrp_para = {
	.ctrl_para_ptr = &ctrl_para,
	.phy_para_ptr = &phy_para,
	.sys_para_ptr = &sys_para,
};

int32_t ddrp_get_para(struct ddr_config_para** para)
{
	if (para == NULL) {
		return -1;
	}

	*para = &ddrp_para;
	return 0;
}


