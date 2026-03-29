/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Be called by DRM Core
 * @file hb_mipi_dsi_tx_drv.c
 *
 * @NO{S12E01C04}
 * @ASIL{B}
 *
 */
#include <asm-generic/errno-base.h>
#include <linux/clk.h>
#include <linux/component.h>
#include <linux/iopoll.h>
#include <linux/math64.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/phy/phy.h>
#include <linux/pm_runtime.h>
#include <linux/regmap.h>
#include <linux/reset.h>
#include <linux/mfd/syscon.h>
#include <linux/media-bus-format.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_crtc.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_of.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm.h>
#include <video/mipi_display.h>
#include <drm/drm_print.h>

#include "hb_ide_drv.h"
#include "hb_idu_common.h"
#include "hb_idu_crtc.h"
#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_dsi_host_drv.h"
#include "hb_mipi_dsi_host_ops.h"
#include "hb_mipi_dsi_host.h"
#include "hobot_camsys_ops.h"
#include "hb_ide_wrapper_drv.h"

#ifdef DEBUG_ONLY
uint32_t mipi_dsi_host_nocheck = 1;
#else
uint32_t mipi_dsi_host_nocheck = 0;
#endif
static uint32_t mipi_dsi_host_debug = 1;
static uint32_t mipi_dsi_host_hsi_debug = 1;
uint32_t mipi_dsi_host_notimeout = 0;
uint32_t mipi_dsi_host_vpgmode = 0;
uint32_t mipi_dsi_host_vid_send_cmd = 0; // 1: send cmds in video mode, 0: send cmds in command mode
uint32_t mipi_dsi_host_vid_lpcmd_en = 0; // 1: send cmds in LP state of video mode, 0: send cmds in HS video mode
uint32_t mipi_dsi_host_vid_chunks_num = 0;
uint32_t mipi_dsi_host_vid_null_size = 0;
module_param(mipi_dsi_host_nocheck, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_notimeout, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_vpgmode, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_debug, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_hsi_debug, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_vid_send_cmd, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_vid_lpcmd_en, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_vid_chunks_num, uint, S_IRUGO | S_IWUSR);
module_param(mipi_dsi_host_vid_null_size, uint, S_IRUGO | S_IWUSR);

#define  DSI_DEFAULT_LANES 4

static inline struct hobot_mipi_dsi_host_s *con_to_dsi(struct drm_connector *con)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return container_of(con, struct hobot_mipi_dsi_host_s, connector);
}

static inline struct hobot_mipi_dsi_host_s *encoder_to_dsi(struct drm_encoder *encoder)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return container_of(encoder, struct hobot_mipi_dsi_host_s, encoder);
}

static inline struct hobot_mipi_dsi_host_s *host_to_dsi(struct mipi_dsi_host *host)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return container_of(host, struct hobot_mipi_dsi_host_s, dsi_host);
}


static int32_t hobot_mipi_dsi_host_attach(struct mipi_dsi_host *host,
				   struct mipi_dsi_device *dev)
{
	struct hobot_mipi_dsi_host_s *dsi = host_to_dsi(host);

	if (dev->lanes < 1U || dev->lanes > 4U)
		return -EINVAL;

	dsi->client = dev->dev.of_node;
	dsi->lanes = dev->lanes;
	dsi->channel = dev->channel;
	dsi->format = (u32)dev->format;
	dsi->mode_flags = dev->mode_flags;

	dsi->panel = of_drm_find_panel(dsi->client);
	if (IS_ERR_OR_NULL(dsi->panel)) {
		dev_err(host->dev, "Failed to find panel\n");
		return -EFAULT;
	}
	dev->host = host;

	return 0;
}

static int32_t hobot_mipi_dsi_host_detach(struct mipi_dsi_host *host,
				   struct mipi_dsi_device *dev)
{
	struct hobot_mipi_dsi_host_s *dsi = host_to_dsi(host);

	dsi->panel = NULL;

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static ssize_t hobot_mipi_dsi_transfer(struct hobot_mipi_dsi_host_s *dsi,
				    const struct mipi_dsi_msg *msg)
{
	struct mipi_dsi_packet packet;
	int32_t ret;
	int32_t len = (int32_t)msg->tx_len;

	if (msg->flags & MIPI_DSI_MSG_USE_LPM) {
		// set lp cmd enable
	} else {
		// disable lp cmd
	}

	// set cmd type
	switch (msg->type) {
	case MIPI_DSI_SHUTDOWN_PERIPHERAL:

	case MIPI_DSI_TURN_ON_PERIPHERAL:

	case MIPI_DSI_DCS_SHORT_WRITE:

		break;
	case MIPI_DSI_DCS_SHORT_WRITE_PARAM:

		break;
	case MIPI_DSI_DCS_LONG_WRITE:

		break;
	case MIPI_DSI_DCS_READ:

		break;
	case MIPI_DSI_SET_MAXIMUM_RETURN_PACKET_SIZE:

		break;
	case MIPI_DSI_GENERIC_SHORT_WRITE_0_PARAM:

		break;
	case MIPI_DSI_GENERIC_SHORT_WRITE_1_PARAM:

		break;
	case MIPI_DSI_GENERIC_SHORT_WRITE_2_PARAM:

		break;
	case MIPI_DSI_GENERIC_LONG_WRITE:

		break;
	case MIPI_DSI_GENERIC_READ_REQUEST_0_PARAM:

		break;
	case MIPI_DSI_GENERIC_READ_REQUEST_1_PARAM:

		break;
	case MIPI_DSI_GENERIC_READ_REQUEST_2_PARAM:

		break;
	default:
		return -EINVAL;
	}

	if (msg->flags & MIPI_DSI_MSG_REQ_ACK)
		regmap_update_bits(dsi->dsi_regmap, DSI_CMD_MODE_CFG,
				   (unsigned int)ACK_RQST_EN, (unsigned int)ACK_RQST_EN);

	/* create a packet to the DSI protocol */
	ret = mipi_dsi_create_packet(&packet, msg);
	if (ret) {
		dev_err(dsi->dev, "failed to create packet: %d\n", ret);
		return ret;
	}

	//adapt to mipi dsi ops send cmd

	return len;
}

static ssize_t hobot_mipi_dsi_host_transfer(struct mipi_dsi_host *host,
					 const struct mipi_dsi_msg *msg)
{
	struct hobot_mipi_dsi_host_s *dsi = host_to_dsi(host);

	return hobot_mipi_dsi_transfer(dsi, msg);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct mipi_dsi_host_ops hb_mipi_dsi_host_ops = {
	.attach = hobot_mipi_dsi_host_attach,
	.detach = hobot_mipi_dsi_host_detach,
	.transfer = hobot_mipi_dsi_host_transfer,
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void hobot_mipi_dsi_encoder_disable(struct drm_encoder *encoder)
{
	struct hobot_mipi_dsi_host_s *dsi = encoder_to_dsi(encoder);
	struct mipi_dsi_host_hw_ops *ops;
	int32_t ret;

	if (0U == dsi->dsi_priv->cfg.enable) {
		DRM_WARN("Encoder %s already disabled.\n", encoder->name);
		return;
	}

	ops = &dsi->dsi_priv->ops;
	if (NULL == ops->stop) {
		DRM_DEV_ERROR(dsi->dev, "No available tx ops.\n");
		return;
	}

	if (NULL != dsi->panel)
		drm_panel_disable(dsi->panel);

	ret = ops->stop(dsi->port, dsi->dsi_priv->regs);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "Encoder %s stop failed[%d].\n", encoder->name, ret);
		return;
	}

	if (NULL != dsi->panel)
		drm_panel_unprepare(dsi->panel);


	ret = ops->deinit(dsi->port, dsi->dsi_priv->regs);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "Encoder %s deinit failed[%d].\n", encoder->name, ret);
		return;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi->dsi_priv->cfg.enable = 0;
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	mipi_dsi_host_clock_configure(dsi->dsi_priv, dsi->dsi_priv->refclk, 0);
#endif
}

static int32_t mipi_dsi_pixel_format_to_color_bpp(uint32_t fmt, uint16_t *color_coding, uint32_t *bpp)
{
	switch (fmt) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case	MIPI_DSI_FMT_RGB888:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*color_coding = MIPI_DSI_DPI_COLOR_CODE_24BIT;
			*bpp = 24U;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case	MIPI_DSI_FMT_RGB565:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*color_coding = MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG1;
			*bpp = 16U;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case	MIPI_DSI_FMT_RGB666:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*color_coding = MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG1;
			*bpp = 18U;
			break;

		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*color_coding = MIPI_DSI_DPI_COLOR_CODE_16BIT_YCC422;
			*bpp = 16U;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void hobot_mipi_dsi_mode_config(struct drm_encoder *encoder)
{
	struct hobot_mipi_dsi_host_s *dsi = encoder_to_dsi(encoder);
	struct drm_display_mode *mode = &dsi->mode;
	struct mipi_dsi_host_cfg_t *cfg = &dsi->dsi_priv->cfg;
	uint32_t bpp = 0;


	cfg->lanes = (uint16_t)dsi->lanes;
	cfg->channel = (uint16_t)dsi->channel;

	cfg->width = mode->hdisplay;
	cfg->height = mode->vdisplay;
	cfg->hline = mode->htotal;

	cfg->hbp = ((uint32_t)mode->htotal - (uint32_t)mode->hsync_end);
	cfg->hsa = ((uint32_t)mode->hsync_end - (uint32_t)mode->hsync_start);

	cfg->vbp = ((uint32_t)mode->vtotal - (uint32_t)mode->vsync_end);
	cfg->vfp = ((uint32_t)mode->vsync_start - (uint32_t)mode->vdisplay);
	cfg->vsa = ((uint32_t)mode->vsync_end - (uint32_t)mode->vsync_start);
	cfg->pixel_clock = (uint32_t)mode->clock;
	(void)mipi_dsi_pixel_format_to_color_bpp(dsi->format, &cfg->color_coding, &bpp);
	cfg->mipiclk = ((uint32_t)mode->clock * bpp / (uint32_t)1000U);


	if (dsi->mode_flags & MIPI_DSI_MODE_VIDEO_SYNC_PULSE)
		cfg->video_mode = (uint16_t)MIPI_DSI_MODE_VIDEO_SYNC_PULSE_M;
	else if (dsi->mode_flags & MIPI_DSI_MODE_VIDEO_BURST)
		cfg->video_mode = (uint16_t)MIPI_DSI_MODE_VIDEO_BURST_M;
	else
		cfg->video_mode = (uint16_t)MIPI_DSI_MODE_VIDEO_SYNC_EVENT_M;

	if (dsi->mode_flags & MIPI_DSI_MODE_LPM)
		cfg->lp_cmd_en = 1;
	else
	 	cfg->lp_cmd_en = 0;
#ifdef  CONFIG_HOBOT_CHIP_J5
	if (dsi->mode_flags & MIPI_DSI_MODE_EOT_PACKET)
#else
	if (dsi->mode_flags & MIPI_DSI_MODE_NO_EOT_PACKET)
#endif
		cfg->eotp_tx_en = 1;
	else
	 	cfg->eotp_tx_en = 0;

}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void hobot_mipi_dsi_encoder_enable(struct drm_encoder *encoder)
{
	struct hobot_mipi_dsi_host_s *dsi = encoder_to_dsi(encoder);
	uint32_t ide_format = 0;
	int32_t ret;

	if (dsi->dsi_priv == NULL) {
		DRM_DEV_ERROR(dsi->dev, "MIPI-DSI%d no register priv data\n", dsi->port);
		return;
	}
	DRM_DEV_ERROR(dsi->dev, "MIPI-DSI%d is enable\n", dsi->port);

	if (dsi->dsi_priv->cfg.enable) {
		DRM_WARN("MIPI-DSI%d already enabled\n", dsi->port);
		return;
	}

#if !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG) && IS_ENABLED(CONFIG_HOBOT_CHIP_J6X)
	ret = mipi_dsi_host_clock_configure(dsi->dsi_priv, dsi->dsi_priv->refclk, MIPI_DSI_HOST_REFCLK_MHZ);
	if (ret) {
		DRM_DEV_ERROR(dsi->dev, "mipi-dsi%d REFCLK init failed[%d].\n",dsi->port, ret);
		return;
	}
#endif

	hobot_mipi_dsi_mode_config(encoder);

	camsys_set_tx_fun((uint32_t)dsi->port, 0x2U);
	ide_format = (uint32_t)dsi_color_coding_to_ide_format(dsi->dsi_priv->cfg.color_coding);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	hb_ide_wrapper_path_cfg((uint32_t)dsi->port, TX_IPI, (int8_t)RGB2YUV_OUT_DT_YUV422_8BIT, 0); //close ide dpi output
#endif
	ret = dsi->dsi_priv->ops.init(dsi->port, dsi->dsi_priv->regs, &dsi->dsi_priv->cfg);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "Encoder %s init failed[%d].\n", encoder->name, ret);
		return;
	}

	if (NULL != dsi->panel)
		drm_panel_prepare(dsi->panel);

	ret = dsi->dsi_priv->ops.start(dsi->port, dsi->dsi_priv->regs, &dsi->dsi_priv->cfg);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "Encoder %s start failed[%d].\n", encoder->name, ret);
		return;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = hb_ide_wrapper_path_cfg((uint32_t)dsi->port, TX_DPI, (int8_t)ide_format, 0);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "ide data path cfg failed.[%d]\n", ret);
		return;
	}
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi->dsi_priv->cfg.enable = 1;

	if (NULL != dsi->panel)
		drm_panel_enable(dsi->panel);
}

static int32_t
hobot_mipi_dsi_encoder_atomic_check(struct drm_encoder *encoder,
				 struct drm_crtc_state *crtc_state,
				 struct drm_connector_state *conn_state)
{
	struct hb_crtc_state *hobot_crtc_state = to_hb_crtc_state(crtc_state);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct hobot_mipi_dsi_host_s *dsi = encoder_to_dsi(encoder);

	switch (dsi->format) {
		case (int32_t)MIPI_DSI_FMT_RGB888:
			hobot_crtc_state->output_fmt = (uint32_t)MEDIA_BUS_FMT_RGB888_1X24;
			break;
		case (int32_t)MIPI_DSI_FMT_RGB666:
			hobot_crtc_state->output_fmt = (uint32_t)DPI_RGB666CFG1;
			break;
		case (int32_t)MIPI_DSI_FMT_RGB565:
			hobot_crtc_state->output_fmt = (uint32_t)DPI_RGB565CFG1;
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			hobot_crtc_state->output_fmt = (uint32_t)MEDIA_BUS_FMT_RGB888_1X24;
			break;
	}

	hobot_crtc_state->encoder_type = (uint32_t)encoder->encoder_type;

	return 0;
}

static void hobot_mipi_dsi_encoder_mode_set(struct drm_encoder *encoder,
				 struct drm_display_mode *mode,
				 struct drm_display_mode *adj_mode)
{
	struct hobot_mipi_dsi_host_s *dsi = encoder_to_dsi(encoder);

	drm_mode_copy(&dsi->mode, adj_mode);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_encoder_helper_funcs
hobot_mipi_dsi_encoder_helper_funcs = {
	.mode_set = hobot_mipi_dsi_encoder_mode_set,
	.enable = hobot_mipi_dsi_encoder_enable,
	.disable = hobot_mipi_dsi_encoder_disable,
	.atomic_check = hobot_mipi_dsi_encoder_atomic_check,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_encoder_funcs hobot_mipi_dsi_encoder_funcs = {
	.destroy = drm_encoder_cleanup,
};

static int32_t hobot_mipi_dsi_connector_get_modes(struct drm_connector *connector)
{
	struct hobot_mipi_dsi_host_s *dsi = con_to_dsi(connector);

	return drm_panel_get_modes(dsi->panel, connector);
}

static struct drm_encoder *hobot_mipi_dsi_connector_best_encoder(
					struct drm_connector *connector)
{
	struct hobot_mipi_dsi_host_s *dsi = con_to_dsi(connector);

	return &dsi->encoder;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_helper_funcs
hobot_mipi_dsi_connector_helper_funcs = {
	.get_modes = hobot_mipi_dsi_connector_get_modes,
	.best_encoder = hobot_mipi_dsi_connector_best_encoder,
};

static enum drm_connector_status
hobot_mipi_dsi_detect(struct drm_connector *connector, bool force)
{
	return connector_status_connected;
}

static void hobot_mipi_dsi_drm_connector_destroy(struct drm_connector *connector)
{
	drm_connector_unregister(connector);
	drm_connector_cleanup(connector);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_funcs hobot_mipi_dsi_atomic_connector_funcs = {
	.dpms = drm_helper_connector_dpms,
	.fill_modes = drm_helper_probe_single_connector_modes,
	.detect = hobot_mipi_dsi_detect,
	.destroy = hobot_mipi_dsi_drm_connector_destroy,
	.reset = drm_atomic_helper_connector_reset,
	.atomic_duplicate_state = drm_atomic_helper_connector_duplicate_state,
	.atomic_destroy_state = drm_atomic_helper_connector_destroy_state,
};

static int32_t hobot_mipi_dsi_host_register(struct drm_device *drm,
				      struct hobot_mipi_dsi_host_s *dsi)
{
	struct drm_encoder *encoder = &dsi->encoder;
	struct drm_connector *connector = &dsi->connector;
	struct device *dev = dsi->dev;
	int32_t ret;

	encoder->possible_crtcs = drm_of_find_possible_crtcs(drm,
							     dev->of_node);
	if (encoder->possible_crtcs == 0U) {
		DRM_DEV_ERROR(dev, "Failed to find dsi%d possible crtc\n", dsi->port);
		return -EPROBE_DEFER;
	}


	drm_encoder_helper_add(&dsi->encoder,
			       &hobot_mipi_dsi_encoder_helper_funcs);
	ret = drm_encoder_init(drm, &dsi->encoder, &hobot_mipi_dsi_encoder_funcs,
			 DRM_MODE_ENCODER_DSI, NULL);
	if (ret) {
		DRM_DEV_ERROR(dev, "Failed to initialize dsi%d encoder with drm\n", dsi->port);
		return ret;
	}

	ret = drm_connector_init(drm, &dsi->connector,
					&hobot_mipi_dsi_atomic_connector_funcs,
					DRM_MODE_CONNECTOR_DSI);
	if (ret) {
		dev_err(dev, "Failed to initialize connector\n");
		drm_connector_cleanup(connector);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto encoder_cleanup;
	}
	drm_connector_helper_add(connector,
					&hobot_mipi_dsi_connector_helper_funcs);
	ret = drm_connector_attach_encoder(connector, encoder);
	if (ret) {
		DRM_DEV_ERROR(dev,
				"Failed to attach connector&encoder[%d]\n", ret);
	}
	return 0;

encoder_cleanup:
	drm_encoder_cleanup(encoder);

	return ret;
}

static int32_t hobot_mipi_dsi_bind(struct device *dev, struct device *master,
			     void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_device *drm = data;
	struct hb_drm_private *priv = drm->dev_private;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_dsi_host_s *dsi = dev_get_drvdata(dev);
	int32_t ret;

	ret = hobot_mipi_dsi_host_register(drm, dsi);
	if (ret) {
		dev_err(dev, "Failed to register mipi_dsi: %d\n", ret);
		return ret;
	}

	priv->dsi_host_dev[dsi->port] = dev;

	DRM_DEV_INFO(dev, "MIPI DSI HOST%d bind finish\n", dsi->port);

	return ret;
}

static void hobot_mipi_dsi_unbind(struct device *dev, struct device *master,
	void *data)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "hobot mipi dsi unbind.\n");
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct component_ops hobot_mipi_dsi_ops = {
	.bind	= hobot_mipi_dsi_bind,
	.unbind	= hobot_mipi_dsi_unbind,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const char * const dphy_error[] = {
	"ErrEsc escape entry error from Lane 0",
	"ErrSyncEsc low-power data transmission synchronization error from Lane 0",
	"the ErrControl error from Lane 0",
	"LP0 contention error ErrContentionLP0 from Lane 0",
	"LP1 contention error ErrContentionLP1 from Lane 0",
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const char * const ack_with_err[] = {
	"the SoT error from the Acknowledge error report",
	"the SoT Sync error from the Acknowledge error report",
	"the EoT Sync error from the Acknowledge error report",
	"the Escape Mode Entry Command error from the Acknowledge error report",
	"the LP Transmit Sync error from the Acknowledge error report",
	"the Peripheral Timeout error from the Acknowledge Error report",
	"the False Control error from the Acknowledge error report",
	"the reserved (specific to device) from the Acknowledge error report",
	"the ECC error, single-bit (detected and corrected) from the Acknowledge error report",
	"the ECC error, multi-bit (detected, not corrected) from the Acknowledge error report",
	"the checksum error (long packet only) from the Acknowledge error report",
	"the not recognized DSI data type from the Acknowledge error report",
	"the DSI VC ID Invalid from the Acknowledge error report",
	"the invalid transmission length from the Acknowledge error report",
	"the reserved (specific to device) from the Acknowledge error report",
	"the DSI protocol violation from the Acknowledge error report",
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const char * const error_report[] = {
	"Host reports that the configured timeout counter for the high-speed transmission has expired",
	"Host reports that the configured timeout counter for the low-power reception has expired",
	"Host reports that a received packet contains a single bit error",
	"Host reports that a received packet contains multiple ECC errors",
	"Host reports that a received long packet has a CRC error in its payload",
	"Host receives a transmission that does not end in the expected by boundaries",
	"Host receives a transmission that does not end with an End of Transmission packet",
	"An overflow occurs in the DPI pixel payload FIFO",
	"An overflow occurs in the Generic command FIFO",
	"An overflow occurs in the Generic write payload FIFO",
	"An underflow occurs in the Generic write payload FIFO",
	"An underflow occurs in the Generic read FIFO",
	"An overflow occurs in the Generic read FIFO",
};

static irqreturn_t hobot_mipi_dsi_host_s_irq_handler(int32_t irq, void *dev_id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_dsi_host_s *dsi = dev_id;
	struct mipi_dsi_host_priv_s* priv = NULL;
	uint32_t int_st0, int_st1, i;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv = mipi_dsi_host_get_priv_data(dsi->port);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	int_st0 = mipi_dsi_read_reg(priv->port, priv->regs, MIPI_DSI_HOST_R_INT_ST0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	int_st1 = mipi_dsi_read_reg(priv->port, priv->regs, MIPI_DSI_HOST_R_INT_ST1);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(ack_with_err); i++)
		if (int_st0 & BIT(i))
			MIPI_ERR("[P%d]%s\n", priv->port, ack_with_err[i]);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(dphy_error); i++)
		if (int_st0 & BIT(16U + i))
			MIPI_ERR("[P%d]%s\n", priv->port, dphy_error[i]);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(error_report); i++)
		if (int_st1 & BIT(i))
			MIPI_ERR("[P%d]%s\n", priv->port, error_report[i]);

	if (int_st1 & DPI_PLD_WR_ERR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_dsi_write_reg(priv->port, priv->regs, MIPI_DSI_HOST_R_PWR_UP, RESET);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mipi_dsi_write_reg(priv->port, priv->regs, MIPI_DSI_HOST_R_PWR_UP, POWERUP);
	}

	return IRQ_HANDLED;
}

static int32_t hobot_mipi_dsi_host_attach_dphy(struct hobot_mipi_dsi_host_s *dsi,
						struct mipi_dsi_host_priv_s *priv)
{
	int32_t ret;
	struct hobot_mipi_tx_dphy_state *ctrl = &priv->state;

	ctrl->ctrl_base = priv->regs;
	ctrl->ctrl_port = priv->port;
	ctrl->ctrl_dev = dsi->dev;
	ctrl->ctrl_type = MIPI_DSI_TYPE;
	ctrl->set_cb = mipi_dsi_host_dphy_testdata;
	ctrl->get_cb = mipi_dsi_host_dphy_testdata_read;

	ret = hobot_mipi_tx_dphy_register(MIPI_DSI_TYPE, ctrl);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "mipi_dsi%d register to dphy failed[%d].\n", priv->port, ret);
	}

	return ret;
}

static int32_t hobot_mipi_dsi_tx_detach_dphy(struct hobot_mipi_dsi_host_s *dsi)
{
	int32_t ret;

	ret = hobot_mipi_tx_dphy_unregister(MIPI_DSI_TYPE, (int32_t)dsi->port);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "unregister mipi_dsi%d dphy failed[%d].\n", dsi->port, ret);
	}

	return ret;
}

static int32_t hobot_mipi_dsi_parse_dt(struct hobot_mipi_dsi_host_s *dsi)
{
	struct device *dev = dsi->dev;
	struct device_node *np = dev->of_node;
	struct device_node *endpoint, *remote = NULL;
	uint32_t port;

	port = (uint32_t)of_alias_get_id(np, "mipidsi");
	if (port >= MIPI_DSI_MAX_NUM) {
		dev_err(dev, "failed to get mipi dsi id[%d]\n", port);
		return (int32_t)port;
	}
	dsi->port = port;

	endpoint = of_graph_get_endpoint_by_regs(np, 1, -1);
	if (NULL != endpoint) {
		remote = of_graph_get_remote_port_parent(endpoint);
		of_node_put(endpoint);
		if (NULL == remote) {
			dev_err(dev, "no panel connected\n");
			return -ENODEV;
		}
		of_node_put(remote);
	} else {
		DRM_WARN("mipi dsi host has no remote panel\n");
	}

	return 0;
}

static int32_t hobot_mipi_dsi_host_reg_init(struct platform_device *pdev,
					 struct hobot_mipi_dsi_host_s *dsi,
					 struct mipi_dsi_host_priv_s *priv)
{
	struct resource *res;
	int32_t ret = 0;
	struct device *dev = dsi->dev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	priv->regs = devm_ioremap_resource(dev, res);
	if (IS_ERR_OR_NULL(priv->regs)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = PTR_ERR(priv->regs);
		priv->regs = NULL;
	}

	return ret;
}

static int32_t hobot_mipi_dsi_host_irq_init(struct platform_device *pdev,
					  struct hobot_mipi_dsi_host_s *dsi,
					  struct mipi_dsi_host_priv_s *priv)
{
	int32_t ret = 0;
	struct device *dev = dsi->dev;

	priv->irq = platform_get_irq(pdev, 0);
	if (priv->irq < 0) {
		dev_err(dev, "failed to get mipi_dsi%d irq\n", dsi->port);
		return dsi->irq;
	}

	ret = devm_request_threaded_irq(&pdev->dev, (uint32_t)priv->irq,
					hobot_mipi_dsi_host_s_irq_handler, NULL,
					IRQF_TRIGGER_HIGH, dev_name(&pdev->dev),
					(void *)dsi);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Failed to request irq[%d]\n", ret);
	}

	return ret;
}

static int32_t hobot_mipi_dsi_host_clk_init(struct platform_device *pdev,
					  struct hobot_mipi_dsi_host_s *dsi,
					  struct mipi_dsi_host_priv_s *priv)
{
	struct device *dev = dsi->dev;
	uint64_t clk_rate;
#if !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG) && IS_ENABLED(CONFIG_HOBOT_CHIP_J6X)
	int32_t ret;

	priv->cfgclk = devm_clk_get(dev, "mipi_dphy_cfg");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->cfgclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get mipi-dsi%d cfgclk[%d].\n",dsi->port, ret);
		return ret;
	}

	ret = mipi_dsi_host_clock_configure(priv, priv->cfgclk, MIPI_DSI_HOST_CFGCLK_MHZ);
	if (0 != ret) {
		DRM_DEV_ERROR(dsi->dev, "cfgclk:%s configure failed[%d].\n",
				 "cfgclk", ret);
		return ret;
	}
	clk_rate = clk_get_rate(priv->cfgclk);

	priv->apbclk = devm_clk_get(dev, "mipi_dsi_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->apbclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get mipi-dsi%d apbclk[%d].\n",dsi->port, ret);
		return ret;
	}

#else
	clk_rate = MIPI_DSI_HOST_SPARKLER_CLK;
#endif
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "cfgclk rate = %lld\n", clk_rate);

#if !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG) && IS_ENABLED(CONFIG_HOBOT_CHIP_J6X)
	priv->refclk = devm_clk_get(dev, "mipi_dphy_ref");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->refclk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get mipi-dsi%d refclk[%d].\n",dsi->port, ret);
		return ret;
	}
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mipi_dsi_host_cmm_ctrl(priv->port, 1U);
	priv->gp_lanebyte_clk = devm_clk_get(dev, "mipi_tx_gp_clk");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(priv->gp_lanebyte_clk)) {
		ret = -ENOMEM;
		DRM_DEV_ERROR(dev, "Failed to get mipi_tx_gp_clk[%d].\n", ret);
		return ret;
	}
	(void)clk_prepare_enable(priv->gp_lanebyte_clk);
#endif

	return 0;
}

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
static bool mipidsi_rpm_enable = true;
module_param(mipidsi_rpm_enable, bool, 0444);
MODULE_PARM_DESC(mipidsi_rpm_enable, "mipi-dsi enable runtime pm support");

static int32_t mipidsi_runtime_probe(struct platform_device *pdev)
{
	pm_runtime_use_autosuspend(&pdev->dev);
	pm_runtime_set_autosuspend_delay(&pdev->dev, 500);
	pm_runtime_set_active(&pdev->dev);
	if (mipidsi_rpm_enable) {
		pm_runtime_enable(&pdev->dev);
	} else {
		pm_runtime_disable(&pdev->dev);
	}

	return 0;
}

static int32_t hobot_mipi_dsi_host_reset_init(struct platform_device *pdev,
					  struct mipi_dsi_host_priv_s *priv)
{
	char rst_name[20];
	struct device *dev = &pdev->dev;
	int32_t ret = 0;

	(void)snprintf(rst_name, sizeof(rst_name), "mipi_tx%d_dsi_rst", priv->port);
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
		DRM_DEV_ERROR(dev, "failed to reset mipi dsi\n");
	}

	return ret;

}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_mipi_dsi_host_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hobot_mipi_dsi_host_s *dsi;
	struct mipi_dsi_host_priv_s *dsi_priv;
	int32_t ret;

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret = mipidsi_runtime_probe(pdev);
	if (ret) {
		DRM_ERROR("failed to init dsi pm runtime\n");
		return ret;
	}
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	dsi = devm_kzalloc(dev, sizeof(*dsi), GFP_KERNEL);
	if (NULL == dsi) {
		DRM_DEV_ERROR(dev, "fail to kzalloc for mipi_dsi\n");
		return -ENOMEM;
	}
	dsi->dev = dev;
	platform_set_drvdata(pdev, dsi);
	dev_set_drvdata(dev, dsi);

	ret = hobot_mipi_dsi_parse_dt(dsi);
	if (ret) {
		DRM_DEV_ERROR(dev, "failed to parse mipi_dsi%d DT\n", dsi->port);
		return ret;
	}

	dsi_priv = mipi_dsi_host_get_priv_data((int32_t)dsi->port);
	if (IS_ERR_OR_NULL(dsi_priv)) {
		DRM_DEV_ERROR(dev, "mipi_dsi%d priv data get failed.\n", dsi->port);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(dsi_priv);
	}
	dsi_priv->port = (int32_t)dsi->port;
	dsi_priv->status = 0;
	dsi_priv->cur_dev = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv->status = BIT(MIPI_DSI_HOST_DEINIT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	spin_lock_init(&dsi_priv->hw_lock);
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	dsi_io_lock_init();

	dsi_priv->debugfs = mipi_dsi_host_create_debugfs(&dsi_priv->debug, (uint8_t)dsi->port);
	if (NULL == dsi_priv->debugfs) {
		DRM_DEV_ERROR(dev, "dsi create debugfs file(%d)", ret);
		ret = -EFAULT;
		return ret;
	}
	// 2. init struct hobot_mipi_dsi_host_s
	ret = hobot_mipi_dsi_host_reg_init(pdev, dsi, dsi_priv);
	if (ret) {
		DRM_DEV_ERROR(dev, "Failed to get register[%d].\n", ret);
		return ret;
	}

	ret = hobot_mipi_dsi_host_irq_init(pdev, dsi, dsi_priv);
	if (ret) {
		return ret;
	}
#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret = hobot_mipi_dsi_host_reset_init(pdev, dsi_priv);
	if (ret) {
		return ret;
	}
#endif
	dsi->pdata = of_device_get_match_data(dev);
	if (ret) {
		DRM_DEV_ERROR(dev, "Failed to get register[%d].\n", ret);
		return ret;
	}

	ret = hobot_mipi_dsi_host_clk_init(pdev, dsi, dsi_priv);
	if (ret) {
		return ret;
	}

	dsi_priv->ops = hobot_mipi_dsi_host_hw_ops;
	ret = hobot_mipi_dsi_host_attach_dphy(dsi, dsi_priv);
	if (ret) {
		DRM_DEV_ERROR(dev, "failed to attach mipi_dsi%d tx dphy\n", dsi->port);
		return ret;
	}

	dsi->dsi_host.ops = &hb_mipi_dsi_host_ops;
	dsi->dsi_host.dev = dev;
	ret = mipi_dsi_host_register(&dsi->dsi_host);
	if (ret) {
		DRM_DEV_ERROR(dev, "fail to register mipi_dsi%d to DRM Core\n", dsi->port);
		return ret;
	}

	ret = component_add(dev, &hobot_mipi_dsi_ops);
	if (ret) {
		dev_err(dev, "fail to register a component, mipi_dsi%d\n", dsi->port);
		mipi_dsi_host_unregister(&dsi->dsi_host);
		return ret;
	}
	DRM_DEV_INFO(dev, "MIPI DSI HOST%d probe success\n", dsi->port);

	return ret;
}

static int32_t hb_mipi_dsi_host_remove(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_mipi_dsi_host_s *dsi = platform_get_drvdata(pdev);
	struct mipi_dsi_host_priv_s *priv = NULL;

	if (NULL != dsi) {
		mipi_dsi_host_unregister(&dsi->dsi_host);
	}
	component_del(&pdev->dev, &hobot_mipi_dsi_ops);

	if (NULL != dsi) {
		ret = hobot_mipi_dsi_tx_detach_dphy(dsi);
		if (ret) {
			DRM_DEV_ERROR(dev, "hobot mipi_dsi%d detach fail.\n", dsi->port);
		} else {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			DRM_DEV_DEBUG_DRIVER(dev, "hobot mipi_dsi%d remove successfully.\n", dsi->port);
		}

		priv = mipi_dsi_host_get_priv_data((int32_t)dsi->port);
		if (IS_ERR_OR_NULL(priv)) {
			DRM_DEV_ERROR(dev, "mipi_dsi%d priv data get failed.\n", dsi->port);
		} else {
			debugfs_remove(priv->debugfs);
		}
	}
#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	if (mipidsi_rpm_enable) {
		pm_runtime_disable(&pdev->dev);
	}
	pm_runtime_set_suspended(&pdev->dev);
#endif

	return ret;
}

static const struct of_device_id hb_mipi_dsi_dt_ids[] = {
	{.compatible = "hobot,mipi-dsi-host"},
	{/* sentinel */ }
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hb_mipi_dsi_dt_ids);

struct platform_driver hobot_mipi_dsi_host_driver = {
	.probe		= hb_mipi_dsi_host_probe,
	.remove		= hb_mipi_dsi_host_remove,
	.driver		= {
		.of_match_table = hb_mipi_dsi_dt_ids,
		.name	= DSI_DRIVER_NAME,
	},
};

MODULE_VERSION("1.0.0");
MODULE_DESCRIPTION("HORIZON MIPI DSI host controller driver");
MODULE_AUTHOR("Yuxin.ye <yuxin.ye@horizon.cc>");
MODULE_LICENSE("GPL");
