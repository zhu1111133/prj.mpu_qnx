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

#include "system_stdlib.h"
#include "acamera_command_api.h"
#include "acamera_histogram_mem_config.h"
#include "acamera_isp_core_settings.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_math.h"
#include "isp_frameid.h"

#include "sbuf.h"

#ifndef ARRAY_SIZE
#define ARRAY_SIZE( x ) ( sizeof( x ) / sizeof( x[0] ) )
#endif

void gamma_manual_init( gamma_manual_fsm_ptr_t p_fsm )
{
	p_fsm->hw_update_pending = 0;
}

void gamma_manual_output_ready( gamma_manual_fsm_ptr_t p_fsm )
{
	LOG( LOG_DEBUG, "ready" );
	p_fsm->hw_update_pending = 1;
}

/* This function just gets an empty sbuf and sets its status to done,
 * so that it keeps the sbuf status to loop correctly (no data to send)
 */
void gamma_manual_update_algo( gamma_manual_fsm_ptr_t p_fsm )
{
	struct sbuf_item sbuf;

	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID( p_fsm );
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	system_memset( &sbuf, 0, sizeof( sbuf ) );
	sbuf.buf_type = SBUF_TYPE_GAMMA;
	sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;

	if ( sbuf_get_item(hw_id, slot_id, &sbuf ) ) {
		LOG( LOG_ERR, "Error: Failed to get gamma sbuf, return." );
		return;
	}

	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	if ( sbuf_set_item(hw_id, slot_id, &sbuf ) ) {
		LOG( LOG_ERR, "Error: Failed to set sbuf, return." );
	}
}

void gamma_manual_update_hw( gamma_manual_fsm_ptr_t p_fsm )
{
	// Do not update gain and offset if there is no gamma update from user
	if (!p_fsm->hw_update_pending) {
		return;
	}
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	p_fsm->hw_update_pending = 0;
	p_fsm->module_en_old = p_fsm->module_en;

	acamera_isp_color_matrix_rgb_coefft_wb_r_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_gain);
	acamera_isp_color_matrix_rgb_coefft_wb_g_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_gain);
	acamera_isp_color_matrix_rgb_coefft_wb_b_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_gain);

	acamera_isp_color_matrix_rgb_coefft_fog_offset_r_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_offset);
	acamera_isp_color_matrix_rgb_coefft_fog_offset_g_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_offset);
	acamera_isp_color_matrix_rgb_coefft_fog_offset_b_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, p_fsm->gamma_offset);

	LOG(LOG_INFO, "[hw%d][slot%d]new gain: %u offset %u.", hw_id, slot_id, p_fsm->gamma_gain, p_fsm->gamma_offset);
}

void gamma_manual_reload_calibrations(gamma_manual_fsm_ptr_t p_fsm)
{
	p_fsm->module_en = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_AUTO_LEVEL_CONTROL)[6];
	if (!p_fsm->module_en) {
		/* Using this to trigger one HW update to set default velues when module becomes disabled. */
		p_fsm->module_en_old = !p_fsm->module_en;
		p_fsm->gamma_gain = ACAMERA_ISP_COLOR_MATRIX_RGB_COEFFT_WB_R_DEFAULT;
		p_fsm->gamma_offset = ACAMERA_ISP_COLOR_MATRIX_RGB_COEFFT_FOG_OFFSET_R_DEFAULT;
	}
}
