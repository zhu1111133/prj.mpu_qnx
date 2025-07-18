/**
 * @file: hobot_ynr_api.h
 * @
 * @NO{S09E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef HOBOT_YNR_API_H
#define HOBOT_YNR_API_H
/**
 * Select 2D Noise Reduction
 */
#define YNR_2D_CHOOSE 1u << 0u
/**
 * Select 3D Noise Reduction
 */
#define YNR_3D_CHOOSE 1u << 1u


/**
 * @struct hobot_2dnr_channel_dynamic_config_data
 * @brief 2DNR channel parameter definition.
 * @NO{S09E01C01}
 */
struct hobot_2dnr_channel_dynamic_config_data {
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_y_sigma_lut_thd_o
     * ynr2d y sigma lut output threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_y_sigma_lut_thd_o[32];
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_y_sigma_lut_slope
     * ynr2d y sigma lut slope[0], signed data use 2's.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_y_sigma_lut_slope[32];
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_uv_sigma_lut_thd_o
     * ynr2d uv sigma lut output threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_uv_sigma_lut_thd_o[16];
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_uv_sigma_lut_slope
     * ynr2d uv sigma lut slope[0], signed data use 2's.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_uv_sigma_lut_slope[16];
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_uv_match_dist_thd
     * ynr2d uv block sad threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_uv_match_dist_thd;
	/**
     * @var hobot_2dnr_channel_dynamic_config_data::ch_nr2d_y_match_dist_thd
     * ynr2d y block sad threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr2d_y_match_dist_thd;
};

/**
 * @struct hobot_3dnr_channel_dynamic_config_data
 * @brief 3DNR channel parameter definition.
 * @NO{S09E01C01}
 */
struct hobot_3dnr_channel_dynamic_config_data {
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_pix_blk_en
     * 1: enable ynr3d pixel base block mode motion detection, 0: disable.
     * range:[0, 1]; default: N/A
     */
	uint32_t ch_nr3d_pix_blk_en;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_blk_uvd_en
     * 1: enable ynr3d block mode uv motion detection, 0: disable.
     * range:[0, 1]; default: N/A
     */
	uint32_t ch_nr3d_blk_uvd_en;
#if 0
    /**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_force_en
     * 1: only use pre frame image to output, 0: use current and pre frame image to output.
     * range:N/A; default: N/A
     */
    uint32_t ch_nr3d_force_en;
#endif
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_md_blk_strength
     * ynr3d motion detect block base strength.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_md_blk_strength;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_md_pix_strength
     * ynr3d motion detect pixel base strength.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_md_pix_strength;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_md_mode
     * ynr3d motion detect mode
     * 0: blend pixel base and block base 
     * 1: only block base
     * 2: only pixel base
     * 3: maximum of pixel base and block base
     * range:[0, 3]; default: N/A
     */
	uint32_t ch_nr3d_md_mode;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_mr_blend_wgt
     * ynr3d pixel base and block base blend weight.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_mr_blend_wgt;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_mr_thd_h
     * ynr3d motion high threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_mr_thd_h;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_mr_thd_l
     * ynr3d motion low threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_mr_thd_l;
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_motion_lut_slope
     * ynr3d motion lut slope.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_motion_lut_slope[4];
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_motion_lut_thd_o
     * ynr3d motion lut output threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_motion_lut_thd_o[5];
	/**
     * @var hobot_3dnr_channel_dynamic_config_data::ch_nr3d_motion_lut_thd_i
     * ynr3d motion lut input threshold.
     * range:N/A; default: N/A
     */
	uint32_t ch_nr3d_motion_lut_thd_i[5];
};

/**
 * @struct hobot_ynr_channel_config_data
 * @brief YNR channel parameter definition.
 * @NO{S09E01C01}
 */
struct hobot_ynr_channel_config_data {
	/**
     * @var hobot_ynr_channel_config_data::ch0_nr2d_en
     * 1: enable ynr2d, 0: disable.
     * range:N/A; default: N/A
     */
	uint32_t ch0_nr2d_en;
	/**
     * @var hobot_ynr_channel_config_data::ch0_nr3d_en
     * 1: enable ynr3d, 0: disable.
     * range:N/A; default: N/A
     */
	uint32_t ch0_nr3d_en;
	/**
     * @var hobot_ynr_channel_config_data::channel_dynamic_config_2dnr_data
     * 2DNR dynamic configuration parameters.
     * range:N/A; default: N/A
     */
	struct hobot_2dnr_channel_dynamic_config_data channel_dynamic_config_2dnr_data;
	/**
     * @var hobot_ynr_channel_config_data::channel_dynamic_config_3dnr_data
     * 3DNR dynamic configuration parameters.
     * range:N/A; default: N/A
     */
	struct hobot_3dnr_channel_dynamic_config_data channel_dynamic_config_3dnr_data;
};

#endif /*HOBOT_YNR_API_H*/
