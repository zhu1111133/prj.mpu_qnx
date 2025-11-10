/*
 * Copyright (C) 2020 Horizon Robotics
 *
 * Zhu Xin <xin01.zhu@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#ifndef _RESET_J6B_CPUSYS_REGION_H
#define _RESET_J6B_CPUSYS_REGION_H

#include <hobot_j6b_rst.h>
#include "reset_driver.h"

#define CPUSYS_MP4_BASEADDR    (0x21030000)
#define CPUSYS_SIZE        (0x10000)

#define CPUSYS_WDT_PAUSE   (0x0)
#define CPUSYS_WDT_RESET   (0x4)

#define CPUSYS_WDT_PAUSE0  (BIT(0))
#define CPUSYS_WDT_PAUSE1  (BIT(1))
#define CPUSYS_WDT_PAUSE2  (BIT(2))
#define CPUSYS_WDT_PAUSE3  (BIT(3))

#define CPUSYS_WDT_RESET0  (BIT(0))
#define CPUSYS_WDT_RESET1  (BIT(1))
#define CPUSYS_WDT_RESET2  (BIT(2))
#define CPUSYS_WDT_RESET3  (BIT(3))

/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]##violation reason SYSSW_V_8.4_02 */
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]##violation reason SYSSW_V_8.7_04 */
j6x_reset_dev cpusys_region_devs[] = {
DECLARE_J6X_RSDEV(mp4_wdt_pause0, RST_IDX_CPU0_WWDT_PAUSE0,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_PAUSE, CPUSYS_WDT_PAUSE0, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_pause1, RST_IDX_CPU0_WWDT_PAUSE1,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_PAUSE, CPUSYS_WDT_PAUSE1, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_pause2, RST_IDX_CPU0_WWDT_PAUSE2,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_PAUSE, CPUSYS_WDT_PAUSE2, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_pause3, RST_IDX_CPU0_WWDT_PAUSE3,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_PAUSE, CPUSYS_WDT_PAUSE3, false, 0, NULL)

DECLARE_J6X_RSDEV(mp4_wdt_reset0, RST_IDX_CPU0_WWDT_0,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_RESET, CPUSYS_WDT_RESET0, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_reset1, RST_IDX_CPU0_WWDT_1,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_RESET, CPUSYS_WDT_RESET1, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_reset2, RST_IDX_CPU0_WWDT_2,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_RESET, CPUSYS_WDT_RESET2, false, 0, NULL)
DECLARE_J6X_RSDEV(mp4_wdt_reset3, RST_IDX_CPU0_WWDT_3,
			CPUSYS_MP4_BASEADDR, CPUSYS_SIZE,
			CPUSYS_WDT_RESET, CPUSYS_WDT_RESET3, false, 0, NULL)

};

#endif