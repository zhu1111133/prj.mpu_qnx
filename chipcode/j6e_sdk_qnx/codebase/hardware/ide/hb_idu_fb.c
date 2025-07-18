/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Manage framebuffer malloc and free
 * @file hb_idu_fb.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/module.h>
#include <linux/version.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 5, 0)
#include <drm/drm_fourcc.h>
#else
#include <drm/drm.h>
#endif
#include <drm/drm_gem.h>
#include <drm/drm_crtc.h>
#include <drm/drm_damage_helper.h>
#include <drm/drm_fb_helper.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_framebuffer.h>
#include <drm/drm_gem_framebuffer_helper.h>

#include "idu/hardware/hb_idu_common.h"
#include "hb_idu_fb.h"
#include "hb_idu_gem.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct drm_framebuffer_funcs hb_fb_funcs = {
	.create_handle = drm_gem_fb_create_handle,
	.destroy = drm_gem_fb_destroy,
	.dirty = drm_atomic_helper_dirtyfb,
};

static struct drm_framebuffer *
hb_fb_alloc(struct drm_device *dev, const struct drm_mode_fb_cmd2 *mode_cmd,
	    struct hb_gem_object **obj, uint32_t num_planes)
{
	struct drm_framebuffer *fb;
	int32_t ret;
	uint32_t i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	fb = kzalloc(sizeof(*fb), GFP_KERNEL);
	if (NULL == fb) {
		DRM_DEV_ERROR(dev->dev, "Fail to create struct drm_framebuffer\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	drm_helper_mode_fill_fb_struct(dev, fb, mode_cmd);

	for (i = 0; i < num_planes; i++)
		fb->obj[i] = &obj[i]->base;

	ret = drm_framebuffer_init(dev, fb, &hb_fb_funcs);
	if (ret) {
		DRM_DEV_ERROR(dev->dev, "Failed to initialize framebuffer: %d\n",
			ret);
		kfree(fb);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	return fb;
}

static struct drm_framebuffer *
hb_fb_create(struct drm_device *dev, struct drm_file *file_priv,
	     const struct drm_mode_fb_cmd2 *mode_cmd)
{
	struct drm_framebuffer *fb;
	const struct drm_format_info *info;
	struct hb_gem_object *objs[MAX_NUM_PLANES];
	struct drm_gem_object *obj;
	int32_t height;
	size_t size;
	uint8_t i, num_planes;
	int32_t ret = 0;

	info = drm_get_format_info(dev, mode_cmd);
	if (NULL == info) {
		DRM_DEV_ERROR(dev->dev, "Fail to get format info\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	num_planes = info->num_planes;
	if (num_planes > MAX_NUM_PLANES) {
		DRM_DEV_ERROR(dev->dev, "Invalid plane nums = %d\n", num_planes);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	for (i = 0; i < num_planes; i++) {
		obj = drm_gem_object_lookup(file_priv, mode_cmd->handles[i]);
		if (NULL == obj) {
			DRM_DEV_ERROR(dev->dev, "Failed to lookup GEM object.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		height =
			drm_format_info_plane_height(info, mode_cmd->height, i);

		size = (size_t)height * mode_cmd->pitches[i] + mode_cmd->offsets[i];

		if (obj->size < size) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 9, 0)
			drm_gem_object_put(obj);
#else
			drm_gem_object_put_unlocked(obj);
#endif
			DRM_DEV_ERROR(dev->dev, "FB[%d] size is error,expect %ld,actual %ld.\n", i, obj->size, size);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

		objs[i] = to_hb_gem_object(obj);
	}

	fb = hb_fb_alloc(dev, mode_cmd, objs, i);
	if (IS_ERR_OR_NULL(fb)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = PTR_ERR(fb);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	return fb;

err:
	for (; i > 0U; i--)
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 9, 0)
		drm_gem_object_put(&objs[i - 1U]->base);
#else
		drm_gem_object_put_unlocked(&objs[i - 1U]->base);
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return NULL;
}

struct hb_gem_object *hb_fb_get_gem_obj(struct drm_framebuffer *fb,
					unsigned char plane)
{
	if (plane > MAX_NUM_PLANES)
		return NULL;

	return to_hb_gem_object(fb->obj[plane]);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],  ## violation reason SYSSW_V_9.3_01
static const struct drm_format_info hb_formats[2] = {
	{ .format = DRM_FORMAT_NV12,
	  .depth = 0,
	  .num_planes = 2,
	  .char_per_block = { 20, 40, 0 },
	  .block_w = { 4, 4, 0 },
	  .block_h = { 4, 4, 0 },
	  .hsub = 2,
	  .vsub = 2,
	  //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	  .is_yuv = true },
	{ .format = DRM_FORMAT_YUV444,
	  .depth = 0,
	  .num_planes = 3,
	  .char_per_block = { 20, 20, 20 },
	  .block_w = { 4, 4, 4 },
	  .block_h = { 4, 4, 4 },
	  .hsub = 1,
	  .vsub = 1,
	  //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	  .is_yuv = true },
};

static const struct drm_format_info *
hb_lookup_format_info(const struct drm_format_info formats[], int32_t num_formats,
		      uint32_t format)
{
	int32_t i;

	for (i = 0; i < num_formats; i++) {
		if (formats[i].format == format)
			return &formats[i];
	}

	return NULL;
}

static const struct drm_format_info *
hb_get_format_info(const struct drm_mode_fb_cmd2 *cmd)
{
	if (fourcc_mod_hb_get_type(cmd->modifier[0]) ==
	    (uint32_t)DRM_FORMAT_MOD_HB_TYPE_CUSTOM_10BIT)
	    	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return hb_lookup_format_info(hb_formats, ARRAY_SIZE(hb_formats),
					     cmd->pixel_format);
	else
		return NULL;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_mode_config_funcs hb_mode_config_funcs = {
	.fb_create = hb_fb_create,
	.get_format_info = hb_get_format_info,
	.output_poll_changed = drm_fb_helper_output_poll_changed,
	.atomic_check = drm_atomic_helper_check,
	.atomic_commit = drm_atomic_helper_commit,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct drm_mode_config_helper_funcs hb_mode_config_helpers = {
	.atomic_commit_tail = drm_atomic_helper_commit_tail_rpm,
};

void hb_mode_config_init(struct drm_device *dev)
{
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
	dev->mode_config.allow_fb_modifiers = true;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->mode_config.fb_modifiers_not_supported = true;
#endif

	if (dev->mode_config.max_width == 0 ||
	    dev->mode_config.max_height == 0) {
		dev->mode_config.min_width = 0;
		dev->mode_config.min_height = 0;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dev->mode_config.max_width = MAX_FRAME_IN_WIDTH;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dev->mode_config.max_height = MAX_FRAME_IN_HIGHT;
	}
	dev->mode_config.funcs = &hb_mode_config_funcs;
	dev->mode_config.helper_private = &hb_mode_config_helpers;
}
