/**
 * @file        snps_ddrp_phyinit_pie_pstate_l.c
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
static uint32_t phyinit_pie_pstate_l_offset[] = {
	DWC_DDRPHYA_INITENG0_p0_Seq0BGPR4_p0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BGPR5_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_SingleEndedMode_p0_OFFSET,
	DWC_DDRPHYA_AC0_p0_OdtImpedanceDIFF0T_p0_OFFSET,
	DWC_DDRPHYA_AC0_p0_OdtImpedanceDIFF0C_p0_OFFSET,
	DWC_DDRPHYA_AC1_p0_OdtImpedanceDIFF0T_p0_OFFSET,
	DWC_DDRPHYA_AC1_p0_OdtImpedanceDIFF0C_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllCtrl5_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllCtrl6_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ACSMWckFreeRunMode_p0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BGPR2_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ACSMRptCntOverride_p0_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_RxClkCntl1_p0_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_RxClkCntl1_p0_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_RxClkCntl1_p0_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_RxClkCntl1_p0_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_RxReplicaCtl04_p0_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_RxReplicaCtl04_p0_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_RxReplicaCtl04_p0_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_RxReplicaCtl04_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_HwtLpCsEnA_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BGPR14_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_HwtLpCsEnB_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_Seq0BGPR15_p0_OFFSET,
};

static uint16_t phyinit_pie_pstate_l_value[] = {
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_Seq0BGPR4_p0_OFFSET */
	0xff00, /* DWC_DDRPHYA_INITENG0_p0_Seq0BGPR5_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_MASTER0_p0_SingleEndedMode_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_AC0_p0_OdtImpedanceDIFF0T_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_AC0_p0_OdtImpedanceDIFF0C_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_AC1_p0_OdtImpedanceDIFF0T_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_AC1_p0_OdtImpedanceDIFF0C_p0_OFFSET */
	0x2c0f, /* DWC_DDRPHYA_MASTER0_p0_PllCtrl5_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_MASTER0_p0_PllCtrl6_p0_OFFSET */
	0x0001, /* DWC_DDRPHYA_MASTER0_p0_ACSMWckFreeRunMode_p0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_Seq0BGPR2_p0_OFFSET */
	0x0096, /* DWC_DDRPHYA_MASTER0_p0_ACSMRptCntOverride_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE0_p0_RxClkCntl1_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE1_p0_RxClkCntl1_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE2_p0_RxClkCntl1_p0_OFFSET */
	0x0000, /* DWC_DDRPHYA_DBYTE3_p0_RxClkCntl1_p0_OFFSET */
	0x000a, /* DWC_DDRPHYA_DBYTE0_p0_RxReplicaCtl04_p0_OFFSET */
	0x000a, /* DWC_DDRPHYA_DBYTE1_p0_RxReplicaCtl04_p0_OFFSET */
	0x000a, /* DWC_DDRPHYA_DBYTE2_p0_RxReplicaCtl04_p0_OFFSET */
	0x000a, /* DWC_DDRPHYA_DBYTE3_p0_RxReplicaCtl04_p0_OFFSET */
	0x0001, /* DWC_DDRPHYA_MASTER0_p0_HwtLpCsEnA_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_Seq0BGPR14_p0_OFFSET */
	0x0001, /* DWC_DDRPHYA_MASTER0_p0_HwtLpCsEnB_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_Seq0BGPR15_p0_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_pie_pstate_l = {
	.offset_array = (void*)phyinit_pie_pstate_l_offset,
	.value_array = (void*)phyinit_pie_pstate_l_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_pie_pstate_l_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_pie_pstate_l_offset),
};
