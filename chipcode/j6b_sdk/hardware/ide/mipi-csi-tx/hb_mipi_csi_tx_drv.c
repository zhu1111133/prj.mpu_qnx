/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/component.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/filter.h>
#include <linux/ioport.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_graph.h>
#include <linux/platform_device.h>
#include <linux/stddef.h>
#include <linux/types.h>
#include <linux/of_device.h>
#include <linux/media-bus-format.h>
#include <linux/pm_runtime.h>

#include <drm/drm_bridge.h>
#include <drm/drm_connector.h>
#include <drm/drm_device.h>
#include <drm/drm_encoder.h>
#include <drm/drm_mode.h>
#include <drm/drm_of.h>
#include <drm/drm_print.h>
#include <drm/drm_panel.h>
#include <drm/drm_modeset_helper_vtables.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_atomic_state_helper.h>
#include <drm/drm_modes.h>

#include "hb_ide_drv.h"
#include "hb_idu_crtc.h"
#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_csi_tx_drv.h"
#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_csi_device_debug.h"
#include "hobot-panel/hb_mipi_csi_host_panel.h"
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
#include "hb_ide_wrapper_drv.h"
#endif
#include "hobot_camsys_ops.h"
#ifdef CONFIG_HOBOT_CHIP_J5
static const char *hobot_mipi_csi_tx_cfgclk_name[] = {
	"cam_dphy_cfg_tx0",
	"cam_dphy_cfg_tx1",
};

static const char *hobot_mipi_csi_tx_refclk_name[] = {
	"cam_dphy_ref_tx0",
	"cam_dphy_ref_tx1",
};
#endif

#define DEFAULT_TX_SEL_IDI_VC_MASK 0x1C
static int32_t hobot_mipi_csi_tx_connector_set_property(
	struct drm_connector *connector, struct drm_connector_state *state,
	struct drm_property *tx_property, uint64_t val)
{
	return 0;
}

static int32_t hobot_mipi_csi_tx_connector_get_property(
	struct drm_connector *connector,
	const struct drm_connector_state *state, struct drm_property *tx_property,
	uint64_t *val)
{
	return 0;
}

static int32_t
hobot_mipi_csi_tx_connector_get_modes(struct drm_connector *connector)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_csi_tx_s *csi_tx = connector_to_csi(connector);
	struct drm_panel *panel = csi_tx->panel;

	return drm_panel_get_modes(panel, connector);
}

static void
hobot_mipi_csi_drm_connector_destroy(struct drm_connector *connector)
{
	drm_connector_unregister(connector);
	drm_connector_cleanup(connector);
}

static enum drm_connector_status
hobot_mipi_csi_detect(struct drm_connector *connector, bool force)
{
	return connector_status_connected;
}

static int32_t mipi_csi_tx_pixel_format_to_datatype_bpp(uint32_t fmt, uint32_t *datatype, uint32_t *bpp)
{
	int32_t ret = 0;

	switch (fmt) {
		case MEDIA_BUS_FMT_RGB888_1X24:
			*datatype = (uint32_t)MIPI_CSI2_DT_RGB888;
			*bpp = 24;
			break;
		case MEDIA_BUS_FMT_UYVY8_1X16:
		case MEDIA_BUS_FMT_YUYV8_1X16:
			*datatype = (uint32_t)MIPI_CSI2_DT_YUV422_8;
			*bpp = 16;
			break;
		default:
			ret = -EINVAL;
			break;
	}

	return ret;
}

static void mipi_csi_tx_cal_mipiclk(struct mipi_csi_dev_cfg_t *cfg)
{
	uint64_t cal_clk;
	cal_clk = (uint64_t)cfg->linelenth*cfg->framelenth*cfg->bpp*cfg->fps;
	cfg->mipiclk = (uint16_t)(cal_clk/1000U/1000U); //convert to Mbps
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_csi_tx_mode_print(struct mipi_csi_dev_cfg_t *cfg)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct mipi_csi_dev_priv_s *csi_priv = cfg_to_priv(cfg);
	struct device* dev = csi_priv->cur_dev;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "MIPI CSI TX Configure:\n");
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tmode: %dx%d@%dHZ\n", cfg->width, cfg->height,cfg->fps);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tdatatype: %d\n", cfg->datatype);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tlanes: %d\n", cfg->lanes);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tlinelenth: %d\n", cfg->linelenth);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tframelenth: %d\n", cfg->framelenth);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tipi_lines: %d\n", cfg->ipi_lines);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tmipiclk: %d\n", cfg->mipiclk);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "\tvpg: %d\n", cfg->vpg);


}

static int32_t hobot_mipi_csi_tx_mode_set(struct drm_encoder *encoder)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_csi_tx_s *csi_tx = encoder_to_csi(encoder);
	struct hb_crtc_state *state = to_hb_crtc_state(encoder->crtc->state);
	struct drm_display_mode *mode = &csi_tx->mode;
	struct mipi_csi_dev_cfg_t *cfg = &csi_tx->priv_data->cfg;
	int32_t ret = 0;

	/* default config for J6 */
	cfg->lanes = 4;
	cfg->channel_num=1;
	drm_mode_debug_printmodeline(mode);

	cfg->width = mode->hdisplay;
	cfg->height = mode->vdisplay;
	cfg->linelenth = mode->htotal;
	cfg->framelenth = mode->vtotal;
	cfg->fps = (uint16_t)drm_mode_vrefresh(mode);
	ret = mipi_csi_tx_pixel_format_to_datatype_bpp(state->output_fmt, &cfg->datatype, &cfg->bpp);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "No match output_fmt%d [%d]\n", state->output_fmt, ret);
		return ret;
	}
#ifdef CONFIG_HOBOT_CHIP_J5
	cfg->ipi_lines = mode->vtotal - mode->vsync_start + mode->vdisplay + 1U;
#else
	cfg->ipi_lines = mode->vtotal;
#endif
	cfg->vpg = 0;
	cfg->lpclk_mode = 1;
	mipi_csi_tx_cal_mipiclk(cfg);
	mipi_csi_tx_mode_print(cfg);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void hobot_mipi_csi_encoder_enable(struct drm_encoder *encoder)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_csi_tx_s *csi_tx = encoder_to_csi(encoder);
	struct device *dev = csi_tx->dev;
	struct mipi_csi_dev_priv_s *priv;
	struct mipi_csi_device_ops *ops;
	int32_t port = csi_tx->port;
	int32_t ret;

	if (csi_tx->priv_data == NULL) {
		DRM_ERROR("csi device is not register.\n");
		return;
	}

	priv = csi_tx->priv_data;
	ops = &priv->ops;
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS],  ## violation reason SYSSW_V_11.9_01
	if (csi_tx->panel) {
		drm_panel_enable(csi_tx->panel);
	}

#ifndef CONFIG_DISP_SPARKLER_DEBUG
	ret = mipi_csi_clock_configure(priv, priv->refclk, MIPI_CSI_TX_REFCLK_MHZ);
	if (0 != ret) {
		DRM_DEV_ERROR(dev, "REFCLK init failed[%d].\n", ret);
		return;
	}
#endif

	hobot_mipi_csi_tx_mode_set(encoder);
	if (NULL == ops->init || NULL == ops->start) {
		DRM_DEV_ERROR(dev, "No available tx ops.\n");
		return;
	}

	camsys_set_tx_fun((uint32_t)port, DEFAULT_TX_SEL_IDI_VC_MASK);

	ret = ops->init(port, priv->regs, NULL, &priv->cfg);
	if (0 != ret) {
		DRM_DEV_ERROR(dev, "Encoder %s init failed[%d].\n", encoder->name, ret);
		return;
	}

	ret = ops->conn_start(port, priv->regs, &priv->cfg);
	if (0 != ret) {
		DRM_DEV_ERROR(dev, "Encoder %s start failed[%d].\n", encoder->name, ret);
		return;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_tx->priv_data->cfg.enable = 1;
}

static void hobot_mipi_csi_encoder_disable(struct drm_encoder *encoder)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_csi_tx_s *csi_tx = encoder_to_csi(encoder);
	int32_t ret;

	if (csi_tx->priv_data == NULL) {
		DRM_ERROR("csi device is not register.\n");
		return;
	}

	if (NULL == csi_tx->priv_data->ops.stop) {
		DRM_DEV_ERROR(csi_tx->dev, "No available tx ops.\n");
		return;
	}
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS],  ## violation reason SYSSW_V_11.9_01
	if (csi_tx->panel) {
		drm_panel_disable(csi_tx->panel);
	}

	ret = csi_tx->priv_data->ops.stop(csi_tx->port, csi_tx->priv_data->regs);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "Encoder %s stop failed[%d].\n", encoder->name, ret);
		return;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_tx->priv_data->cfg.enable = 0;
}

static int32_t hobot_mipi_csi_encoder_atomic_check(struct drm_encoder *encoder,
				 struct drm_crtc_state *crtc_state,
				 struct drm_connector_state *conn_state)
{
	struct hb_crtc_state *state = to_hb_crtc_state(crtc_state);
	struct drm_connector *connector = conn_state->connector;
	struct drm_display_info *info = &connector->display_info;
	uint32_t bus_format;

	if (info->num_bus_formats)
		bus_format = info->bus_formats[0];
	else
		bus_format = MEDIA_BUS_FMT_RBG888_1X24;
	state->output_fmt = bus_format;

	return 0;
}

static void hobot_mipi_csi_tx_encoder_mode_set(struct drm_encoder *encoder,
				 struct drm_display_mode *mode,
				 struct drm_display_mode *adj_mode)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_csi_tx_s *csi_tx = encoder_to_csi(encoder);

	drm_mode_copy(&csi_tx->mode, adj_mode);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	hb_csi_panel_set_board_mode(csi_tx->port, adj_mode);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_encoder_helper_funcs
hobot_mipi_csi_tx_encoder_helper_funcs = {
	.enable = hobot_mipi_csi_encoder_enable,
	.disable = hobot_mipi_csi_encoder_disable,
	.mode_set = hobot_mipi_csi_tx_encoder_mode_set,
	.atomic_check = hobot_mipi_csi_encoder_atomic_check,

};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_encoder_funcs hobot_mipi_csi_tx_encoder_funcs = {
	.destroy = drm_encoder_cleanup,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_helper_funcs
	hobot_mipi_csi_tx_connector_helper_funcs = {
		.get_modes = hobot_mipi_csi_tx_connector_get_modes,
	};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_funcs
	hobot_mipi_csi_tx_atomic_connector_funcs = {
		.dpms = drm_helper_connector_dpms,
		.fill_modes = drm_helper_probe_single_connector_modes,
		.detect = hobot_mipi_csi_detect,
		.destroy = hobot_mipi_csi_drm_connector_destroy,
		.reset = drm_atomic_helper_connector_reset,
		.atomic_duplicate_state =
			drm_atomic_helper_connector_duplicate_state,
		.atomic_destroy_state =
			drm_atomic_helper_connector_destroy_state,
		.atomic_set_property = hobot_mipi_csi_tx_connector_set_property,
		.atomic_get_property = hobot_mipi_csi_tx_connector_get_property,
	};

static int32_t hobot_mipi_csi_tx_register(struct drm_device *drm,
					  struct hobot_mipi_csi_tx_s *csi_tx)
{
	struct drm_encoder *encoder = &csi_tx->encoder;
	struct drm_connector *connector = &csi_tx->connector;
	struct device *dev = csi_tx->dev;
	int32_t ret = 0;

	encoder->possible_crtcs = drm_of_find_possible_crtcs(drm, dev->of_node);

	if (0U == encoder->possible_crtcs) {
		DRM_DEV_ERROR(dev, "Failed to find possible crtc[%d].\n", ret);
		return -EINVAL;
	}

	drm_encoder_helper_add(encoder,
			       &hobot_mipi_csi_tx_encoder_helper_funcs);
	ret = drm_encoder_init(drm, encoder, &hobot_mipi_csi_tx_encoder_funcs,
			       DRM_MODE_ENCODER_VIRTUAL, NULL);
	if (ret) {
		DRM_DEV_ERROR(dev, "Filed to initialize encoder with drm[%d].\n", ret);
		return ret;
	}

	ret = drm_of_find_panel_or_bridge(dev->of_node, 1, -1, &csi_tx->panel,
					  &csi_tx->bridge);
	if (ret) {
		DRM_DEV_ERROR(dev, "Failed to find panel or bridge[%d]\n", ret);
		return ret;
	}
	if (NULL != csi_tx->panel) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		DRM_DEV_DEBUG_DRIVER(dev, "Find panel\n");
		ret = drm_connector_init(drm, connector,
					&hobot_mipi_csi_tx_atomic_connector_funcs,
					DRM_MODE_CONNECTOR_VIRTUAL);
		if (ret) {
			DRM_DEV_ERROR(dev, "Failed to initialize connector[%d]\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto encoder_cleanup;
		}
		drm_connector_helper_add(
			connector, &hobot_mipi_csi_tx_connector_helper_funcs);
		ret = drm_connector_attach_encoder(connector, encoder);
		if (ret) {
			DRM_DEV_ERROR(dev,
					"Failed to attach connector&encoder[%d]\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto connector_cleanup;
		}
	} else if (NULL != csi_tx->bridge) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		DRM_DEV_DEBUG_DRIVER(dev, "Find bridge\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = drm_bridge_attach(encoder, csi_tx->bridge, NULL, 0);
		if (ret) {
			DRM_DEV_ERROR(dev, "Failed to attach bridge.[%d]\n", ret);
		}
	} else {
		DRM_DEV_ERROR(dev, "Without panel or bridge to register\n");
	}

	return ret;

connector_cleanup:
	drm_connector_cleanup(connector);
encoder_cleanup:
	drm_encoder_cleanup(encoder);

	return ret;
}

static irqreturn_t hobot_mipi_csi_tx_irq_handle(int32_t this_irq, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_csi_tx_s *csi_tx = (struct hobot_mipi_csi_tx_s *)data;

	mipi_csi_dev_irq_func((uint32_t)csi_tx->port);

	return IRQ_HANDLED;
}

static int32_t hobot_mipi_csi_tx_bind(struct device *dev, struct device *master,
				      void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_device *drm = data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_csi_tx_s *csi_tx = dev_get_drvdata(dev);
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_drm_private *priv = drm->dev_private;

	priv->csi_tx_dev[csi_tx->port] = dev;
	ret = hobot_mipi_csi_tx_register(drm, csi_tx);
	if (0 != ret) {
		DRM_DEV_ERROR(dev, "Failed to register mipi_csi_tx[%d].\n", ret);
		return ret;
	}

	return ret;
}

static void hobot_mipi_csi_tx_unbind(struct device *dev, struct device *master,
				     void *data)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "hobot mipi csi tx unbind.\n");
}

static const struct component_ops hobot_mipi_csi_tx_ops = {
	.bind = hobot_mipi_csi_tx_bind,
	.unbind = hobot_mipi_csi_tx_unbind,
};

static int32_t hobot_mipi_csi_tx_parse_dt(struct platform_device *pdev,
					  struct hobot_mipi_csi_tx_s *csi_tx)
{
	struct device *dev = csi_tx->dev;
	struct device_node *np = dev->of_node;
	int32_t port;

	port = of_alias_get_id(np, "mipidev");
	if (port >= MIPITX_DEV_MAX_NUM) {
		DRM_DEV_ERROR(dev, "Port %d >= %d overflow error\n", port,
			      MIPITX_DEV_MAX_NUM);
		return -ERANGE;
	}
	csi_tx->port = port;

	return 0;
}

static int32_t hobot_mipi_csi_tx_reg_init(struct platform_device *pdev,
					  struct hobot_mipi_csi_tx_s *csi_tx,
					  struct mipi_csi_dev_priv_s *priv)
{
	struct resource *res;
	int32_t ret = 0;
	struct device *dev = csi_tx->dev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	priv->regs = devm_ioremap_resource(dev, res);
	if (IS_ERR_OR_NULL(priv->regs)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = PTR_ERR(priv->regs);
		priv->regs = NULL;
	}

	return ret;
}

static int32_t hobot_mipi_csi_tx_irq_init(struct platform_device *pdev,
					  struct hobot_mipi_csi_tx_s *csi_tx,
					  struct mipi_csi_dev_priv_s *priv)
{
	int32_t ret = 0;
	struct device *dev = csi_tx->dev;

	priv->irq = platform_get_irq(pdev, 0);
	ret = devm_request_threaded_irq(&pdev->dev, (uint32_t)priv->irq,
					hobot_mipi_csi_tx_irq_handle, NULL,
					IRQF_TRIGGER_HIGH, dev_name(&pdev->dev),
					(void *)csi_tx);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Failed to request irq[%d]\n", ret);
	}

	return ret;
}

static int32_t hobot_mipi_csi_tx_clk_init(struct platform_device *pdev,
					  struct hobot_mipi_csi_tx_s *csi_tx,
					  struct mipi_csi_dev_priv_s *priv)
{
	struct device *dev = csi_tx->dev;
	uint64_t clk_rate;
	int32_t ret = 0;
#ifdef CONFIG_HOBOT_CHIP_J5
	priv->cfgclk =
		devm_clk_get(dev, hobot_mipi_csi_tx_cfgclk_name[csi_tx->port]);
	if (IS_ERR_OR_NULL(priv->cfgclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get cfgclk[%d].\n", ret);
		return ret;
	}

	ret = mipi_csi_clock_configure(priv, priv->cfgclk, MIPI_CSI_TX_CFGCLK_MHZ);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "cfgclk:%s configure failed[%d].\n",
				 hobot_mipi_csi_tx_cfgclk_name[csi_tx->port], ret);
		return ret;
	}
	clk_rate = clk_get_rate(priv->cfgclk);
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	priv->cfgclk = devm_clk_get(dev, "mipi_dphy_cfg");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->cfgclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get cfgclk[%d].\n", ret);
		return ret;
	}

	ret = mipi_csi_clock_configure(priv, priv->cfgclk, MIPI_CSI_TX_CFGCLK_MHZ);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "cfgclk:%s configure failed[%d].\n",
				 "mipi_dphy_cfg", ret);
		return ret;
	}
	clk_rate = clk_get_rate(priv->cfgclk);

	priv->apbclk = devm_clk_get(dev, "mipi_dev_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->apbclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get apbclk[%d].\n", ret);
		return ret;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_csi_dev_cmm_assert_ctrl(priv->port, 1U);
	priv->gp_lanebyte_clk = devm_clk_get(dev, "mipi_tx_gp_clk");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->gp_lanebyte_clk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get mipi_tx_gp_clk[%d].\n", ret);
		return ret;
	}
	(void)clk_prepare_enable(priv->gp_lanebyte_clk);
#endif

#else
	clk_rate = MIPI_DEV_SPARKLER_CLK;
#endif
#endif
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "cfgclk rate = %lld\n", clk_rate);

#ifdef CONFIG_HOBOT_CHIP_J5
	priv->refclk =
		devm_clk_get(dev, hobot_mipi_csi_tx_refclk_name[csi_tx->port]);
	if (IS_ERR_OR_NULL(priv->refclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get refclk[%d].\n", ret);
		return ret;
	}
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	priv->refclk = devm_clk_get(dev, "mipi_dphy_ref");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->refclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get refclk[%d].\n", ret);
		return ret;
	}
#endif
#endif
	return ret;
}

static int32_t hobot_mipi_csi_tx_attach_dphy(struct hobot_mipi_csi_tx_s *csi_tx,
						struct mipi_csi_dev_priv_s *priv)
{
	int32_t ret;
	struct hobot_mipi_tx_dphy_state *ctrl = &priv->state;

	ctrl->ctrl_base = priv->regs;
	ctrl->ctrl_dev = csi_tx->dev;
	ctrl->ctrl_port = priv->port;
	ctrl->ctrl_type = MIPI_CSI_TX_TYPE;
	ctrl->set_cb = mipi_csi_dev_dphy_testdata;
	ctrl->get_cb = mipi_csi_dev_dphy_testdata_read;

	ret = hobot_mipi_tx_dphy_register(MIPI_CSI_TX_TYPE, ctrl);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "csi_dev%d register to dphy failed[%d].\n", csi_tx->port, ret);
	}

	return  ret;
}

static int32_t hobot_mipi_csi_tx_dettach_dphy(struct hobot_mipi_csi_tx_s *csi_tx)
{
	int32_t ret;

	ret = hobot_mipi_tx_dphy_unregister(MIPI_CSI_TX_TYPE, csi_tx->port);
	if (0 != ret) {
		DRM_DEV_ERROR(csi_tx->dev, "unregister to dphy failed[%d].\n", ret);
	}

	return  ret;
}

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
static bool mipidev_rpm_enable = true;
module_param(mipidev_rpm_enable, bool, 0444);
MODULE_PARM_DESC(mipidev_rpm_enable, "mipi-dev enable runtime pm support");

static int32_t mipidev_runtime_probe(struct platform_device *pdev)
{
	pm_runtime_use_autosuspend(&pdev->dev);
	pm_runtime_set_autosuspend_delay(&pdev->dev, 500);
	pm_runtime_set_active(&pdev->dev);
	if (mipidev_rpm_enable) {
		pm_runtime_enable(&pdev->dev);
	} else {
		pm_runtime_disable(&pdev->dev);
	}

	return 0;
}

static int32_t hobot_mipi_csi_tx_reset_init(struct platform_device *pdev,
					  struct mipi_csi_dev_priv_s *priv)
{
	char rst_name[20];
	struct device *dev = &pdev->dev;
	int32_t ret = 0;

	(void)snprintf(rst_name, sizeof(rst_name), "mipi_tx%d_csi_rst", priv->port);
	priv->rst = devm_reset_control_get(dev, rst_name);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->rst)) {
		DRM_DEV_ERROR(dev, "failed to get %s\n", rst_name);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(priv->rst);
	}

	ret = reset_control_reset(priv->rst);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "failed to reset mipi tx\n");
	}

	return ret;

}
#endif

static int32_t hobot_mipi_csi_tx_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hobot_mipi_csi_tx_s *csi_tx;
	struct mipi_csi_dev_priv_s *csi_priv;
	int32_t ret = 0;

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret = mipidev_runtime_probe(pdev);
	if (ret) {
		DRM_ERROR("failed to init csi dev pm runtime\n");
		return ret;
	}
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	csi_tx = devm_kzalloc(dev, sizeof(*csi_tx), GFP_KERNEL);
	if (IS_ERR_OR_NULL(csi_tx)) {
		DRM_DEV_ERROR(dev, "Failed to alloc mipi csi tx struct.\n");
		return -ENOMEM;
	}
	csi_tx->dev = dev;

	platform_set_drvdata(pdev, csi_tx);

	ret = hobot_mipi_csi_tx_parse_dt(pdev, csi_tx);
	if (ret)
		return ret;

	csi_priv = mipi_csi_get_priv_data(csi_tx->port);
	if (IS_ERR_OR_NULL(csi_priv)) {
		DRM_DEV_ERROR(dev, "Failed to get mipi csi dev priv data.\n");
		return -ENOMEM;
	}

	csi_priv->port = csi_tx->port;
	csi_priv->status = 0;
	csi_priv->cur_dev = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	csi_priv->status = BIT(MIPI_CSI_DEV_DEINIT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	spin_lock_init(&csi_priv->hw_lock);

	csi_priv->debugfs = mipi_csi_dev_create_debugfs(&csi_priv->debug, (uint8_t)csi_tx->port);
	if (NULL == csi_priv->debugfs) {
		DRM_DEV_ERROR(dev, "csi_priv create debugfs file(%d)", ret);
		ret = -EFAULT;
		return ret;
	}

	ret = hobot_mipi_csi_tx_reg_init(pdev, csi_tx, csi_priv);
	if (ret) {
		DRM_DEV_ERROR(dev, "Failed to get register[%d].\n", ret);
		return ret;
	}

	ret = hobot_mipi_csi_tx_irq_init(pdev, csi_tx, csi_priv);
	if (ret) {
		return ret;
	}

	ret = hobot_mipi_csi_tx_clk_init(pdev, csi_tx, csi_priv);
	if (ret) {
		return ret;
	}
#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret = hobot_mipi_csi_tx_reset_init(pdev, csi_priv);
	if (ret) {
		return ret;
	}
#endif

	csi_priv->ops = mipi_csi_dev_ops;
	ret = hobot_mipi_csi_tx_attach_dphy(csi_tx, csi_priv);
	if (ret) {
		return ret;
	}

	component_add(dev, &hobot_mipi_csi_tx_ops);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "hobot mipi csi tx probe.\n");

	return 0;
}

static int32_t hobot_mipi_csi_tx_remove(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_csi_tx_s *csi_tx = platform_get_drvdata(pdev);
	struct mipi_csi_dev_priv_s *csi_priv = NULL;

	csi_priv = mipi_csi_get_priv_data(csi_tx->port);
	if (IS_ERR_OR_NULL(csi_priv)) {
		DRM_DEV_ERROR(dev, "Failed to get mipi csi dev priv data.\n");
		return -ENOMEM;
	}

	debugfs_remove(csi_priv->debugfs);

	ret = hobot_mipi_csi_tx_dettach_dphy(csi_tx);
	if (ret) {
		return ret;
	}

	component_del(dev, &hobot_mipi_csi_tx_ops);
#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	if (mipidev_rpm_enable) {
		pm_runtime_disable(&pdev->dev);
	}
	pm_runtime_set_suspended(&pdev->dev);
#endif
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "hobot mipi csi tx remove.\n");

	return 0;
}

static const struct of_device_id hobot_mipi_csi_tx_dt_ids[] = {
	{ .compatible = "hobot,mipi-csi-tx" }, {}
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_mipi_csi_tx_dt_ids);

struct platform_driver hobot_mipi_csi_tx_driver = {
	.probe 		= hobot_mipi_csi_tx_probe,
	.remove 	= hobot_mipi_csi_tx_remove,
	.driver		= {
		.of_match_table = hobot_mipi_csi_tx_dt_ids,
		.name		= DRIVER_NAME,
	},
};

MODULE_DESCRIPTION("Hobot CSI TX Driver");
MODULE_AUTHOR("Ye Yuxin <yuxin.ye@horizon.cc>");
MODULE_LICENSE("GPL");
