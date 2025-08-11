/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_TX_DPHY_DEBUG_H
#define HB_MIPI_TX_DPHY_DEBUG_H
#ifdef __linux__
#include <linux/types.h>
#endif
#include "hb_mipi_common.h"

struct hobot_mipi_tx_wrap_phy_params_s {
	uint32_t	tx_fixed_lane_rate;
	uint32_t	tx_shadow_control;
	uint32_t	dsi_tx_shadow_control;
	uint32_t	clkprepare;
	uint32_t	clkzero;
	uint32_t	dataprepare;
	uint32_t	datazero;
};
struct mipi_dphy_debug_pri_s {
	uint32_t			id;
	uint32_t			trace_log;
	struct hobot_mipi_tx_wrap_phy_params_s param;
};

extern struct mipi_dphy_debug_pri_s *g_dphy_debug;

struct dentry *mipi_tx_dphy_create_debugfs(struct mipi_dphy_debug_pri_s *debug);
#endif //HB_MIPI_CSI_DEVICE_DEBUG_H
