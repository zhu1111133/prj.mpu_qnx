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
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_ioretention_save_reg[] = {
	0x010880,
	0x010780,
	0x010680,
	0x0106b0,
	0x010b84,
	0x020090,
	0x010000,
	0x010010,
	0x01018c,
	0x010200,
	0x000c00,
	0x000c84,
	0x000c88,
	0x010380,
	0x01038c,
	0x010390,
	0x030030,
	0x010500,
	0x010508,
	0x010510,
	0x010518,
	0x000d80,
	0x010984,
	0x010c94,
	0x010c90,
	0x010d00,
	0x000000,
	0x000004,
	0x000008,
	0x00000c,
	0x000010,
	0x000014,
	0x000018,
	0x00001c,
	0x000024,
	0x000030,
	0x000034,
	0x000038,
	0x00005c,
	0x000060,
	0x000064,
	0x000078,
	0x000080,
	0x000580,
	0x000584,
	0x000588,
	0x000590,
	0x000594,
	0x0005a0,
	0x0005a4,
	0x000600,
	0x000604,
	0x000608,
	0x00060c,
	0x000610,
	0x000650,
	0x000800,
	0x000804,
	0x010280,
	0x000d04,
	0x000d08,
	0x000d0c,
	0x000b80,
	0x000d00,
	0x030004,
	0x03000c,
	0x030010,
	0x030014,
	0x030018,
	0x03001c,
	0x030020,
	0x030024,
	0x030028,
	0x03002c,
	0x010104,
	0x010108,
	0x010118,
	0x000b00,
	0x000b04,
	0x000b08,
	0x010208,
	0x010600, //ECCCFG0
	0x010300,
	0x010180,
};
/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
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
int8_t ddrc_get_ioretention_save_reg_list(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config)
{
	/* FIXME: add lpddr4 */
	if (input->ddr_type != (uint8_t)LPDDR5) {
		return -1;
	}
	if (input->freq != (uint32_t)FREQ_6400) {
		return -1;
	}

	if (input->freq == (uint32_t)FREQ_6400) {
		config->offset_array = ddrctl_ioretention_save_reg;
		config->value_array = NULL;
		config->array_size = (uint32_t)ARRAY_SIZE(ddrctl_ioretention_save_reg);
	} else {
		return -1;
	}

	return 0;
}
