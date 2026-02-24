/**
 * @file        snps_ddrp_phyinit_config_head.c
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
static uint32_t phyinit_config_head_offset[] = {
	DWC_DDRPHYA_APBONLY0_NeverGateAcCsrClock_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PhyPerfCtrEnable_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalRZN_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalRate_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalCompVref_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_VrefDacRefCtl_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalBaseCtrl_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ZCalCompCtrl_OFFSET,
	DWC_DDRPHYA_AC0_p0_DFIPHYUPD_OFFSET,
	DWC_DDRPHYA_AC1_p0_DFIPHYUPD_OFFSET,
	DWC_DDRPHYA_AC0_p0_PClkAcLnDis_OFFSET,
	DWC_DDRPHYA_AC0_p0_DfiClkAcLnDis_OFFSET,
	DWC_DDRPHYA_AC0_p0_AcLnDisable_OFFSET,
	DWC_DDRPHYA_AC1_p0_PClkAcLnDis_OFFSET,
	DWC_DDRPHYA_AC1_p0_DfiClkAcLnDis_OFFSET,
	DWC_DDRPHYA_AC1_p0_AcLnDisable_OFFSET,
	DWC_DDRPHYA_DRTUB0_ArcPmuEccCtl_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_PptCtlStatic_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_PptCtlStatic_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_PptCtlStatic_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_PptCtlStatic_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat1_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat2_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat3_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat4_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat5_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat6_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat7_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat9_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat10_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat11_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat13_OFFSET,
	DWC_DDRPHYA_DRTUB0_DfiFreqXlat15_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_DxRxPowerDown_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_DxRxPowerDown_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_DxRxPowerDown_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_DxRxPowerDown_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_DfiMode_OFFSET,
};

static uint16_t phyinit_config_head_value[] = {
	0x0000, /* DWC_DDRPHYA_APBONLY0_NeverGateAcCsrClock_OFFSET */
	0x00ff, /* DWC_DDRPHYA_MASTER0_p0_PhyPerfCtrEnable_OFFSET */
	0x0808, /* DWC_DDRPHYA_MASTER0_p0_ZCalRZN_OFFSET */
	0x0009, /* DWC_DDRPHYA_MASTER0_p0_ZCalRate_OFFSET */
	0x0026, /* DWC_DDRPHYA_MASTER0_p0_ZCalCompVref_OFFSET */
	0x0000, /* DWC_DDRPHYA_MASTER0_p0_VrefDacRefCtl_OFFSET */
	0x0003, /* DWC_DDRPHYA_MASTER0_p0_ZCalBaseCtrl_OFFSET */
	0x0000, /* DWC_DDRPHYA_MASTER0_p0_ZCalCompCtrl_OFFSET */
	0x0037, /* DWC_DDRPHYA_AC0_p0_DFIPHYUPD_OFFSET */
	0x0037, /* DWC_DDRPHYA_AC1_p0_DFIPHYUPD_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC0_p0_PClkAcLnDis_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC0_p0_DfiClkAcLnDis_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC0_p0_AcLnDisable_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC1_p0_PClkAcLnDis_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC1_p0_DfiClkAcLnDis_OFFSET */
	0x0280, /* DWC_DDRPHYA_AC1_p0_AcLnDisable_OFFSET */
	0x0000, /* DWC_DDRPHYA_DRTUB0_ArcPmuEccCtl_OFFSET */
	0x091d, /* DWC_DDRPHYA_DBYTE0_p0_PptCtlStatic_OFFSET */
	0x0911, /* DWC_DDRPHYA_DBYTE1_p0_PptCtlStatic_OFFSET */
	0x0911, /* DWC_DDRPHYA_DBYTE2_p0_PptCtlStatic_OFFSET */
	0x091d, /* DWC_DDRPHYA_DBYTE3_p0_PptCtlStatic_OFFSET */
	0x6000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat1_OFFSET */
	0x00a9, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat2_OFFSET */
	0x8000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat3_OFFSET */
	0x0005, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat4_OFFSET */
	0x4000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat5_OFFSET */
	0x0002, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat6_OFFSET */
	0xf000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat7_OFFSET */
	0x6000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat9_OFFSET */
	0x00a9, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat10_OFFSET */
	0x8000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat11_OFFSET */
	0x4000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat13_OFFSET */
	0xf000, /* DWC_DDRPHYA_DRTUB0_DfiFreqXlat15_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE0_p0_DxRxPowerDown_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE1_p0_DxRxPowerDown_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE2_p0_DxRxPowerDown_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE3_p0_DxRxPowerDown_OFFSET */
	0x0003, /* DWC_DDRPHYA_MASTER0_p0_DfiMode_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_config_head = {
	.offset_array = (void*)phyinit_config_head_offset,
	.value_array = (void*)phyinit_config_head_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_config_head_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_config_head_offset),
};
