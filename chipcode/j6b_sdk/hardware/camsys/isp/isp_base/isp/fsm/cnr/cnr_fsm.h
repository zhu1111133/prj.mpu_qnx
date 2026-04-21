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

#if !defined(__CNR_FSM_H__)
#define __CNR_FSM_H__

typedef struct _cnr_fsm_t cnr_fsm_t;
typedef struct _cnr_fsm_t *cnr_fsm_ptr_t;
typedef const struct _cnr_fsm_t *cnr_fsm_const_ptr_t;

enum _cnr_state_t {
	cnr_state_initialized,
	cnr_state_configured,
	cnr_state_reload_calibration,
	cnr_state_ready,
	cnr_state_stopped,
	cnr_state_deinit,
	cnr_state_update_hw,
	cnr_state_invalid
};

typedef enum _cnr_state_t cnr_state_t;

void cnr_init(cnr_fsm_ptr_t p_fsm);
void cnr_config(cnr_fsm_ptr_t p_fsm);
void cnr_update_hw(cnr_fsm_ptr_t p_fsm);
void cnr_reload_calibration(cnr_fsm_ptr_t p_fsm);
void cnr_deinit(cnr_fsm_ptr_t p_fsm);

struct _cnr_fsm_t {
	acamera_fsmgr_t *p_fsmgr;
	cnr_state_t state;
	system_fw_interrupt_mask_t irq_mask;
	system_fw_interrupt_mask_t repeat_irq_mask;
};

void cnr_fsm_clear(cnr_fsm_ptr_t p_fsm);
void cnr_fsm_switch_state(cnr_fsm_ptr_t p_fsm, cnr_state_t state);
void cnr_fsm_process_state(cnr_fsm_ptr_t p_fsm);
uint8_t cnr_fsm_process_event(cnr_fsm_ptr_t p_fsm, event_id_t event_id);

void cnr_fsm_process_interrupt(cnr_fsm_const_ptr_t p_fsm, uint8_t irq_event);

void cnr_request_interrupt(cnr_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask);

#endif /* __CNR_FSM_H__ */
