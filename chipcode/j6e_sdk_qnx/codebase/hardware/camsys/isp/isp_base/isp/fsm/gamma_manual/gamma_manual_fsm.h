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

#if !defined(__GAMMA_MANUAL_FSM_H__)
#define __GAMMA_MANUAL_FSM_H__

typedef struct _gamma_manual_fsm_t gamma_manual_fsm_t;
typedef struct _gamma_manual_fsm_t *gamma_manual_fsm_ptr_t;
typedef const struct _gamma_manual_fsm_t *gamma_manual_fsm_const_ptr_t;

enum _gamma_manual_state_t {
	gamma_manual_state_initialized,
	gamma_manual_state_configured,
	gamma_manual_state_reload_calibration,
	gamma_manual_state_ready,
	gamma_manual_state_stopped,
	gamma_manual_state_deinit,
	gamma_manual_state_update_algo,
	gamma_manual_state_output_ready,
	gamma_manual_state_update_hw,
	gamma_manual_state_invalid
};

typedef enum _gamma_manual_state_t gamma_manual_state_t;

#include "acamera_isp_core_settings.h"

void gamma_manual_init(gamma_manual_fsm_ptr_t p_fsm);
void gamma_manual_output_ready(gamma_manual_fsm_ptr_t p_fsm);
void gamma_manual_update_algo( gamma_manual_fsm_ptr_t p_fsm );
void gamma_manual_update_hw( gamma_manual_fsm_ptr_t p_fsm );
void gamma_manual_reload_calibrations(gamma_manual_fsm_ptr_t p_fsm);

struct _gamma_manual_fsm_t {
	acamera_fsmgr_t *p_fsmgr;
	gamma_manual_state_t state;
	system_fw_interrupt_mask_t irq_mask;
	system_fw_interrupt_mask_t repeat_irq_mask;
	uint32_t gamma_gain;
	uint32_t gamma_offset;
	uint32_t hw_update_pending;
	uint32_t module_en;
	uint32_t module_en_old;
};

void gamma_manual_fsm_clear(gamma_manual_fsm_ptr_t p_fsm);
void gamma_manual_fsm_switch_state(gamma_manual_fsm_ptr_t p_fsm, gamma_manual_state_t state);
void gamma_manual_fsm_process_state(gamma_manual_fsm_ptr_t p_fsm);
uint8_t gamma_manual_fsm_process_event(gamma_manual_fsm_ptr_t p_fsm, event_id_t event_id);

void gamma_manual_fsm_process_interrupt(gamma_manual_fsm_const_ptr_t p_fsm, uint8_t irq_event);

void gamma_manual_request_interrupt(gamma_manual_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask);

#endif /* __GAMMA_MANUAL_FSM_H__ */
