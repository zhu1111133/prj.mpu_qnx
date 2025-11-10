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

#if !defined(__PURPLE_FRINGE_FSM_H__)
#define __PURPLE_FRINGE_FSM_H__

typedef struct _purple_fringe_fsm_t purple_fringe_fsm_t;
typedef struct _purple_fringe_fsm_t *purple_fringe_fsm_ptr_t;
typedef const struct _purple_fringe_fsm_t *purple_fringe_fsm_const_ptr_t;

enum _purple_fringe_state_t {
	purple_fringe_state_initialized,
	purple_fringe_state_configured,
	purple_fringe_state_reload_calibration,
	purple_fringe_state_ready,
	purple_fringe_state_stopped,
	purple_fringe_state_deinit,
	purple_fringe_state_invalid
};

typedef enum _purple_fringe_state_t purple_fringe_state_t;

void purple_fringe_init(purple_fringe_fsm_ptr_t p_fsm);
void purple_fringe_config(purple_fringe_fsm_ptr_t p_fsm);
void purple_fringe_reload_calibration(purple_fringe_fsm_ptr_t p_fsm);
void purple_fringe_deinit(purple_fringe_fsm_ptr_t p_fsm);

struct _purple_fringe_fsm_t {
	acamera_fsmgr_t *p_fsmgr;
	purple_fringe_state_t state;
	system_fw_interrupt_mask_t irq_mask;
	system_fw_interrupt_mask_t repeat_irq_mask;
};

void purple_fringe_fsm_clear(purple_fringe_fsm_ptr_t p_fsm);
void purple_fringe_fsm_switch_state(purple_fringe_fsm_ptr_t p_fsm, purple_fringe_state_t state);
void purple_fringe_fsm_process_state(purple_fringe_fsm_ptr_t p_fsm);
uint8_t purple_fringe_fsm_process_event(purple_fringe_fsm_ptr_t p_fsm, event_id_t event_id);

void purple_fringe_fsm_process_interrupt(purple_fringe_fsm_const_ptr_t p_fsm, uint8_t irq_event);

void purple_fringe_request_interrupt(purple_fringe_fsm_ptr_t p_fsm, system_fw_interrupt_mask_t mask);

#endif /* __PURPLE_FRINGE_FSM_H__ */
