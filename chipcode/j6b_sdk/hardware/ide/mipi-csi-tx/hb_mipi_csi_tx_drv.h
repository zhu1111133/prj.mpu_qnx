/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_MIPI_CSI_TX_H
#define HOBOT_MIPI_CSI_TX_H

#ifdef __linux__
#include <drm/drm_bridge.h>
#include <drm/drm_encoder.h>
#endif

#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_csi_device.h"

#define DRIVER_NAME "hobot-mipi-csi-tx"

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define encoder_to_csi(encoder) container_of(encoder, struct hobot_mipi_csi_tx_s, encoder)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define connector_to_csi(connector) container_of(connector, struct hobot_mipi_csi_tx_s, connector)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define cfg_to_priv(cfg) container_of(cfg, struct mipi_csi_dev_priv_s, cfg)


enum mipi_csi_tx_clk_t {
	HOBOT_MIPI_CSI_TX_CFGCLK = 0U,
	HOBOT_MIPI_CSI_TX_REFCLK,
	HOBOT_MIPI_CSI_TX_IPICLK,
	HOBOT_MIPI_CSI_TX_CLK_NUM,
};

struct hobot_mipi_csi_tx_s {
#ifdef __linux__
	struct drm_encoder	    encoder;
	struct drm_connector	    connector;
	struct drm_display_mode	    mode;
	struct drm_bridge	   *bridge;
	struct drm_panel	   *panel;
#endif
	struct device		   *dev;
	int32_t			    port;
	struct mipi_csi_dev_priv_s *priv_data;
};

extern struct platform_driver hobot_mipi_csi_tx_driver;
extern int32_t hobot_mipi_csi_tx_probe_os(struct platform_device *pdev);
#endif //HOBOT_MIPI_CSI_TX_H