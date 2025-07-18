/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_PLANE_H
#define HB_IDU_PLANE_H

#ifdef __linux__
#include <drm/drm_plane_helper.h>
#include <drm/drm_fourcc.h>
#endif

#include "hb_idu_type.h"
#include "hb_idu_fb.h"

#define MAX_NUM_PLANES 3U /* colour format plane */

struct hb_plane;

struct hb_plane_funcs {
	int32_t (*update)(struct device *dev, struct hb_plane *plane);
	int32_t (*disable)(struct device *dev, struct hb_plane *plane,
			struct drm_plane_state *old_state);
	int32_t (*check)(struct device *dev, struct hb_plane *plane,
		     struct drm_plane_state *state);
};

struct hb_plane_status {
	uint32_t tile_mode;
#ifdef __linux__
	struct drm_rect src;
	struct drm_rect dest;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
	struct drm_format_name_buf format_name;
#endif
#endif
};

struct hb_plane_state {
#ifdef __linux__
	struct drm_plane_state base;
	struct hb_plane_status status; /* for debugfs */

	struct drm_property_blob *roi;
	struct drm_property_blob *alpha_blending;
	struct drm_property_blob *keycolor;// color key color_mgmt
	struct drm_property_blob *position;
#endif

	bool roi_changed;
	bool alpha_blending_changed;
	bool keycolor_changed;
	bool position_changed;
};

struct hb_plane {
	struct drm_plane base;
	uint32_t id;
	dma_addr_t dma_addr[MAX_NUM_PLANES];

	struct drm_property *roi_prop;
	struct drm_property *alpha_blending_prop;
	struct drm_property *keycolor_prop;
	struct drm_property *position_prop;
	struct drm_property *upsample_prop;

	const struct hb_plane_funcs *funcs;
};

void hb_plane_destory(struct drm_plane *plane);

struct hb_plane *hb_plane_create(struct drm_device *drm_dev,
				 struct hb_dc_info *info, uint32_t index,
				 uint32_t possible_crtcs);

static inline struct hb_plane *to_hb_plane(struct drm_plane *plane)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(plane, struct hb_plane, base);
}

static inline struct hb_plane_state *
to_hb_plane_state(struct drm_plane_state *state)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(state, struct hb_plane_state, base);
}
#endif //HB_IDU_PLANE_H
