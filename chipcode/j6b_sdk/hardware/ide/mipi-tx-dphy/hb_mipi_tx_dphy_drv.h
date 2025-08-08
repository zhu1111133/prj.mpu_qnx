/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_MIPI_TX_DPHY_DRV_H
#define HB_MIPI_TX_DPHY_DRV_H



#include <osal.h>
#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_tx_dphy_debug.h"

struct hobot_mipi_tx_wrap_phy_s {
	void __iomem *regs;
	osal_spinlock_t lock;
	struct device *dev;
	struct hobot_mipi_tx_dphy_hw_ops *ops;
	struct hobot_mipi_tx_dphy_state ctrl_state[MIPI_TX_DPHY_MAX_NUM][2];
	struct dentry		   	*debugfs;
	struct mipi_dphy_debug_pri_s	debug;
	int32_t port;
};

extern struct platform_driver hobot_mipi_tx_dphy_driver;

extern int32_t hobot_mipi_tx_dphy_register(int32_t type, struct hobot_mipi_tx_dphy_state *state);
extern int32_t hobot_mipi_tx_dphy_unregister(int32_t type, int32_t port);
extern int32_t hobot_mipi_tx_dphy_configure(int32_t type, int32_t port, int16_t mipiclk, int16_t lane, int16_t settle);
extern int32_t hobot_mipi_tx_dphy_reset(int32_t type, int32_t port);
extern int32_t hobot_mipi_tx_dphy_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value);
extern int32_t hobot_mipi_tx_dphy_get_freqrange(int32_t type, int32_t port, int32_t region);
extern int32_t hobot_mipi_tx_dphy_set_lanemode(int32_t type, int32_t port, int32_t value);
extern int32_t hobot_mipi_tx_dphy_get_lanemode(int32_t type, int32_t port);
extern int32_t hobot_mipi_tx_dphy_wait_srcal(int32_t type, int32_t port);
extern int32_t hobot_mipi_tx_dphy_probe_os(struct platform_device *pdev);
extern int32_t hobot_mipi_tx_dphy_remove(struct platform_device *pdev);

#endif //HB_MIPI_TX_DPHY_DRV_H