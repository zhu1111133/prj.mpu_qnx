/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Manage plane configurations
 * @file hb_idu_plane.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/version.h>
#include <linux/stat.h>

#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
#include <drm/drm_fb_cma_helper.h>
#include <drm/drm_gem_cma_helper.h>
#endif
#include <drm/drm_framebuffer.h>
#include <drm/drm_blend.h>
#include <drm/hb_drm.h>
#include <drm/drm_atomic.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_plane_helper.h>

#include "hb_idu_type.h"
#include "hb_idu_crtc.h"
#include "hb_idu_plane.h"
#include "hb_idu_gem.h"
#include "hb_idu_fb.h"

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief release drm plane and hobot plane
 *
 * @param[in] plane drm plane
 *
 * @return None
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
void hb_plane_destory(struct drm_plane *plane)
{
	struct hb_plane *hobot_plane = to_hb_plane(plane);

	drm_plane_cleanup(plane);
	kfree(hobot_plane);
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief reset plane
 *
 * @param[in] plane drm plane
 *
 * @return None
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
static void hb_plane_reset(struct drm_plane *plane)
{
	struct hb_plane_state *state;
	struct hb_plane *hobot_plane = to_hb_plane(plane);

	if (NULL != plane->state) {
		__drm_atomic_helper_plane_destroy_state(plane->state);

		state = to_hb_plane_state(plane->state);
		kfree(state);
		plane->state = NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (state == NULL) {
		DRM_DEV_ERROR(plane->dev->dev, "Fail to malloc hb_plane_state.\n");
		return;
	}

	__drm_atomic_helper_plane_reset(plane, &state->base);

	state->base.color_encoding = DRM_COLOR_YCBCR_BT2020;
	state->base.zpos = hobot_plane->id;

	memset(&state->status, 0, sizeof(state->status));
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief reset plane
 *
 * @param[in] plane drm plane
 *
 * @return None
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
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void _hb_plane_duplicate_blob(struct hb_plane_state *state,
				     struct hb_plane_state *ori_state)
{
	state->roi = ori_state->roi;
	state->alpha_blending = ori_state->alpha_blending;
	state->keycolor = ori_state->keycolor;
	state->position = ori_state->position;

	if (NULL != state->roi)
		drm_property_blob_get(state->roi);
	if (NULL != state->alpha_blending)
		drm_property_blob_get(state->alpha_blending);
	if (NULL != state->keycolor)
		drm_property_blob_get(state->keycolor);
	if (NULL != state->position)
		drm_property_blob_get(state->position);
}

static int32_t _hb_plane_set_property_blob_from_id(struct drm_device *dev,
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
			DRM_DEV_ERROR(dev->dev, "Fail to find new blob.\n");
			return -EINVAL;
		}

		if (new_blob->length != expected_size) {
			drm_property_blob_put(new_blob);
			DRM_DEV_ERROR(dev->dev, "New blob's length is error.\n");
			return -EINVAL;
		}
	}

	data_changed = drm_property_replace_blob(blob, new_blob);
	if (NULL != changed)
		*changed = data_changed;

	drm_property_blob_put(new_blob);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG(dev->dev, "Set blob property successfully.\n");

	return 0;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief duplicate drm plane state
 *
 * @param[in] plane drm plane
 *
 * @retval "= NULL" fail to duplicate property
 * @retval "!= NULL" success to duplicate plane
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static struct drm_plane_state *
hb_plane_atomic_duplicate_state(struct drm_plane *plane)
{
	struct hb_plane_state *ori_state;
	struct hb_plane_state *state;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (WARN_ON(NULL == plane->state)) {
		DRM_DEV_ERROR(plane->dev->dev, "Plane state is NULL.\n");
		return NULL;
	}

	ori_state = to_hb_plane_state(plane->state);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	state = kzalloc(sizeof(*state), GFP_KERNEL);
	if (NULL == state) {
		DRM_DEV_ERROR(plane->dev->dev, "Malloc hb_plane_state error.\n");
		return NULL;
	}

	__drm_atomic_helper_plane_duplicate_state(plane, &state->base);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->roi_changed = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->alpha_blending_changed = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->keycolor_changed = false;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	state->position_changed = false;

	_hb_plane_duplicate_blob(state, ori_state);
	memcpy(&state->status, &ori_state->status, sizeof(ori_state->status));

	return &state->base;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief destroy drm plane state and hobot plane state
 *
 * @param[in] plane drm plane
 * @param[in] state drm plane state
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static void hb_plane_atomic_destroy_state(struct drm_plane *plane,
					  struct drm_plane_state *state)
{
	struct hb_plane_state *plane_state = to_hb_plane_state(state);

	__drm_atomic_helper_plane_destroy_state(state);

	drm_property_blob_put(plane_state->roi);
	drm_property_blob_put(plane_state->alpha_blending);
	drm_property_blob_put(plane_state->keycolor);
	drm_property_blob_put(plane_state->position);
	kfree(plane_state);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG(plane->dev->dev, "Free hb_plane_state successfully.\n");
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief sets plane properties
 *
 * @param[in] plane: drm plane
 * @param[in] state: the state of drm plane
 * @param[in] property: plane property to set
 * @param[in] val: the value of property
 *
 * @retval "= -EINVAL": fail to set property
 * @retval "= 0": success to set plane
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
static int32_t hb_plane_atomic_set_property(struct drm_plane *plane,
					struct drm_plane_state *state,
					struct drm_property *prop,
					uint64_t val)
{
	struct drm_device *dev = plane->dev;
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct hb_plane_state *plane_state = to_hb_plane_state(state);
	int32_t ret = 0;

	if (prop == hobot_plane->roi_prop) {
		ret = _hb_plane_set_property_blob_from_id(
			dev, &plane_state->roi, val,
			sizeof(struct drm_hb_roi),
			&plane_state->roi_changed);
	} else if (prop == hobot_plane->alpha_blending_prop) {
		ret = _hb_plane_set_property_blob_from_id(
			dev, &plane_state->alpha_blending, val,
			sizeof(struct drm_hb_alpha_blending),
			&plane_state->alpha_blending_changed);
	} else if (prop == hobot_plane->keycolor_prop) {
		ret = _hb_plane_set_property_blob_from_id(
			dev, &plane_state->keycolor, val,
			sizeof(struct drm_hb_data_block),
			&plane_state->keycolor_changed);
	} else if (prop == hobot_plane->position_prop) {
		ret = _hb_plane_set_property_blob_from_id(
			dev, &plane_state->position, val,
			sizeof(struct drm_hb_data_block),
			&plane_state->position_changed);
	} else {
		DRM_DEV_ERROR(dev->dev, "Invalid property");
		return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief get plane properties
 *
 * @param[in] plane drm plane
 * @param[in] state the state of drm plane
 * @param[in] property plane property to set
 * @param[out] val the value of property
 *
 * @retval "= -EINVAL" fail to set property
 * @retval "= 0" success to set plane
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
static int32_t hb_plane_atomic_get_property(struct drm_plane *plane,
					const struct drm_plane_state *state,
					struct drm_property *prop,
					uint64_t *val)
{
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	const struct hb_plane_state *plane_state =
		container_of(state, const struct hb_plane_state, base);

	if (prop == hobot_plane->roi_prop) {
		*val = (plane_state->roi != NULL) ? plane_state->roi->base.id : 0U;
	} else if (prop == hobot_plane->alpha_blending_prop) {
		*val = (plane_state->alpha_blending != NULL) ?
			plane_state->alpha_blending->base.id :
			0U;
	} else if (prop == hobot_plane->keycolor_prop) {
		*val = (plane_state->keycolor != NULL) ?
			plane_state->keycolor->base.id :
			0U;
	} else if (prop == hobot_plane->position_prop) {
		*val = (plane_state->position != NULL) ?
			plane_state->position->base.id :
			0U;
	} else {
		DRM_DEV_ERROR(plane->dev->dev, "Invalid property\n");
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_plane_funcs hb_drm_crtc_funcs = {
	.update_plane = drm_atomic_helper_update_plane,
	.disable_plane = drm_atomic_helper_disable_plane, // only be called by drm_mode_setplane
	.destroy = hb_plane_destory,
	.reset = hb_plane_reset,
	.atomic_duplicate_state = hb_plane_atomic_duplicate_state,
	.atomic_destroy_state = hb_plane_atomic_destroy_state,
	.atomic_set_property = hb_plane_atomic_set_property,
	.atomic_get_property = hb_plane_atomic_get_property,
};

static uint32_t hb_get_plane_number(struct drm_framebuffer *fb)
{
	const struct drm_format_info *info;

	if (NULL == fb)
		return 0;

	info = fb->format;
	if (NULL == info || info->num_planes > MAX_NUM_PLANES)
		return 0;

	return info->num_planes;
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief check plane parameters
 *
 * @param[in] plane: drm plane
 * @param[in] state: drm plane state
 *
 * @retval "< 0" plane parameter invalid
 * @retval "= 0" plane parameter valid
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
static int32_t hb_plane_atomic_check(struct drm_plane *plane,
				 struct drm_plane_state *state)
{
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct drm_framebuffer *fb = state->fb;
	struct drm_crtc *crtc = state->crtc;
	struct hb_crtc *hb_crtc = to_hb_crtc(crtc);

	if (!crtc || !fb)
		return 0;

	return hobot_plane->funcs->check(hb_crtc->dev, hobot_plane,
				      state); /* hb_dc_check_plane */
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief update plane parameters
 *
 * @param[in] plane drm plane
 * @param[in] old_state drm plane state
 *
 * @retval "< 0" plane parameter invalid
 * @retval "= 0" plane parameter valid
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static void hb_plane_atomic_update(struct drm_plane *plane,
				   struct drm_plane_state *old_state)
{
	uint32_t i, num_planes;
	struct drm_framebuffer *fb;
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct drm_plane_state *state = plane->state;
	struct hb_crtc *hb_crtc = to_hb_crtc(state->crtc);
	struct hb_plane_state *plane_state = to_hb_plane_state(state);
	struct drm_format_name_buf *name = &plane_state->status.format_name;

	if (!state->fb || !state->crtc) {
		DRM_DEV_ERROR(hb_crtc->dev, "Invalid state\n");
		return;
	}

	fb = state->fb;

	num_planes = hb_get_plane_number(fb);
	if (0 == num_planes) {
		DRM_DEV_ERROR(hb_crtc->dev, "Framebuffer plane count is 0\n");
		return;
	}

	for (i = 0; i < num_planes; i++) {
		struct hb_gem_object *hb_obj;

		hb_obj = hb_fb_get_gem_obj(fb, i);
		if (IS_ERR_OR_NULL(hb_obj)) {
			DRM_DEV_ERROR(hb_crtc->dev, "Fail to get gem object\n");
			return;
		}
		hobot_plane->dma_addr[i] = hb_obj->iova + fb->offsets[i];
	}

	plane_state->status.src = drm_plane_state_src(state);
	plane_state->status.dest = drm_plane_state_dest(state);
	drm_get_format_name(fb->format->format, name);

	hobot_plane->funcs->update(hb_crtc->dev,
				hobot_plane); /* hb_dc_update_plane*/
}

/**
 * @NO{S12E01C02I}
 * @ASIL{B}
 * @brief disable plane
 *
 * @param[in] plane drm plane
 * @param[in] old_state drm plane state
 *
 * @retval "< 0" plane parameter invalid
 * @retval "= 0" plane parameter valid
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static void hb_plane_atomic_disable(struct drm_plane *plane,
				    struct drm_plane_state *old_state)
{
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct hb_crtc *hb_crtc = to_hb_crtc(old_state->crtc);

	hobot_plane->funcs->disable(hb_crtc->dev, hobot_plane,
				 old_state); /* hb_dc_disable_plane*/
}
#else
static int32_t hb_plane_atomic_check(struct drm_plane *plane,
				 struct drm_atomic_state *new_state)
{
	struct drm_plane_state *new_plane_state = drm_atomic_get_new_plane_state(new_state,
										 plane);
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct drm_framebuffer *fb = new_plane_state->fb;
	struct drm_crtc_state *crtc_state = new_state->crtcs[plane->possible_crtcs >> 1].new_state;
	struct hb_crtc *_hb_crtc = to_hb_crtc(crtc_state->crtc);

	if (NULL == fb)
		return 0;

	return hobot_plane->funcs->check(_hb_crtc->dev, hobot_plane,
				      new_plane_state); /* hb_dc_check_plane */
}

static void hb_plane_atomic_update(struct drm_plane *plane,
				   struct drm_atomic_state *new_state)
{
	uint32_t i, num_planes;
	struct drm_framebuffer *fb;
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct drm_plane_state *state = plane->state;
	struct drm_crtc_state *crtc_state = new_state->crtcs[plane->possible_crtcs >> 1].new_state;
	struct hb_crtc *_hb_crtc = to_hb_crtc(crtc_state->crtc);
	struct hb_plane_state *plane_state = to_hb_plane_state(state);

	if (NULL == state->fb || NULL == state->crtc) {
		DRM_DEV_ERROR(_hb_crtc->dev, "Invalid state\n");
		return;
	}

	fb = state->fb;

	num_planes = hb_get_plane_number(fb);
	if (0U == num_planes) {
		DRM_DEV_ERROR(_hb_crtc->dev, "Framebuffer plane count is 0\n");
		return;
	}

	for (i = 0; i < num_planes; i++) {
		struct hb_gem_object *hb_obj;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_obj = hb_fb_get_gem_obj(fb, i);
		if (IS_ERR_OR_NULL(hb_obj)) {
			DRM_DEV_ERROR(_hb_crtc->dev, "Fail to get gem object\n");
			return;
		}
		hobot_plane->dma_addr[i] = hb_obj->iova + fb->offsets[i];
	}

	plane_state->status.src = drm_plane_state_src(state);
	plane_state->status.dest = drm_plane_state_dest(state);

	hobot_plane->funcs->update(_hb_crtc->dev,
				hobot_plane); /* hb_dc_update_plane*/
}

static void hb_plane_atomic_disable(struct drm_plane *plane,
				    struct drm_atomic_state *new_state)
{
	struct hb_plane *hobot_plane = to_hb_plane(plane);
	struct drm_plane_state *new_plane_state = drm_atomic_get_new_plane_state(new_state,
								 plane);
	struct drm_crtc_state *crtc_state = new_state->crtcs[plane->possible_crtcs >> 1].new_state;
	struct hb_crtc *_hb_crtc = to_hb_crtc(crtc_state->crtc);

	hobot_plane->funcs->disable(_hb_crtc->dev, hobot_plane,
				 new_plane_state); /* hb_dc_disable_plane*/
}
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_plane_helper_funcs hb_plane_helper_funcs = {
	.atomic_check = hb_plane_atomic_check,
	.atomic_update = hb_plane_atomic_update,
	.atomic_disable = hb_plane_atomic_disable,
};

enum plane_owner_enum {
	HB_PLANE_IDLE = 0,
	HB_PLANE_USED_BY_SERVER,
	HB_PLANE_USED_BY_VPF,
	HB_PLANE_OWNER_MAX,
};

static int32_t hb_plane_alphablend_property_create(struct drm_device *drm_dev, struct hb_plane *plane, const struct hb_plane_info *plane_info)
{
	int32_t ret = 0;

	ret = drm_plane_create_blend_mode_property(
		&plane->base, plane_info->blend_mode);
	if (ret) {
		DRM_DEV_ERROR(drm_dev->dev, "Failed to create drm blend mode property\n");
		return ret;
	}

	ret = drm_plane_create_alpha_property(&plane->base);
	if (ret) {
		DRM_DEV_ERROR(drm_dev->dev, "Failed to create drm alpha property\n");
		return ret;
	}

	return 0;
}

static int32_t hb_plane_colorcode_property_create(struct drm_device *drm_dev, struct hb_plane *plane, const struct hb_plane_info *plane_info)
{
	int32_t ret = 0;

	ret = drm_plane_create_color_properties(
			&plane->base, plane_info->color_encoding,
			plane_info->color_range, DRM_COLOR_YCBCR_BT601,
			DRM_COLOR_YCBCR_LIMITED_RANGE);
	if (ret) {
		DRM_DEV_ERROR(drm_dev->dev, "Failed to create drm colorcode property\n");
		return ret;
	}

	if (plane_info->max_uv_phase) {
		plane->upsample_prop = drm_property_create_range(
			drm_dev, 0, "UP_SAMPLE", 0, 0xffff);
		if (NULL == plane->upsample_prop) {
			DRM_DEV_ERROR(drm_dev->dev, "Failed to create upsample range\n");
			return ret;
		}

		drm_object_attach_property(&plane->base.base,
						plane->upsample_prop, 0);
	}

	return 0;
}

static int32_t hb_plane_property_create(struct drm_device *drm_dev, struct hb_plane *plane, const struct hb_plane_info *plane_info, struct hb_dc_info *info)
{
	int32_t ret = 0;
	uint32_t blend_mode = plane_info->blend_mode;
	uint32_t color_encoding = plane_info->color_encoding;
	uint32_t zpos = plane_info->zpos;
	struct drm_plane *plane_base = &plane->base;
	struct device *dev = drm_dev->dev;

	/* Standard properties */
	if (plane_info->rotation) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ret = drm_plane_create_rotation_property(
			plane_base, DRM_MODE_ROTATE_0, plane_info->rotation);
		if (ret) {
			DRM_DEV_ERROR(dev, "Failed to create drm rotation property\n");
			return ret;
		}

	}

	if (blend_mode) {
		ret = hb_plane_alphablend_property_create(drm_dev, plane, plane_info);
		if (ret)
			return ret;
	}

	if (color_encoding) {
		ret = hb_plane_colorcode_property_create(drm_dev, plane, plane_info);
		if (ret)
			return ret;
	}

	if (zpos != 255U) {
		ret = drm_plane_create_zpos_property(plane_base,
						     zpos, 0,
						     info->max_blend_layer - 1U);
		if (ret) {
			DRM_DEV_ERROR(dev, "Failed to create drm zpos property\n");
			return ret;
		}
	}
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 8, 0)
	else {
		ret = drm_plane_create_zpos_immutable_property(
			plane_base, zpos);
		if (ret) {
			DRM_DEV_ERROR(dev, "Failed to create drm zpos immutable property\n");
			return ret;
		}
	}
#endif

	if (plane_info->roi) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		plane->roi_prop = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "ROI", 0);
		if (NULL == plane->roi_prop) {
			DRM_DEV_ERROR(dev, "Failed to create drm ROI blob property\n");
			return ret;
		}

		drm_object_attach_property(&plane_base->base, plane->roi_prop,
					   0);
	}

	if (plane_info->blend_config) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		plane->alpha_blending_prop = drm_property_create(
			drm_dev, DRM_MODE_PROP_BLOB, "ALPHA_BLENDING", 0);
		if (NULL == plane->alpha_blending_prop) {
			DRM_DEV_ERROR(dev, "Failed to create drm alpha_blending blob property\n");
			return ret;
		}

		drm_object_attach_property(&plane_base->base,
					   plane->alpha_blending_prop, 0);
	}

	return 0;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief creates plane and initializes plane properties
 *
 * @param[in] drm_dev drm device
 * @param[in] info plane hardware information
 * @param[in] index plane id
 * @param[in] possible_crtcs bitmask of possible CRTCs
 *
 * @retval "= NULL" fail to create plane
 * @retval "!= NULL" success to create plane
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
struct hb_plane *hb_plane_create(struct drm_device *drm_dev,
				 struct hb_dc_info *info, uint32_t index,
				 uint32_t possible_crtcs)
{
	struct hb_plane *plane;
	const struct hb_plane_info *plane_info = NULL;
	int32_t ret;

	if (NULL == info)
		return NULL;

	plane_info = (const struct hb_plane_info *)&info->planes[index];
	if (NULL == plane_info) {
		DRM_DEV_ERROR(drm_dev->dev, "Plane info table is NULL\n");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	plane = kzalloc(sizeof(struct hb_plane), GFP_KERNEL);
	if (NULL == plane) {
		DRM_DEV_ERROR(drm_dev->dev, "Fail to alloc struct hb_plane\n");
		return NULL;
	}


	ret = drm_universal_plane_init(
		drm_dev, &plane->base, possible_crtcs, &hb_drm_crtc_funcs,
		plane_info->formats, plane_info->num_formats,
		plane_info->modifiers, plane_info->type,
		plane_info->name != NULL ? plane_info->name : NULL);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_plane;

	drm_plane_helper_add(&plane->base, &hb_plane_helper_funcs);

	/* Set up the plane properties */
	ret = hb_plane_property_create(drm_dev, plane, plane_info, info);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error_cleanup_plane;

	return plane;

error_cleanup_plane:
	drm_plane_cleanup(&plane->base);
	drm_mode_config_cleanup(drm_dev);
err_free_plane:
	kfree(plane);

	return NULL;
}
