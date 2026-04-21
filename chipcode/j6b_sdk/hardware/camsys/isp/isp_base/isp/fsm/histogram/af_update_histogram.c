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

#include "af_update_histogram.h"
#include "acamera_isp_config.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "isp.h"

void af_update_histogram_geometry(histogram_fsm_const_ptr_t p_fsm)
{
	acamera_cmd_sensor_info sensor_info;

#if defined(ISP_HAS_RAW_SCALER_FSM)
	const uint8_t raw_scaler_enable = get_context_param(ACAMERA_FSM2ICTX_PTR(p_fsm), IMAGE_RAW_SCALER_ENABLE_ID_PARAM);

	const uint16_t scaled_height = get_context_param(ACAMERA_FSM2ICTX_PTR(p_fsm), IMAGE_RAW_SCALER_HEIGHT_ID_PARAM);
	const uint16_t scaled_width = get_context_param(ACAMERA_FSM2ICTX_PTR(p_fsm), IMAGE_RAW_SCALER_WIDTH_ID_PARAM);
	const uint16_t scaled_center_x = scaled_width >> 1;
	const uint16_t scaled_center_y = scaled_height >> 1;
	const uint16_t scaled_center_multxy = (raw_scaler_enable) ? ((1UL << 31) / (((uint32_t)scaled_center_x * (uint32_t)scaled_center_x) + ((uint32_t)scaled_center_y * (uint32_t)scaled_center_y))) : 0U;
#endif

	WRAP_GENERAL_CMD(ACAMERA_FSM2ICTX_PTR(p_fsm), CMD_ID_SENSOR_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)&sensor_info);

	const uint16_t full_height = sensor_info.active_height;
	const uint16_t full_width = sensor_info.active_width;
	const uint16_t full_center_x = full_width >> 1;
	const uint16_t full_center_y = full_height >> 1;
	const uint16_t full_center_multxy = (1UL << 31) / (((uint32_t)full_center_x * (uint32_t)full_center_x) + ((uint32_t)full_center_y * (uint32_t)full_center_y));

	const uint32_t cfg_offset = (ISP_HISTOGRAM_POSITION_IS_BE) ? ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base : phy_addr_isp(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id);

	// Update histogram geometry if either input matches or histogram position is on back-end
#if defined(ISP_HAS_RAW_SCALER_FSM)
	//only tap point 3 located after raw scaler
	if (raw_scaler_enable) {
		acamera_isp_antifog_hist_center_x_write(cfg_offset, scaled_center_x);
		acamera_isp_antifog_hist_center_y_write(cfg_offset, scaled_center_y);
		acamera_isp_antifog_hist_off_center_multx_write(cfg_offset, scaled_center_multxy);
		acamera_isp_antifog_hist_off_center_multy_write(cfg_offset, scaled_center_multxy);
	} else {
		acamera_isp_antifog_hist_center_x_write(cfg_offset, full_center_x);
		acamera_isp_antifog_hist_center_y_write(cfg_offset, full_center_y);
		acamera_isp_antifog_hist_off_center_multx_write(cfg_offset, full_center_multxy);
		acamera_isp_antifog_hist_off_center_multy_write(cfg_offset, full_center_multxy);
	}
#else
	acamera_isp_antifog_hist_center_x_write(cfg_offset, full_center_x);
	acamera_isp_antifog_hist_center_y_write(cfg_offset, full_center_y);
	acamera_isp_antifog_hist_off_center_multx_write(cfg_offset, full_center_multxy);
	acamera_isp_antifog_hist_off_center_multy_write(cfg_offset, full_center_multxy);
#endif
}

void af_update_histogram_zone_weights(histogram_fsm_const_ptr_t p_fsm)
{
	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);

	const uint16_t horz_zones = acamera_isp_antifog_hist_nodes_used_horiz_read(acamera_isp_ctx_ptr->settings.isp_base);
	const uint16_t vert_zones = acamera_isp_antifog_hist_nodes_used_vert_read(acamera_isp_ctx_ptr->settings.isp_base);

	const uint16_t *ptr_ae_zone_whgh_h = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AE_ZONE_WGHT_HOR);
	const uint16_t *ptr_ae_zone_whgh_v = calib_mgr_u16_lut_get(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AE_ZONE_WGHT_VER);

	const uint32_t ae_zone_wght_hor_len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AE_ZONE_WGHT_HOR);
	const uint32_t ae_zone_wght_ver_len = calib_mgr_lut_len(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_AE_ZONE_WGHT_VER);

	if ((horz_zones * vert_zones) > ISP_METERING_HISTOGRAM_ZONES_MAX) {
		LOG(LOG_CRIT, "Antifog histogram zone weights update failed. Number of zones configured (%d * %d = %d) is out of range (%d)",
		    horz_zones, vert_zones, (horz_zones * vert_zones), ISP_METERING_HISTOGRAM_ZONES_MAX);
		return;
	}

	if (horz_zones > ae_zone_wght_hor_len) {
		LOG(LOG_CRIT, "Antifog histogram zone weight update failed. Nodes Used Horiz > ae_zone_wght_hor_len (%u > %u)", horz_zones, ae_zone_wght_hor_len);
		return;
	}

	if (vert_zones > ae_zone_wght_ver_len) {
		LOG(LOG_CRIT, "Antifog histogram zone weight update failed. Nodes Used Vert > ae_zone_wght_ver_len (%u > %u)", vert_zones, ae_zone_wght_ver_len);
		return;
	}

	// NOTE: histogram can be on CDMA or not depends on where it is located
	const uint32_t base_addr = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	uint16_t x, y, hw_y = 0, hw_x = 0;
	for (y = 0; y < vert_zones; y++) {
		const uint16_t coeff_y = ptr_ae_zone_whgh_v[y];

		for (x = 0; x < horz_zones; x++) {
			const uint16_t coeff_x = ptr_ae_zone_whgh_h[x];

			uint8_t ae_coeff = (coeff_x * coeff_y) >> 4;

			if (ae_coeff > 1) {
				ae_coeff--;
			}

#if ACAMERA_ISP_ANTIFOG_HIST_WEIGHT_TABLE_ARRAY_DIM_1_SIZE == 1
			acamera_isp_antifog_hist_weight_table_write(base_addr, (hw_y * vert_zones) + hw_x, ae_coeff);
#else
			acamera_isp_antifog_hist_weight_table_write(base_addr, hw_y, hw_x, ae_coeff);
#endif

			// Convert current zone configuration to HW coordinates
			// HW array write function expects zone coordinates in 15x15 format
			if (++hw_x >= ACAMERA_ISP_ANTIFOG_HIST_WEIGHT_TABLE_ARRAY_DIM_0_SIZE) {
				hw_y++;
				hw_x = 0;
			}
		}
	}
}
