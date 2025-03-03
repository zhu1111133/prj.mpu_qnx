/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 #ifndef HB_MIPI_CSI_HOST_PANEL_H
 #define HB_MIPI_CSI_HOST_PANEL_H

 #include <drm/drm_panel.h>
 #include <drm/drm_mode.h>
 #include <drm/drm_modes.h>
#include "hb_mipi_serial_utility.h"

struct csi_host_panel {
	struct drm_panel base;
	struct device *dev;
	uint32_t port;
	bool prepared;
	bool enabled;

	struct serial_board_adapt board;

	const struct panel_desc *desc;

	struct drm_display_mode override_mode;

	enum drm_panel_orientation orientation;
};

extern struct platform_driver csi_host_simple_panel_driver;
int32_t hb_csi_panel_set_board_mode(uint32_t port, struct drm_display_mode *mode);

 #endif