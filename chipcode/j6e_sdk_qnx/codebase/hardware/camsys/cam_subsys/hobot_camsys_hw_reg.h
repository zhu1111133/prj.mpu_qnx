/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef HOBOT_CAMSYS_HW_REG_H
#define HOBOT_CAMSYS_HW_REG_H

#include "vio_hw_common_api.h"
#ifdef __QNX__
#include "regmap.h"
#endif

enum cam_subsys_reg {
	TX0_FUN_SEL,
	TX1_FUN_SEL,
	NOC_IDLE_STATUS,
	NUM_OF_CAM_REG,
};

enum cam_subsys_field{
	IDU1_NOC_IDLEACK,
	IDU1_NOC_IDLE,
	IDU1_NOC_IDLEREQ,
	IDU0_NOC_IDLEACK,
	IDU0_NOC_IDLE,
	IDU0_NOC_IDLEREQ,
	CPEL_NOC_IDLEACK,
	CPEL_NOC_IDLE,
	CPEL_NOC_IDLEREQ,
	NUM_OF_CAM_FIELD,
};

enum cpe_top_reg {
	NOC_CTRL,
	MNR_ISP_WT_CTRL,
	MNR_ISP_WT_THRES,
	PASSWD,
	RX_DIAG_MASK,
	MISSION_9_MASK,
	MISSION_9_SET,
	MISSION_9_ST,
	NUM_OF_CPE_TOP_REG,
};

enum cpe_top_field{
	YNR_NOC_IDLE,
	YNR_NOC_IDLEACK,
	PYM_NOC_IDLE,
	PYM_NOC_IDLEACK,
	ISP_NOC_IDLE,
	ISP_NOC_IDLEACK,
	CIM_NOC_IDLE,
	CIM_NOC_IDLEACK,
	YNR_NOC_IDLEREQ,
	PYM_NOC_IDLEREQ,
	ISP_NOC_IDLEREQ,
	CIM_NOC_IDLEREQ,
	MNR_ISP_SW_RST,
	NUM_OF_CPE_FIELD,
};

enum cpe_lite_reg {
	CPEL_NOC_CTRL,
	CPEL_PASSWD,
	CPEL_RX_DIAG_MASK,
	CPEL_RX1_DIAG_MASK,
	CPEL_MISSION_1_MASK,
	CPEL_MISSION_1_SET,
	CPEL_MISSION_1_ST,
	CPEL_MISSION_2_MASK,
	CPEL_MISSION_2_SET,
	CPEL_MISSION_2_ST,
	NUM_OF_CPEL_REG,
};

enum cpe_lite_field{
	CIML_NOC_IDLE,
	CIML_NOC_IDLEACK,
	GDC_NOC_IDLE,
	GDC_NOC_IDLEACK,
	PYML_NOC_IDLE,
	PYML_NOC_IDLEACK,
	STH_NOC_IDLE,
	STH_NOC_IDLEACK,
	CIML_NOC_IDLEREQ,
	GDC_NOC_IDLEREQ,
	PYML_NOC_IDLEREQ,
	STH_NOC_IDLEREQ,
	NUM_OF_CPEL_FIELD,
};
#endif //__HOBOT_CAMSYS_HW_REG_H__
