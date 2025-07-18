/**
 * @file        snps_ddrp_ctl_ctrl.c
 * @brief       DDR parameters related to control
 * @details     Provides basic control parameters related to DDR initialization parameters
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
#include "drivers/interface/sys_console.h"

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
 ************************* Function Definition  **********************
 *********************************************************************/

extern const struct ddr_phy_offset_value diags_dmem_lpddr5_pair;
/**
 * @NO{S03E04C02U0172}
 * @ASIL{D}
 * @brief Get ddrctl control parameter
 * @return A pointer for ddrctl control parameter
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
int8_t ddrphy_get_diags_dmem(struct ddr_para_input* input, struct ddr_phy_offset_value* config)
{
	if (input == NULL || config == NULL) {
		return -1;
	}

	if (IS_LPDDR5((uint32_t)input->ddr_type)) {
		*config = diags_dmem_lpddr5_pair;
	} else {
		return -1;
	}

	return 0;
}
