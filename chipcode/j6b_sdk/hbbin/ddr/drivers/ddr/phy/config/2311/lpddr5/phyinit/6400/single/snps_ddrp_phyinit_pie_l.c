/**
 * @file        snps_ddrp_phyinit_pie_l.c
 * @brief       Provide parameters used by ddr phy
 * @details     Provide parameters used by ddr phy
 * @version     v1.0.0
 * @copyright   Copyright (C) Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <common/sys_common.h>
#include <snps_ddr.h>
#include <drivers/ddr/ddr_para.h>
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
static uint32_t phyinit_pie_l_offset[] = {
	DWC_DDRPHYA_MASTER0_p0_ACSMOuterLoopRepeatCnt_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_HwtControlVal_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_FspState_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalReset_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalRun_OFFSET,
	DWC_DDRPHYA_DRTUB0_UcclkHclkEnables_OFFSET,
	DWC_DDRPHYA_APBONLY0_TDRDisable_OFFSET,
};

static uint16_t phyinit_pie_l_value[] = {
	0x000c, /* DWC_DDRPHYA_MASTER0_p0_ACSMOuterLoopRepeatCnt_OFFSET */
	0x0011, /* DWC_DDRPHYA_MASTER0_p0_HwtControlVal_OFFSET */
	0xffff, /* DWC_DDRPHYA_MASTER0_p0_FspState_OFFSET */
	0x0001, /* DWC_DDRPHYA_MASTER0_p0_ZCalReset_OFFSET */
	0x0001, /* DWC_DDRPHYA_MASTER0_p0_ZCalRun_OFFSET */
	0x0002, /* DWC_DDRPHYA_DRTUB0_UcclkHclkEnables_OFFSET */
	0x0000, /* DWC_DDRPHYA_APBONLY0_TDRDisable_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_pie_l = {
	.offset_array = (void*)phyinit_pie_l_offset,
	.value_array = (void*)phyinit_pie_l_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_pie_l_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_pie_l_offset),
};
