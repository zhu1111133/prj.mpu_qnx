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
#include "snps_sys_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
struct ddr_sys_para sys_para = {
	.get_byte_swizzle_config = sys_get_byte_swap_config,
	.get_dqsel_config = sys_get_dqsel_config,
	.sys_parser_adc_func = sys_parser_adc,
	.sys_get_inline_ecc = sys_set_inline_ecc_config,
	.sys_get_ssmod = sys_get_ssmod_config,
	.sys_get_ddr_check_config = sys_get_ddr_check_config,
	.sys_ddr_check_max_fail_callback = sys_ddr_check_max_fail_callback,
};




