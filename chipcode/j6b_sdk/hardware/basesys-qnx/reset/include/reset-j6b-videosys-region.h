/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef _RESET_J6B_VIDEOSYS_REGION_H
#define _RESET_J6B_VIDEOSYS_REGION_H

#include <hobot_j6b_rst.h>
#include "reset_driver.h"

#define VIDEOSYS_BASEADDR (0x23810000)
#define VIDEOSYS_SIZE (0x1000)

#define VIDEOSYS_VPU_IDLE_BASEADDR (0x25A90000)
#define VIDEOSYS_VPU_IDLE_SIZE (0x400)


static j6x_reset_idle pmu_video_vpu_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE_FLAGS(pmu_video_vpu_idle, video_vpu,
			     VIDEOSYS_VPU_IDLE_BASEADDR, VIDEOSYS_VPU_IDLE_SIZE,
			     0x280, (uint32_t)(BIT(1U) | BIT(0U)),
			     0x284, (uint32_t)(BIT(3U) | BIT(0U)), IDLE_FLAGS_REQ_REVERT),
};

/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]##violation reason SYSSW_V_8.4_02 */
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]##violation reason SYSSW_V_8.7_04 */
j6x_reset_dev videosys_region_devs[] = {
DECLARE_J6X_RSDEV(VIDEO_VPU, RST_IDX_VIDEO_VPU, VIDEOSYS_BASEADDR,
		  VIDEOSYS_SIZE, 4, BIT(0U), 1, 1, pmu_video_vpu_idle)
};

#endif