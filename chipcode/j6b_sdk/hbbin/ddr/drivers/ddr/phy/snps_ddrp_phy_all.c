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
#include "snps_phy_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/


/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
struct ddr_phy_para phy_para = {
#if !defined(CONFIG_ONLY_IORETENTION)
	.get_phyinit_imem = ddrphy_get_phyinit_imem,
	.get_phyinit_dmem = ddrphy_get_phyinit_dmem,
	.get_phyinit_str = ddrphy_get_phyinit_string,
	.get_phyinit_debug_level = ddrphy_get_phyinit_debug_level,
	.get_phyinit_config_head = ddrphy_get_phyinit_config_head,
	.get_phyinit_config_psloop = ddrphy_get_phyinit_config_psloop,
	.get_phyinit_config_seq0bdly = ddrphy_get_phyinit_config_seq0bdly,
	.get_phyinit_dmem_head = ddrphy_get_phyinit_dmem_head,
	.get_phyinit_pie_l = ddrphy_get_phyinit_pie_l,
	.get_phyinit_pie_m = ddrphy_get_phyinit_pie_m,
	.get_phyinit_pie_pstate_l = ddrphy_get_phyinit_pie_pstate_l,
	.get_phyinit_pie_pstate = ddrphy_get_phyinit_pie_pstate,
	.get_phyinit_pie_training = ddrphy_get_phyinit_pie_training,
	.get_phyinit_pie = ddrphy_get_phyinit_pie,
	.get_phyinit_config_optimal_pll = ddrphy_get_phyinit_config_optimal_pll,
#endif
	.get_phyinit_config_pll_fstrlock = ddrphy_get_phyinit_config_pll_fstrlock,
#if defined(CONFIG_IORETENTION)
	.get_ioretention_save_phy_reg_list = ddrphy_get_ioretention_phy_reg_list,
#endif

#if !defined(CONFIG_ONLY_IORETENTION)
#if defined(CONFIG_QUICKBOOT)
#if !(defined(CONFIG_SIGIB) && !defined(CONFIG_DIAGNOSTIC))
	.get_quickboot_imem = ddrphy_get_quickboot_imem,
#endif
	.get_quickboot_dmem = ddrphy_get_quickboot_dmem,
	.get_quickboot_str = ddrphy_get_quickboot_str,
	.get_quickboot_pub_reg_list = ddrphy_get_quickboot_pub_reg_list,
	.get_quickboot_version = ddrphy_get_quickboot_version,
#endif

#if defined(CONFIG_DIAGNOSTIC)
	.get_diags_imem = ddrphy_get_diags_imem,
	.get_diags_dmem = ddrphy_get_diags_dmem,
	.get_diags_str = ddrphy_get_diags_str,
	.get_diags_config = ddrphy_get_diags_config,
#endif
#endif
};




