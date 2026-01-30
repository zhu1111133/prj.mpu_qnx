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

#if !defined(__ACAMERA_ISP_CTX_H__)
#define __ACAMERA_ISP_CTX_H__

#include "acamera_calib_mgr.h"
#include "acamera_settings.h"

#include "system_semaphore.h"
//#include "system_types.h"

#include "context_params.h"

// share performation info
typedef struct isp_combine_perfor_s {
	uint32_t total_frame_count;
	uint32_t delay_count;      /** use last info*/
	uint32_t sync_failed_count; /** sync failed*/
	uint64_t last_failed_ts;
	uint32_t last_failed_frame;
} isp_combine_perfor_t;

typedef enum enum_isp_combine_perfor_id_e {
	ISP_COMBINE_PERFOR_AE = 0,
	ISP_COMBINE_PERFOR_AWB,
	ISP_COMBINE_PERFOR_IRIDIX,
	ISP_COMBINE_PERFOR_BUTT
} isp_combine_perfor_id_e;

struct _acamera_isp_ctx_t;
typedef struct _acamera_isp_ctx_t acamera_isp_ctx_t;
typedef struct _acamera_isp_ctx_t *acamera_isp_ctx_ptr_t;

/* Note: this header include should be placed after acamera_isp_ctx_t type definition
         and this creates dependency between isp-ctx and fsm-mgr. */
#include "acamera_fsmgr.h"

#define FW_PAUSE 0
#define FW_RUN 1

#define ACAMERA_FSMGR2ICTX_PTR(p_fsmgr) \
	((p_fsmgr)->acamera_isp_ctx_ptr)

#define ACAMERA_FSM2FSMGR_PTR(p_fsm) \
	((p_fsm)->p_fsmgr)

#define ACAMERA_FSM2ICTX_PTR(p_fsm) \
	((p_fsm)->p_fsmgr->acamera_isp_ctx_ptr)

#define ACAMERA_FSM_GET_FW_ID(p_fsm) \
	((p_fsm)->p_fsmgr->acamera_isp_ctx_ptr->slot_id)

#define ACAMERA_FSMGR2CM_PTR(p_fsmgr) \
	((p_fsmgr)->acamera_isp_ctx_ptr->calib_mgr_data)

#define ACAMERA_FSM2CM_PTR(p_fsm) \
	((p_fsm)->p_fsmgr->acamera_isp_ctx_ptr->calib_mgr_data)

struct _acamera_isp_ctx_t {
#if ACAMERA_ISP_PROFILING
	// Profiler variables
	volatile uint32_t binit_profiler;
	volatile uint32_t breport_profiler;
	volatile uint32_t start_profiling;
	volatile uint32_t stop_profiling;
#endif

	// Frame counters
	volatile uint32_t fe_frame_counter;
	volatile uint32_t be_frame_counter;
	volatile uint32_t dfe_frame_counter;
	volatile uint32_t frame_end_counter;
	volatile uint32_t awb_stats_counter;
	volatile uint32_t ae_stats_counter;
	volatile uint32_t antifog_hist_counter;
	volatile uint32_t frame_sequence;
	uint32_t hw_id;

	// slot
	uint32_t slot_id; //slot_id

	// Shared semaphore
	semaphore_t sync_sem;

	// Context FSM manager
	acamera_fsmgr_t fsmgr;

	// Context calibration
	acamera_calib_mgr_entry_t *calib_mgr_data;
	struct frame_id_desc frameid[2];
	// Context settings
	acamera_settings settings;
	uint32_t drop_output_buf;
	uint32_t output_buf_crc_err;

	// Context specific API params
	context_params params;
	HB_BOOL pipe_release;
	int32_t mcfe_err_return;
	HB_BOOL mcbe_fusa_occured;

	// Multi camera collaboration
	isp_combine_t isp_combine;

	// sync status
	isp_combine_perfor_t ae_info;
	isp_combine_perfor_t awb_info;
	isp_combine_perfor_t iridix_info;
	isp_combine_perfor_t gamma_info;
};

extern void vio_get_frame_id_by_flowid(uint32_t instance, struct frame_id_desc *frameid);

////////////////////////////////////////////////////
// isp_ctx API functions

int32_t acamera_isp_ctx_init(acamera_isp_ctx_ptr_t p_ictx, acamera_settings *settings);

void acamera_isp_ctx_deinit(acamera_isp_ctx_ptr_t p_ictx);

void acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr);

void acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr);

void acamera_isp_ctx_fsm_config(acamera_isp_ctx_ptr_t p_ictx);

void acamera_isp_ctx_fsm_start(acamera_isp_ctx_ptr_t p_ictx);

void acamera_isp_ctx_fsm_stop(acamera_isp_ctx_ptr_t p_ictx);

void acamera_isp_ctx_fsm_deinit(acamera_isp_ctx_ptr_t p_ictx);

void acamera_isp_ctx_process_interrupt(acamera_isp_ctx_ptr_t p_ictx, uint8_t event, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);

int32_t acamera_isp_ctx_process_event(acamera_isp_ctx_ptr_t p_ictx);
void update_frameid_for_be_start(uint32_t isp_pipe, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);
int32_t acamera_raw_buf_crc_check(acamera_isp_ctx_ptr_t p_ictx, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);

void acamera_set_frame_id(acamera_isp_ctx_ptr_t p_ictx, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]);

////////////////////////////////////////////////////
// FSM helper functions

void acamera_isp_ctx_load_custom_settings(acamera_isp_ctx_ptr_t p_ictx);

int32_t acamera_isp_ctx_load_calibrations(acamera_isp_ctx_ptr_t p_ictx, uint32_t slot_id, uint32_t wdr_mode);

int32_t acamera_isp_ctx_load_settings(acamera_isp_ctx_ptr_t p_ictx, uint32_t wdr_mode);

////////////////////////////////////////////////////
// Context param handlers

uint32_t get_context_param(acamera_isp_ctx_ptr_t p_ictx, uint32_t param_id);

void set_context_param(acamera_isp_ctx_ptr_t p_ictx, uint32_t param_id, uint32_t value);

void override_context_param(acamera_isp_ctx_ptr_t p_ictx, uint32_t param_id, uint32_t value);

uint8_t handle_context_param(acamera_isp_ctx_ptr_t p_ictx, uint32_t param_id, uint8_t direction, uint32_t set_value, uint32_t *get_value);

#endif // __ACAMERA_ISP_CTX_H__
