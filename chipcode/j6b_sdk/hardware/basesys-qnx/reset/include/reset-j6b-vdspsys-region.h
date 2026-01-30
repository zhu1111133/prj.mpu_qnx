/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef _RESET_J6B_VDSPSYS_REGION_H
#define _RESET_J6B_VDSPSYS_REGION_H

#include <hobot_j6b_rst.h>
#include "reset_driver.h"

#define VDSPSYS_BASEADDR (0x22230000)

#define VDSPSYS_SIZE (0x10000)

/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]##violation reason SYSSW_V_8.4_02 */
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]##violation reason SYSSW_V_8.7_04 */
j6x_reset_dev vdspsys_region_devs[] = {
DECLARE_J6X_RSDEV(VDSP_VDSP0, RST_IDX_VDSP_VDSP0 , VDSPSYS_BASEADDR,
		  VDSPSYS_SIZE, 4, BIT(0U), 0, 0, NULL)
};

#endif