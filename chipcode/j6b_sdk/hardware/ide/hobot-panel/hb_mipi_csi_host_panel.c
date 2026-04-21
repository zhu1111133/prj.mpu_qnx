/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/dev_printk.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/stddef.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/media-bus-format.h>
#include <linux/component.h>

#include <video/display_timing.h>
#include <video/of_display_timing.h>
#include <video/videomode.h>

#include <drm/drm_print.h>
#include <drm/drm_connector.h>
#include <osal.h>

#include "hb_mipi_csi_host_panel.h"

#define  PANEL_NAME "csi-host-panel"
#define DISPLAY_FLAGS_EXT_MAX9295E_A2Z BIT(20)
#define DISPLAY_FLAGS_EXT_MAX9295E_B2Z BIT(21)
#define DISPLAY_FLAGS_EXT_MAX9295E_A2XY_B2ZU BIT(22)
#define DISPLAY_FLAGS_EXT_MAX9295E_DUAL BIT(23)
#define DISPLAY_FLAGS_EXT_CURRENT BIT(31)

struct panel_desc {
	const struct drm_display_mode *modes;
	uint32_t num_modes;
	const struct display_timing *timings;
	uint32_t num_timings;

	uint32_t bpc;

	/**
	 * @width: width (in millimeters) of the panel's active display area
	 * @height: height (in millimeters) of the panel's active display area
	 */
	struct {
		uint32_t width;
		uint32_t height;
	} size;

	/**
	 * @prepare: the time (in milliseconds) that it takes for the panel to
	 *           become ready and start receiving video data
	 * @hpd_absent_delay: Add this to the prepare delay if we know Hot
	 *                    Plug Detect isn't used.
	 * @enable: the time (in milliseconds) that it takes for the panel to
	 *          display the first valid frame after starting to receive
	 *          video data
	 * @disable: the time (in milliseconds) that it takes for the panel to
	 *           turn the display off (no content is visible)
	 * @unprepare: the time (in milliseconds) that it takes for the panel
	 *             to power itself down completely
	 */
	struct {
		uint32_t prepare;
		uint32_t hpd_absent_delay;
		uint32_t enable;
		uint32_t disable;
		uint32_t unprepare;
	} delay;

	uint32_t bus_format;
	uint32_t bus_flags;
	int32_t connector_type;
};

static struct serial_board_adapt *g_board[2] = { NULL, NULL };

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct display_timing csi_host_panel_timing[] = {
	{
		.pixelclock = { 148500000, 148500000, 148500000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 88, 88, 88 },
		.hback_porch = { 148, 148, 148 },
		.hsync_len = { 44, 44, 44 },
		.vactive = { 100, 1080, 1080 },
		.vfront_porch = { 4, 4, 4 },
		.vback_porch = { 36, 36, 36 },
		.vsync_len = { 5, 5, 5 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW),
	},
	{
		.pixelclock = { 74250000, 74250000, 74250000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 88, 88, 88 },
		.hback_porch = { 148, 148, 148 },
		.hsync_len = { 44, 44, 44 },
		.vactive = { 100, 1080, 1080 },
		.vfront_porch = { 4, 4, 4 },
		.vback_porch = { 36, 36, 36 },
		.vsync_len = { 5, 5, 5 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW),
	},
	{
		.pixelclock = { 74250000, 74250000, 74250000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 148, 148, 148 },
		.hback_porch = { 88, 88, 88 },
		.hsync_len = { 44, 44, 44 },
		.vactive = { 1080, 1080, 1080 },
		.vfront_porch = { 5, 5, 5 },
		.vback_porch = { 36, 36, 36 },
		.vsync_len = { 4, 4, 4 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW | DISPLAY_FLAGS_EXT_MAX9295E_A2Z),
	},
	{
		.pixelclock = { 74250000, 74250000, 74250000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 148, 148, 148 },
		.hback_porch = { 88, 88, 88 },
		.hsync_len = { 44, 44, 44 },
		.vactive = { 1080, 1080, 1080 },
		.vfront_porch = { 6, 6, 6 },
		.vback_porch = { 36, 36, 36 },
		.vsync_len = { 3, 3, 3 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW | DISPLAY_FLAGS_EXT_MAX9295E_B2Z),
	},
	{
		.pixelclock = { 74250000, 74250000, 74250000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 148, 148, 148 },
		.hback_porch = { 89, 89, 89 },
		.hsync_len = { 43, 43, 43 },
		.vactive = { 1080, 1080, 1080 },
		.vfront_porch = { 5, 5, 5 },
		.vback_porch = { 36, 36, 36 },
		.vsync_len = { 4, 4, 4 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW | DISPLAY_FLAGS_EXT_MAX9295E_A2XY_B2ZU),
	},
	{
		.pixelclock = { 74250000, 74250000, 74250000 },
		.hactive = { 1920, 1920, 1920 },
		.hfront_porch = { 148, 148, 148 },
		.hback_porch = { 88, 88, 88 },
		.hsync_len = { 44, 44, 44 },
		.vactive = { 1080, 1080, 1080 },
		.vfront_porch = { 6, 6, 6 },
		.vback_porch = { 35, 35, 35 },
		.vsync_len = { 4, 4, 4 },
		.flags = (enum display_flags)(DISPLAY_FLAGS_VSYNC_LOW | DISPLAY_FLAGS_HSYNC_LOW | DISPLAY_FLAGS_EXT_MAX9295E_DUAL),
	}
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct panel_desc csi_host_panel_desc = {
	.timings = csi_host_panel_timing,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	.num_timings = ARRAY_SIZE(csi_host_panel_timing),
	.bpc = 8,
	.size = {
		.width = 1920,
		.height = 1080,
	},
	.delay = {
		.prepare = 50,
		.enable = 200,
		.disable = 110,
		.unprepare = 1000,
	},
	.bus_format = MEDIA_BUS_FMT_YUYV8_1X16,
	.connector_type = DRM_MODE_CONNECTOR_VIRTUAL,
};

static int32_t store_serial_modes(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	struct csi_host_panel *panel = (struct csi_host_panel *)data;
	panel->board.serial_mode = (uint32_t)val;

	return 0;
}
static int32_t show_serial_modes(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	struct csi_host_panel *panel = (struct csi_host_panel *)data;

	*val = panel->board.serial_mode;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(serial_modes, show_serial_modes, store_serial_modes, "%llu\n");

int32_t hb_csi_panel_set_board_mode(uint32_t port, struct drm_display_mode *mode)
{
	struct serial_board_adapt *board = NULL;
	struct csi_host_panel *panel = NULL;
	if (port >= 2U) {
		DRM_ERROR("failed to parse port %d\n", port);
		return -EINVAL;
	}
	board = g_board[port];
	if (board == NULL) {
		//no board dts adapt, do nothing
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	panel = container_of(board, struct csi_host_panel, board);

	if (0 == strcmp(mode->name, "1920x1080MAX9295E_A2Z")) {
		panel->board.serial_mode = 0;
	} else if (0 == strcmp(mode->name, "1920x1080MAX9295E_B2Z")) {
		panel->board.serial_mode = 1;
	} else if (0 == strcmp(mode->name, "1920x1080MAX9295E_A2XY_B2ZU")) {
		panel->board.serial_mode = 2;
	} else if (0 == strcmp(mode->name, "1920x1080MAX9295E_DUAL")) {
		panel->board.serial_mode = 3;
	} else {
		panel->board.serial_mode = 0xFF;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],  ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],  ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_csi_panel_set_board_mode);

static inline struct csi_host_panel *to_csi_host_panel(struct drm_panel *panel)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(panel, struct csi_host_panel, base);
}

static int32_t csi_host_panel_disable(struct drm_panel *panel)
{
	struct csi_host_panel *p = to_csi_host_panel(panel);

	if (p->desc->delay.disable)
		msleep(p->desc->delay.disable);

	return 0;
}

static int32_t csi_host_panel_enable(struct drm_panel *panel)
{
	struct csi_host_panel *p = to_csi_host_panel(panel);

	if (p->desc->delay.enable)
		msleep(p->desc->delay.enable);

	if (p->board.bus_num != INVALID_BUS_NUM && p->board.serial_addr != INVALID_SERIAL_ADDR) {
		hb_mipi_serial_config(&p->board);
	}


	return 0;
}

static uint32_t csi_host_panel_get_timings_modes(struct csi_host_panel *panel,
						   struct drm_connector *connector)
{
	struct drm_display_mode *mode;
	uint32_t i, num = 0;

	for (i = 0; i < panel->desc->num_timings; i++) {
		const struct display_timing *dt = &panel->desc->timings[i];
		struct videomode vm;

		videomode_from_timing(dt, &vm);
		mode = drm_mode_create(connector->dev);
		if (NULL == mode) {
			dev_err(panel->base.dev, "failed to add mode %ux%u\n",
				dt->hactive.typ, dt->vactive.typ);
			continue;
		}

		drm_display_mode_from_videomode(&vm, mode);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (vm.flags & DISPLAY_FLAGS_EXT_MAX9295E_A2Z) {
			snprintf(mode->name, DRM_DISPLAY_MODE_LEN, "%dx%d%s",
				mode->hdisplay, mode->vdisplay,
				"MAX9295E_A2Z");
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if (vm.flags & DISPLAY_FLAGS_EXT_MAX9295E_B2Z) {
			snprintf(mode->name, DRM_DISPLAY_MODE_LEN, "%dx%d%s",
				mode->hdisplay, mode->vdisplay,
				"MAX9295E_B2Z");
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if (vm.flags & DISPLAY_FLAGS_EXT_MAX9295E_A2XY_B2ZU) {
			snprintf(mode->name, DRM_DISPLAY_MODE_LEN, "%dx%d%s",
				mode->hdisplay, mode->vdisplay,
				"MAX9295E_A2XY_B2ZU");
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if (vm.flags & DISPLAY_FLAGS_EXT_MAX9295E_DUAL) {
			snprintf(mode->name, DRM_DISPLAY_MODE_LEN, "%dx%d%s",
				mode->hdisplay, mode->vdisplay,
				"MAX9295E_DUAL");
		} else {
			/* nothing to do*/
			;
		}

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		mode->type |= DRM_MODE_TYPE_DRIVER;

		if (panel->desc->num_timings == 1U)
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			mode->type |= DRM_MODE_TYPE_PREFERRED;

		drm_mode_probed_add(connector, mode);
		num++;
	}

	return num;
}

static uint32_t csi_host_panel_get_display_modes(struct csi_host_panel *panel,
						   struct drm_connector *connector)
{
	struct drm_display_mode *mode;
	uint32_t i, num = 0;

	for (i = 0; i < panel->desc->num_modes; i++) {
		const struct drm_display_mode *m = &panel->desc->modes[i];

		mode = drm_mode_duplicate(connector->dev, m);
		if (NULL == mode) {
			dev_err(panel->base.dev, "failed to add mode %ux%u@%u\n",
				m->hdisplay, m->vdisplay,
				drm_mode_vrefresh(m));
			continue;
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		mode->type |= DRM_MODE_TYPE_DRIVER;

		if (panel->desc->num_modes == 1U)
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			mode->type |= DRM_MODE_TYPE_PREFERRED;

		drm_mode_probed_add(connector, mode);
		num++;
	}

	return num;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t csi_host_panel_get_non_edid_modes(struct csi_host_panel *panel,
					   struct drm_connector *connector)
{
	struct drm_display_mode *mode;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	bool has_override = panel->override_mode.type;
	uint32_t num = 0;

	if (NULL == panel->desc)
		return 0;

	if (has_override) {
		mode = drm_mode_duplicate(connector->dev,
					  &panel->override_mode);
		if (NULL != mode) {
			drm_mode_probed_add(connector, mode);
			num = 1;
		} else {
			dev_err(panel->base.dev, "failed to add override mode\n");
		}
	}

	/* Only add timings if override was not there or failed to validate */
	if (num == 0U && 0U != panel->desc->num_timings)
		num = csi_host_panel_get_timings_modes(panel, connector);

	/*
	 * Only add fixed modes if timings/override added no mode.
	 *
	 * We should only ever have either the display timings specified
	 * or a fixed mode. Anything else is rather bogus.
	 */
	 //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	WARN_ON((panel->desc->num_timings != 0U) && (panel->desc->num_modes != 0U));
	if (num == 0U)
		num = csi_host_panel_get_display_modes(panel, connector);

	connector->display_info.bpc = panel->desc->bpc;
	connector->display_info.width_mm = panel->desc->size.width;
	connector->display_info.height_mm = panel->desc->size.height;
	if (panel->desc->bus_format)
		drm_display_info_set_bus_formats(&connector->display_info,
						 &panel->desc->bus_format, 1);
	connector->display_info.bus_flags = panel->desc->bus_flags;

	return (int32_t)num;
}

static int32_t csi_host_panel_get_modes(struct drm_panel *panel,
				  struct drm_connector *connector)
{
	struct csi_host_panel *p = to_csi_host_panel(panel);
	int32_t num = 0;

	/* add hard-coded panel modes */
	num += csi_host_panel_get_non_edid_modes(p, connector);

	/* set up connector's "panel orientation" property */
	drm_connector_set_panel_orientation(connector, p->orientation);

	return num;
}

static int32_t csi_host_panel_get_timings(struct drm_panel *panel,
				    uint32_t num_timings,
				    struct display_timing *timings)
{
	struct csi_host_panel *p = to_csi_host_panel(panel);
	uint32_t i;

	if (p->desc->num_timings < num_timings)
		num_timings = p->desc->num_timings;

	if (NULL != timings) {
		for (i = 0; i < num_timings; i++)
			timings[i] = p->desc->timings[i];
		return (int32_t)p->desc->num_timings;
	}

	return -ENOMEM;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_panel_funcs csi_host_panel_funcs = {
	.disable = csi_host_panel_disable,
	.unprepare = NULL,
	.prepare = NULL,
	.enable = csi_host_panel_enable,
	.get_modes = csi_host_panel_get_modes,
	.get_timings = csi_host_panel_get_timings,
};

#define PANEL_BOUNDS_CHECK(to_check, bounds, field) \
	(to_check->field.typ >= bounds->field.min && \
	 to_check->field.typ <= bounds->field.max)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t panel_timing_check(const struct display_timing *ot, const struct display_timing *dt)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!PANEL_BOUNDS_CHECK(ot, dt, hactive) ||
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, hfront_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, hback_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, hsync_len) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, vactive) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, vfront_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, vback_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    !PANEL_BOUNDS_CHECK(ot, dt, vsync_len)) {
			return -1;
		}
	return 0;
}

static void csi_host_panel_parse_panel_timing_node(struct device *dev,
						 struct csi_host_panel *panel,
						 const struct display_timing *ot)
{
	const struct panel_desc *desc = panel->desc;
	struct videomode vm;
	uint32_t i;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(desc->num_modes != 0U)) {
		dev_err(dev, "Reject override mode: panel has a fixed mode\n");
		return;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(desc->num_timings == 0U)) {
		dev_err(dev, "Reject override mode: no timings specified\n");
		return;
	}

	for (i = 0; i < panel->desc->num_timings; i++) {
		const struct display_timing *dt = &panel->desc->timings[i];
		if (panel_timing_check(ot, dt) != 0) {
			dev_info(dev, "Timing miss match timing %d\n",i);
			continue;
		}


		if (ot->flags != dt->flags)
		{
			dev_info(dev, "Flags miss match timing %d-%d\n", ot->flags, dt->flags);
			continue;
		}


		videomode_from_timing(ot, &vm);
		drm_display_mode_from_videomode(&vm, &panel->override_mode);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		panel->override_mode.type |= (uint8_t)(DRM_MODE_TYPE_DRIVER |
					     	DRM_MODE_TYPE_PREFERRED);
		break;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(0U == panel->override_mode.type))
		dev_err(dev, "Reject override mode: No display_timing found\n");
}

static int32_t panel_bind(struct device *dev, struct device *master, void *data)
{
	return 0;
}

static void panel_unbind(struct device *dev, struct device *master, void *data)
{

}

static const struct component_ops csi_panel_component_ops = {
	.bind = panel_bind,
	.unbind = panel_unbind,
};

static const struct of_device_id csi_host_panel_match[] = {
	{
		.compatible = "hobot,mipi-csi-host-panel",
		.data = &csi_host_panel_desc,
	},{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, csi_host_panel_match);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t csi_board_info_parse(struct csi_host_panel *panel)
{
	uint32_t serial_addr = INVALID_SERIAL_ADDR;
	uint32_t bus_num = INVALID_BUS_NUM;
	const char *ser_name;
	uint32_t copy_port;
	struct device *dev = panel->dev;
	int32_t ret = 0;

	panel->board.bus_num = INVALID_BUS_NUM;
	panel->board.serial_addr = INVALID_SERIAL_ADDR;

	ret = of_property_read_u32(dev->of_node, "bus", &bus_num);
	if (ret) {
		dev_warn(dev, "panel no bus node\n");
		return 0;	//no need init board
	}

	ret = of_property_read_u32(dev->of_node, "ser_addr", &serial_addr);
	if (ret) {
		dev_warn(dev, "panel no ser_addr node\n");
		return 0;
	} else {
		ret = of_property_read_string(dev->of_node, "ser_name", &ser_name);
		if (ret) {
			dev_err(dev, "panel parse serial name failed\n");
			return ret;
		}
	}

	panel->board.bus_num = bus_num;
	panel->board.serial_addr = serial_addr;
	panel->board.serial_mode = 0xFF;
	strncpy(panel->board.serial_name, ser_name, sizeof(panel->board.serial_name));
	osal_mutex_init(&panel->board.bus_lock);

	if (panel->port == 0U) {
		copy_port = 1U;
	} else {
		copy_port = 0U;
	}

	if (g_board[copy_port] != NULL) {
		if (g_board[copy_port]->bus_num == panel->board.bus_num) {
			panel->board.need_open = 0;
		} else {
			panel->board.need_open = 1;
		}
	} else {
		panel->board.need_open = 1;
	}

	if (panel->board.bus_num != INVALID_BUS_NUM && panel->board.serial_addr != INVALID_SERIAL_ADDR) {
		if (panel->board.need_open) {
			ret = board_i2c_open(&panel->board, panel->board.bus_num, panel->board.serial_addr);
			if (ret) {
				dev_err(dev, "panel open i2c bus:%d faile(ret=%d)\n", panel->board.bus_num, ret);
				return ret;
			}
			g_board[panel->port] = &panel->board;
		} else {
			if (g_board[copy_port] != NULL) {
				panel->board.client = g_board[copy_port]->client;
				g_board[panel->port] = &panel->board;
			}
		}
	}

	return 0;
}

static int32_t csi_host_panel_platform_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	const struct of_device_id *id;
	int32_t connector_type;
	struct display_timing dt;
	const struct panel_desc *desc = NULL;
	struct csi_host_panel *panel = NULL;
	char devname[16] = {0, };

	id = of_match_node(csi_host_panel_match, pdev->dev.of_node);
	if (NULL == id)
		return -ENODEV;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	desc = (const struct panel_desc *)id->data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	panel = devm_kzalloc(dev, sizeof(*panel), GFP_KERNEL);
	if (NULL == panel)
		return -ENOMEM;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	panel->enabled = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	panel->prepared = false;
	panel->desc = desc;
	panel->dev = dev;

	panel->port = (uint32_t)of_alias_get_id(dev->of_node, "csi_panel");
	if (panel->port >= 2U) {
		DRM_ERROR("failed to parse port %d\n", panel->port);
		return -EFAULT;
	}

	ret = of_drm_get_panel_orientation(dev->of_node, &panel->orientation);
	if (ret) {
		dev_err(dev, "%pOF: failed to get orientation %d\n", dev->of_node, ret);
		return ret;
	}

	if (0 == of_get_display_timing(dev->of_node, "panel-timing", &dt)) {
		dev_info(dev, "parse device tree panel timing.\n");
		csi_host_panel_parse_panel_timing_node(dev, panel, &dt);
	}

	connector_type = desc->connector_type;

	drm_panel_init(&panel->base, dev, &csi_host_panel_funcs, connector_type);

	drm_panel_add(&panel->base);

	dev_set_drvdata(dev, panel);

	csi_board_info_parse(panel);

	snprintf(devname, sizeof(devname), "%s%d", "csi_panel", panel->port);
	panel->board.debugfs = debugfs_create_dir(devname, NULL);
	if (panel->board.debugfs == NULL) {
		return -EFAULT;
	}
	debugfs_create_file("serial_modes", (umode_t)0644, panel->board.debugfs, panel, &serial_modes);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "%s probe.\n", PANEL_NAME);
	return  component_add(dev, &csi_panel_component_ops);
}

static int32_t csi_host_panel_platform_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct csi_host_panel *panel = dev_get_drvdata(dev);

	component_del(dev, &csi_panel_component_ops);
	drm_panel_remove(&panel->base);
	drm_panel_disable(&panel->base);
	drm_panel_unprepare(&panel->base);
	if (panel->board.need_open == 1U) {
		board_i2c_release(&panel->board);
	}
	debugfs_remove(panel->board.debugfs);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "%s remove.\n", PANEL_NAME);
	return  0;
}

struct platform_driver csi_host_simple_panel_driver = {
	.driver = {
		.name = PANEL_NAME,
		.of_match_table = csi_host_panel_match,
	},
	.probe = csi_host_panel_platform_probe,
	.remove = csi_host_panel_platform_remove,
};

MODULE_AUTHOR("yuxin.ye <yuxin.ye@horizon.cc>");
MODULE_DESCRIPTION("DRM Driver for CSI HOST Panels");
