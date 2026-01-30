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
#include "interface/sys_console.h"
#include "ddrp_api.h"
#include "snps_sys_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

uint32_t g_inline_ecc_config = 0x7;
uint8_t g_inline_ecc_enable = 0x0;

uint8_t sys_set_inline_ecc_config(uint32_t input_inline_ecc)
{
	uint8_t ddrp_inline_ecc_on = 0;

#if defined(CONFIG_INLINE_ECC)
	ddrp_inline_ecc_on = CONFIG_INLINE_ECC;
#endif

	g_inline_ecc_config = input_inline_ecc;

	if ((input_inline_ecc & 0x7U) == 0x4U)
		g_inline_ecc_enable = 1;
	else if ((input_inline_ecc & 0x7U) == 0x0U)
		g_inline_ecc_enable = 0;
	else if ((input_inline_ecc & 0x7U) == 0x7U)
		g_inline_ecc_enable = ddrp_inline_ecc_on;
	else {
		/* do nothing */
	}

	return g_inline_ecc_enable;
}
