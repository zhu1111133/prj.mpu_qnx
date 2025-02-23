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

#include "acamera.h"
#include "system_assert.h"
#include "system_stdlib.h"
#include "acamera_calib_mgr.h"
#include "acamera_command_api.h"
#include "acamera_configuration.h"
#include "acamera_frontend_config.h"
#include "acamera_isp_ctx.h"
#include "acamera_math.h"
#include "revision.h"
#include "isp.h"
#include "isp_drv.h"
#include "interlock.h"
#include "isp_buffer.h"
#include "isp_context.h"

#ifdef ISP_STL
#include "isp_stl_common.h"
#include "aid_mechanism.h"
#include "system_isp_io.h"
#include "aid_safety_slot_config.h"
#endif

#if FW_HAS_CONTROL_CHANNEL
#include "acamera_ctrl_channel.h"
#endif

#if defined(ISP_HAS_MCFE_FSM)
#include "module_mcfe.h"
#endif

#if ACAMERA_ISP_PROFILING
#define CHECK_STACK_SIZE_DWORDS 1024
#define CHECK_STACK_SIZE_START 512
#endif

////////////////////////////////////////////////////
// Static helper functions
void *get_g_isp_ptr(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return NULL;
	}

	return &p_hw_ctx->acamera_isp;
}

// TODO: to make this static.
static void *get_active_ctx_ptr(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return NULL;
	}

	return &(p_hw_ctx->acamera_isp.acamera_isp_ctx[get_isp_param(hw_id, ACTIVE_CONTEXT_PARAM)]);
}

// Helper function to support this module and Command API layer ( only )
void *get_ctx_ptr_by_id(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return NULL;
	}

	if (slot_id >= FIRMWARE_CONTEXT_NUMBER) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Invalid parameter. slot_id is out of range [0;%d]",
		    hw_id, slot_id, ((FIRMWARE_CONTEXT_NUMBER > 0) ? (FIRMWARE_CONTEXT_NUMBER - 1) : 0));

		return NULL;
	}

	return &(p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

acamera_isp_ctx_t *get_ctx_ptr(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);

		return NULL;
	}

	if (slot_id >= FIRMWARE_CONTEXT_NUMBER) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Invalid parameter. slot_id is out of range [0;%d]",
		    hw_id, slot_id, ((FIRMWARE_CONTEXT_NUMBER > 0) ? (FIRMWARE_CONTEXT_NUMBER - 1) : 0));

		return NULL;
	}
	return &(p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

////////////////////////////////////////////////////
// ISP API functions
int32_t acamera_init(uint32_t hw_id, acamera_settings *settings, uint8_t num_of_slots, semaphore_t sem)
{
	int32_t result = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	assert(settings != NULL);

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	LOG(LOG_INFO, "[hw%d]Control SW Init", hw_id);
	LOG(LOG_NOTICE, "DRIVER: " FIRMWARE_VERSION_STR " (%x)", FIRMWARE_REVISION);
	LOG(LOG_NOTICE, "HW GEN: " ISP_RTL_VERSION_STR " (" ISP_RTL_SVN_REVISION_STR ")");

#if ACAMERA_ISP_PROFILING && ACAMERA_ISP_PROFILING_INIT
	acamera_profiler_init();
	acamera_profiler_start(GENERAL_PERF_SECTION);
#endif

#if defined(ISP_HAS_MCFE_FSM)
	module_mcfe_init(hw_id);
#endif

#if (ISP_RTL_VERSION_R == 0)
	acamera_frontend_pipeline_frontend_global_fsm_reset_write(phy_addr_isp(hw_id), 1);
	acamera_frontend_pipeline_frontend_global_fsm_reset_write(phy_addr_isp(hw_id), 0);
#endif

	init_isp_params(&p_hw_ctx->acamera_isp.params);

	set_isp_param(hw_id, ACTIVE_CONTEXT_PARAM, 0);
	override_isp_param(hw_id, CONTEXT_NUMBER_PARAM, num_of_slots);

	uint32_t idx = 0;
	for (idx = 0; idx < get_isp_param(hw_id, CONTEXT_NUMBER_PARAM); idx++) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[idx]);
		system_memset((void *)acamera_isp_ctx_ptr, 0, sizeof(struct _acamera_isp_ctx_t));

		// Each context has unique id.
		acamera_isp_ctx_ptr->slot_id = idx;
		acamera_isp_ctx_ptr->sync_sem = sem;
		acamera_isp_ctx_ptr->hw_id = hw_id;
		if ((acamera_isp_ctx_ptr->calib_mgr_data =
			     acamera_calib_mgr_init(hw_id, idx, settings[idx].get_calibrations)) == NULL) {
			LOG(LOG_CRIT, "[hw%d][slot%d]Failed to initialize calibration.", hw_id, (int)idx);
			result = 1;
			break;
		}

		result = acamera_isp_ctx_init(acamera_isp_ctx_ptr, &settings[idx]);
		if (result != 0) {
			LOG(LOG_CRIT, "[hw%d][slot%d]Failed to initialize the ctx", hw_id, (int)idx);
			break;
		}
	}

	for (idx = FIRMWARE_SENSOR_NUMBER; idx < FIRMWARE_CONTEXT_NUMBER; idx++) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[idx]);
		system_memset((void *)acamera_isp_ctx_ptr, 0, sizeof(struct _acamera_isp_ctx_t));
		acamera_isp_ctx_ptr->slot_id = idx;
		acamera_isp_ctx_ptr->hw_id = hw_id;

		p_isp_ctx = isp_drv_get_ctx(hw_id, idx);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d], p_isp_ctx is null", hw_id, idx);
			return HB_FAILURE;
		}

		osal_mutex_init(&p_isp_ctx->interrupt_ctx_mutex); /* [12, 15] */
		osal_sema_init(&p_isp_ctx->close_sem, 1); /*[12, 15] */
	}

	/*sema init*/
	osal_sema_init(&p_hw_ctx->acamera_isp.histogram_sem, 1);
	osal_sema_init(&p_hw_ctx->acamera_isp.awb_sem, 1);

	if (result == 0) {
		p_hw_ctx->acamera_isp.isp_initialized = 1;
	} else {
		p_hw_ctx->acamera_isp.isp_initialized = 0;
		LOG(LOG_CRIT, "[hw%d]One or more contexts were not initialized properly.", hw_id);
	}
	int32_t ret = isp_all_ctx_init(hw_id);
	if (ret != HB_SUCCESS) {
		p_hw_ctx->acamera_isp.isp_initialized = 0;
		return ret;
	}

#if defined(ISP_HAS_MCFE_FSM)
	module_mcfe_start(hw_id);
#endif

#if ACAMERA_ISP_PROFILING && ACAMERA_ISP_PROFILING_INIT
	acamera_profiler_stop(GENERAL_PERF_SECTION, 1);
	acamera_profiler_report();
#endif

	return result;
}

int32_t acamera_deinit(uint32_t hw_id)
{
	uint32_t idx;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_all_ctx_deinit(hw_id);

#if defined(ISP_HAS_MCFE_FSM)
	module_mcfe_stop(hw_id);
#endif

	for (idx = 0; idx < get_isp_param(hw_id, CONTEXT_NUMBER_PARAM); idx++) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[idx]);
		acamera_isp_ctx_deinit(acamera_isp_ctx_ptr);
		acamera_calib_mgr_deinit(acamera_isp_ctx_ptr->calib_mgr_data);
	}

#if defined(ISP_HAS_MCFE_FSM)
	module_mcfe_deinit(hw_id);
#endif

	return 0;
}

void acamera_config_ctx(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	acamera_isp_ctx_fsm_config(&p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

void acamera_start_ctx(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	acamera_isp_ctx_fsm_start(&p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

void acamera_stop_ctx(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	acamera_isp_ctx_fsm_stop(&p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

void acamera_deinit_ctx(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	acamera_isp_ctx_fsm_deinit(&p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);
}

void acamera_process_interrupt(uint32_t hw_id, uint32_t slot_id, const irq_masks_t mask)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	acamera_irq_t irq;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	// Check if slot_id number within range.
	if (slot_id >= FIRMWARE_CONTEXT_NUMBER) {
		LOG(LOG_WARNING, "[hw%d][slot%d]IRQ slot_id number is out of range, skipping. mask: 0x%x, contexts: %d",
		    hw_id, slot_id, mask.irq, FIRMWARE_CONTEXT_NUMBER);
		return;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id]);

	if (acamera_isp_ctx_ptr && mask.irq) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]: mask: 0x%x", hw_id, slot_id, mask.irq);
		for (irq = 0; irq < ACAMERA_IRQ_COUNT; ++irq) {
			if (BIT(irq) & mask.irq) {
#ifdef ISP_STL
				if (SAFETY_STATUS_START != p_hw_ctx->power_bist_status)
#endif
				{
					if (slot_id < FIRMWARE_SENSOR_NUMBER) {
						acamera_isp_ctx_process_interrupt(acamera_isp_ctx_ptr,
										  irq, mask.buff_status);
					} else {
						if (ACAMERA_IRQ_BE_FRAME_END == irq) {
							LOG(LOG_NOTICE, "[hw%d][slot%d]BE_END safety slot",
							    hw_id, slot_id);

							#ifdef ISP_STL
							isp_ctx_t *p_isp_ctx = HB_NULL;
							p_isp_ctx = isp_drv_get_ctx(hw_id, p_hw_ctx->aid_mec.ref_slot_id);
							if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
								LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx = %pK, is null", hw_id, slot_id, p_isp_ctx);
								return;
							}
							if (0 != osal_sema_down_timeout(&p_isp_ctx->close_sem, SOFT_SEM_TIMER_OUT_MS)) {
								LOG(LOG_ERR, "[hw%d][slot%d]get close_sem is timeout",
										acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
								return;
							}

							acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[p_hw_ctx->aid_mec.ref_slot_id]);
							if (((HB_TRUE == acamera_isp_ctx_ptr->pipe_release) || (HB_FALSE == p_isp_ctx->isp_mcfe_start))) {
								isp_set_hw_free(acamera_isp_ctx_ptr->hw_id, p_hw_ctx->aid_mec.ref_slot_id);
								osal_sema_up(&p_isp_ctx->close_sem);
								return;
							}

							if(p_hw_ctx->sched_mode == SCHED_MODE_MANUAL) {
								isp_set_hw_free(acamera_isp_ctx_ptr->hw_id, p_hw_ctx->aid_mec.ref_slot_id);
							} else if(p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) {
								if (HB_TRUE == p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en
									&& SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status ) {
									isp_dump_context(acamera_isp_ctx_ptr->hw_id, p_hw_ctx->aid_mec.ref_slot_id, ACAMERA_IRQ_BE_FRAME_END);
								}
								uint32_t is_fw_freeze= get_context_param(acamera_isp_ctx_ptr, SYSTEM_FREEZE_FIRMWARE_PARAM);
								if (is_fw_freeze == 0u) {
									acamera_isp_ctx_fsm_update_hw(acamera_isp_ctx_ptr);
								}
							} else {
								//tdmf
							}
							osal_sema_up(&p_isp_ctx->close_sem);
							#endif
						}
					}
				}
#ifdef ISP_STL
				if (SAFETY_STATUS_START == p_hw_ctx->power_bist_status || SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status) {
					aid_event_data_t evt_data;
					evt_data.port_id = 0;
					int32_t ret;
					ret = aid_mec_process_event(hw_id, irq, slot_id, &evt_data);
					if (HB_SUCCESS != ret) {
						LOG(LOG_NOTICE, "[hw%d][slot%d]aid_mec_process_event ret = %d",
						    hw_id, slot_id, ret);
					}
				}
#endif
			}
		}
	}
}

/**
 * @brief      Event processing interface.
 *
 * @return     0 if no events, >0 if queue not empty, -1 if not initialized.
 *
 */
int32_t acamera_process_event(uint32_t hw_id)
{
	int32_t result = 0; // Return 0 if all event queues are empty.
	uint32_t idx = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

#if ACAMERA_ISP_PROFILING
	// Only used in profiling to detect the stack usage.
	uint32_t i = 0;
	static uint32_t max_stack = CHECK_STACK_SIZE_START;
	uint32_t *stack_ptr;
	stack_ptr = &i;
	i = max_stack;

	while (stack_ptr[-i] != 0xdeedbeef && i < CHECK_STACK_SIZE_DWORDS) {
		i++;
	}
	if (i > max_stack) {
		max_stack = i;
		LOG(LOG_ERR, "Used stack size(Bytes) = %zu", max_stack * sizeof(uint32_t));
	}
#endif

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (p_hw_ctx->acamera_isp.isp_initialized == 1) {
		for (idx = 0; idx < get_isp_param(p_hw_ctx->hw_id, CONTEXT_NUMBER_PARAM); idx++) {
			acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t) & (p_hw_ctx->acamera_isp.acamera_isp_ctx[idx]);

			int32_t ret = acamera_isp_ctx_process_event(acamera_isp_ctx_ptr);
			result = result || ret;
		}
	} else {
		result = -1;
		LOG(LOG_CRIT, "[hw%d]Firmware was not initialized properly. Please initialize the firmware.", hw_id);
	}

#if FW_HAS_CONTROL_CHANNEL
	ctrl_channel_process();
#endif

	return result;
}

////////////////////////////////////////////////////
// Context param handlers

// Get parameter value by its id.
// sub_index may be used as a sub index for a custom param handler function.
static uint8_t get_isp_param_ret(uint32_t hw_id, uint32_t sub_index, uint32_t param_id, uint32_t *value)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint8_t ret = SUCCESS;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_params *params = &(p_hw_ctx->acamera_isp.params);

	// Class check
	if (param_id & ISP_PARAM_CLASS_MASK) {
		param_id ^= ISP_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > ISP_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	// Permission check
	if ((params->params[param_id].flags & PARAM_FLAG_READ) == 0) {
		return NOT_PERMITTED;
	}

	if ((params->params[param_id].flags & PARAM_FLAG_HANDLER_FUNCTION) && (params->params[param_id].param_handler != NULL)) {
		ret = params->params[param_id].param_handler(get_active_ctx_ptr(hw_id), sub_index,
							     COMMAND_GET, &params->params[param_id].value);
	}

	*value = params->params[param_id].value;

	return ret;
}

// Set parameter value by its id.
static uint8_t set_isp_param_ret(uint32_t hw_id, uint32_t param_id, uint32_t value)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t flags;
	uint8_t ret = SUCCESS;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}
	isp_params *params = &(p_hw_ctx->acamera_isp.params);

	// Class check
	if (param_id & ISP_PARAM_CLASS_MASK) {
		param_id ^= ISP_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > ISP_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	// Permission check
	if ((params->params[param_id].flags & PARAM_FLAG_WRITE) == 0) {
		return NOT_PERMITTED;
	}

	// If values list is empty do a simple range check.
	if (params->params[param_id].values_list == NULL) {
		if ((value > params->params[param_id].max) || (value < params->params[param_id].min)) {
			return NOT_EXISTS;
		}
	} else {
		uint32_t i, list_index = 0;

		// Check if new value is in the list.
		for (i = 1; i <= params->params[param_id].values_list[0].value; i++) {
			if (value == params->params[param_id].values_list[i].value) {
				list_index = i;
				break;
			}
		}

		if (!list_index) {
			return NOT_EXISTS;
		}
	}

	// Param flags check
	flags = params->params[param_id].flags;

	if (flags) {
		if (flags & PARAM_FLAG_RECONFIG) {
			const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_active_ctx_ptr(hw_id);
			if (get_context_param(acamera_isp_ctx_ptr, CMD_INTERFACE_MODE_PARAM) == CMD_IF_MODE_ACTIVE) {
				acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_stop);
				acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_config);
				acamera_fsmgr_raise_event(&acamera_isp_ctx_ptr->fsmgr, event_id_fsm_start);
			}
		}

		if ((flags & PARAM_FLAG_HANDLER_FUNCTION) && (params->params[param_id].param_handler != NULL)) {
			uint32_t get_value;
			ret = params->params[param_id].param_handler(get_active_ctx_ptr(hw_id),
								     value, COMMAND_SET, &get_value);
		}
	}

	if (ret == SUCCESS) {
		params->params[param_id].value = value;
	}

	return ret;
}

// Override set (no access mode check, no flags check) parameter value by its id.
static uint8_t override_isp_param_ret(uint32_t hw_id, uint32_t param_id, uint32_t value)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}
	isp_params *params = &(p_hw_ctx->acamera_isp.params);

	// Class check
	if (param_id & ISP_PARAM_CLASS_MASK) {
		param_id ^= ISP_PARAM_CLASS_MASK;
	} else {
		return NOT_SUPPORTED;
	}

	// ID range check
	if (param_id > ISP_PARAM_CLASS_MAX) {
		return NOT_SUPPORTED;
	}

	params->params[param_id].value = value;

	return SUCCESS;
}

// Get parameter value by its id (no return code provided).
uint32_t get_isp_param(uint32_t hw_id, uint32_t param_id)
{
	uint32_t value = 0;

	get_isp_param_ret(hw_id, 0, param_id, &value);

	return value;
}

// Set parameter value by its id (no return code provided).
void set_isp_param(uint32_t hw_id, uint32_t param_id, uint32_t value)
{
	set_isp_param_ret(hw_id, param_id, value);
}

// Override set (no access mode check, no flags check) parameter value by its id (no return code provided).
void override_isp_param(uint32_t hw_id, uint32_t param_id, uint32_t value)
{
	override_isp_param_ret(hw_id, param_id, value);
}

static uint8_t handle_isp_param(uint32_t hw_id, uint32_t param_id, uint8_t direction, uint32_t set_value, uint32_t *get_value)
{
	if (direction == COMMAND_SET) {
		return set_isp_param_ret(hw_id, param_id, set_value);
	} else if (direction == COMMAND_GET) {
		return get_isp_param_ret(hw_id, set_value, param_id, get_value);
	}

	return NOT_SUPPORTED;
}

// Set/Get parameter value by its id and direction.
uint8_t acamera_handle_param(uint32_t hw_id, uint32_t slot_id, uint32_t param_id, uint8_t direction, uint32_t set_value, uint32_t *get_value)
{
	if (param_id & ISP_PARAM_CLASS_MASK) {
		return handle_isp_param(hw_id, param_id, direction, set_value, get_value);
	} else if (param_id & CONTEXT_PARAM_CLASS_MASK) {
		return handle_context_param(get_ctx_ptr_by_id(hw_id, slot_id), param_id,
					    direction, set_value, get_value);
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Unsupported param id: 0x%x.", hw_id, slot_id, param_id);
		return NOT_SUPPORTED;
	}
}

// Set/Get system func to ctrl log mask
uint8_t acamera_handle_logmask_param(uint32_t hw_id, uint32_t slot_id, uint32_t param_id, uint8_t direction,
				     uint32_t set_value, uint32_t *get_value)
{
	uint8_t ret = SUCCESS;
	uint32_t temp_value = 0;
	if ((param_id < ALOG_MODULE_FW_GENERIC) ||
	    (param_id > ALOG_MODULE_SOC_SENSOR)) {
		return NOT_SUPPORTED;
	}

	ret = acamera_handle_param(hw_id, slot_id, SYSTEM_LOGGER_MASK_PARAM,
				   COMMAND_GET, set_value, &temp_value);
	if (ret) {
		return NOT_SUPPORTED;
	}

	if (direction == COMMAND_SET) {
		set_value = set_value ? (temp_value | (1 << (param_id - ALOG_MODULE_FW_GENERIC))) :
					      (temp_value & (~(1 << (param_id - ALOG_MODULE_FW_GENERIC))));

		return acamera_handle_param(hw_id, slot_id, SYSTEM_LOGGER_MASK_PARAM, COMMAND_SET,
					    set_value, &temp_value);
	} else if (direction == COMMAND_GET) {
		*get_value = !!(temp_value & 1 << (param_id - ALOG_MODULE_FW_GENERIC));

		return SUCCESS;
	}

	return ret;
}
