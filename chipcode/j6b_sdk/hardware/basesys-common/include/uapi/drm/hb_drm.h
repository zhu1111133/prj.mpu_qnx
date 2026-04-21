/*
 * kernel/include/uapi/drm/hb_drm.h
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#ifndef HB_DRM_H
#define HB_DRM_H

#include <uapi/drm/drm.h>

#define HB_MAX_Y2R_COEF_NUM 16
#define HB_MAX_R2Y_COEF_NUM 12
#define HB_MAX_GAMUT_COEF_NUM 12

enum drm_hb_degamma_mode {
	HB_DEGAMMA_DISABLE = 0,
	HB_DEGAMMA_BT709 = 1,
	HB_DEGAMMA_BT2020 = 2,
};

enum drm_hb_sync_dc_mode {
	HB_SINGLE_DC = 0,
	HB_MULTI_DC_PRIMARY = 1,
	HB_MULTI_DC_SECONDARY = 2,
};

enum drm_hb_mmu_prefetch_mode {
	HB_MMU_PREFETCH_DISABLE = 0,
	HB_MMU_PREFETCH_ENABLE = 1,
};

enum drm_hb_roi_mode {
	/* read full image, don't support ROI */
	HB_ROI_NONE = 0,

	/* read one ROI region in the image */
	HB_ROI_ONE_RECT = 1,
};

enum drm_hb_alpha_mode {
	HB_ALPHA_NORMAL = 0,
	HB_ALPHA_INVERSE = 1,
};

enum drm_hb_galpha_mode {
	HB_GALPHA_NORMAL = 0,
	HB_GALPHA_GLOBAL = 1,
	HB_GALPHA_MULTIPLE = 2,
};

enum drm_hb_wb_point {
	HB_WB_BLEND = 0,
	HB_WB_COLOR_CALIB = 1,
	HB_WB_DITHER = 2,
	HB_WB_RCD = 3,
	HB_WB_SPR = 4,
	HB_WB_DSC = 5,
	HB_WB_OUT_INF = 6,
};

enum drm_hb_gamut_mode {
	HB_GAMUT_709_TO_2020 = 0,
	HB_GAMUT_2020_TO_709 = 1,
	HB_GAMUT_USER_DEF = 2,
};

#ifdef CONFIG_HOBOT_CHIP_J6X
enum drm_hb_bg_mode {
	HB_BG_PURE_COLOR = 0,
	HB_BG_HORIZONTAL_COLOR_BAR = 1,
	HB_BG_VERTICAL_COLOR_BAR = 2,
	HB_BG_WHITE_BOARD = 3,
};
#endif

enum drm_hb_calcu_mode {
	HB_CALC_LNR_COMBINE = 0,
	HB_CALC_MAX = 1,
	HB_CALC_MIXED = 2,
};

enum drm_hb_data_extend_mode {
	HB_DATA_EXT_STD = 0,
	HB_DATA_EXT_MSB = 1,
};

enum drm_hb_data_trunc_mode {
	HB_DATA_TRUNCATE = 0,
	HB_DATA_ROUNDING = 1,
};

enum drm_hb_cc_roi_prior {
	HB_CC_ROI0_PRIMARY = 0,
	HB_CC_ROI1_PRIMARY = 1,
};

enum drm_hb_dth_frm_idx {
	HB_DTH_FRM_IDX_NONE = 0,
	HB_DTH_FRM_IDX_SW = 1,
	HB_DTH_FRM_IDX_HW = 2,
};

struct drm_hb_rect {
	uint16_t x;
	uint16_t y;
	uint16_t w;
	uint16_t h;
};

struct drm_hb_color {
#ifdef CONFIG_HOBOT_CHIP_J6X
	enum drm_hb_bg_mode mode;
#endif
	uint32_t color;
};

enum dc_hw_yuv_color_space {
	COLOR_SPACE_601 = 0,
	COLOR_SPACE_709 = 1,
};

/**
 * @struct drm_hb_bchs
 * @brief Brightness Contrast Hue Saturation configuration
 * @NO{S12E01C02}
 */
struct drm_hb_bchs {
	/**
	 * @var drm_hb_bchs::bright_en
	 * brightness enable or disable
	 * range:[0, 1]; default: 0, 0: disable brightness, 1 enable brightness
	 */
	bool bright_en;

	/**
	 * @var drm_hb_bchs::off_bright
	 * brightness offset
	 * range:[-128, 127]; default: 0, -128: darkest, 127: brightest
	 */
	int8_t off_bright;

	/**
	 * @var drm_hb_bchs::contrast_en
	 * contrast enable or disable
	 * range:[0, 1]; default: 0, 0: disable contrast, 1 enable contrast
	 */
	bool contrast_en;

	/**
	 * @var drm_hb_bchs::contrast_val
	 * Contrast_val = 32 *contrast, contrast = [0,2), contrast_val = [0, 64)
	 * range:[0, 64); default: 0
	 */
	uint8_t contrast_val;

	/**
	 * @var drm_hb_bchs::off_contrast
	 * Contrast offset
	 * range:[0, 255]; default: 0
	 */
	uint8_t off_contrast;

	/**
	 * @var drm_hb_bchs::hue_en
	 * hue enable or disable
	 * range:[0, 1]; default: 0, 0: disable hue, 1 enable hue
	 */
	bool hue_en;

	/**
	 * @var drm_hb_bchs::theta_sign
	 * Sign of hue angle
	 * range:[0, 1]; default: 0, 0:postive, 1:negative
	 */
	uint8_t theta_sign;

	/**
	 * @var drm_hb_bchs::theta_abs
	 * Absolute value of hue angle
	 * range:[0, 180]; default: 0. theta_sign and theta_abs together is range[0, 360]
	 */
	uint8_t theta_abs;

	/* Saturation adjustment
	 *
	 */
	/**
	 * @var drm_hb_bchs::saturation_en
	 * saturation enable or disable
	 * range:[0, 1]; default: 0, 0: disable saturation, 1 enable saturation
	 */
	bool saturation_en;

	/**
	 * @var drm_hb_bchs::saturation_val
	 * saturation_val value, saturation_val = 64 *saturation, saturation = [0,4), contrast_val = [0, 256)
	 * range:[0, 256); default: 0. 0: saturation maximum, 255: saturation minimization
	 */
	uint8_t saturation_val;
};

/**
 * @struct drm_hb_dither
 * @brief dither configuration
 * @NO{S12E01C02}
 */
struct drm_hb_dither {
	/**
	 * @var drm_hb_dither::enable
	 * Dithering enable, 1: Enable, 0: Bypass(output RGB888)
	 * range:[0, 1]; default: 0. 0: disable dither, 1: enable dither
	 */
	bool enable;

	/**
	 * @var drm_hb_dither::dither_flag
	 * Dithering flag
	 * range:[0, 1]; default: 0. 0: output RGB666, 1: output RGB565
	 */
	uint8_t dither_flag;
};

struct drm_hb_watermark {
	uint32_t watermark;
	uint8_t qos_low;
	uint8_t qos_high;
};

struct drm_hb_keycolor {
#ifdef CONFIG_HOBOT_CHIP_J6X
	uint32_t keycolor_low;
	uint32_t keycolor_high;
#elif CONFIG_HOBOT_CHIP_J5
	uint32_t keycolor;
#endif
};

struct drm_hb_roi {
	enum drm_hb_roi_mode mode;
	struct drm_hb_rect in_rect;
	struct drm_hb_rect out_rect;
};

enum idu_priority {
	IDU_PRIO_1 = 0,
	IDU_PRIO_2 = 1,
	IDU_PRIO_3 = 2,
	IDU_PRIO_4 = 3,
	IDU_PRIO_5 = 4,
	IDU_PRIO_6 = 5,
	IDU_PRIO_MAX = 6,
};

enum idu_overlay_mode {
	IDU_OV_MODE_TRANSPARENT = 0,
	IDU_OV_MODE_AND = 1,
	IDU_OV_MODE_OR = 2,
	IDU_OV_MODE_INV = 3,
};

enum idu_alpha_select {
	/* 0: (layerA * (~BR + 1) + layerB * BR) >> 8 */
	IDU_ALPHA_SELECT_0 =
		0, /**< the smaller alpha value get more transparen	t, 0 is transparent, 255 is non-transparent  */
	/* 1: (layerA * BR + layerB * (~BR + 1)) >> 8 */
	IDU_ALPHA_SELECT_1 =
		1, /**< the larger alpha value get more transparent, 255 is transparent, 0 is non-transparent  */
};

struct drm_hb_dither_cfg {
	/**
	 * @var idu_dither_cfg::enable
	 * Dithering enable, 1: Enable, 0: Bypass(output RGB888)
	 * range:[0, 1]; default: 0. 0: disable dither, 1: enable dither
	 */
	bool enable;

	/**
	 * @var idu_dither_cfg::dither_flag
	 * Dithering flag
	 * range:[0, 1]; default: 0. 0: output RGB666, 1: output RGB565
	 */
	uint8_t dither_flag;
};

struct drm_hb_alpha_blending {
	enum idu_priority priority;
	/**
	 * @var idu_alpha_blending_cfg::ov_en
	 * overlay enable
	 * range:[0, 1]; default: 0
	 */
	bool ov_en;

	/**
	 * @var idu_alpha_blending_cfg::ov_mode
	 * overlay mode
	 * range:[OV_MODE_TRANSPARENT, OV_MODE_INV]; default: 0
	 */
	enum idu_overlay_mode ov_mode;

	/**
	 * @var idu_alpha_blending_cfg::alpha_en
	 * alpha-blending enable
	 * range:[0, 1]; default: 0
	 */
	bool alpha_en;

	/**
	 * @var idu_alpha_blending_cfg::alpha_sel
	 * alpha slect mode
	 * range:[ALPHA_SELECT_0, ALPHA_SELECT_1]; default: 0
	 */
	enum idu_alpha_select alpha_sel;

	/**
	 * @var idu_alpha_blending_cfg::global_alpha
	 * global alpha value
	 * range:[0, 0xff]; default: 0
	 */
	uint32_t global_alpha;
};

struct drm_hb_y2r_config {
	int32_t coef[HB_MAX_Y2R_COEF_NUM];
};

struct drm_hb_r2y_config {
	int32_t coef[HB_MAX_R2Y_COEF_NUM];
};

struct drm_hb_gamut_map {
	enum drm_hb_gamut_mode mode;
	int32_t coef[HB_MAX_GAMUT_COEF_NUM];
};

struct drm_hb_data_block {
	uint32_t size; /* total size of data block buffer */
	uint64_t logical;
};

struct drm_hb_tonemap_y {
	enum drm_hb_calcu_mode y_mode;
	uint16_t coef0;
	uint16_t coef1;
	uint16_t coef2;
	uint16_t weight;
};

struct drm_hb_tone_map {
	struct drm_hb_tonemap_y pseudo_y;
	struct drm_hb_data_block lut;
};

struct drm_hb_data_trunc {
	enum drm_hb_data_trunc_mode mode[2];
};

struct drm_hb_lut_config {
	bool enable[3];
	struct drm_hb_rect rect[2];
	struct drm_hb_data_block data[3];
};

#endif /* HB_DRM_H */
