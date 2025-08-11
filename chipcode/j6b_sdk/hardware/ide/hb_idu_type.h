/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_TYPE_H
#define HB_IDU_TYPE_H

#ifdef __linux__

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 5, 0)
#include <drm/drm.h>
#endif
#include <drm/drm_plane.h>
#include <drm/drm_plane_helper.h>
#elif defined(HOBOT_MCU_CAMSYS)
#include <camsys_common.h>
#else
#include <osal.h>
#endif

enum dc_hw_plane_id {
	YUV_PLANE_0,
	YUV_PLANE_1,
	RGB_PLANE_0,
	RGB_PLANE_1,
	YUV_PLANE_2,
	YUV_PLANE_3,
	PLANE_NUM,
};

struct hb_plane_info {
	const char *name;
	enum dc_hw_plane_id id;
#ifdef __linux__
	enum drm_plane_type type;
#endif
	uint32_t crtc_id; /* default crtc index, only for primary plane */
	uint32_t num_formats;
	const uint32_t *formats;
	uint32_t num_modifiers;
	const u64 *modifiers;
	uint32_t min_width;
	uint32_t min_height;
	uint32_t max_width;
	uint32_t max_height;
	uint32_t rotation;
	uint32_t blend_mode;
	uint32_t color_encoding;
	uint32_t color_range;

	uint32_t min_scale; /* 16.16 fixed point */
	uint32_t max_scale; /* 16.16 fixed point */

	uint32_t zpos; /* default zorder value, and 255 means unsupported zorder capability */
	uint32_t max_uv_phase; /* for uv up-sampling */

	uint32_t color_mgmt : 1;
	uint32_t program_csc : 1;
	uint32_t roi : 1;
	uint32_t cgm_lut : 1;
	uint32_t alpha_ext : 1;
	uint32_t demultiply : 1;
	uint32_t hdr : 1;
	uint32_t tone_map : 1;
	uint32_t blend_config : 1; /* for BLEND_MODE, BLEND_ALPHA properties */
	uint32_t crc : 1;
	uint32_t test_pattern : 1;
	uint32_t compressed : 1;
	uint32_t watermark : 1;
};

struct hb_display_info {
	const char *name;
	uint32_t id;
	uint32_t color_formats;
	uint32_t max_width;
	uint32_t max_height;

	uint32_t min_scale; /* 16.16 fixed point */
	uint32_t max_scale; /* 16.16 fixed point */

	uint32_t bld_size : 1;
	uint32_t background : 1;
	uint32_t dither : 1;
	uint32_t bchs : 1;
	uint32_t bld_cgm : 1; /* for blend EOTF, gamut map modules */
	uint32_t bld_oetf : 1;
	uint32_t bld_dth : 1;
	uint32_t gamma_dth : 1;
	uint32_t panel_dth : 1;
	uint32_t llv_dth : 1;
	uint32_t ltm : 1; /* local tone mapping module */
	uint32_t sharpness : 1;
	uint32_t brightness : 1;
	uint32_t gamma : 1;
	uint32_t ccm_non_linear : 1;
	uint32_t ccm_linear : 1;
	uint32_t cgm_lut : 1;
	uint32_t lut_roi : 1;
	uint32_t blur : 1;
	uint32_t sec_roi : 1;
	uint32_t data_mode : 1;
	uint32_t rcd : 1;
	uint32_t histogram : 1;
	uint32_t rgb_hist : 1;
	uint32_t crc : 1;
	uint32_t test_pattern : 1;
	/* write-back point validity */
	uint32_t blend_wb : 1;
	uint32_t color_calib_wb : 1;
	uint32_t dither_wb : 1;
	uint32_t rcd_wb : 1;
	uint32_t spr_wb : 1;
	uint32_t dsc_wb : 1;
	uint32_t out_inf_wb : 1;
};

struct hb_wb_info {
	const char *name;
	uint32_t id;
	uint32_t num_formats;
	const uint32_t *formats;
	const u64 *modifiers;
	uint32_t max_width;
	uint32_t max_height;
	uint32_t rotation;

	uint32_t min_scale; /* 16.16 fixed point */
	uint32_t max_scale; /* 16.16 fixed point */

	uint32_t src_mask; /* the mask of valid display path*/

	uint32_t program_point : 1;
	uint32_t dither : 1;
	uint32_t csc : 1; /* for R2Y */
	uint32_t crc : 1;
	uint32_t compressed : 1;
};

struct hb_dc_info {
	const char *name;

	/* planes */
	uint32_t plane_num;
	const struct hb_plane_info *planes;
	uint32_t layer_num;

	/* display */
	uint32_t display_num;
	const struct hb_display_info *displays;

	/* write back */
	uint32_t wb_num;
	const struct hb_wb_info *write_back;

	uint32_t max_bpc;
	uint16_t pitch_alignment;
	uint16_t addr_alignment;

	uint32_t max_blend_layer;
	uint32_t max_ext_layer;
	uint32_t max_seg_num;

	/* LUT requirement */
	uint16_t max_eotf_size;
	uint16_t max_tonemap_size;
	uint16_t max_oetf_size;
	int32_t max_gamma_size;
	uint16_t cgm_lut_size; /* for 3D lut */
	uint16_t cgm_ex_lut_size; /* for roi 3D lut */

	uint32_t pre_eotf_bits; /* for FE EOTF module */
	uint32_t hdr_bits;
	uint32_t oetf_bits; /* for FE OETF module */
	uint32_t bld_cgm_bits; /* for blend EOTF, gamut map and OETF modules */
	uint32_t cgm_lut_bits;
	uint32_t gamma_bits;

	uint32_t std_color_lut : 1;
	uint32_t multi_roi : 1;
	uint32_t pipe_sync : 1;
	uint32_t mmu_prefetch : 1;
	uint32_t panel_sync : 1;
};

#endif //HB_IDU_TYPE_H
