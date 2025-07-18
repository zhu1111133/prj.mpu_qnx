/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Be called by DRM Core
 * @file hb_idu_crtc.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/types.h>
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <linux/media-bus-format.h>

#include <drm/drm_atomic_helper.h>
#include <drm/drm_crtc.h>
#include <drm/hb_drm.h>
#include <drm/drm_print.h>

#include "hb_idu_crtc.h"
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 5, 0)
#include <drm/drm_vblank.h>
#endif

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief destroy hb crtc
 *
 * @param[in] crtc: drm crtc
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
*/
void hb_crtc_destroy(struct drm_crtc *crtc)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	drm_crtc_cleanup(crtc);
	kfree(hobot_crtc);
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief reset crtc, remove the connection between crtc ands encoder
 *
 * @param[in] crtc: drm crtc
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_crtc_reset(struct drm_crtc *crtc)
{
	struct hb_crtc_state *state;

	if (NULL != crtc->state) {
		__drm_atomic_helper_crtc_destroy_state(crtc->state);

		state = to_hb_crtc_state(crtc->state);
		kfree(state);
		crtc->state = NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (NULL == state) {
		DRM_DEV_ERROR(crtc->dev->dev, "Fail to alloc crtc state");
		return;
	}

	__drm_atomic_helper_crtc_reset(crtc, &state->base);

	state->output_fmt = MEDIA_BUS_FMT_RBG888_1X24;
	state->encoder_type = DRM_MODE_ENCODER_NONE;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void _hb_crtc_duplicate_blob(struct hb_crtc_state *state,
				    struct hb_crtc_state *ori_state)
{
	state->bg_color = ori_state->bg_color;
	state->gamma = ori_state->gamma;
	state->bchs = ori_state->bchs;
	state->dither = ori_state->dither;

	if (NULL != state->bg_color)
		drm_property_blob_get(state->bg_color);
	if (NULL != state->gamma)
		drm_property_blob_get(state->gamma);
	if (NULL != state->bchs)
		drm_property_blob_get(state->bchs);
	if (NULL != state->dither)
		drm_property_blob_get(state->dither);
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief replace blob property by new blob's id
*
* @param[in] dev: drm device
* @param[in] blob: pointer of struct drm_property_blob *, in order to update new pointer of struct drm_property_blob *
* @param[in] blob_id: blob id
* @param[in] expected_size: the property expected size
* @param[in] changed: changed field
*
* @retval "-EINVAL": blob id is invliad or new blob's length is not equal to old's
* @retval "0": succeed to replace blob property
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t _hb_crtc_set_property_blob_from_id(struct drm_device *dev,
					      struct drm_property_blob **blob,
					      uint64_t blob_id,
					      size_t expected_size,
					      bool *changed)
{
	struct drm_property_blob *new_blob = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	bool data_changed = false;

	if (blob_id) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		new_blob = drm_property_lookup_blob(dev, blob_id);
		if (new_blob == NULL) {
			DRM_DEV_ERROR(dev->dev, "Fail to look up blob %lld\n", blob_id);
			return -EINVAL;
		}

		if (new_blob->length != expected_size) {
			drm_property_blob_put(new_blob);
			DRM_DEV_ERROR(dev->dev, "Invalid new blob size\n");
			return -EINVAL;
		}
	}

	data_changed = drm_property_replace_blob(blob, new_blob);
	if (changed != NULL)
		*changed = data_changed;

	drm_property_blob_put(new_blob);

	return 0;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief kzalloc hb crtc state and inited by origial hb crtc state
 *
 * @param[in] crtc: drm crtc
 *
 * @retval "NULL": fail to duplicate state
 * @retval "!= NULL": succeed to duplicate state
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct drm_crtc_state *
hb_crtc_atomic_duplicate_state(struct drm_crtc *crtc)
{
	struct hb_crtc_state *ori_state;
	struct hb_crtc_state *state;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(NULL == crtc->state))
		return NULL;

	ori_state = to_hb_crtc_state(crtc->state);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (NULL == state) {
		DRM_DEV_ERROR(crtc->dev->dev, "Fail to alloc crtc state");
		return NULL;
	}


	__drm_atomic_helper_crtc_duplicate_state(crtc, &state->base);


	state->output_fmt = ori_state->output_fmt;
	state->encoder_type = ori_state->encoder_type;
	state->bpp = ori_state->bpp;
	state->underflow = ori_state->underflow;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->gamma_changed = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->bchs_changed = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->dither_changed = false;

	_hb_crtc_duplicate_blob(state, ori_state);

	return &state->base;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief destroy hb crtc state
 *
 * @param[in] crtc: drm crtc
 * @param[in] state: drm crtc state
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_crtc_atomic_destroy_state(struct drm_crtc *crtc,
					 struct drm_crtc_state *state)
{
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(state);

	__drm_atomic_helper_crtc_destroy_state(state);
	drm_property_blob_put(crtc_state->bg_color);
	drm_property_blob_put(crtc_state->gamma);
	drm_property_blob_put(crtc_state->bchs);
	drm_property_blob_put(crtc_state->dither);
	kfree(crtc_state);
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief atomic set crtc's property
 *
 * @param[in] crtc: drm crtc
 * @param[in] state: drm crtc state
 * @param[in] property: crtc's property
 * @param[in] val: value of property
 *
 * @retval "-EINVAL ": unknown property
 * @retval "0": succeed to set property
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_crtc_atomic_set_property(struct drm_crtc *crtc,
				       struct drm_crtc_state *state,
				       struct drm_property *prop,
				       uint64_t val)
{
	struct drm_device *dev = crtc->dev;
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(state);
	int32_t ret = 0;

	if (prop == hobot_crtc->bg_color) {
		ret = _hb_crtc_set_property_blob_from_id(
			dev, &crtc_state->bg_color, val,
			sizeof(struct drm_hb_color), NULL);
	} else if (prop == hobot_crtc->bchs_prop) {
		ret = _hb_crtc_set_property_blob_from_id(
			dev, &crtc_state->bchs, val,
			sizeof(struct drm_hb_bchs),
			&crtc_state->bchs_changed);
	} else if (prop == hobot_crtc->dither_prop) {
		ret = _hb_crtc_set_property_blob_from_id(
			dev, &crtc_state->dither, val,
			sizeof(struct drm_hb_dither),
			&crtc_state->dither_changed);
	} else {
		DRM_DEV_ERROR(dev->dev, "Invalid property\n");
		return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief atomic get crtc's property
 *
 * @param[in] crtc: drm crtc
 * @param[in] state: drm crtc state
 * @param[in] property: crtc's property
 * @param[in] val: store the value of property
 *
 * @retval "-EINVAL ": unknown property
 * @retval "0": succeed to get property
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_crtc_atomic_get_property(struct drm_crtc *crtc,
				       const struct drm_crtc_state *state,
				       struct drm_property *prop,
				       uint64_t *val)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	const struct hb_crtc_state *crtc_state = container_of(state, const struct hb_crtc_state, base);

	if (prop == hobot_crtc->dither_prop)
		*val = (crtc_state->dither != NULL) ?
			       crtc_state->dither->base.id :
			       0U;
	else if (prop == hobot_crtc->bg_color)
		*val = (crtc_state->bg_color != NULL) ?
			       crtc_state->bg_color->base.id :
			       0U;
	else if (prop == hobot_crtc->gamma_prop)
		*val = (crtc_state->gamma != NULL) ? crtc_state->gamma->base.id :
						0U;
	else if (prop == hobot_crtc->bchs_prop)
		*val = (crtc_state->bchs != NULL) ? crtc_state->bchs->base.id : 0U;
	else
		return -EINVAL;

	return 0;
}

#ifdef CONFIG_DEBUG_FS
static int32_t hb_crtc_debugfs_show(struct seq_file *s, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_crtc *crtc = s->private;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);
	struct drm_display_mode *mode = &crtc->state->adjusted_mode;

	seq_printf(s, "crtc[%u]: %s\n", crtc->base.id, crtc->name);
	seq_printf(s, "\tactive = %d\n", crtc->state->active);
	seq_printf(s, "\tsize = %dx%d\n", mode->hdisplay, mode->vdisplay);
	seq_printf(s, "\tbpp = %u\n", crtc_state->bpp);
	seq_printf(s, "\tunderflow = %d\n", crtc_state->underflow);

	return 0;
}

static int32_t hb_crtc_debugfs_open(struct inode *drm_inode, struct file *fl)
{
	return single_open(fl, hb_crtc_debugfs_show, drm_inode->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations hb_crtc_debugfs_fops = {
	.open = hb_crtc_debugfs_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static int32_t hb_crtc_debugfs_init(struct drm_crtc *crtc)
{
	debugfs_create_file("status", 0444, crtc->debugfs_entry, crtc,
			    &hb_crtc_debugfs_fops);

	return 0;
}
#else
static int32_t hb_crtc_debugfs_init(struct drm_crtc *crtc)
{
	return 0;
}
#endif /* CONFIG_DEBUG_FS */

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief init crtc debugfs, create status node
*
* @param[in] crtc: drm crtc
*
* @retval "0": succeed to register crtc
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_crtc_late_register(struct drm_crtc *crtc)
{
	return hb_crtc_debugfs_init(crtc);
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief enable vblank, actually enable interrupt
 *
 * @param[in] crtc: drm crtc
 *
 * @retval "0": succeed to enable vblank
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_crtc_enable_vblank(struct drm_crtc *crtc)
{
	int32_t ret = 0;
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	ret = hobot_crtc->funcs->enable_vblank(hobot_crtc->dev, crtc,
				 true); // hb_dc_enable_vblank
	if (0 != ret) {
		DRM_DEV_ERROR(crtc->dev->dev, "Fail to enable crtc%d vblank", crtc->index);
	}

	return ret;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief disable vblank, actually disable interrupt
 *
 * @param[in] crtc: drm crtc
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_crtc_disable_vblank(struct drm_crtc *crtc)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	hobot_crtc->funcs->enable_vblank(hobot_crtc->dev, crtc, false);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_crtc_funcs hb_drm_crtc_funcs = {
	.set_config = drm_atomic_helper_set_config,
	.destroy = hb_crtc_destroy,
	.page_flip = drm_atomic_helper_page_flip,
	.reset = hb_crtc_reset,
	.atomic_duplicate_state = hb_crtc_atomic_duplicate_state,
	.atomic_destroy_state = hb_crtc_atomic_destroy_state,
	.atomic_set_property = hb_crtc_atomic_set_property,
	.atomic_get_property = hb_crtc_atomic_get_property,
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
	.gamma_set = drm_atomic_helper_legacy_gamma_set,
#endif
	.late_register      = hb_crtc_late_register,
	.enable_vblank = hb_crtc_enable_vblank,
	.disable_vblank = hb_crtc_disable_vblank,
};

static uint32_t cal_pixel_bits(uint32_t bus_format)
{
	uint32_t bpp;

	switch (bus_format) {
	case MEDIA_BUS_FMT_RGB565_1X16:
	case MEDIA_BUS_FMT_UYVY8_1X16:
		bpp = 16;
		break;
	case MEDIA_BUS_FMT_RGB666_1X18:
	case MEDIA_BUS_FMT_RGB666_1X24_CPADHI:
		bpp = 18;
		break;
	case MEDIA_BUS_FMT_UYVY10_1X20:
		bpp = 20;
		break;
	case MEDIA_BUS_FMT_BGR888_1X24:
	case MEDIA_BUS_FMT_UYYVYY8_0_5X24:
	case MEDIA_BUS_FMT_YUV8_1X24:
		bpp = 24;
		break;
	case MEDIA_BUS_FMT_RGB101010_1X30:
	case MEDIA_BUS_FMT_UYYVYY10_0_5X30:
	case MEDIA_BUS_FMT_YUV10_1X30:
		bpp = 30;
		break;
	default:
		bpp = 24;
		break;
	}

	return bpp;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief
*
* @param[in] crtc: drm crtc
* @param[in] mode: the display mode that userspace requested
* @param[in] adjusted_mode: the mode that the encoders need to be fed with
*
* @retval "true": can fix up
* @retval "false": can not fix up
*
* @retval
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static bool hb_crtc_mode_fixup(struct drm_crtc *crtc,
			       const struct drm_display_mode *mode,
			       struct drm_display_mode *adjusted_mode)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	return hobot_crtc->funcs->mode_fixup(hobot_crtc->dev, mode,
					  adjusted_mode); // hb_dc_mode_fixup
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief set crtc mode and enable vblank events on a CRTC
*
* @param[in] crtc: drm crtc
* @param[in] old_state: drm crtc state, not be used here
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void hb_crtc_atomic_enable(struct drm_crtc *crtc,
				  struct drm_crtc_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);

	crtc_state->bpp = cal_pixel_bits(crtc_state->output_fmt);

	hobot_crtc->funcs->enable(hobot_crtc->dev, crtc); // hb_dc_enable

	drm_crtc_vblank_on(crtc);
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief disable crtc output and disable vblank event
*
* @param[in] crtc: drm crtc
* @param[in] old_state: drm crtc state, not be used here
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void hb_crtc_atomic_disable(struct drm_crtc *crtc,
				   struct drm_crtc_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	drm_crtc_vblank_off(crtc);

	hobot_crtc->funcs->disable(hobot_crtc->dev, crtc); // hb_dc_disable

	if (crtc->state->event && !crtc->state->active) {
		spin_lock_irq(&crtc->dev->event_lock);
		drm_crtc_send_vblank_event(crtc, crtc->state->event);
		spin_unlock_irq(&crtc->dev->event_lock);

		crtc->state->event = NULL;
	}
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief do preparatory work before any plane commit functions are called, e.g. update gamma
*
* @param[in] crtc: drm crtc
* @param[in] old_crtc_state: drm crtc state, not be used here
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void hb_crtc_atomic_begin(struct drm_crtc *crtc,
				 struct drm_crtc_state *old_crtc_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct device *dev = hobot_crtc->dev;
	struct drm_property_blob *blob = crtc->state->gamma_lut;
	struct drm_color_lut *lut;

	/* Standard GAMMA_LUT property entry point for 8x00*/
	if (crtc->state->color_mgmt_changed && hobot_crtc->funcs->enable_gamma &&
	    hobot_crtc->funcs->set_gamma) {
		if ((blob) && (blob->length)) {
			lut = blob->data;
			hobot_crtc->funcs->set_gamma(
				dev, crtc, lut,
				blob->length / sizeof(*lut)); // hb_dc_set_gamma
			hobot_crtc->funcs->enable_gamma(
				dev, crtc, true); // hb_dc_enable_gamma
		} else {
			hobot_crtc->funcs->enable_gamma(dev, crtc, false);
		}
	}

	if (hobot_crtc->funcs->config)
		hobot_crtc->funcs->config(dev, crtc); // hb_dc_conf_display
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief write crtc register
*
* @param[in] crtc: drm crtc
* @param[in] old_crtc_state: drm crtc state, not be used here
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void hb_crtc_atomic_flush(struct drm_crtc *crtc,
				 struct drm_crtc_state *old_crtc_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct drm_pending_vblank_event *event = crtc->state->event;

	hobot_crtc->funcs->commit(hobot_crtc->dev); // hb_dc_commit

	if (event) {
		WARN_ON(drm_crtc_vblank_get(crtc) != 0);

		spin_lock_irq(&crtc->dev->event_lock);
		drm_crtc_arm_vblank_event(crtc, event);
		spin_unlock_irq(&crtc->dev->event_lock);
		crtc->state->event = NULL;
	}
}
#else

static void hb_crtc_atomic_enable(struct drm_crtc *crtc,
				  struct drm_atomic_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);

	crtc_state->bpp = cal_pixel_bits(crtc_state->output_fmt);

	hobot_crtc->funcs->enable(hobot_crtc->dev, crtc); // hb_dc_enable

	drm_crtc_vblank_on(crtc);
}

static void hb_crtc_atomic_disable(struct drm_crtc *crtc,
				   struct drm_atomic_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);

	drm_crtc_vblank_off(crtc);

	hobot_crtc->funcs->disable(hobot_crtc->dev, crtc); // hb_dc_disable

	if (crtc->state->event != NULL && !crtc->state->active) {
		spin_lock_irq(&crtc->dev->event_lock);
		drm_crtc_send_vblank_event(crtc, crtc->state->event);
		spin_unlock_irq(&crtc->dev->event_lock);

		crtc->state->event = NULL;
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void hb_crtc_atomic_begin(struct drm_crtc *crtc,
				 struct drm_atomic_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct device *dev = hobot_crtc->dev;
	struct drm_property_blob *blob = crtc->state->gamma_lut;
	struct drm_color_lut *lut;
	const struct hb_crtc_funcs *funcs = hobot_crtc->funcs;

	/* Standard GAMMA_LUT property entry point for 8x00*/
	if (crtc->state->color_mgmt_changed && funcs != NULL && funcs->enable_gamma != NULL &&
	    funcs->set_gamma != NULL) {
		if ((blob != NULL) && (blob->length != 0U)) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			lut = blob->data;
			funcs->set_gamma(
				dev, crtc, lut,
				blob->length / sizeof(*lut)); // hb_dc_set_gamma
			funcs->enable_gamma(
				dev, crtc, true); // hb_dc_enable_gamma
		} else {
			funcs->enable_gamma(dev, crtc, false);
		}
	}

	if (funcs != NULL && NULL != funcs->config)
		funcs->config(dev, crtc); // hb_dc_conf_display
}

static void hb_crtc_atomic_flush(struct drm_crtc *crtc,
				 struct drm_atomic_state *old_state)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct drm_pending_vblank_event *event = crtc->state->event;

	hobot_crtc->funcs->commit(hobot_crtc->dev); // hb_dc_commit

	if (NULL != event) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ON(drm_crtc_vblank_get(crtc) != 0);

		spin_lock_irq(&crtc->dev->event_lock);
		drm_crtc_arm_vblank_event(crtc, event);
		spin_unlock_irq(&crtc->dev->event_lock);
		crtc->state->event = NULL;
	}
}
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_crtc_helper_funcs hb_crtc_helper_funcs = {
	.mode_fixup = hb_crtc_mode_fixup,
	.atomic_enable = hb_crtc_atomic_enable,
	.atomic_disable = hb_crtc_atomic_disable,
	.atomic_begin = hb_crtc_atomic_begin,
	.atomic_flush = hb_crtc_atomic_flush,
};

static int32_t hb_idu_gamma_property_create(struct drm_device *drm_dev, struct hb_crtc *crtc, struct hb_dc_info *info)
{
	int32_t ret = 0;

	if (info->std_color_lut) {
		ret = drm_mode_crtc_set_gamma_size(
			&crtc->base, info->max_gamma_size);
		if (ret) {
			DRM_DEV_ERROR(drm_dev->dev, "Fail to set the gamma table size.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			return ret;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		drm_crtc_enable_color_mgmt(&crtc->base, 0, false,
						info->max_gamma_size);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		crtc->gamma_prop = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "GAMMA", 0);

		if (NULL == crtc->gamma_prop) {
			DRM_DEV_ERROR(drm_dev->dev, "Fail to create drm gamma property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			return -ENOMEM;
		}
		drm_object_attach_property(&crtc->base.base,
						crtc->gamma_prop, 0);
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
struct hb_crtc *hb_crtc_create(struct drm_device *drm_dev,
			       struct hb_dc_info *info, uint32_t index)
{
	struct hb_crtc *crtc;
	struct drm_crtc *base;
	struct device *dev = drm_dev->dev;
	const struct hb_display_info *display_info = NULL;
	int32_t ret;

	if (NULL == info) {
		DRM_DEV_ERROR(dev, "DC info is NULL.\n");
		return NULL;
	}

	display_info = (const struct hb_display_info *)&info->displays[index];
	if (NULL == display_info) {
		DRM_DEV_ERROR(dev, "Display info is NULL.\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	crtc = kzalloc(sizeof(struct hb_crtc), GFP_KERNEL);
	if (NULL == crtc) {
		DRM_DEV_ERROR(dev, "Fail to malloc struct hb_crtc.\n");
		return NULL;
	}

	base = &crtc->base;
	ret = drm_crtc_init_with_planes(
		drm_dev, base, NULL, NULL, &hb_drm_crtc_funcs,
		display_info->name != NULL ? display_info->name : NULL);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to initialise a new CRTC object.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_crtc;
	}
	drm_crtc_helper_add(base, &hb_crtc_helper_funcs);

	/* Set up the crtc properties */
	if (display_info->gamma) {
		ret = hb_idu_gamma_property_create(drm_dev, crtc, info);
		if (ret) {
			DRM_DEV_ERROR(dev, "Fail to create idu gamma property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free_crtc;
		}
	}

	if (display_info->background) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		crtc->bg_color = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "BG_COLOR", 0);

		if (NULL == crtc->bg_color) {
			DRM_DEV_ERROR(drm_dev->dev, "Fail to create background property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_cleanup_crts;
		}

		drm_object_attach_property(&base->base, crtc->bg_color, 0);
	}

	if (display_info->dither) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		crtc->dither_prop = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "dither", 0);

		if (NULL == crtc->dither_prop) {
			DRM_DEV_ERROR(dev, "Fail to create dither property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_cleanup_crts;
		}

		drm_object_attach_property(&base->base, crtc->dither_prop,
					   0);
	}

	if (display_info->bchs) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		crtc->bchs_prop = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "bchs", 0);

		if (NULL == crtc->bchs_prop) {
			DRM_DEV_ERROR(dev, "Fail to create bchs property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_cleanup_crts;
		}

		drm_object_attach_property(&base->base, crtc->bchs_prop,
					   0);
	}

	crtc->max_bpc = info->max_bpc;
	crtc->color_formats = display_info->color_formats;
	drm_dev->num_crtcs++;
	return crtc;

err_cleanup_crts:
	drm_crtc_cleanup(base);
	drm_mode_config_cleanup(drm_dev);

err_free_crtc:
	kfree(crtc);
	return NULL;
}

void hb_crtc_handle_vblank(struct drm_crtc *crtc, bool underflow)
{
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);

	drm_crtc_handle_vblank(crtc);

	crtc_state->underflow = underflow;
}
