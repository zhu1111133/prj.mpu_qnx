/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_FB_H
#define HB_IDU_FB_H

struct hb_gem_object *hb_fb_get_gem_obj(struct drm_framebuffer *fb,
					unsigned char plane);
#define fourcc_mod_hb_get_type(val) \
    (((val) & DRM_FORMAT_MOD_HB_TYPE_MASK) >> 54)

void hb_mode_config_init(struct drm_device *dev);
#endif /* HB_IDU_FB_H */
