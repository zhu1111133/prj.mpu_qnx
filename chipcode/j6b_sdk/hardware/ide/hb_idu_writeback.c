/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Writeback functions
 * @file hb_ide_writeback.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/media-bus-format.h>

#include <drm/drm_print.h>
#include <drm/drm_atomic.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_framebuffer.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_edid.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_writeback.h>
#include <drm/drm_gem_framebuffer_helper.h>

#include <drm/hb_drm.h>

#include "hb_idu_type.h"
#include "hb_idu_gem.h"
#include "hb_idu_writeback.h"

static int32_t wb_connector_get_modes(struct drm_connector *connector)
{
	struct drm_device *dev = connector->dev;

	return drm_add_modes_noedid(connector, dev->mode_config.max_width,
				    dev->mode_config.max_height);
}

static enum drm_mode_status
wb_connector_mode_valid(struct drm_connector *connector,
			struct drm_display_mode *mode)
{
	struct drm_device *dev = connector->dev;
	struct drm_mode_config *mode_config = &dev->mode_config;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	int32_t width = mode->hdisplay, height = mode->vdisplay;

	if ((width < mode_config->min_width) || (width > mode_config->max_width)) {
		DRM_DEV_ERROR(dev->dev, "Image width is too small, current [%d], but need [%d, %d].\n", width,
								mode_config->min_width, mode_config->max_width);
		return MODE_BAD_HVALUE;
	}

	if ((height < mode_config->min_height) || (height > mode_config->max_height)) {
		DRM_DEV_ERROR(dev->dev, "Image height is too small, current [%d], but need [%d, %d].\n", height,
								mode_config->min_height, mode_config->max_height);
		return MODE_BAD_VVALUE;
	}

	return MODE_OK;
}

static int32_t wb_connector_prepare_writeback_job(struct drm_writeback_connector *connector,
				   struct drm_writeback_job *job)
{
	struct drm_framebuffer *fb;
	struct hb_writeback_connector *hb_wb_connector =
		to_hb_writeback_connector(connector);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_drm_private *priv = connector->base.dev->dev_private;
	struct device *dev = connector->base.dev->dev;
	struct hb_gem_object *hb_obj;
	uint32_t num_planes;
	uint32_t i;

	if (NULL == job->fb) {
		DRM_DEV_ERROR(dev, "Writeback fb is NULL.\n");
		return 0;
	}

	fb = job->fb;

	num_planes = fb->format->num_planes;
	for (i = 0; i < num_planes; i++) {
		hb_obj = to_hb_gem_object(fb->obj[i]);
		hb_wb_connector->dma_addr[i] = hb_obj->iova + fb->offsets[i];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_wb_connector->pitch[i] =
			ALIGN(fb->pitches[i], priv->pitch_alignment);
	}

	return 0;
}

static void wb_connector_cleanup_writeback_job(struct drm_writeback_connector *connector,
				   struct drm_writeback_job *job)
{
	struct hb_writeback_connector *hb_wb_connector =
						to_hb_writeback_connector(connector);

	if (0U == hb_wb_connector->armed)
		hb_wb_connector->funcs->disable(hb_wb_connector);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
static void wb_connector_atomic_commit(struct drm_connector *connector,
				       struct drm_connector_state *state)
{
	struct drm_framebuffer *fb;
	struct drm_writeback_connector *wb_connector =
		drm_connector_to_writeback(connector);
	struct hb_writeback_connector *hb_wb_connector =
		to_hb_writeback_connector(wb_connector);
	struct device *dev = connector->dev->dev;

	if (WARN_ON(!state->writeback_job)) {
		DRM_DEV_ERROR(dev, "Writeback job is NULL.\n");
		return;
	}

	if (!hb_wb_connector->armed) {
		fb = state->writeback_job->fb;
		drm_writeback_queue_job(wb_connector, state);

		hb_wb_connector->funcs->config(hb_wb_connector, fb);

		hb_wb_connector->armed++;
	}
}
#else //KERNEL_VERSION(5,10,59)
static void wb_connector_atomic_commit(struct drm_connector *connector,
				       struct drm_atomic_state *new_state)
{
	struct drm_framebuffer *fb;
	struct drm_writeback_connector *wb_connector =
		drm_connector_to_writeback(connector);
	struct hb_writeback_connector *hb_wb_connector =
		to_hb_writeback_connector(wb_connector);
	struct drm_connector_state *state = drm_atomic_get_new_connector_state(new_state,
										 connector);
	struct device *dev = connector->dev->dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(NULL == state->writeback_job)) {
		DRM_DEV_ERROR(dev, "Writeback job is NULL.\n");
		return;
	}

	if (0U == hb_wb_connector->armed) {
		fb = state->writeback_job->fb;
		drm_writeback_queue_job(wb_connector, state);

		hb_wb_connector->funcs->config(hb_wb_connector, fb);

		hb_wb_connector->armed++;
	}
}
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_helper_funcs wb_connector_helper_funcs = {
	.get_modes = wb_connector_get_modes,
	.mode_valid = wb_connector_mode_valid,
	.prepare_writeback_job = wb_connector_prepare_writeback_job,
	.cleanup_writeback_job = wb_connector_cleanup_writeback_job,
	.atomic_commit = wb_connector_atomic_commit,
};

static enum drm_connector_status
wb_connector_detect(struct drm_connector *connector, bool force)
{
	return connector_status_connected;
}

static void wb_connector_reset(struct drm_connector *connector)
{
	struct hb_writeback_connector_state *state;
	struct device *dev = connector->dev->dev;

	if (NULL != connector->state) {
		__drm_atomic_helper_connector_destroy_state(connector->state);

		state = to_hb_writeback_connector_state(connector->state);
		kfree(state);
		connector->state = NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (state == NULL) {
		DRM_DEV_ERROR(dev, "Fail to malloc struct hb_writeback_connector_state.\n");
		return;
	}

	__drm_atomic_helper_connector_reset(connector, &state->base);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->wb_point = HB_WB_BLEND;
}

static struct drm_connector_state *
wb_connector_atomic_duplicate_state(struct drm_connector *connector)
{
	struct hb_writeback_connector_state *ori_state;
	struct hb_writeback_connector_state *state;
	struct device *dev = connector->dev->dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(NULL == connector->state)) {
		DRM_DEV_ERROR(dev, "Writeback state is NULL.\n");
		return NULL;
	}

	ori_state = to_hb_writeback_connector_state(connector->state);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (NULL == state) {
		DRM_DEV_ERROR(dev, "Fail to malloc struct hb_writeback_connector_state.\n");
		return NULL;
	}

	__drm_atomic_helper_connector_duplicate_state(connector, &state->base);

	state->wb_point = ori_state->wb_point;

	return &state->base;
}

static void wb_connector_atomic_destroy_state(struct drm_connector *connector,
					      struct drm_connector_state *state)
{
	__drm_atomic_helper_connector_destroy_state(state);
	kfree(to_hb_writeback_connector_state(state));
}

static int32_t wb_connector_atomic_set_property(struct drm_connector *connector,
					    struct drm_connector_state *state,
					    struct drm_property *wb_property,
					    uint64_t val)
{
	struct drm_writeback_connector *wb_connector = drm_connector_to_writeback(connector);
	struct hb_writeback_connector *hb_wb_connector = to_hb_writeback_connector(wb_connector);
	struct hb_writeback_connector_state *hb_wb_state = to_hb_writeback_connector_state(state);
	struct device *dev = connector->dev->dev;

	if (wb_property == hb_wb_connector->point_prop) {
		hb_wb_state->wb_point = (uint32_t)val;
	} else {
		DRM_DEV_ERROR(dev, "Writeback point property is error, can not update writeback point.\n");
		return -EINVAL;
	}

	return 0;
}

static int32_t
wb_connector_atomic_get_property(struct drm_connector *connector,
				 const struct drm_connector_state *state,
				 struct drm_property *wb_property, uint64_t *val)
{
	struct drm_writeback_connector *wb_connector = drm_connector_to_writeback(connector);
	struct hb_writeback_connector *hb_wb_connector = to_hb_writeback_connector(wb_connector);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	const struct hb_writeback_connector_state *hb_wb_state = container_of(
					state, const struct hb_writeback_connector_state, base);
	struct device *dev = connector->dev->dev;

	if (wb_property == hb_wb_connector->point_prop) {
		*val = hb_wb_state->wb_point;
	} else {
		DRM_DEV_ERROR(dev, "Writeback point property is error, can not get writeback point.\n");
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_connector_funcs wb_connector_funcs = {
	.fill_modes = drm_helper_probe_single_connector_modes,
	.detect = wb_connector_detect,
	.destroy = drm_connector_cleanup,
	.reset = wb_connector_reset,
	.atomic_duplicate_state = wb_connector_atomic_duplicate_state,
	.atomic_destroy_state = wb_connector_atomic_destroy_state,
	.atomic_set_property = wb_connector_atomic_set_property,
	.atomic_get_property = wb_connector_atomic_get_property,
};

static int32_t wb_encoder_atomic_check(struct drm_encoder *encoder,
				   struct drm_crtc_state *crtc_state,
				   struct drm_connector_state *conn_state)
{
	struct drm_framebuffer *fb;
	struct hb_writeback_connector *hb_wb_connector;
	struct device *dev = encoder->dev->dev;

	if (NULL == conn_state->writeback_job) {
		DRM_DEV_ERROR(dev, "Writeback job is NULL.\n");
		return 0;
	}

	fb = conn_state->writeback_job->fb;
	if (NULL == fb->format || fb->format->num_planes > (uint8_t)MAX_WB_NUM_PLANES || !crtc_state->active) {
		DRM_DEV_ERROR(dev, "Writeback format is not supported, or crtc is not active, wb will not work.\n");
		return -EINVAL;
	}

	hb_wb_connector =
		to_hb_writeback_connector(conn_state->writeback_job->connector);

	return hb_wb_connector->funcs->check(hb_wb_connector, fb,
					     &crtc_state->mode);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_encoder_helper_funcs wb_encoder_helper_funcs = {
	.atomic_check = wb_encoder_atomic_check,
};

void hb_writeback_handle_vblank(struct hb_writeback_connector *hb_wb_connector)
{
	struct drm_writeback_job *job;
	struct device *dev = NULL;

	if (NULL == hb_wb_connector) {
		DRM_DEV_ERROR(dev, "Hobot writeback is NULL.\n");
		return;
	}
	dev = hb_wb_connector->base.base.dev->dev;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	job = list_first_entry_or_null(&hb_wb_connector->base.job_queue,
				       struct drm_writeback_job, list_entry);

	/*
	* Use hb_wb_connector->armed to delay signal userspace by one vblank
	* Make sure buffer is written completed.
	*/
	if (NULL != job) {
		if (0U == hb_wb_connector->armed)
			drm_writeback_signal_completion(&hb_wb_connector->base,
							0);
		else
			hb_wb_connector->armed--;
	}
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_prop_enum_list hb_wb_point_enum_list[] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_BLEND, "after blend module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_COLOR_CALIB, "after color calibration module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_DITHER, "after dither module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_RCD, "after RCD module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_SPR, "after SPR module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_DSC, "after DSC module" },
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{ HB_WB_OUT_INF, "after out interface" },
};

struct hb_writeback_connector *hb_writeback_create(struct drm_device *drm_dev,
						   const struct hb_wb_info *info,
						   int32_t possible_crtcs)
{
	struct hb_writeback_connector *hb_writeback;
	int32_t ret;

	if (NULL == info) {
		DRM_DEV_ERROR(drm_dev->dev, "Writeback info is NULL, can not create writeback connector.\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_writeback =
		kzalloc(sizeof(struct hb_writeback_connector), GFP_KERNEL);
	if (NULL == hb_writeback) {
		DRM_DEV_ERROR(drm_dev->dev, "Fail to malloc struct hb_writeback_connector.\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return NULL;
	}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
	ret = drm_writeback_connector_init(drm_dev, &hb_writeback->base,
					   &wb_connector_funcs,
					   &wb_encoder_helper_funcs,
					   info->formats, info->num_formats);
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = drm_writeback_connector_init(drm_dev, &hb_writeback->base,
					   &wb_connector_funcs,
					   &wb_encoder_helper_funcs,
					   info->formats, (int)info->num_formats, (u32)possible_crtcs);
#endif

	if (0 != ret) {
		DRM_DEV_ERROR(drm_dev->dev, "Fail to init writeback connector, ret %d.\n", ret);
		kfree(hb_writeback);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	hb_writeback->base.encoder.possible_crtcs = (uint32_t)possible_crtcs;

	drm_connector_helper_add(&hb_writeback->base.base,
				 &wb_connector_helper_funcs);

	/* Set up the writeback properties */
	if (info->program_point) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_writeback->point_prop = drm_property_create_enum(drm_dev, 0, "WB_POINT", hb_wb_point_enum_list, ARRAY_SIZE(hb_wb_point_enum_list));
		if (NULL == hb_writeback->point_prop) {
			DRM_DEV_ERROR(drm_dev->dev, "Fail to create WB_POINT property.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free_wb_connector;
		}

		drm_object_attach_property(&hb_writeback->base.base.base,
					   hb_writeback->point_prop,
					   (uint64_t)HB_WB_BLEND);
	}

	return hb_writeback;

err_free_wb_connector:
	kfree(hb_writeback);

	return NULL;
}
