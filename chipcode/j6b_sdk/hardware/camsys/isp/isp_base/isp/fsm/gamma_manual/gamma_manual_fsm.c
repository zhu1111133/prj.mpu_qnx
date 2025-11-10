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

#include "system_interrupts.h"
#include "acamera_isp_ctx.h"

void gamma_manual_fsm_clear(gamma_manual_fsm_t *p_fsm)
{
	p_fsm->gamma_gain = ACAMERA_ISP_COLOR_MATRIX_RGB_COEFFT_WB_R_DEFAULT;
	p_fsm->gamma_offset = ACAMERA_ISP_COLOR_MATRIX_RGB_COEFFT_FOG_OFFSET_R_DEFAULT;
	p_fsm->hw_update_pending = 0;
	p_fsm->module_en = 0;
	p_fsm->module_en_old = 0;
}

void gamma_manual_request_interrupt(gamma_manual_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask)
{
	system_interrupts_disable(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id);
	p_fsm->irq_mask |= mask;
	system_interrupts_enable(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id);
}

void gamma_manual_fsm_switch_state(gamma_manual_fsm_t *p_fsm, gamma_manual_state_t new_state)
{
	gamma_manual_state_t prev_state = p_fsm->state;
	if (new_state == prev_state)
		return;
	p_fsm->state = new_state;
	if (new_state == gamma_manual_state_initialized) {
		/* Switching into gamma_manual_state_initialized */
		gamma_manual_init(p_fsm);
	} else if (new_state == gamma_manual_state_reload_calibration) {
		/* Switching into gamma_manual_state_reload_calibration */
		gamma_manual_reload_calibrations(p_fsm);
	} else if ( new_state == gamma_manual_state_update_algo ) {
		/* Switching into gamma_manual_state_update_algo */
		gamma_manual_update_algo( p_fsm );
	} else if (new_state == gamma_manual_state_output_ready) {
		/* Switching into gamma_manual_state_output_ready */
		gamma_manual_output_ready(p_fsm);
	} else if (new_state == gamma_manual_state_update_hw) {
		/* Switching into gamma_manual_state_update_hw */
		gamma_manual_update_hw( p_fsm );
	}
}

void gamma_manual_fsm_process_state(gamma_manual_fsm_t *p_fsm)
{
	gamma_manual_state_t state = p_fsm->state;
	for (;;) {
		gamma_manual_state_t prev_state = state;
		switch (state) {
		default:
			break;
		case gamma_manual_state_output_ready:
			state = gamma_manual_state_ready;
			break;
		case gamma_manual_state_reload_calibration:
			state = gamma_manual_state_ready;
			break;
		case gamma_manual_state_update_algo:
			state = gamma_manual_state_ready;
			break;
		case gamma_manual_state_update_hw:
			state = gamma_manual_state_ready;
			break;
		}
		if (state == prev_state) {
			break;
		}
		gamma_manual_fsm_switch_state(p_fsm, state);
	}
}

uint8_t gamma_manual_fsm_process_event(gamma_manual_fsm_t *p_fsm, event_id_t event_id)
{
	uint8_t b_event_processed = 0;
	switch (event_id) {
	default:
		break;
	case event_id_fsm_config:
		if (p_fsm->state == gamma_manual_state_initialized) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_configured);
			b_event_processed = 1;
			break;
		}
		if (p_fsm->state == gamma_manual_state_stopped) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_configured);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_fsm_start:
		if (p_fsm->state == gamma_manual_state_configured) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_reload_calibration);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_fsm_stop:
		if (p_fsm->state == gamma_manual_state_ready) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_stopped);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_isphw_stats_ready_antifog:
		if (p_fsm->state == gamma_manual_state_ready) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_update_algo);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_gamma_output_ready:
		if (p_fsm->state == gamma_manual_state_ready) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_output_ready);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_fsm_reload_calibration:
		if (p_fsm->state == gamma_manual_state_ready) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_reload_calibration);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_fsm_update_hw:
		if (p_fsm->state == gamma_manual_state_ready) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_update_hw);
			b_event_processed = 1;
			break;
		}
		break;
	case event_id_fsm_deinit:
		if (p_fsm->state == gamma_manual_state_stopped) {
			gamma_manual_fsm_switch_state(p_fsm, gamma_manual_state_deinit);
			b_event_processed = 1;
			break;
		}
		break;
	}
	if (b_event_processed) {
		gamma_manual_fsm_process_state(p_fsm);
	}
	return b_event_processed;
}
