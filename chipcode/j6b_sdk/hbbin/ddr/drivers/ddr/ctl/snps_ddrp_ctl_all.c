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

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
struct ddr_ctrl_para ctrl_para = {
#if !defined(CONFIG_ONLY_IORETENTION)
	.get_common_config = ddrc_get_common_config,
	.get_addrmap_config = ddrc_get_addrmap_config,
	.get_time_config = ddrc_get_time_config,
	.get_time2_config = ddrc_get_time2_config,
	.get_perf_config = ddrc_get_perf_config,
	.get_after_train_config = ddrc_get_after_train_config,
#endif
#if defined(CONFIG_IORETENTION)
	.get_ioretention_reg_list = ddrc_get_ioretention_save_reg_list,
#endif
};




