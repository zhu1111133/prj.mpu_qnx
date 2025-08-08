/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/iopoll.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>

#include <video/display_timing.h>
#include <video/of_display_timing.h>
#include <video/videomode.h>
#include <video/mipi_display.h>
#include <linux/media-bus-format.h>
#include <linux/i2c.h>
#include <linux/backlight.h>

#include <drm/drm_crtc.h>
#include <drm/drm_device.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_panel.h>
#include <drm/drm_edid.h>

#define MAX_DISPLAY_PORT 2U

/**
 * @modes: Pointer to array of fixed modes appropriate for this panel.  If
 *         only one mode then this can just be the address of this the mode.
 *         NOTE: cannot be used with "timings" and also if this is specified
 *         then you cannot override the mode in the device tree.
 * @num_modes: Number of elements in modes array.
 * @timings: Pointer to array of display timings.  NOTE: cannot be used with
 *           "modes" and also these will be used to validate a device tree
 *           override if one is present.
 * @num_timings: Number of elements in timings array.
 * @bpc: Bits per color.
 * @size: Structure containing the physical size of this panel.
 * @delay: Structure containing various delay values for this panel.
 * @bus_format: See MEDIA_BUS_FMT_... defines.
 * @bus_flags: See DRM_BUS_FLAG_... defines.
 */
 //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct panel_desc {
	const struct drm_display_mode *modes;
	uint32_t num_modes;
	char *name;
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

	u32 bus_format;
	u32 bus_flags;
	int32_t connector_type;
};

struct hobot_panel {
	struct drm_panel base;
	struct device *dev;
	uint32_t port;
	bool prepared;
	bool enabled;
	bool no_hpd;

	const struct panel_desc *desc;

	struct regulator *supply;
	struct i2c_adapter *ddc;

	struct gpio_desc *enable_gpio;
	struct gpio_desc *hpd_gpio;

	struct drm_display_mode override_mode;

	enum drm_panel_orientation orientation;
};

static inline struct hobot_panel *to_hobot_panel(struct drm_panel *panel)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return container_of(panel, struct hobot_panel, base);
}

static uint32_t hobot_panel_get_timings_modes(struct hobot_panel *panel,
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

static uint32_t hobot_panel_get_display_modes(struct hobot_panel *panel,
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

		drm_mode_set_name(mode);

		drm_mode_probed_add(connector, mode);
		num++;
	}

	return num;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hobot_panel_get_non_edid_modes(struct hobot_panel *panel,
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
		if (mode != NULL) {
			drm_mode_probed_add(connector, mode);
			num = 1;
		} else {
			dev_err(panel->base.dev, "failed to add override mode\n");
		}
	}

	/* Only add timings if override was not there or failed to validate */
	if (num == 0U && 0U != panel->desc->num_timings)
		num = hobot_panel_get_timings_modes(panel, connector);

	/*
	 * Only add fixed modes if timings/override added no mode.
	 *
	 * We should only ever have either the display timings specified
	 * or a fixed mode. Anything else is rather bogus.
	 */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	WARN_ON(0U != panel->desc->num_timings && 0U != panel->desc->num_modes);
	if (num == 0U)
		num = hobot_panel_get_display_modes(panel, connector);

	connector->display_info.bpc = panel->desc->bpc;
	connector->display_info.width_mm = panel->desc->size.width;
	connector->display_info.height_mm = panel->desc->size.height;
	if (panel->desc->bus_format)
		drm_display_info_set_bus_formats(&connector->display_info,
						 &panel->desc->bus_format, 1);
	connector->display_info.bus_flags = panel->desc->bus_flags;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return num;
}

static int32_t hobot_panel_disable(struct drm_panel *panel)
{
	struct hobot_panel *p = to_hobot_panel(panel);

	if (!p->enabled) {
		dev_warn(p->dev, "panel already disable\n");
		return 0;
	}

	if (p->desc->delay.disable)
		msleep(p->desc->delay.disable);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	p->enabled = false;

	return 0;
}

static int32_t hobot_panel_unprepare(struct drm_panel *panel)
{
	struct hobot_panel *p = to_hobot_panel(panel);

	if (!p->prepared) {
		dev_warn(p->dev, "panel already unprepare\n");
		return 0;
	}

	gpiod_set_value_cansleep(p->enable_gpio, 0);

	regulator_disable(p->supply);

	if (p->desc->delay.unprepare)
		msleep(p->desc->delay.unprepare);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	p->prepared = false;

	return 0;
}

static int32_t hobot_panel_get_hpd_gpio(struct device *dev,
				     struct hobot_panel *p, bool from_probe)
{
	int32_t err;

	p->hpd_gpio = devm_gpiod_get_optional(dev, "hpd", GPIOD_IN);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(p->hpd_gpio)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		err = PTR_ERR(p->hpd_gpio);

		/*
		 * If we're called from probe we won't consider '-EPROBE_DEFER'
		 * to be an error--we'll leave the error code in "hpd_gpio".
		 * When we try to use it we'll try again.  This allows for
		 * circular dependencies where the component providing the
		 * hpd gpio needs the panel to init before probing.
		 */
		if (err != -EPROBE_DEFER || !from_probe) {
			dev_err(dev, "failed to get 'hpd' GPIO: %d\n", err);
			return err;
		}
	}

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hobot_panel_prepare(struct drm_panel *panel)
{
	struct hobot_panel *p = to_hobot_panel(panel);
	uint32_t delay;
	int32_t err;
	int32_t hpd_asserted;

	if (p->prepared) {
		dev_warn(p->dev, "panel already prepare\n");
		return 0;
	}

	err = regulator_enable(p->supply);
	if (err < 0) {
		dev_err(panel->dev, "failed to enable supply: %d\n", err);
		return err;
	}

	gpiod_set_value_cansleep(p->enable_gpio, 1);

	delay = p->desc->delay.prepare;
	if (p->no_hpd)
		delay += p->desc->delay.hpd_absent_delay;
	if (delay)
		msleep(delay);

	if (p->hpd_gpio != NULL) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		if (IS_ERR(p->hpd_gpio)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			err = hobot_panel_get_hpd_gpio(panel->dev, p, false);
			if (err)
				return err;
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		err = readx_poll_timeout(gpiod_get_value_cansleep, p->hpd_gpio,
					 hpd_asserted, hpd_asserted,
					 1000, 2000000);
		if (hpd_asserted < 0)
			err = hpd_asserted;

		if (err) {
			dev_err(panel->dev,
				"error waiting for hpd GPIO: %d\n", err);
			return err;
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	p->prepared = true;

	return 0;
}

static int32_t hobot_panel_enable(struct drm_panel *panel)
{
	struct hobot_panel *p = to_hobot_panel(panel);

	if (p->enabled) {
		dev_warn(p->dev, "panel already enable\n");
		return 0;
	}

	if (p->desc->delay.enable)
		msleep(p->desc->delay.enable);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	p->enabled = true;

	return 0;
}

static int32_t hobot_panel_get_modes(struct drm_panel *panel,
				  struct drm_connector *connector)
{
	struct hobot_panel *p = to_hobot_panel(panel);
	int32_t num = 0;

	/* probe EDID if a DDC bus is available */
	if (p->ddc != NULL) {
		struct edid *panel_edid = drm_get_edid(connector, p->ddc);

		drm_connector_update_edid_property(connector, panel_edid);
		if (panel_edid != NULL) {
			num += drm_add_edid_modes(connector, panel_edid);
			kfree(panel_edid);
		}
	}

	/* add hard-coded panel modes */
	num += hobot_panel_get_non_edid_modes(p, connector);

	/* set up connector's "panel orientation" property */
	drm_connector_set_panel_orientation(connector, p->orientation);

	return num;
}

static int32_t hobot_panel_get_timings(struct drm_panel *panel,
				    uint32_t num_timings,
				    struct display_timing *timings)
{
	struct hobot_panel *p = to_hobot_panel(panel);
	uint32_t i;

	if (p->desc->num_timings < num_timings)
		num_timings = p->desc->num_timings;

	if (timings != NULL)
		for (i = 0; i < num_timings; i++)
			timings[i] = p->desc->timings[i];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return p->desc->num_timings;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct drm_panel_funcs hobot_panel_funcs = {
	.disable = hobot_panel_disable,
	.unprepare = hobot_panel_unprepare,
	.prepare = hobot_panel_prepare,
	.enable = hobot_panel_enable,
	.get_modes = hobot_panel_get_modes,
	.get_timings = hobot_panel_get_timings,
};

static struct panel_desc panel_dpi;

static int32_t panel_dpi_probe(struct device *dev,
			   struct hobot_panel *panel)
{
	struct display_timing *timing;
	const struct device_node *np;
	struct panel_desc *desc;
	uint32_t bus_flags;
	struct videomode vm;
	int32_t ret;

	np = dev->of_node;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	desc = devm_kzalloc(dev, sizeof(*desc), GFP_KERNEL);
	if (NULL == desc) {
		dev_err(dev, "alloc panel_desc failed\n");
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	timing = devm_kzalloc(dev, sizeof(*timing), GFP_KERNEL);
	if (NULL == timing) {
		dev_err(dev, "alloc display_timing failed\n");
		return -ENOMEM;
	}

	ret = of_get_display_timing(np, "panel-timing", timing);
	if (ret < 0) {
		dev_err(dev, "%pOF: no panel-timing node found for \"panel-dpi\" binding\n",
			np);
		return ret;
	}

	desc->timings = timing;
	desc->num_timings = 1;

	of_property_read_u32(np, "width-mm", &desc->size.width);
	of_property_read_u32(np, "height-mm", &desc->size.height);

	/* Extract bus_flags from display_timing */
	bus_flags = 0;
	vm.flags = timing->flags;
	drm_bus_flags_from_videomode(&vm, &bus_flags);
	desc->bus_flags = bus_flags;

	/* We do not know the connector for the DT node, so guess it */
	desc->connector_type = DRM_MODE_CONNECTOR_DPI;

	panel->desc = desc;

	return 0;
}

#define PANEL_SIMPLE_BOUNDS_CHECK(to_check, bounds, field) \
	((to_check->field.typ >= bounds->field.min) && \
	 (to_check->field.typ <= bounds->field.max))
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void hobot_panel_parse_panel_timing_node(struct device *dev,
						 struct hobot_panel *panel,
						 const struct display_timing *ot)
{
	const struct panel_desc *desc = panel->desc;
	struct videomode vm;
	uint32_t i;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(0U != desc->num_modes)) {
		dev_err(dev, "Reject override mode: panel has a fixed mode\n");
		return;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(0U == desc->num_timings)) {
		dev_err(dev, "Reject override mode: no timings specified\n");
		return;
	}

	for (i = 0; i < panel->desc->num_timings; i++) {
		const struct display_timing *dt = &panel->desc->timings[i];
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		if (!PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, hactive) ||
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, hfront_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, hback_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, hsync_len) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, vactive) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, vfront_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, vback_porch) ||
		    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		    !PANEL_SIMPLE_BOUNDS_CHECK(ot, dt, vsync_len))
			continue;

		if (ot->flags != dt->flags)
			continue;

		videomode_from_timing(ot, &vm);
		drm_display_mode_from_videomode(&vm, &panel->override_mode);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		panel->override_mode.type |= DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED;
		break;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(0U == panel->override_mode.type))
		dev_err(dev, "Reject override mode: No display_timing found\n");
}

static int32_t dsi_panel_set_brightness(struct backlight_device *bl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_panel *panel =  bl_get_data(bl);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	struct mipi_dsi_device *dsi = container_of(panel->dev, struct mipi_dsi_device, dev);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	u8 brightness = bl->props.brightness;
	int32_t ret;

	dev_info(&dsi->dev, "set brightness %d\n", brightness);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_dcs_write(dsi, MIPI_DCS_SET_DISPLAY_BRIGHTNESS,
				 &brightness,
				 sizeof(brightness));
	if (ret < 0) {
		dev_err(&dsi->dev, "DCS SET_DISPLAY_BRIGHTNESS failed");
		return ret;
	}

	return 0;
}

//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
static const struct backlight_ops dsi_panel_bl_ops = {
	.update_status = dsi_panel_set_brightness,
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t hobot_panel_probe(struct device *dev, const struct panel_desc *desc)
{
	struct hobot_panel *panel;
	struct display_timing dt;
	struct device_node *ddc;
	uint32_t port;
	int32_t connector_type;
	u32 bus_flags;
	int32_t err;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	panel = devm_kzalloc(dev, sizeof(*panel), GFP_KERNEL);
	if (NULL == panel) {
		dev_err(dev, "failed to alloc panel struct\n");
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	panel->enabled = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	panel->prepared = false;
	panel->desc = desc;
	panel->dev = dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	port = of_alias_get_id(dev->of_node, "dsi_panel");
	if (port >= MAX_DISPLAY_PORT) {
		dev_err(dev, "failed to get panel id[%d]\n", port);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return port;
	}
	panel->port = port;

	panel->no_hpd = of_property_read_bool(dev->of_node, "no-hpd");
	if (!panel->no_hpd) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		err = hobot_panel_get_hpd_gpio(dev, panel, true);
		if (err) {
			dev_err(dev, "failed to get panel hpd gpio\n");
			return err;
		}
	}

	panel->supply = devm_regulator_get(dev, "power");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR(panel->supply)) {
		dev_err(dev, "failed to get panel supply\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(panel->supply);
	}


	panel->enable_gpio = devm_gpiod_get_optional(dev, "enable",
						     GPIOD_OUT_LOW);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR(panel->enable_gpio)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		err = PTR_ERR(panel->enable_gpio);
		if (err != -EPROBE_DEFER)
			dev_err(dev, "failed to request GPIO: %d\n", err);
		return err;
	}

	err = of_drm_get_panel_orientation(dev->of_node, &panel->orientation);
	if (err) {
		dev_err(dev, "%pOF: failed to get orientation %d\n", dev->of_node, err);
		return err;
	}

	ddc = of_parse_phandle(dev->of_node, "ddc-i2c-bus", 0);
	if (ddc != NULL) {
		panel->ddc = of_find_i2c_adapter_by_node(ddc);
		of_node_put(ddc);

		if (NULL == panel->ddc) {
			dev_err(dev, "failed to get ddc i2c bus\n");
			return -EPROBE_DEFER;
		}
	}

	if (desc == &panel_dpi) {
		/* Handle the generic panel-dpi binding */
		err = panel_dpi_probe(dev, panel);
		if (err) {
			dev_err(dev, "failed to probe panel_dpi\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free_ddc;
		}
	} else {
		if (0 == of_get_display_timing(dev->of_node, "panel-timing", &dt))
			hobot_panel_parse_panel_timing_node(dev, panel, &dt);
	}

	connector_type = desc->connector_type;
	/* Catch common mistakes for panels. */
	switch (connector_type) {
	case DRM_MODE_CONNECTOR_Unknown:
		dev_warn(dev, "Specify missing connector_type\n");
		connector_type = DRM_MODE_CONNECTOR_DPI;
		break;
	case DRM_MODE_CONNECTOR_LVDS:
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ON(desc->bus_flags &
			~(DRM_BUS_FLAG_DE_LOW |
			  DRM_BUS_FLAG_DE_HIGH |
			  DRM_BUS_FLAG_DATA_MSB_TO_LSB |
			  DRM_BUS_FLAG_DATA_LSB_TO_MSB));
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ON(desc->bus_format != MEDIA_BUS_FMT_RGB666_1X7X3_SPWG &&
			desc->bus_format != MEDIA_BUS_FMT_RGB888_1X7X4_SPWG &&
			desc->bus_format != MEDIA_BUS_FMT_RGB888_1X7X4_JEIDA);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ON(desc->bus_format == MEDIA_BUS_FMT_RGB666_1X7X3_SPWG &&
			desc->bpc != 6U);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ON((desc->bus_format == MEDIA_BUS_FMT_RGB888_1X7X4_SPWG ||
			 desc->bus_format == MEDIA_BUS_FMT_RGB888_1X7X4_JEIDA) &&
			desc->bpc != 8U);
		break;
	case DRM_MODE_CONNECTOR_eDP:
		if (desc->bus_format == 0U)
			dev_warn(dev, "Specify missing bus_format\n");
		if (desc->bpc != 6U && desc->bpc != 8U)
			dev_warn(dev, "Expected bpc in {6,8} but got: %u\n", desc->bpc);
		break;
	case DRM_MODE_CONNECTOR_DSI:
		if (desc->bpc != 6U && desc->bpc != 8U)
			dev_warn(dev, "Expected bpc in {6,8} but got: %u\n", desc->bpc);
		break;
	case DRM_MODE_CONNECTOR_DPI:
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		bus_flags = DRM_BUS_FLAG_DE_LOW |
			    DRM_BUS_FLAG_DE_HIGH |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_PIXDATA_SAMPLE_POSEDGE |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_PIXDATA_SAMPLE_NEGEDGE |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_DATA_MSB_TO_LSB |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_DATA_LSB_TO_MSB |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_SYNC_SAMPLE_POSEDGE |
			    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			    DRM_BUS_FLAG_SYNC_SAMPLE_NEGEDGE;
		if (desc->bus_flags & ~bus_flags)
			dev_warn(dev, "Unexpected bus_flags(%d)\n", desc->bus_flags & ~bus_flags);
		if (0U == (desc->bus_flags & bus_flags))
			dev_warn(dev, "Specify missing bus_flags\n");
		if (desc->bus_format == 0U)
			dev_warn(dev, "Specify missing bus_format\n");
		if (desc->bpc != 6U && desc->bpc != 8U)
			dev_warn(dev, "Expected bpc in {6,8} but got: %u\n", desc->bpc);
		break;
	default:
		dev_warn(dev, "Specify a valid connector_type: %d\n", desc->connector_type);
		connector_type = DRM_MODE_CONNECTOR_DPI;
		break;
	}

	drm_panel_init(&panel->base, dev, &hobot_panel_funcs, connector_type);

	err = drm_panel_of_backlight(&panel->base);
	if (err) {
		dev_err(dev, "failed to get panel backlight\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_ddc;
	}

	drm_panel_add(&panel->base);

	dev_set_drvdata(dev, panel);
	dev_info(dev, "%s done\n", __func__);

	return 0;

err_free_ddc:
	if (NULL != panel->ddc)
		put_device(&panel->ddc->dev);

	return err;
}

static int32_t hobot_panel_remove(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_panel *panel = dev_get_drvdata(dev);

	drm_panel_remove(&panel->base);
	drm_panel_disable(&panel->base);
	drm_panel_unprepare(&panel->base);

	if (NULL != panel->ddc)
		put_device(&panel->ddc->dev);

	return 0;
}

static void hobot_panel_shutdown(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_panel *panel = dev_get_drvdata(dev);

	drm_panel_disable(&panel->base);
	drm_panel_unprepare(&panel->base);
}

static const struct drm_display_mode hobot_panel_mode = {
	.clock = 148800,
	.hdisplay = 1920,
	.hsync_start = 1920 + 88,
	.hsync_end = 1920 + 88 + 44,
	.htotal = 1920 + 88 + 44 + 148,
	.vdisplay = 1080,
	.vsync_start = 1080 + 4,
	.vsync_end = 1080 + 4 + 5,
	.vtotal = 1080 + 4 + 5 + 36,
};

static const struct panel_desc hobot_panel_desc = {
	.modes = &hobot_panel_mode,
	.name = "hobot_dsi_panel",
	.num_modes = 1,
	.bpc = 6,
	.size = {
		.width = 217,
		.height = 136,
	},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	.bus_flags = DRM_BUS_FLAG_DE_HIGH,
	.bus_format = MEDIA_BUS_FMT_RGB888_1X7X4_SPWG,
	.connector_type = DRM_MODE_CONNECTOR_DSI,
};

static const struct of_device_id platform_of_match[] = {
	{
		.compatible = "hobot,no-panel",
		.data = &hobot_panel_desc,
	}, {
		/* Must be the last entry */
		.compatible = "panel-dpi",
		.data = &panel_dpi,
	}, {
		/* sentinel */
	}
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, platform_of_match);

static int32_t hobot_panel_platform_probe(struct platform_device *pdev)
{
	const struct of_device_id *id;
	int32_t ret = 0;

	id = of_match_node(platform_of_match, pdev->dev.of_node);
	if (NULL == id) {
		dev_err(NULL, "failed to match hobot panel\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = hobot_panel_probe(&pdev->dev, id->data);
	if (ret) {
		dev_err(&pdev->dev, "failed to probe hobot panel\n");
	}

	return ret;
}

static int32_t hobot_panel_platform_remove(struct platform_device *pdev)
{
	return hobot_panel_remove(&pdev->dev);
}

static void hobot_panel_platform_shutdown(struct platform_device *pdev)
{
	hobot_panel_shutdown(&pdev->dev);
}

static struct platform_driver hobot_panel_platform_driver = {
	.driver = {
		.name = "hobot-no-panel",
		.of_match_table = platform_of_match,
	},
	.probe = hobot_panel_platform_probe,
	.remove = hobot_panel_platform_remove,
	.shutdown = hobot_panel_platform_shutdown,
};

struct panel_desc_dsi {
	struct panel_desc desc;

	unsigned long flags;
	enum mipi_dsi_pixel_format format;
	uint32_t lanes;
};

static const struct drm_display_mode hobot_panel_dsi_mode = {
	.clock = 148500,
	.hdisplay = 1920,
	.hsync_start = 1920 + 88,
	.hsync_end = 1920 + 88 + 44,
	.htotal = 1920 + 88 + 44 + 148,
	.vdisplay = 1080,
	.vsync_start = 1080 + 4,
	.vsync_end = 1080 + 4 + 5,
	.vtotal = 1080 + 4 + 5 + 36,
};

static const struct panel_desc_dsi hobot_dsi_panel = {
	.desc = {
		.modes = &hobot_panel_dsi_mode,
		.num_modes = 1,
		.bpc = 8,
		.size = {
			.width = 108,
			.height = 272,
		},
		.connector_type = DRM_MODE_CONNECTOR_DSI,
	},
	.flags = MIPI_DSI_MODE_VIDEO_BURST,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	.format = 4,
	.lanes = 4,
};

static const struct of_device_id dsi_of_match[] = {
	{
		.compatible = "hobot,panel",
		.data = &hobot_dsi_panel
	}, {
		/* sentinel */
	}
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, dsi_of_match);

static int32_t hobot_panel_dsi_probe(struct mipi_dsi_device *dsi)
{
	const struct panel_desc_dsi *desc;
	const struct of_device_id *id;
	struct hobot_panel *panel;
	int32_t err;

	id = of_match_node(dsi_of_match, dsi->dev.of_node);
	if (NULL == id) {
		dev_err(NULL, "failed to match hobot dsi panel\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	desc = id->data;

	err = hobot_panel_probe(&dsi->dev, &desc->desc);
	if (err < 0)
		return err;

	dsi->mode_flags = desc->flags;
	dsi->format = desc->format;
	dsi->lanes = desc->lanes;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	panel = dev_get_drvdata(&dsi->dev);

	err = mipi_dsi_attach(dsi);
	if (err) {
		drm_panel_remove(&panel->base);
		return err;
	}

	return 0;
}

static void hobot_panel_dsi_remove(struct mipi_dsi_device *dsi)
{
	int32_t err;

	err = mipi_dsi_detach(dsi);
	if (err < 0)
		dev_err(&dsi->dev, "failed to detach from DSI host: %d\n", err);

	hobot_panel_remove(&dsi->dev);

	return;
}

static void hobot_panel_dsi_shutdown(struct mipi_dsi_device *dsi)
{
	hobot_panel_shutdown(&dsi->dev);
}

static struct mipi_dsi_driver hobot_panel_dsi_driver = {
	.driver = {
		.name = "hobot-panel-dsi",
		.of_match_table = dsi_of_match,
	},
	.probe = hobot_panel_dsi_probe,
	.remove = hobot_panel_dsi_remove,
	.shutdown = hobot_panel_dsi_shutdown,
};

static int32_t __init hobot_panel_init(void)
{
	int32_t err;

	err = platform_driver_register(&hobot_panel_platform_driver);
	if (err < 0) {
		dev_err(NULL, "failed to register hobot_panel_platform_driver\n");
		return err;
	}

	if (IS_ENABLED(CONFIG_DRM_MIPI_DSI)) {
		err = mipi_dsi_driver_register(&hobot_panel_dsi_driver);
		if (err < 0) {
			dev_err(NULL, "failed to register hobot_panel_dsi_driver\n");
			platform_driver_unregister(&hobot_panel_platform_driver);
			return err;
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_init(hobot_panel_init);

static void __exit hobot_panel_exit(void)
{
	if (IS_ENABLED(CONFIG_DRM_MIPI_DSI))
		mipi_dsi_driver_unregister(&hobot_panel_dsi_driver);

	platform_driver_unregister(&hobot_panel_platform_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(hobot_panel_exit);

MODULE_AUTHOR("yuxin.ye@horizon.cc");
MODULE_DESCRIPTION("DRM Driver for hobot panel");
MODULE_LICENSE("GPL and additional rights");
