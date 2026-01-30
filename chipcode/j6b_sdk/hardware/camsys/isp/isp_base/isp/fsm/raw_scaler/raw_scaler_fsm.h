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

#if !defined(__RAW_SCALER_FSM_H__)
#define __RAW_SCALER_FSM_H__

typedef struct _raw_scaler_fsm_t raw_scaler_fsm_t;
typedef struct _raw_scaler_fsm_t *raw_scaler_fsm_ptr_t;
typedef const struct _raw_scaler_fsm_t *raw_scaler_fsm_const_ptr_t;

enum _raw_scaler_state_t {
	raw_scaler_state_initialized,
	raw_scaler_state_configured,
	raw_scaler_state_reload_calibration,
	raw_scaler_state_ready,
	raw_scaler_state_stopped,
	raw_scaler_state_deinit,
	raw_scaler_state_invalid
};

typedef enum _raw_scaler_state_t raw_scaler_state_t;

void raw_scaler_init(raw_scaler_fsm_ptr_t p_fsm);
void raw_scaler_config(raw_scaler_fsm_ptr_t p_fsm);
void raw_scaler_reload_calibration(raw_scaler_fsm_ptr_t p_fsm);
void raw_scaler_deinit(raw_scaler_fsm_ptr_t p_fsm);
void raw_scaler_get_general_invert_ratio(const raw_scaler_fsm_ptr_t p_psm, uint32_t *invert_ratio);

struct _raw_scaler_fsm_t {
	acamera_fsmgr_t *p_fsmgr;
	raw_scaler_state_t state;
	system_fw_interrupt_mask_t irq_mask;
	system_fw_interrupt_mask_t repeat_irq_mask;
	uint32_t invert_ratio;
};

void raw_scaler_fsm_clear(raw_scaler_fsm_ptr_t p_fsm);
void raw_scaler_fsm_switch_state(raw_scaler_fsm_ptr_t p_fsm, raw_scaler_state_t state);
void raw_scaler_fsm_process_state(raw_scaler_fsm_ptr_t p_fsm);
uint8_t raw_scaler_fsm_process_event(raw_scaler_fsm_ptr_t p_fsm, event_id_t event_id);

void raw_scaler_fsm_process_interrupt(raw_scaler_fsm_const_ptr_t p_fsm, uint8_t irq_event);

void raw_scaler_request_interrupt(raw_scaler_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask);

#endif /* __RAW_SCALER_FSM_H__ */
