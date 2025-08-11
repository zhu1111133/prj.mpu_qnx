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
#include "acamera_logger.h"
#include "hb_comm_isp.h"

#include "acamera_isp_ctx.h"
#include "system_assert.h"
#include "system_stdlib.h"
#include "system_types.h"
#include "acamera_command_api.h"
#include "interlock.h"
#include "acamera_raw_buffers_config.h"
#include "isp_drv.h"
#include "acamera.h"
#include "isp_frameid.h"
#include "isp_context.h"
#include "isp_buffer.h"
#include "module_ctrl.h"
#include "acamera_frontend_config.h"

#ifdef ISP_STL
#include "arm/aid/mechanism/aid_tlb.h"
#endif

#if DEBUG_FRAME_COUNT
#include "system_timer.h" // Used to get system ticks for counters.
#endif

#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
#include "acamera_faults_cfg_config.h" // @TODO move this.

// @TODO: eventually remove this
// Workaround for r1a0 and r1b0 builds
#ifndef ACAMERA_FAULTS_CFG_FAULTS_CFG_STATUS_IC_SCONFIG_PCLK2_TOP_APB_FAULT_S_ADDRESS_RANGE_DEFAULT

#ifdef ACAMERA_FAULTS_CFG_FAULTS_CFG_STATUS_IC_SCONFIG_PCLK2_TOP_FAULT_S_ADDRESS_RANGE_DEFAULT
#define acamera_faults_cfg_faults_cfg_status_ic_sconfig_pclk2_top_apb_fault_s_address_range_write acamera_faults_cfg_faults_cfg_status_ic_sconfig_pclk2_top_fault_s_address_range_write
#else
#define acamera_faults_cfg_faults_cfg_status_ic_sconfig_pclk2_top_apb_fault_s_address_range_write(base, val)
#endif /* ACAMERA_FAULTS_CFG_FAULTS_CFG_STATUS_IC_SCONFIG_PCLK2_TOP_FAULT_S_ADDRESS_RANGE_DEFAULT */

#endif /* ACAMERA_FAULTS_CFG_FAULTS_CFG_STATUS_IC_SCONFIG_PCLK2_TOP_APB_FAULT_S_ADDRESS_RANGE_DEFAULT */
#endif /* ISP_RTL_VERSION_R */

extern void awb_postprocess(AWB_fsm_t *p_fsm);
extern void cmos_calculate_gains(cmos_fsm_const_ptr_t p_fsm);
extern void cmos_write_isp_settings(cmos_fsm_const_ptr_t p_fsm);

////////////////////////////////////////////////////
// Static functions

// Raise_event functions.
static void raise_context_event(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, event_id_t event_id, int event_flags)
{
	LOG(LOG_DEBUG, "[hw%d][slot%d]raise event_id %d",acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, event_id);
	acamera_event_queue_push(&acamera_isp_ctx_ptr->fsmgr.event_queue, (int)(event_id), event_flags);

	system_semaphore_raise(acamera_isp_ctx_ptr->sync_sem);
}

////////////////////////////////////////////////////
// isp_ctx API functions

int32_t acamera_isp_ctx_init(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, acamera_settings *settings)
{
	int32_t result = 0;

#if ACAMERA_ISP_PROFILING
	// Profiler init
#if ACAMERA_ISP_PROFILING_INIT
	acamera_isp_ctx_ptr->binit_profiler = 0;
	acamera_isp_ctx_ptr->breport_profiler = 0;
#else
	acamera_isp_ctx_ptr->binit_profiler = 1;
	acamera_isp_ctx_ptr->breport_profiler = 1;
#endif // ACAMERA_ISP_PROFILING_INIT
	acamera_isp_ctx_ptr->start_profiling = 500; // Start when gframe == 500
	acamera_isp_ctx_ptr->stop_profiling = 1000; // Stop  when gframe == 1000
#endif // ACAMERA_ISP_PROFILING

	LOG(LOG_INFO, "[hw%d][slot%d]Start initializing------------",
	    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);

	// Copy settings.
	system_memcpy((void *)&acamera_isp_ctx_ptr->settings, (void *)settings, sizeof(acamera_settings));

	// Initialize context API parameters.
	// Should be done before FSM manager init as FSM may initialize default param values.
	init_context_params(&acamera_isp_ctx_ptr->params);

	override_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM, acamera_isp_ctx_ptr->settings.context_options.cmd_if_is_passive_mode);

	// Initialize FSM manager.
	acamera_isp_ctx_ptr->fsmgr.acamera_isp_ctx_ptr = acamera_isp_ctx_ptr;
	acamera_event_queue_init(&(acamera_isp_ctx_ptr->fsmgr.event_queue), acamera_isp_ctx_ptr->fsmgr.event_queue_data, ACAMERA_EVENT_QUEUE_SIZE);

	// Set context state parameter
	override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_UNKNOWN);

	acamera_fsmgr_init(&acamera_isp_ctx_ptr->fsmgr);

	// Set context state parameter
	override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_INIT);

	return result;
}

void acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	raise_context_event(acamera_isp_ctx_ptr, event_id_isphw_frame_end, 0);
}

void acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_update_hw, 0);
}

void acamera_isp_ctx_deinit(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	acamera_isp_ctx_ptr->fsmgr.acamera_isp_ctx_ptr = acamera_isp_ctx_ptr;

	// Deinitialize FSM manager.
	acamera_event_queue_free(&(acamera_isp_ctx_ptr->fsmgr.event_queue));
}

void acamera_isp_ctx_fsm_config(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	// Dispatch config event to FSM manager.
	raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_config, EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
}

void acamera_isp_ctx_fsm_start(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	// Dispatch start event to FSM manager.
	raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_start, EVENT_QUEUE_EVENT_FLAG_FILTER | EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
}

void acamera_isp_ctx_fsm_stop(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	// Dispatch stop event to FSM manager.
	raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_stop, EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
}

void acamera_isp_ctx_fsm_deinit(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	// Dispatch stop event to FSM manager.
	raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_deinit, EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
}

void acamera_raw_buf_check_while_frame_start(isp_ctx_t *p_isp_ctx, acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	module_mcfe_bufset_t *bufset;
	uint32_t hw_id, slot_id;

	hw_id = acamera_isp_ctx_ptr->hw_id;
	slot_id = acamera_isp_ctx_ptr->slot_id;

	if (HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		LOG(LOG_ERR, "[hw%d][slot%d]usecase_cfg.bufset_raw = %pK", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id, acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw);
		return;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (HB_NULL == bufset->buffs.buff[0][0] || HB_NULL == bufset->buffs.buff[1][0]) {
		LOG(LOG_ERR, "[hw%d][slot%d]buff[0][0] = %pK, buff[1][0] = %pK", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
		return;
	}

	buf0_status = buff_status[bufset->buffs.buff[0][0]->index];
	buf1_status = buff_status[bufset->buffs.buff[1][0]->index];

	if ((buf0_status == 1) && (acamera_isp_ctx_ptr->frameid[0].frame_id == 0)) {
		mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0);
		LOG_PR_INFO("[hw%d][slot%d][S%d] Frame start check buf0 = %d(drop), buf1 = %d, frameid0 = %d, frameid1 = %d", acamera_isp_ctx_ptr->hw_id,
			acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
	}

	if ((buf1_status == 1) && (acamera_isp_ctx_ptr->frameid[1].frame_id == 0)) {
		mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0);
		LOG_PR_INFO("[hw%d][slot%d][S%d]Frame start check buf0 = %d, buf1 = %d(drop), frameid0 = %d, frameid1 = %d", acamera_isp_ctx_ptr->hw_id,
			acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
	}

}

void acamera_set_frame_id(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	module_mcfe_bufset_t *bufset;

	if (HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "acamera_isp_ctx_ptr = %pK", acamera_isp_ctx_ptr);

		return;
	}

	if (acamera_isp_ctx_ptr->slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		LOG(LOG_ERR, "[hw%d][slot%d]slot_id is not match, its must be [0, 3]",
		    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
		return;
	}

	p_isp_ctx = isp_drv_get_ctx(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null",
		    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);

		return;
	}

	if (HB_FALSE == p_isp_ctx->slot_init) {
		LOG(LOG_WARNING, "[hw%d][slot%d]p_isp_ctx->slot_init = %d,  is not inited",
		    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->slot_init);

		return;
	}

	if (SCHED_MODE_PASS_THRU == p_isp_ctx->isp_attr.sched_mode) {
		return;
	}

	if (HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		LOG(LOG_ERR, "[hw%d][slot%d]usecase_cfg.bufset_raw = %pK",
		    acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id,
		    acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw);

		return;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (HB_NULL == bufset->buffs.buff[0][0] || HB_NULL == bufset->buffs.buff[1][0]) {
		LOG(LOG_ERR, "[hw%d][slot%d]buff[0][0] = %pK, buff[1][0] = %pK",
		    acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id,
		    bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);

		return;
	}

	buf0_status = buff_status[bufset->buffs.buff[0][0]->index];
	buf1_status = buff_status[bufset->buffs.buff[1][0]->index];

	if (buf0_status == 2)
		memcpy(&acamera_isp_ctx_ptr->frameid[0], &p_isp_ctx->frameid_sets.fs_start_frameid,
		       sizeof(acamera_isp_ctx_ptr->frameid[0]));
	if (buf1_status == 2)
		memcpy(&acamera_isp_ctx_ptr->frameid[1], &p_isp_ctx->frameid_sets.fs_start_frameid,
		       sizeof(acamera_isp_ctx_ptr->frameid[1]));

	if (((buf0_status == 2) && (buf1_status == 2)) || ((buf0_status != 2) && (buf1_status != 2))) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]buf0_status(%d), buf1_status(%d),frame_id = %d dropped ",
		    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id,
		    buf0_status, buf1_status, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);

		acamera_raw_buf_check_while_frame_start(p_isp_ctx, acamera_isp_ctx_ptr, buff_status);
		if (ISP_WORK_MODE_TPG != p_isp_ctx->isp_attr.work_mode)
			isp_release_frameid_on_isp_mcfe_start(acamera_isp_ctx_ptr->hw_id,
							      acamera_isp_ctx_ptr->slot_id, p_isp_ctx);
		//vio_set_drop_info(p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]buf0_status(%d), buf1_status(%d), buf0_id(%d)-buf1_id(%d) frameid = %d",
		acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
			acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);

	LOG_ISP_TRACE("[hw%d][slot%d][S%d]FS b0s(%d), b1s(%d), b0id(%d)-b1id(%d) fid = %d",
		acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
			acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
}

int32_t acamera_raw_buf_crc_check(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	module_mcfe_bufset_t *bufset;
	uint32_t buf0_crc = 0, buf1_crc = 0;
	//p_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;
	uint8_t axi_frame_status, extra_field_error = 0;
	uint32_t ret = HB_SUCCESS;

#ifdef ISP_STL
	isp_fw_ctx_t *p_fw_ctx = isp_drv_get_fw_ctx();
#endif

	if (HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "acamera_isp_ctx_ptr = %pK", acamera_isp_ctx_ptr);

		return HB_SUCCESS;
	}

	if (acamera_isp_ctx_ptr->slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		return HB_SUCCESS;
	}

	p_isp_ctx = isp_drv_get_ctx(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		return HB_SUCCESS;
	}

	if (HB_FALSE == p_isp_ctx->slot_init || HB_TRUE == acamera_isp_ctx_ptr->pipe_release) {
		return HB_SUCCESS;
	}

	if (SCHED_MODE_PASS_THRU == p_isp_ctx->isp_attr.sched_mode) {
		return HB_SUCCESS;
	}

	if (HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		return HB_SUCCESS;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (HB_NULL == bufset->buffs.buff[0][0] || HB_NULL == bufset->buffs.buff[1][0]) {
		return HB_SUCCESS;
	}

	buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
	buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);
	buf0_crc = mcfe_hwif_buff_crc_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
	buf1_crc = mcfe_hwif_buff_crc_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);

	if (SCHED_MODE_MANUAL == p_isp_ctx->isp_attr.sched_mode) {
		if ((((buf0_crc & 0xffff) == 0xdead) && (buf0_status == 1)) || (((buf1_crc & 0xffff) == 0xdead) && (buf1_status == 1))) {
			axi_frame_status = isp_drv_get_axi_frame_drop_status(acamera_isp_ctx_ptr->hw_id,
									     acamera_isp_ctx_ptr->slot_id);
			extra_field_error = isp_drv_get_sensor_error_extra_field_status(acamera_isp_ctx_ptr->hw_id,
											acamera_isp_ctx_ptr->slot_id);
			if ((HB_TRUE == axi_frame_status) || (HB_TRUE == extra_field_error)) {
				if (((buf0_crc & 0xffff) == 0xdead) && (buf0_status == 1)) {
					mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0);

					acamera_isp_ctx_ptr->drop_output_buf = HB_TRUE;
					(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
					p_isp_ctx->crc_dead_count++;
					vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
					LOG_PR_INFO("[hw%d][slot%d][S%d]drop (%d) raw, axi_frame_status = %d, extra_field_status = %d", acamera_isp_ctx_ptr->hw_id,
						acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id, axi_frame_status, extra_field_error);
				}

				if (((buf1_crc & 0xffff) == 0xdead) && (buf1_status == 1)) {
					mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0);
					vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);

					acamera_isp_ctx_ptr->drop_output_buf = HB_TRUE;
					p_isp_ctx->crc_dead_count++;
					LOG_PR_INFO("[hw%d][slot%d][S%d]drop (%d) raw, axi_frame_status = %d, extra_field_status = %d", acamera_isp_ctx_ptr->hw_id,
						acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id, axi_frame_status, extra_field_error);
				}

				p_isp_ctx->mcfe_fusa_occured = HB_FALSE;
				ret = HB_FAILURE;
			}
		} else {

			#ifdef ISP_STL
			if ((p_isp_ctx->mcfe_fusa_occured == HB_FALSE) && (p_fw_ctx->hw_ctx[acamera_isp_ctx_ptr->hw_id].isp_stl_repeat_frame_en == HB_TRUE))
				if (isp_drv_check_rsf_error_status(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id) || isp_drv_check_rsf_warning_status(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id))
					p_isp_ctx->mcfe_fusa_occured = HB_TRUE;
			#endif

			if (p_isp_ctx->mcfe_fusa_occured == HB_TRUE) {
				if ((buf0_status == ISP_BUFFER_STATUS_FILLED) && (buf1_status == ISP_BUFFER_STATUS_FILLED)) {
					if (acamera_isp_ctx_ptr->frameid[0].frame_id < acamera_isp_ctx_ptr->frameid[1].frame_id) {
						mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0);
						vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);

						(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[1], 0, sizeof(acamera_isp_ctx_ptr->frameid[1]));

						LOG_PR_INFO("[hw%d][slot%d][S%d]fusa_drop_count = %d, frame_id(%d) dropped", acamera_isp_ctx_ptr->hw_id,
							acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->fusa_drop_count, acamera_isp_ctx_ptr->frameid[1].frame_id);
					} else {
						mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0);
						vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);

						(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
						LOG_PR_INFO("[hw%d][slot%d][S%d]fusa_drop_count = %d, frame_id(%d) dropped", acamera_isp_ctx_ptr->hw_id,
							acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->fusa_drop_count, acamera_isp_ctx_ptr->frameid[0].frame_id);
					}
				} else {
					if (buf0_status == ISP_BUFFER_STATUS_FILLED) {
						mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0);
						vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);

						(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
						LOG_PR_INFO("[hw%d][slot%d][S%d]fusa_drop_count = %d, frame_id(%d) dropped", acamera_isp_ctx_ptr->hw_id,
							 acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->fusa_drop_count, acamera_isp_ctx_ptr->frameid[0].frame_id);
					}
					if (buf1_status == ISP_BUFFER_STATUS_FILLED) {
						mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0);
						(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[1], 0, sizeof(acamera_isp_ctx_ptr->frameid[1]));
						vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);

						LOG_PR_INFO("[hw%d][slot%d][S%d]fusa_drop_count = %d, frame_id(%d) dropped", acamera_isp_ctx_ptr->hw_id,
							 acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->fusa_drop_count, acamera_isp_ctx_ptr->frameid[1].frame_id);
					}
				}

				p_isp_ctx->fusa_drop_count++;
				p_isp_ctx->mcfe_fusa_occured = HB_FALSE;
				LOG_PR_INFO("[hw%d][slot%d][S%d]buf0_status(%d), buf1_status(%d), buf0_id(%d)-buf1_id(%d) ,buf0_crc(%#x), buf_crc1(%#x)",
					 acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
						acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, buf0_crc, buf1_crc);
				ret = HB_FAILURE;
			}
		}

		buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
		buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);

		if ((buf0_status == ISP_BUFFER_STATUS_FILLED) && (0u == acamera_isp_ctx_ptr->frameid[0].frame_id)) {
			mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0 );
			vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
			LOG_PR_INFO("[hw%d][slot%d][S%d] buf0 frame(%d) abnoram dropped", acamera_isp_ctx_ptr->hw_id,
				acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
			ret = HB_FAILURE;
		}

		if ((buf1_status == ISP_BUFFER_STATUS_FILLED) && (0u == acamera_isp_ctx_ptr->frameid[1].frame_id))
		{
			mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0 );
			vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
			LOG_PR_INFO("[hw%d][slot%d][S%d] buf1 frame(%d) abnoram dropped", acamera_isp_ctx_ptr->hw_id,
				acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id); /*PRQA S ALL*/
			ret = HB_FAILURE;
		}

		buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
		buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);

		if ((buf0_status == ISP_BUFFER_STATUS_FILLED) && (buf1_status == ISP_BUFFER_STATUS_FILLED))
		{
			uint32_t frame_id;
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d] force drop backlog frame frame0(%d) frame1(%d)",
				acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id,
					acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
			if (acamera_isp_ctx_ptr->frameid[0].frame_id < acamera_isp_ctx_ptr->frameid[1].frame_id) {
				frame_id = acamera_isp_ctx_ptr->frameid[0].frame_id;
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0 );
				vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[1], 0, sizeof(acamera_isp_ctx_ptr->frameid[1]));
			} else {
				frame_id = acamera_isp_ctx_ptr->frameid[1].frame_id;
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0 );
				vio_set_drop_info(p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
			}
			p_isp_ctx->loss_interrupt++;
			ret = HB_FAILURE;

			if(p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id == frame_id - 1u) {
				if (HB_FALSE == p_isp_ctx->is_remote) {
					ret = isp_get_frame_id_on_mcfe_end(p_isp_ctx, acamera_isp_ctx_ptr, &p_isp_ctx->frameid_sets.fe_end_frameid, buff_status);
					if (HB_SUCCESS != ret) {
						LOG_PR_INFO("[hw%d][slot%d]isp_get_frame_id_on_mcfe_end ret = %d", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, ret);
					}
					isp_local_sensor_qbuf(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
				}
				LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]trigger qbuf", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id);
			} else if(p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id == frame_id) {
				LOG_PR_INFO("[hw%d][slot%d][S%d]no need to trigger qbuf, last qbuf frameid=%d", acamera_isp_ctx_ptr->hw_id,
						acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id,p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id);
			} else {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]unexpect situation, %d %d",acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id,
						p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id, frame_id);
			}
		}
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]buf0_status(%d), buf1_status(%d), buf0_id(%d)-buf1_id(%d) ,buf0_crc(%#x), buf_crc1(%#x)",
		acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
			acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, buf0_crc, buf1_crc);

	LOG_ISP_TRACE("[hw%d][slot%d][S%d]FE b0s(%d), b1s(%d), b0id(%d)-b1id(%d) ,b0crc(%#x), b1crc(%#x)",
		acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
			acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, buf0_crc, buf1_crc);

	return ret;
}

int32_t acamera_raw_buf_vio_drop_check(isp_ctx_t *p_isp_ctx, acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	module_mcfe_bufset_t *bufset;
	uint32_t ret = HB_SUCCESS;
	uint32_t hw_id, slot_id;

	hw_id = acamera_isp_ctx_ptr->hw_id;
	slot_id = acamera_isp_ctx_ptr->slot_id;

	if ((module_mcfe_bufset_t *)HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		return HB_FAILURE;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) ||
	    ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0])) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]buff[0][0] = %pK, buff[1][0] = %pK", hw_id, slot_id,
		    p_isp_ctx->flow_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
		return HB_FAILURE;
	}
	buf0_status = mcfe_hwif_buff_status_get(hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
	buf1_status = mcfe_hwif_buff_status_get(hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);

	if((buf0_status == ISP_BUFFER_STATUS_FILLED) && (buf1_status == ISP_BUFFER_STATUS_FILLED))
	{
		if (acamera_isp_ctx_ptr->frameid[0].frame_id < acamera_isp_ctx_ptr->frameid[1].frame_id) {
			ret = vio_check_drop_info(p_isp_ctx->flow_id , acamera_isp_ctx_ptr->frameid[0].frame_id);
			if (1 == ret) {
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0 );
				LOG_PR_INFO("[hw%d][slot%d][S%d] buf0 frame(%d) need dropped by drop info", acamera_isp_ctx_ptr->hw_id,
					acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
				ret = HB_FAILURE;
			}
		} else {
			ret = vio_check_drop_info(p_isp_ctx->flow_id , acamera_isp_ctx_ptr->frameid[1].frame_id);
			if (1 == ret) {
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0 );
				LOG_PR_INFO("[hw%d][slot%d][S%d] buf1 frame(%d) need dropped by drop info", acamera_isp_ctx_ptr->hw_id,
					acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[1], 0, sizeof(acamera_isp_ctx_ptr->frameid[1]));
				ret = HB_FAILURE;
			}
		}
	} else {
		if (buf0_status == ISP_BUFFER_STATUS_FILLED){
			ret = vio_check_drop_info(p_isp_ctx->flow_id , acamera_isp_ctx_ptr->frameid[0].frame_id);
			if (1 == ret) {
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index, 0 );
				LOG_PR_INFO("[hw%d][slot%d][S%d] buf0 frame(%d) need dropped by drop info", acamera_isp_ctx_ptr->hw_id,
					acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[0].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[0], 0, sizeof(acamera_isp_ctx_ptr->frameid[0]));
				ret = HB_FAILURE;
			}
		}
		if (buf1_status == ISP_BUFFER_STATUS_FILLED)
		{
			ret = vio_check_drop_info(p_isp_ctx->flow_id , acamera_isp_ctx_ptr->frameid[1].frame_id);
			if (1 == ret) {
				mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index, 0 );
				LOG_PR_INFO("[hw%d][slot%d][S%d] buf1 frame(%d) need dropped by drop info", acamera_isp_ctx_ptr->hw_id,
					acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, acamera_isp_ctx_ptr->frameid[1].frame_id);
				(HB_VOID)system_memset((HB_VOID*)&acamera_isp_ctx_ptr->frameid[1], 0, sizeof(acamera_isp_ctx_ptr->frameid[1]));
				ret = HB_FAILURE;
			}
		}
	}

	return ret;

}

static void isp_frame_check_drop(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);
		return;
	}

	if ((p_isp_ctx->is_remote) && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)){
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
		if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
				LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, slot_id);
				return;
		}

		if ((p_isp_ctx->not_self_feedback == HB_TRUE)
				&& (p_isp_ctx->cimdma_crc_value != acamera_isp_pipeline_crc_check_channel_switch_crc_out_1_read(acamera_isp_ctx_ptr->settings.isp_base)))
		{
			LOG(LOG_ERR, "[hw%d][slot%d][S%d] enable crc drop =%d, cimdma crc value (%#x) is mismatch with isp crc value(%#x)",
				hw_id, slot_id, p_isp_ctx->flow_id, p_isp_ctx->cimdma_crc_drop, p_isp_ctx->cimdma_crc_value,
				acamera_isp_pipeline_crc_check_channel_switch_crc_out_1_read(acamera_isp_ctx_ptr->settings.isp_base));
			vio_set_drop_info(p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
		} else {
			if (HB_TRUE == p_isp_ctx->cimdma_crc_drop) {
				LOG_PR_INFO("[hw%d][slot%d][S%d] enable crc drop =%d, cimdma crc value (%#x) is and isp crc value(%#x)",
					hw_id, slot_id, p_isp_ctx->flow_id, p_isp_ctx->cimdma_crc_drop, p_isp_ctx->cimdma_crc_value,
					acamera_isp_pipeline_crc_check_channel_switch_crc_out_1_read(acamera_isp_ctx_ptr->settings.isp_base));
				vio_set_drop_info(p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
				p_isp_ctx->cimdma_crc_drop = HB_FALSE;
			}
		}
	}
}

void acamera_isp_ctx_process_interrupt(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint8_t event, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint8_t is_event_stats = 0;
	uint8_t are_stats_processed = 0;
	uint8_t is_fw_freeze = get_context_param(acamera_isp_ctx_ptr, SYSTEM_FREEZE_FIRMWARE_PARAM);
	sensor_private_t *priv = acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	sensor_param_t *cfg = &priv->param;
	isp_ctx_t *p_isp_ctx = HB_NULL;

	uint32_t isp_pipe, ctx_id;
	uint32_t ret;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(acamera_isp_ctx_ptr->hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", acamera_isp_ctx_ptr->hw_id, p_hw_ctx);
		return;
	}

	p_isp_ctx = isp_drv_get_ctx(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id);
		return;
	}

	if (cfg == (sensor_param_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]cfg is null", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id);
		return;
	}
	if (0 != osal_sema_down_timeout(&p_isp_ctx->close_sem, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d][slot%d]get close_sem is timeout", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
		return;
	}

	if (((HB_TRUE == acamera_isp_ctx_ptr->pipe_release) || (HB_FALSE == p_isp_ctx->isp_mcfe_start))) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]pipe_release=%d, mcfe_stat=%d", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id,
			p_isp_ctx->flow_id, acamera_isp_ctx_ptr->pipe_release, p_isp_ctx->isp_mcfe_start);
		osal_sema_up(&p_isp_ctx->close_sem);
		return;
	}

	if (event == ACAMERA_IRQ_FE_FRAME_START) {
		// Front End Frame Start
		acamera_isp_ctx_ptr->fe_frame_counter++;
		//vio_set_stat_info(cfg->flow_id, ISP_MODULE, STAT_FS, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
		//isp_update_frameid_via_frame_start(acamera_isp_ctx_ptr->hw_id, p_isp_ctx, acamera_isp_ctx_ptr, buff_status);
		if (ISP_WORK_MODE_TPG == p_isp_ctx->isp_attr.work_mode) {
			uint32_t buf0_status, buf1_status;
			module_mcfe_bufset_t *bufset;
			bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
			if (((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) ||
				((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0])) {
				LOG(LOG_ERR, "[hw%d][slot%d]bufset is null", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
			}
			buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
			buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);
			if(buf0_status == ISP_BUFFER_STATUS_WRITING) {
				acamera_isp_ctx_ptr->frameid[0].frame_id = acamera_isp_ctx_ptr->fe_frame_counter;
			} else if(buf1_status == ISP_BUFFER_STATUS_WRITING) {
				acamera_isp_ctx_ptr->frameid[1].frame_id = acamera_isp_ctx_ptr->fe_frame_counter;
			} else {
				LOG(LOG_WARNING, "[hw%d][slot%d]no writing raw_buffer in FE_START, buf0=%d, buf1=%d",
						acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id,
						buf0_status, buf1_status);
			}
		}

		if (SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode) {
			module_mcfe_usecase_check_out_buffer(&(acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg));
		}
	}

	if (event == ACAMERA_IRQ_BE_FRAME_START) {
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]BE_START, frame_id = %d", acamera_isp_ctx_ptr->hw_id,
			acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
		// Back End Frame Start
		acamera_isp_ctx_ptr->be_frame_counter++;
		if (acamera_isp_ctx_ptr->be_frame_counter != acamera_isp_ctx_ptr->fe_frame_counter) {
			if (acamera_isp_ctx_ptr->fe_frame_counter < 20)
				acamera_isp_ctx_ptr->be_frame_counter = acamera_isp_ctx_ptr->fe_frame_counter;
		}

		if (ISP_WORK_MODE_TPG != p_isp_ctx->isp_attr.work_mode) {
			isp_get_frameid_on_mcbe_start(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx,
							  &p_isp_ctx->frameid_sets.be_start_list_frameid);
		}
		isp_fs_get_frame_id(acamera_isp_ctx_ptr, &p_isp_ctx->frameid_sets.be_start_frameid, buff_status);

		acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_FALSE;
		isp_pipe = acamera_isp_ctx_ptr->hw_id * ((uint32_t)(ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + acamera_isp_ctx_ptr->slot_id;
		ret = isp_get_ctx_id(isp_pipe, &ctx_id);
		if (ret == HB_SUCCESS ) {
			vnode = &p_hw_ctx->vnode[ctx_id];
			vdev = vnode->ich_subdev[0];
			vio_fps_calculate(&vdev->fdebug, &p_isp_ctx->frameid_sets.be_start_frameid);

			if (SCHED_MODE_TDMF == p_hw_ctx->sched_mode) {
				memcpy(&vnode->frameid, &p_isp_ctx->frameid_sets.be_start_frameid, sizeof(struct frame_id_desc));
			}
		} else {
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d]get ctx failed", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id);
		}

		if (SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode) {
			module_mcfe_usecase_check_out_buffer(&(acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg));
		}

		if (HB_TRUE == p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en) {
			isp_dump_context(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, ACAMERA_IRQ_BE_FRAME_START);
		}
	}

	if (event == ACAMERA_IRQ_AE_STATS) {
		// Front End AE Stats
		acamera_isp_ctx_ptr->ae_stats_counter++;
		if (acamera_isp_ctx_ptr->ae_stats_counter != acamera_isp_ctx_ptr->fe_frame_counter) {
			if (acamera_isp_ctx_ptr->fe_frame_counter < 20)
				acamera_isp_ctx_ptr->ae_stats_counter = acamera_isp_ctx_ptr->fe_frame_counter;
		}

		is_event_stats = 1;

		// Division by 0 is checked
		are_stats_processed = STATS_PROCESSING_RATIO > 0 && (acamera_isp_ctx_ptr->ae_stats_counter % STATS_PROCESSING_RATIO) == 0;
	}

	if (event == ACAMERA_IRQ_AWB_STATS) {
		// Back End AWB Stats
		acamera_isp_ctx_ptr->awb_stats_counter++;
		if (acamera_isp_ctx_ptr->awb_stats_counter != acamera_isp_ctx_ptr->be_frame_counter) {
			if (acamera_isp_ctx_ptr->be_frame_counter < 20)
				acamera_isp_ctx_ptr->awb_stats_counter = acamera_isp_ctx_ptr->be_frame_counter;
		}

		is_event_stats = 1;
		// Division by 0 is checked
		are_stats_processed = STATS_PROCESSING_RATIO > 0 && (acamera_isp_ctx_ptr->awb_stats_counter % STATS_PROCESSING_RATIO) == 0;
	}

	if (event == ACAMERA_IRQ_ANTIFOG_STATS) {
		acamera_isp_ctx_ptr->antifog_hist_counter++;
		is_event_stats = 1;
		// Division by 0 is checked
		are_stats_processed = STATS_PROCESSING_RATIO > 0 && (acamera_isp_ctx_ptr->antifog_hist_counter % STATS_PROCESSING_RATIO) == 0;
	}

	if (event == ACAMERA_IRQ_FE_FRAME_END) {

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]FE_END, frame_id = %d", acamera_isp_ctx_ptr->hw_id,
			acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);

		if (p_isp_ctx->isp_attr.work_mode == ISP_WORK_MODE_TPG) {
			(void)isp_drv_tpg_trigger(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
		}

		ret = acamera_raw_buf_crc_check(acamera_isp_ctx_ptr, buff_status);
		if (HB_SUCCESS != ret) {
			osal_sema_up(&p_isp_ctx->close_sem);
			return;
		}

		ret = acamera_raw_buf_vio_drop_check(p_isp_ctx, acamera_isp_ctx_ptr, buff_status);
		if (HB_SUCCESS != ret) {
			osal_sema_up(&p_isp_ctx->close_sem);
			return;
		}

		(HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->frameid_sets.fe_end_frameid,
						(HB_VOID *)&p_isp_ctx->frameid_sets.fs_start_frameid, sizeof(struct frame_id_desc));

		if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
			if (HB_FALSE == p_isp_ctx->is_remote) {
				ret = isp_get_frame_id_on_mcfe_end(p_isp_ctx, acamera_isp_ctx_ptr, &p_isp_ctx->frameid_sets.fe_end_frameid, buff_status);
				if (HB_SUCCESS != ret) {
					LOG_PR_INFO("[hw%d][slot%d]isp_get_frame_id_on_mcfe_end ret = %d", acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, ret);
					osal_sema_up(&p_isp_ctx->close_sem);
					return;
				}
				isp_local_sensor_qbuf(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
			}
		}

		// Front End Frame End
		acamera_isp_ctx_ptr->dfe_frame_counter++;
		if (acamera_isp_ctx_ptr->fe_frame_counter != acamera_isp_ctx_ptr->dfe_frame_counter) {
			if (acamera_isp_ctx_ptr->fe_frame_counter < 20)
				acamera_isp_ctx_ptr->dfe_frame_counter = acamera_isp_ctx_ptr->fe_frame_counter;
		}

	}

	if (event == ACAMERA_IRQ_BE_FRAME_END) {
		// Back End Frame End
		acamera_isp_ctx_ptr->frame_end_counter++;
		p_hw_ctx->frame_monitor.slot_mcbe_counter[acamera_isp_ctx_ptr->slot_id]++;

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]BE_END, index=%lld, frame_id = %d", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, p_hw_ctx->frame_monitor.slot_mcbe_counter[acamera_isp_ctx_ptr->slot_id],
		    p_isp_ctx->frameid_sets.be_start_frameid.frame_id);

		if (p_isp_ctx->isp_attr.work_mode == ISP_WORK_MODE_TPG) {
			(void)isp_drv_tpg_trigger(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
		}
		isp_update_frameid_via_be_end(cfg->flow_id, acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx);
		isp_pipe = acamera_isp_ctx_ptr->hw_id * ((uint32_t)(ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + acamera_isp_ctx_ptr->slot_id;
		ret = isp_get_ctx_id(isp_pipe, &ctx_id);
		if (ret == HB_SUCCESS ) {
			vnode = &p_hw_ctx->vnode[ctx_id];
			vdev = vnode->och_subdev[0];
			vio_fps_calculate(&vdev->fdebug, &p_isp_ctx->frameid_sets.be_start_frameid);
		}

		if (1u == p_hw_ctx->frame_monitor.slot_mcbe_counter[acamera_isp_ctx_ptr->slot_id]) {
			(HB_VOID) isp_drv_set_fault_enable(p_hw_ctx->hw_id);
		}

#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
		// TODO: to move this to somewhere-else.
		if (acamera_isp_ctx_ptr->be_frame_counter == 2) {
			acamera_faults_cfg_faults_cfg_status_ic_sconfig_vclk_top_fault_s_address_range_write(phy_addr_isp(acamera_isp_ctx_ptr->hw_id), 1);
			acamera_faults_cfg_faults_cfg_status_ic_sconfig_pclk2_top_apb_fault_s_address_range_write(phy_addr_isp(acamera_isp_ctx_ptr->hw_id), 1);
			acamera_faults_cfg_faults_cfg_status_ic_sconfig_frontend_top_fault_s_address_range_write(phy_addr_isp(acamera_isp_ctx_ptr->hw_id), 1);
		}
#endif
		if (acamera_isp_ctx_ptr->frame_end_counter != acamera_isp_ctx_ptr->be_frame_counter) {
			if (acamera_isp_ctx_ptr->be_frame_counter < 20)
				acamera_isp_ctx_ptr->frame_end_counter = acamera_isp_ctx_ptr->be_frame_counter;
		}

		isp_frame_check_drop(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);

		#ifdef ISP_STL
		ret = isp_drv_get_scoreboard_crc_mismatch_status(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
		if (HB_SUCCESS != ret) {
			vio_set_drop_info(p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
		}

		if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
			if (p_hw_ctx->aid_mec.ref_slot_id == acamera_isp_ctx_ptr->slot_id
			    && SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status) {
				aid_tlb_prepare_safety_slots_handshake(p_hw_ctx->hw_id);
				isp_frame_done(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, 1);
			} else {
				isp_frame_done(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, 0);
			}
			if (is_fw_freeze == 0) {
				acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr);
			}
		} else if(SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode){
			if (HB_TRUE == p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en
				&& SAFETY_STATUS_START != p_hw_ctx->runtime_bist_status) {
				isp_dump_context(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, ACAMERA_IRQ_BE_FRAME_END);
			}

			// isp_frame_done(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, 0);
			acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			if (is_fw_freeze == 0) {
				acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr);
			}
#endif
		} else {
			isp_frame_done(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, 0);
			if (is_fw_freeze == 0) {
				acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr);
			}
		}
		#else
		if (HB_TRUE == p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en && p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) {
			isp_dump_context(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, ACAMERA_IRQ_BE_FRAME_END);
		}
		if (SCHED_MODE_PASS_THRU != p_hw_ctx->sched_mode) {
			isp_frame_done(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, 0);
		} else {
			acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
		}
		if (is_fw_freeze == 0) {
			acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr);
		}
		#endif
#if ACAMERA_ISP_PROFILING
		acamera_profiler_new_frame();
#endif

	}

	if (acamera_isp_ctx_ptr->pipe_release == 0) {
		// Process FSM interrupts.
		// Stats IRQ have special logic.
		if (is_event_stats) {
			// Block statistics irq when firmware is frozen/on stat skip to block 3a to run.
			// Logic for auto-skipping: only process every STATS_PROCESSING_RATIO-th frame.
			// 1 => all processed ... 4 => processed pattern = 10001000... and so on.
			// (see above where are_stats_processed is assigned to).
			if (!is_fw_freeze && are_stats_processed) {
				acamera_fsmgr_process_interrupt(&acamera_isp_ctx_ptr->fsmgr, (uint8_t)event);
			}
		} else {
			acamera_fsmgr_process_interrupt(&acamera_isp_ctx_ptr->fsmgr, (uint8_t)event);
		}
	}
	osal_sema_up(&p_isp_ctx->close_sem);
}

int32_t acamera_isp_ctx_process_event(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	int i;

#if ACAMERA_ISP_PROFILING
	if ((acamera_isp_ctx_ptr->fe_frame_counter >= acamera_isp_ctx_ptr->start_profiling) && (!acamera_isp_ctx_ptr->binit_profiler)) {
		acamera_profiler_init();
		acamera_isp_ctx_ptr->binit_profiler = 1;
	}
#endif

	// Process events and handle context state param.
	for (i = 0; i < ISP_PROCESS_NUM_EVENTS_QUANT; i++) {
		const int event_id = acamera_fsmgr_process_event(&(acamera_isp_ctx_ptr->fsmgr));
		if (event_id < 0) {
			break;
		}

		// States CTX_STATE_UNKOWN and CTX_STATE_INIT are set in acamera_isp_ctx_init()
		switch (event_id) {
		case event_id_fsm_config:
			override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_CONFIG);
			break;
		case event_id_fsm_start:
			override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_START);
			break;
		case event_id_fsm_stop:
			override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_STOP);
			break;
		case event_id_fsm_deinit:
			override_context_param(acamera_isp_ctx_ptr, CONTEXT_STATE_PARAM, CTX_STATE_DEINIT);
			break;
		default:
			break;
		}
	}

#if ACAMERA_ISP_PROFILING
	if ((acamera_isp_ctx_ptr->fe_frame_counter >= acamera_isp_ctx_ptr->stop_profiling) && (!acamera_isp_ctx_ptr->breport_profiler)) {
		acamera_profiler_report();
		acamera_isp_ctx_ptr->breport_profiler = 1;
	}
#endif

	// Returns 0 if queue is empty.
	// return acamera_event_queue_is_empty( &(( &acamera_isp_ctx_ptr->fsmgr )->event_queue) );
	return !acamera_event_queue_is_empty(&(acamera_isp_ctx_ptr->fsmgr.event_queue));
}

////////////////////////////////////////////////////
// FSM helper functions

/**
 * @brief      Loads custom settings if they exist in calibrations for this context.
 *
 * @param[in]  acamera_isp_ctx_ptr  The ictx
 */
void acamera_isp_ctx_load_custom_settings(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr)
{
	assert(acamera_isp_ctx_ptr);
	if (calib_mgr_lut_exists(acamera_isp_ctx_ptr->calib_mgr_data, CALIBRATION_CUSTOM_SETTINGS)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Loading custom settings CTX", acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id);

		const uint32_t *lut = calib_mgr_u32_lut_get(acamera_isp_ctx_ptr->calib_mgr_data,
							    CALIBRATION_CUSTOM_SETTINGS);
		for (;;) {
			const uint32_t offset = *lut++;
			const uint32_t value = *lut++;
			const uint32_t mask = *lut++;
			const uint32_t length = *lut++;
			// const uint32_t address = phy_addr_isp(acamera_isp_ctx_ptr->hw_id) + offset;
			const uint32_t address = offset + acamera_isp_ctx_ptr->settings.isp_base;

			/* It may be possible to have a register at offset 0x0000_0000,
			* but a mask of 0x0000_0000 does not do anything so a zero offset
			* with a non zero write is a legitimate operation where as a zero
			* offset with a zero mask is a terminating sequence. */
			if (!(offset | mask))
				break;

			switch (length) {
			case sizeof(uint8_t):
				system_isp_write_8(address,
						   (system_isp_read_8(address) & ~mask) |
							   (value & mask));
				break;
			case sizeof(uint16_t):
				system_isp_write_16(address,
						    (system_isp_read_16(address) & ~mask) |
							    (value & mask));
				break;
			case sizeof(uint32_t):
			/* By default assume 32bit register. */
			default:
				system_isp_write_32(address,
						    (system_isp_read_32(address) & ~mask) |
							    (value & mask));
				break;
			}
		}
	}
}

int32_t acamera_isp_ctx_load_calibrations(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t slot_id, uint32_t wdr_mode)
{
	int32_t result = 0;

	if (acamera_isp_ctx_ptr->calib_mgr_data != NULL) {
		if ((result = acamera_calib_mgr_update(slot_id, acamera_isp_ctx_ptr->calib_mgr_data, wdr_mode)) != 0) {
			LOG(LOG_CRIT, "[hw%d][slot%d]Failed to update calibration set. Fatal error.",
			    acamera_isp_ctx_ptr->hw_id,
			    acamera_isp_ctx_ptr->slot_id);
		}
	} else {
		LOG(LOG_CRIT, "[hw%d][slot%d]Calibration entry is not initialized. Failed to get calibrations.",
		    acamera_isp_ctx_ptr->hw_id,
		    acamera_isp_ctx_ptr->slot_id);
		result = -1;
	}

	return result;
}

#if DEBUG_FRAME_COUNT
static void count_algo_done(acamera_fsmgr_t *p_fsmgr)
{
	static size_t last_stamps[FIRMWARE_SENSOR_NUMBER] = { 0 };
	static size_t counters[FIRMWARE_SENSOR_NUMBER] = { 0 };
	const size_t fps = 30;
	const uint32_t slot_id = ACAMERA_FSMGR2ICTX_PTR(p_fsmgr)->slot_id;

	if (slot_id >= FIRMWARE_SENSOR_NUMBER)
		return;

	if ((++counters[slot_id] % fps) == 0) {
		const size_t this_stamp = system_timer_timestamp();
		const size_t elapsed_stamp = this_stamp - last_stamps[slot_id];
		const size_t elapsed_ms = (elapsed_stamp * 1000) / system_timer_frequency();
		const size_t current_fps = (fps * system_timer_frequency()) / elapsed_stamp;
		const size_t average_frame_time = elapsed_ms / fps;

		last_stamps[slot_id] = this_stamp;

		LOG(LOG_NOTICE, "Algo done, slot_id %d, count %zu, ftime %zums, fps: %zu.",
		    slot_id,
		    counters[slot_id],
		    average_frame_time,
		    current_fps);
	}
}
#endif

/* Note: acamera_fsmgr_raise_event() is defined in acamera_fsmgr.h (generated one).
         This creates dependancy between isp_ctx and fsm-mgr.
         We are keeping this unavoidable evil to make raise_context_event static. */
void acamera_fsmgr_raise_event(acamera_fsmgr_t *p_fsmgr, event_id_t event_id)
{
#if DEBUG_FRAME_COUNT
	if (event_id == event_id_algo_ae_done) {
		count_algo_done(p_fsmgr);
	}
#endif

	raise_context_event(p_fsmgr->acamera_isp_ctx_ptr, event_id, 0);
}

////////////////////////////////////////////////////
// Context param handlers

// Functions to handle register access requests by context param handler.
static uint8_t handle_register_get_value(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t *value);
static uint8_t handle_register_set_value(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t value);

// Get parameter value by its id.
// sub_index may be used as a sub index for a custom param handler function.
static uint8_t get_context_param_ret(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t sub_index, uint32_t param_id, uint32_t *value)
{
	context_params *params = &(acamera_isp_ctx_ptr->params);
	uint32_t flags;
	uint8_t ret = SUCCESS;

	// Class check
	if (param_id & CONTEXT_PARAM_CLASS_MASK) {
		param_id ^= CONTEXT_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > CONTEXT_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	flags = params->params[param_id].flags;

	// Permission check
	if ((flags & PARAM_FLAG_READ) == 0) {
		return NOT_PERMITTED;
	}

	if (flags) {
		if (flags & PARAM_FLAG_REGISTER_REQUEST) {
			ret = handle_register_get_value(acamera_isp_ctx_ptr, &params->params[param_id].value);
		}

		if ((flags & PARAM_FLAG_HANDLER_FUNCTION) && (params->params[param_id].param_handler != NULL)) {
			ret = params->params[param_id].param_handler(acamera_isp_ctx_ptr, sub_index, COMMAND_GET, &params->params[param_id].value);
		}
	}

	*value = params->params[param_id].value;

	return ret;
}

// Set parameter value by its id.
static uint8_t set_context_param_ret(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id, uint32_t value)
{
	context_params *params = &(acamera_isp_ctx_ptr->params);
	uint32_t flags, new_value;
	uint8_t ret = SUCCESS;
	struct {
		uint8_t fsm_start : 1;
		uint8_t fsm_stop : 1;
		uint8_t fsm_config : 1;
	} trigger_events = { 0 };

	// Class check
	if (param_id & CONTEXT_PARAM_CLASS_MASK) {
		param_id ^= CONTEXT_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > CONTEXT_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	// Permission check
	if ((params->params[param_id].flags & PARAM_FLAG_WRITE) == 0) {
		return NOT_PERMITTED;
	}

	// If values list is empty do a simple range check.
	if (params->params[param_id].values_list == NULL) {
		if ((value > params->params[param_id].max) || (value < params->params[param_id].min)) {
			LOG(LOG_ERR, "[hw%d][slot%d]param out of range!max = %u,min = %u,value = %u,param_id=%u",
			    acamera_isp_ctx_ptr->hw_id,
			    acamera_isp_ctx_ptr->slot_id,
			    params->params[param_id].max,
			    params->params[param_id].min,
			    value, param_id);
			return NOT_EXISTS;
		}
	} else {
		uint32_t i, list_index = 0;
		// Check if new value is in the list
		for (i = 1; i <= params->params[param_id].values_list[0].value; i++) {
			if (value == params->params[param_id].values_list[i].value) {
				list_index = i;
				break;
			}
		}

		if (!list_index) {
			return NOT_EXISTS;
		} else {
			// Check if value has specific flags.
			flags = params->params[param_id].values_list[list_index].flags;

			if (flags) {
				if (flags & PARAM_FLAG_RECONFIG_ON_LIST_VALUE) {
					trigger_events.fsm_stop = 1;
					trigger_events.fsm_config = 1;
					trigger_events.fsm_start = 1;
				}
			}
		}
	}

	new_value = value;

	// Param flags check
	flags = params->params[param_id].flags;

	if (flags) {
		if (flags & PARAM_FLAG_RECONFIG) {
			trigger_events.fsm_stop = 1;
			trigger_events.fsm_config = 1;
			trigger_events.fsm_start = 1;
			params->params[param_id].value = new_value;
		}

		if (flags & PARAM_FLAG_STOP) {
			trigger_events.fsm_stop = 1;
		}
		if ((flags & PARAM_FLAG_RECONFIG_ON_TRUE_DEFAULT_RESET) && value) {
			trigger_events.fsm_stop = 1;
			trigger_events.fsm_config = 1;
			trigger_events.fsm_start = 1;
			new_value = params->params[param_id].default_value;
		} else if (flags & PARAM_FLAG_REGISTER_REQUEST) {
			ret = handle_register_set_value(acamera_isp_ctx_ptr, value);
		} else if ((flags & PARAM_FLAG_HANDLER_FUNCTION) && (params->params[param_id].param_handler != NULL)) {
			// Update new value with current parameter value so handler function can
			// decide whether to update parameter value or not
			new_value = params->params[param_id].value;
			ret = params->params[param_id].param_handler(acamera_isp_ctx_ptr, value, COMMAND_SET, &new_value);
		}

		if ((flags & PARAM_FLAG_STOP_ON_FALSE) && !value) {
			trigger_events.fsm_stop = 1;
		} else if ((flags & PARAM_FLAG_START_ON_TRUE) && value) {
			trigger_events.fsm_start = 1;
		}

		if ((trigger_events.fsm_stop || trigger_events.fsm_config || trigger_events.fsm_start) &&
		    (get_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM) == CMD_IF_MODE_ACTIVE)) {
			if (trigger_events.fsm_stop) {
				raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_stop, EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
			}

			if (trigger_events.fsm_config) {
				raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_config, EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
			}

			if (trigger_events.fsm_start) {
				raise_context_event(acamera_isp_ctx_ptr, event_id_fsm_start, EVENT_QUEUE_EVENT_FLAG_FILTER | EVENT_QUEUE_EVENT_FLAG_FSM_TYPE);
			}
		}
	}

	if (ret == SUCCESS) {
		params->params[param_id].value = new_value;

		if (OPT_MODE_MANUAL == params->params[SYSTEM_MANUAL_AWB_PARAM ^ CONTEXT_PARAM_CLASS_MASK].value && ((SYSTEM_AWB_CCT_PARAM ^ CONTEXT_PARAM_CLASS_MASK) == param_id)) {
			awb_postprocess(&(acamera_isp_ctx_ptr->fsmgr.AWB_fsm));
			cmos_calculate_gains(&(acamera_isp_ctx_ptr->fsmgr.cmos_fsm));
			cmos_write_isp_settings(&(acamera_isp_ctx_ptr->fsmgr.cmos_fsm));
		}
	}

	return ret;
}

// Override set (no access mode check, no flags check) parameter value by its id.
static uint8_t override_context_param_ret(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id, uint32_t value)
{
	context_params *params = &(acamera_isp_ctx_ptr->params);

	// Class check
	if (param_id & CONTEXT_PARAM_CLASS_MASK) {
		param_id ^= CONTEXT_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > CONTEXT_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	params->params[param_id].value = value;

	return SUCCESS;
}

// Get parameter value by its id (no return code provided).
uint32_t get_context_param(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id)
{
	uint32_t value = 0;

	get_context_param_ret(acamera_isp_ctx_ptr, 0, param_id, &value);

	return value;
}

// Set parameter value by its id (no return code provided).
void set_context_param(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id, uint32_t value)
{
	set_context_param_ret(acamera_isp_ctx_ptr, param_id, value);
}

// Override set (no access mode check, no flags check) parameter value by its id (no return code provided).
void override_context_param(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id, uint32_t value)
{
	override_context_param_ret(acamera_isp_ctx_ptr, param_id, value);
}

uint8_t handle_context_param(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t param_id, uint8_t direction, uint32_t set_value, uint32_t *get_value)
{
	if (direction == COMMAND_SET) {
		return set_context_param_ret(acamera_isp_ctx_ptr, param_id, set_value);

	} else if (direction == COMMAND_GET) {
		return get_context_param_ret(acamera_isp_ctx_ptr, set_value, param_id, get_value);
	}

	return NOT_SUPPORTED;
}

static uint8_t handle_register_get_value(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t *value)
{
	acamera_sbus_t *s_bus = &acamera_isp_ctx_ptr->fsmgr.control_fsm.isp_sbus;
	const uint32_t isp_base = acamera_isp_ctx_ptr->settings.isp_base;

	const uint32_t reg_addr = get_context_param(acamera_isp_ctx_ptr, REGISTERS_ADDRESS_ID_PARAM);
	const uint32_t reg_size = get_context_param(acamera_isp_ctx_ptr, REGISTERS_SIZE_ID_PARAM);
	const uint32_t reg_src = get_context_param(acamera_isp_ctx_ptr, REGISTERS_SOURCE_ID_PARAM);

	switch (reg_src) {
#if defined(ISP_HAS_SENSOR_FSM)
	case SENSOR:
		*value = acamera_isp_ctx_ptr->fsmgr.sensor_fsm.ctrl.read_sensor_register(acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv, reg_addr);
		return SUCCESS;
#endif
	case ISP:
		switch (reg_size) {
		case 8:
			*value = acamera_sbus_read_u8(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base);
			break;
		case 16:
			*value = acamera_sbus_read_u16(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base);
			break;
		case 32:
			*value = acamera_sbus_read_u32(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base);
			break;
		default:
			return NOT_EXISTS;
		}

		return SUCCESS;

	default:
		return NOT_EXISTS;
	}

	return SUCCESS;
}

static uint8_t handle_register_set_value(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, uint32_t value)
{
	acamera_sbus_t *s_bus = &acamera_isp_ctx_ptr->fsmgr.control_fsm.isp_sbus;
	const uint32_t isp_base = acamera_isp_ctx_ptr->settings.isp_base;

	const uint32_t reg_addr = get_context_param(acamera_isp_ctx_ptr, REGISTERS_ADDRESS_ID_PARAM);
	const uint32_t reg_size = get_context_param(acamera_isp_ctx_ptr, REGISTERS_SIZE_ID_PARAM);
	const uint32_t reg_src = get_context_param(acamera_isp_ctx_ptr, REGISTERS_SOURCE_ID_PARAM);

	switch (reg_src) {
#if defined(ISP_HAS_SENSOR_FSM)
	case SENSOR:
		acamera_isp_ctx_ptr->fsmgr.sensor_fsm.ctrl.write_sensor_register(acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv, reg_addr, value);
		return SUCCESS;
#endif
	case ISP:
		switch (reg_size) {
		case 8:
			acamera_sbus_write_u8(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base, (uint8_t)value);
			break;
		case 16:
			acamera_sbus_write_u16(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base, (uint16_t)value);
			break;
		case 32:
			acamera_sbus_write_u32(acamera_isp_ctx_ptr->hw_id, s_bus, reg_addr + isp_base, value);
			break;
		default:
			return NOT_EXISTS;
		}

		return SUCCESS;

	default:
		return NOT_EXISTS;
	}

	return SUCCESS;
}
