/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "acamera_isp_ctx.h"

/**
 *   @brief     Initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Initialise corresponding HW/SW modules to initial status.
 */
void purple_fringe_init(purple_fringe_fsm_ptr_t p_fsm)
{
	acamera_isp_pipeline_bypass_pf_correction_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0);
}

/**
 *   @brief     Configure FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Configure corresponding HW/SW modules to given mode of operation with given parameters.
 */
void purple_fringe_config(purple_fringe_fsm_ptr_t p_fsm)
{
}

/**
 *   @brief     Reload FSM calibration LUTs
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Reloads corresponding calibration LUTs and updates HW.
 */
void purple_fringe_reload_calibration(purple_fringe_fsm_ptr_t p_fsm)
{
	uint8_t i;
	const uint8_t *lut_pf;
	const uint16_t *p_pf_radial_params;

	lut_pf = calib_mgr_u8_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_PF_RADIAL_LUT);

	for (i = 0; i < calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_PF_RADIAL_LUT); i++) {
		acamera_isp_pf_correction_shading_shading_lut_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, lut_pf[i]);
	}

	p_pf_radial_params = calib_mgr_u16_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_PF_RADIAL_PARAMS);
	acamera_isp_pf_correction_use_color_corrected_rgb_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_strength_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_strength_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma_strength_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_purple_strength_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_saturation_strength_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_off_center_mult_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_center_x_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_center_y_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sad_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sad_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sad_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_low_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_low_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_low_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_high_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_high_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hue_high_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_low_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_low_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_low_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_high_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_high_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_sat_high_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_low_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_low_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_low_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_high_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_high_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma1_high_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_low_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_low_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_low_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_high_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_high_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_luma2_high_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hsl_slope_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hsl_offset_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
	acamera_isp_pf_correction_hsl_thresh_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, *p_pf_radial_params++);
}

/**
 *   @brief     De-initialise FSM
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   De-initialise corresponding HW/SW modules to reset status and release all allocated resources.
 */
void purple_fringe_deinit(purple_fringe_fsm_ptr_t p_fsm)
{
	acamera_isp_pipeline_bypass_pf_correction_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
}
