
#include <stdint.h>
#include <common/sys_common.h>
#include "drivers/ddr/ddr_para.h"
#include <snps_ddr.h>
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
static uint32_t phyinit_config_pll_fstrlock_offset[] = {
	DWC_DDRPHYA_MASTER0_p0_PllCtrl1_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllCtrl4_p0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllUPllProg0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllUPllProg1_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllUPllProg2_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_PllUPllProg3_OFFSET,
};

static uint16_t phyinit_config_pll_fstrlock_value[] = {
	0x1c7c,  //  DWC_DDRPHYA_MASTER0_p0_PllCtrl1_p0_OFFSET,
	0x1c7c,  //  DWC_DDRPHYA_MASTER0_p0_PllCtrl4_p0_OFFSET,
	0x2531,  //  DWC_DDRPHYA_MASTER0_p0_PllUPllProg0_OFFSET,
	0x1800,  //  DWC_DDRPHYA_MASTER0_p0_PllUPllProg1_OFFSET,
	0x0003,  //  DWC_DDRPHYA_MASTER0_p0_PllUPllProg2_OFFSET,
	0x0000,  //  DWC_DDRPHYA_MASTER0_p0_PllUPllProg3_OFFSET,
};

const struct ddr_phy_offset_value phyinit_config_pll_fstrlock_lpddr5 = {
	.offset_array = (void*)phyinit_config_pll_fstrlock_offset,
	.value_array = (void*)phyinit_config_pll_fstrlock_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_config_pll_fstrlock_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_config_pll_fstrlock_offset),
};
