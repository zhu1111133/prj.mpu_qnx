/**
 * @file        snps_ddrp_phyinit_pie_m.c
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
static uint32_t phyinit_pie_m_offset[] = {
	DWC_DDRPHYA_DRTUB0_PieInitVecSel_OFFSET,
	DWC_DDRPHYA_DRTUB0_PieInitVecSelB_OFFSET,
	DWC_DDRPHYA_DRTUB0_PieInitVecSelC_OFFSET,
	DWC_DDRPHYA_DRTUB0_PieVecCfg_OFFSET,
	DWC_DDRPHYA_DRTUB0_PieVecCfg1_OFFSET,
	DWC_DDRPHYA_DRTUB0_PieVecCfg2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag3_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag4_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag5_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag7_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag8_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag9_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag6_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag11_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag15_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag10_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag12_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag13_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_FspSkipList_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_FspSkipList1_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_FspSkipList2_OFFSET,
};

static uint16_t phyinit_pie_m_value[] = {
	0x5061, /* DWC_DDRPHYA_DRTUB0_PieInitVecSel_OFFSET */
	0x7098, /* DWC_DDRPHYA_DRTUB0_PieInitVecSelB_OFFSET */
	0x0000, /* DWC_DDRPHYA_DRTUB0_PieInitVecSelC_OFFSET */
	0xbedc, /* DWC_DDRPHYA_DRTUB0_PieVecCfg_OFFSET */
	0xb0db, /* DWC_DDRPHYA_DRTUB0_PieVecCfg1_OFFSET */
	0x0000, /* DWC_DDRPHYA_DRTUB0_PieVecCfg2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag0_OFFSET */
	0x07ff, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag1_OFFSET */
	0x0668, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag2_OFFSET */
	0x7910, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag3_OFFSET */
	0x355e, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag4_OFFSET */
	0xcbb5, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag5_OFFSET */
	0xffff, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag7_OFFSET */
	0x0710, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag8_OFFSET */
	0x7800, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag9_OFFSET */
	0x2ee8, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag6_OFFSET */
	0x7e10, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag11_OFFSET */
	0xfeef, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag15_OFFSET */
	0xff9f, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag10_OFFSET */
	0xffff, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag12_OFFSET */
	0xff10, /* DWC_DDRPHYA_INITENG0_p0_Seq0BDisableFlag13_OFFSET */
	0x27f7, /* DWC_DDRPHYA_MASTER0_p0_FspSkipList_OFFSET */
	0x2108, /* DWC_DDRPHYA_MASTER0_p0_FspSkipList1_OFFSET */
	0x2108, /* DWC_DDRPHYA_MASTER0_p0_FspSkipList2_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_pie_m = {
	.offset_array = (void*)phyinit_pie_m_offset,
	.value_array = (void*)phyinit_pie_m_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_pie_m_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_pie_m_offset),
};
