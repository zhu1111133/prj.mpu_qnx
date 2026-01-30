/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_DRV_H
#define HB_IDU_DRV_H
#ifdef __linux__
#include <linux/device.h>
#include <linux/types.h>
#include <linux/version.h>
#include <linux/mm_types.h>

#include <drm/drm_modes.h>
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 5, 0)
#include <drm/drm.h>
#endif
#endif

#include "hb_idu_type.h"
#ifdef __linux__
#include "hb_idu_common.h"
#include "hb_idu_plane.h"
#include "hb_idu_crtc.h"
#endif
#include "hb_idu_hw.h"

struct hb_dc_plane {
	enum dc_hw_plane_id id;
};

struct hb_dc {
	struct device *dev;
	struct hb_crtc *crtc[DC_DISPLAY_NUM];
	struct dc_hw *hw;
	struct hb_dc_info *info;
	uint32_t irq;
	uint32_t port;
	bool first_frame;
	uint32_t frame_time_ms;
	struct hb_dc_plane planes[IDU_CHANNEL_NUM];
#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
	struct hb_writeback_connector *writeback;
#endif
};

extern struct platform_driver dc_platform_driver;

#endif /* HB_IDU_DRV_H */
