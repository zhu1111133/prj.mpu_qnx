/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VIDEOSYS_HW_REG_H
#define HOBOT_VIDEOSYS_HW_REG_H
#ifdef __linux__
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#else
#include "regmap.h"
#endif

#include "videosys_hw_common_api.h"

#define VIDEOSYS_RST_NEED_REQ_IDLE

enum videosys_reg {
	/*VIDEO_SYS*/
	MEM_CFG_REGISTER00,
	MEM_CFG_REGISTER01,
	MEM_CFG_REGISTER02,
	CLK_GATE_EN,
	SOFT_RST_EN,
	VPU_ADDR_CFG_00,
	VPU_ADDR_CFG_01,
	VPU_ADDR_CFG_02,
	VPU_ADDR_CFG_03,
	JPG_ADDR_CFG_00,
	JPG_ADDR_CFG_01,
	JPG_ADDR_CFG_02,
	JPG_ADDR_CFG_03,
	VIDEO_LITE_MMU_EN,
	NUM_OF_VIDEOSYS_REG,
};

enum videosys_field {
	VIDEOSYS_F_CGM_VIO_NOC_EN,
	VIDEOSYS_F_CGM_VIO_JPEG_EN,
	VIDEOSYS_F_CGM_VIO_VPU_EN,
	VIDEOSYS_F_VIDEO_CORE_SOFT_RST_EN,
	VIDEOSYS_F_VIDEO_AXI_SOFT_RST_EN,
	VIDEOSYS_F_MJPEG_CORE_SOFT_RST_EN,
	VIDEOSYS_F_MJPEG_AXI_SOFT_RST_EN,
	NUM_OF_VIDEOSYS_FIELD,
};

int32_t videosys_module_reset(struct regmap *regmap, uint32_t modules);

#endif //HOBOT_VIDEOSYS_HW_REG_H
