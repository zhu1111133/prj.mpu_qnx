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

#if !defined(__RGB_SCALER_FSM_H__)
#define __RGB_SCALER_FSM_H__

typedef struct _rgb_scaler_fsm_t rgb_scaler_fsm_t;
typedef struct _rgb_scaler_fsm_t *rgb_scaler_fsm_ptr_t;
typedef const struct _rgb_scaler_fsm_t *rgb_scaler_fsm_const_ptr_t;

enum _rgb_scaler_state_t {
	rgb_scaler_state_initialized,
	rgb_scaler_state_configured,
	rgb_scaler_state_reload_calibration,
	rgb_scaler_state_ready,
	rgb_scaler_state_stopped,
	rgb_scaler_state_deinit,
	rgb_scaler_state_invalid
};

typedef enum _rgb_scaler_state_t rgb_scaler_state_t;

void rgb_scaler_init(rgb_scaler_fsm_ptr_t p_fsm);
void rgb_scaler_config(rgb_scaler_fsm_ptr_t p_fsm);
void rgb_scaler_reload_calibration(rgb_scaler_fsm_ptr_t p_fsm);
void rgb_scaler_deinit(rgb_scaler_fsm_ptr_t p_fsm);

struct _rgb_scaler_fsm_t {
	acamera_fsmgr_t *p_fsmgr;
	rgb_scaler_state_t state;
	system_fw_interrupt_mask_t irq_mask;
	system_fw_interrupt_mask_t repeat_irq_mask;
};

void rgb_scaler_fsm_clear(rgb_scaler_fsm_ptr_t p_fsm);
void rgb_scaler_fsm_switch_state(rgb_scaler_fsm_ptr_t p_fsm, rgb_scaler_state_t state);
void rgb_scaler_fsm_process_state(rgb_scaler_fsm_ptr_t p_fsm);
uint8_t rgb_scaler_fsm_process_event(rgb_scaler_fsm_ptr_t p_fsm, event_id_t event_id);

void rgb_scaler_fsm_process_interrupt(rgb_scaler_fsm_const_ptr_t p_fsm, uint8_t irq_event);

void rgb_scaler_request_interrupt(rgb_scaler_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask);

#endif /* __RGB_SCALER_FSM_H__ */
