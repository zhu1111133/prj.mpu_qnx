/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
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

/** @file system_interrupts.c */

#include "vio_debug_api.h"
#include "system_interrupts.h"
#include "acamera_logger.h"
#include "interlock.h"
#include "isp.h"
#include "acamera_frontend_config.h"
#include "acamera.h"
#include "isp_drv.h"
#include "isp_frameid.h"
#include "isp_interrupt_work.h"
#include "acamera_interrupts.h"
#include "system_types.h"
#include "acamera_faults_cfg_config.h"
#ifdef __QNX__
#include "qnx_cdev.h"
#endif

#ifdef ISP_STL
#include "isp_stl_common.h"
#include "isp_stl_handle.h"

#endif

static int isp_button_half_thread(void *data)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)data;
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)HB_NULL;
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );

	p_hw_ctx = isp_drv_get_hw_ctx(acamera_isp_ctx_ptr->hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", acamera_isp_ctx_ptr->hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);

		return MCFE_ERR_INV_PARM;
	}

#ifdef ISP_STL
	while ((!osal_thread_should_stop(&p_hw_ctx->isp_fw_interrupt_thread[acamera_isp_ctx_ptr->slot_id])
		   && (0 != osal_atomic_read(&p_hw_ctx->isp_open_cnt)))
	       || (SAFETY_STATUS_START == p_hw_ctx->power_bist_status) )
#else
	while (!osal_thread_should_stop(&p_hw_ctx->isp_fw_interrupt_thread[acamera_isp_ctx_ptr->slot_id])
		   && (0 != osal_atomic_read(&p_hw_ctx->isp_open_cnt)))
#endif
	{
		ret = osal_sema_down_interruptible(&p_isp_ctx->interrupt_sem);
		if (ret != 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]interrupted by singal", p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
			break;
		}

		isp_work_item_node_t *isp_ctx_work_item_node = (isp_work_item_node_t *)HB_NULL;
		isp_ctx_work_item_node = isp_ctx_interrupt_work_get_input_node(p_isp_ctx);
		if (isp_ctx_work_item_node == (HB_VOID *)HB_NULL) {
			LOG(LOG_NOTICE, "[hw%d][slot%d]p_isp_ctx->isp_ctx_work_item.u32InputNum = %d",
			    p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->isp_ctx_work_item.u32InputNum);
			continue;
		}

#ifdef ISP_STL
		if ((0 == osal_atomic_read(&p_hw_ctx->isp_open_cnt)) && (SAFETY_STATUS_START != p_hw_ctx->power_bist_status)) {
			isp_interrupt_work_put_free_node(p_hw_ctx, isp_ctx_work_item_node);

			LOG(LOG_WARNING, "[hw%d][slot%d]isp_open_cnt = %d, isp was exited, or power_bist_status = %d ",
			    p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, osal_atomic_read(&p_hw_ctx->isp_open_cnt), p_hw_ctx->power_bist_status);
			continue;
		}
#else
		if (0 == osal_atomic_read(&p_hw_ctx->isp_open_cnt)) {
			isp_interrupt_work_put_free_node(p_hw_ctx, isp_ctx_work_item_node);

			LOG(LOG_WARNING, "[hw%d][slot%d]isp_open_cnt = %d, isp was exited",
			    p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, osal_atomic_read(&p_hw_ctx->isp_open_cnt));
			continue;
		}
#endif

		isp_work_t *w = &isp_ctx_work_item_node->stWork;
		w->data.hw_id = p_hw_ctx->hw_id;

		if (p_hw_ctx->isp_irq.irq_app_handler && ((HB_FALSE == acamera_isp_ctx_ptr->pipe_release) || (acamera_isp_ctx_ptr->slot_id >= ISP_MCFE_MAX_INPUT))) {
			if (0 != osal_atomic_read(&p_hw_ctx->isp_open_cnt)) {
				p_hw_ctx->isp_irq.irq_app_handler((void *)&w->data);
			} else {
				LOG(LOG_WARNING, "[hw%d][slot%d]isp_open_cnt = %d ",
				    p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, osal_atomic_read(&p_hw_ctx->isp_open_cnt));
			}
		} else {
			LOG_PR_INFO("[hw%d][slot%d]irq_app_handler=%pK, pipe_release=%d ,eof=%#x sof=%#x, mcfe=%#x",
			    p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id, p_hw_ctx->isp_irq.irq_app_handler, acamera_isp_ctx_ptr->pipe_release, w->data.regs.eof, w->data.regs.sof, w->data.regs.mcfe);
		}

		isp_interrupt_work_put_free_node(p_hw_ctx, isp_ctx_work_item_node);
	}
#ifdef __linux__
	if (!osal_mutex_trylock(&p_isp_ctx->interrupt_ctx_mutex)) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]isp_button_half_thread stop", p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
		return 0;
	}

	memset(&p_hw_ctx->isp_fw_interrupt_thread[acamera_isp_ctx_ptr->slot_id], 0, sizeof(osal_thread_t));
	osal_mutex_unlock(&p_isp_ctx->interrupt_ctx_mutex);
#endif
	LOG(LOG_NOTICE, "[hw%d][slot%d]isp_button_half_thread stop", p_hw_ctx->hw_id, acamera_isp_ctx_ptr->slot_id);
	return 0;
}

/**
 * @brief      update fe frame id in isp handler.
 *
 * @param      current slot
 *
 * @details    Passes the pointer to #isr_data_t to user handler.
 */
extern void isp_reg_show(uint32_t hw_id, uint32_t slot_id, uint32_t reg_addr);
static void update_fe_start_frame_id(uint32_t hw_id, isp_work_item_node_t *isp_work_item_node, uint8_t curr_slot, acamera_interrupt_regs_t mask)
{
	uint8_t slot = 0;

	isp_hw_ctx_t *p_hw_ctx;
	isp_ctx_t *p_isp_ctx;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return;
	}

//find mcfe fs-fe  slot
	for ( slot = 0; slot < ISP_MCFE_MAX_INPUT; ++slot ) {
#if defined( ISP_HAS_MCFE_FSM )
		const int remapped_slot_id = module_mcfe_get_slot_id_for_input(hw_id, slot, MODULE_MCFE_SLOT_INPUT_FIRST_ONLY );
		// If this is -1 then it has not been mapped. If it is larger than
		// ISP_MCFE_MAX_SLOT then something is horribly wrong.
		if ( remapped_slot_id < 0 || remapped_slot_id >= ISP_MCFE_MAX_SLOT ) continue;
#endif
		p_isp_ctx = isp_drv_get_ctx(hw_id, remapped_slot_id);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!", hw_id, remapped_slot_id);
			goto put_free_node;
		}

		/* SOF bitmask */
		const uint32_t sof_mask = ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK << slot;

		if ( (mask.sof & sof_mask) && (remapped_slot_id < FIRMWARE_CONTEXT_NUMBER) ) {
			const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, remapped_slot_id);

			isp_update_frameid_via_frame_start(acamera_isp_ctx_ptr->hw_id, p_isp_ctx, acamera_isp_ctx_ptr, mask.buff_status);
			vio_set_stat_info(p_isp_ctx->flow_id, ISP_MODULE, STAT_FS, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
			}
	}

	/*
	* ########### BE_START ###########
	* 1. #ACAMERA_IRQ_BE_FRAME_START for the new frame slot id.
	*/
	if (mask.sof & ACAMERA_FRONTEND_INTERRUPTS_ISP_START_FIELD_MASK) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, curr_slot);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, curr_slot);
			goto put_free_node;
		}

		if (ISP_MCFE_MAX_INPUT <= curr_slot && FIRMWARE_SENSOR_NUMBER > curr_slot) {
			vio_loading_calculate(&p_hw_ctx->loading, STAT_FS);
		}

		if (curr_slot < (FIRMWARE_CONTEXT_NUMBER)) {
			(HB_VOID) isp_ctx_interrupt_work_put_input_node(p_isp_ctx, isp_work_item_node);
			p_hw_ctx->last_isp_slot = curr_slot;
			osal_sema_up(&p_isp_ctx->interrupt_sem);
			return;
		}
	}

	/*
	* ########### BE_END ###########
	* 1. Frame enters back end.
	*/
	if (mask.mcfe & ACAMERA_FRONTEND_INTERRUPTS_SLOT_MASK) {
		// Shift the mask so that the first bit corresponds to SLOT1 field.
		const uint32_t mcfe_slot_mask = (mask.mcfe & ACAMERA_FRONTEND_INTERRUPTS_SLOT_MASK) >> ACAMERA_FRONTEND_INTERRUPTS_SLOT_1_FIELD_OFFSET;

		if (!is_power_of_two(mcfe_slot_mask)) {
			LOG(LOG_WARNING, "[hw%d][mask.mcfe:%#x]More than one MCFE slot, proccessed previous slot late",
			    hw_id, mask.mcfe);
		}

		uint8_t slot;
		/* coverity[same_on_both_sides] */
		for (slot = 0; slot < MIN(ISP_MCFE_MAX_SLOT, FIRMWARE_CONTEXT_NUMBER); ++slot) {
			if (mcfe_slot_mask & (1u << slot)) {
				if (slot != p_hw_ctx->last_isp_slot) {
					LOG(LOG_DEBUG, "BE_FS last_isp_slot %u doesn't match CDMA out slot %u", p_hw_ctx->last_isp_slot, slot);
				}

				p_isp_ctx = isp_drv_get_ctx(hw_id, slot);
				const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot);
				if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
					LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot);
					goto put_free_node;
				}
				// add reg show fun
				isp_reg_show(hw_id, slot, acamera_isp_ctx_ptr->settings.isp_base);

				if (HB_TRUE == acamera_isp_ctx_ptr->pipe_release) {
					LOG(LOG_NOTICE, "[hw%d][slot%d]acamera_isp_ctx_ptr->pipe_release = %d", hw_id, slot, acamera_isp_ctx_ptr->pipe_release);
					continue;
				}

				#ifdef ISP_STL
				isp_hw_fault_status_mcbe_check(hw_id, slot, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
				#endif

				(HB_VOID) isp_ctx_interrupt_work_put_input_node(p_isp_ctx, isp_work_item_node);
				osal_sema_up(&p_isp_ctx->interrupt_sem);

				if (ISP_MCFE_MAX_INPUT <= slot && FIRMWARE_SENSOR_NUMBER > slot ) {
					vio_loading_calculate(&p_hw_ctx->loading, STAT_FE);
				}
				return;
			}
		}
	}

	/*
	* ########### FE_START & FE_END ###########
	*/
	for (slot = 0; slot < ISP_MCFE_MAX_INPUT; ++slot) {

		#if defined(ISP_HAS_MCFE_FSM)
		const int remapped_slot_id = module_mcfe_get_slot_id_for_input(hw_id, slot, MODULE_MCFE_SLOT_INPUT_FIRST_ONLY);
		// If this is -1 then it has not been mapped. If it is larger than
		// ISP_MCFE_MAX_SLOT then something is horribly wrong.
		if (remapped_slot_id < 0 || remapped_slot_id >= ISP_MCFE_MAX_SLOT)
			continue;
		#endif

		p_isp_ctx = isp_drv_get_ctx(hw_id, remapped_slot_id);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, remapped_slot_id);
			goto put_free_node;
		}

		const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, remapped_slot_id);
		if ((HB_TRUE == acamera_isp_ctx_ptr->pipe_release) && (HB_FALSE == p_isp_ctx->not_self_feedback)) {
			LOG(LOG_NOTICE, "[hw%d][slot%d]acamera_isp_ctx_ptr->pipe_release = %d", hw_id, slot, acamera_isp_ctx_ptr->pipe_release);
			continue;
		}

		/* SOF bitmask */
		const uint32_t sof_mask = ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK << slot;

		/* EOF bitmask */
		const uint32_t eof_mask = ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_FIELD_MASK << slot;

		#ifdef ISP_STL
			if ((mask.mcfe & eof_mask) && (remapped_slot_id < ISP_MCFE_MAX_INPUT))
				isp_hw_fault_status_mcfe_check(hw_id, remapped_slot_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);

		#endif

		if (((mask.sof & sof_mask) || (mask.mcfe & eof_mask)) && (remapped_slot_id < (FIRMWARE_CONTEXT_NUMBER)))
		{
			(HB_VOID) isp_ctx_interrupt_work_put_input_node(p_isp_ctx, isp_work_item_node);
			osal_sema_up(&p_isp_ctx->interrupt_sem);
			return;
		}
	}

put_free_node:
	isp_interrupt_work_put_free_node(p_hw_ctx, isp_work_item_node);
}

/**
 * @brief      System interrupt handler.
 *
 * @param[in]  irq     The irq
 * @param      dev_id  Device id
 *
 * @return     One of the following codes:
 * - IRQ_NONE        Interrupt was not from this device or was not handled.
 * - IRQ_HANDLED     Interrupt was handled by this device.
 * - IRQ_WAKE_THREAD Handler requests to wake the handler thread.
 *
 * @details    Reads and acks the interrupt, passes the data to be handled in
 *             bottom half.
 */
static irqreturn_t system_interrupt_handler(int irq, void *dev_id)
{
	(void)irq; // Unused.
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)dev_id;

	isp_work_item_node_t *isp_work_item_node = (isp_work_item_node_t *)HB_NULL;

	/* Allocate work item using ATOMIC since we are running in ISR context. */
	isp_work_item_node = isp_interrupt_work_get_free_node(p_hw_ctx);

	if ((HB_VOID *)HB_NULL == isp_work_item_node) {
		/* Failed to allocate work item. Ensure we acknowledged the interrupts
		  * anyway but ignore the results. */
		(void)acamera_interrupt_read_acknowledge(p_hw_ctx->hw_id);
		LOG(LOG_CRIT, "Failed to allocate work item for bottom half handler");
		return IRQ_HANDLED;
	}

	// Read ISP registers.
	isp_work_item_node->stWork.data.slot = acamera_interrupt_read_current_slot(p_hw_ctx->hw_id);
	isp_work_item_node->stWork.data.regs = acamera_interrupt_read_acknowledge(p_hw_ctx->hw_id);

	LOG(LOG_NOTICE, "hw_id = %d, w_item->data.slot = %d, stats = %#x, mcfe= %#x, sof= %#x, eof= %#x", p_hw_ctx->hw_id,
	    isp_work_item_node->stWork.data.slot, isp_work_item_node->stWork.data.regs.stats,
	    isp_work_item_node->stWork.data.regs.mcfe, isp_work_item_node->stWork.data.regs.sof, isp_work_item_node->stWork.data.regs.eof);

	if (isp_work_item_node->stWork.data.regs.mcfe == 0u &&
			isp_work_item_node->stWork.data.regs.sof == 0u &&
			isp_work_item_node->stWork.data.regs.eof == 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d]Invalid interrupt",
				p_hw_ctx->hw_id,
				isp_work_item_node->stWork.data.slot);
		(void)diag_send_event_software(((ISP0_HW_ID == p_hw_ctx->hw_id) ? (uint16_t)ModuleId_Isp0 : (uint16_t)ModuleId_Isp1), (uint16_t)EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
	}

	update_fe_start_frame_id(p_hw_ctx->hw_id, isp_work_item_node, isp_work_item_node->stWork.data.slot, isp_work_item_node->stWork.data.regs);
	interlock_check_manual_sched(p_hw_ctx->hw_id);

	// Succeeded to queue up work.
	return IRQ_HANDLED;
}


/**
 * @brief      System system_interrupt fusa handler.
 *
 * @param[in]  irq     The irq
 * @param      dev_id  Device id
 *
 * @return     One of the following codes:
 * - IRQ_NONE        Interrupt was not from this device or was not handled.
 * - IRQ_HANDLED     Interrupt was handled by this device.
 * - IRQ_WAKE_THREAD Handler requests to wake the handler thread.
 *
 * @details    Reads and acks the interrupt, passes the data to be handled in
 *             bottom half.
 */

static irqreturn_t system_interrupt_fusa_handler(int irq, void *dev_id)
{
	int32_t ret;
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)dev_id;
	uint32_t stats = 0;
	uint32_t isp_pipe, ctx_id, slot_id = 0;
	uint32_t geo_stats = 0;

	LOG_PR_INFO("[hw%d]system_interrupt_fusa_handler[%#x]:%#x, [%#x]:%#x", p_hw_ctx->hw_id,
		(phy_addr_isp(p_hw_ctx->hw_id) + 0x1c70),
		system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + 0x1c70),
		(phy_addr_isp(p_hw_ctx->hw_id) + 0x1c50),
		system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + 0x1c50));

	LOG_PR_INFO("[hw%d]fusa_handler[%#x]:%#x, [%#x]:%#x", p_hw_ctx->hw_id,
		(phy_addr_isp(p_hw_ctx->hw_id) + 0x128),
		system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + 0x128),
		(phy_addr_isp(p_hw_ctx->hw_id) + 0x12c),
		system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + 0x12c));

	isp_pipe = p_hw_ctx->hw_id * ((uint32_t)(ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret == HB_SUCCESS) {
		//vio_notify_recovery(&p_hw_ctx->vnode[ctx_id], VIO_OVERFLOW);
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", p_hw_ctx->hw_id, slot_id);
	}

	/* step1: disable interrupt mask and cpu route mask*/
	acamera_frontend_interrupts_stats_mask_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
#ifdef ISP_J6
	acamera_faults_cfg_faults_cfg_mask_interrupt_frame_check_isp_out_2_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
	acamera_faults_cfg_faults_cfg_mask_interrupt_frame_check_isp_out_1_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
#else
	acamera_faults_cfg_faults_cfg_mask_interrupt_mcfe_error_serializer3_output_overflow_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
#endif

	/* step-2: Read interrupt ISP registers.*/
	stats = acamera_frontend_interrupts_stats_status_read(phy_addr_isp(p_hw_ctx->hw_id)) & ACAMERA_FRONTEND_INTERRUPTS_FAULT_COLLECTOR_STATUS_FIELD_MASK;
	if (stats == 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d]Invalid fusa interrupt", p_hw_ctx->hw_id, slot_id);
		(void)diag_send_event_software(((ISP0_HW_ID == p_hw_ctx->hw_id) ? (uint16_t)ModuleId_Isp0 : (uint16_t)ModuleId_Isp1), (uint16_t)EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
	}

	/* step-3: clear interrupt ISP fusa stats registers.*/
	acamera_frontend_interrupts_stats_clear_write(phy_addr_isp(p_hw_ctx->hw_id), stats);

	/* step-4: clear flag */
#ifdef ISP_J6
	if (0 != acamera_faults_cfg_faults_cfg_status_frame_check_isp_out_2_fault_o_read(phy_addr_isp(p_hw_ctx->hw_id))) {
		acamera_faults_cfg_faults_cfg_status_frame_check_isp_out_2_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
	}

	if (0 != acamera_faults_cfg_faults_cfg_status_frame_check_isp_out_1_fault_o_read(phy_addr_isp(p_hw_ctx->hw_id))) {
		acamera_faults_cfg_faults_cfg_status_frame_check_isp_out_1_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
	}
#else
	if (0 != acamera_faults_cfg_faults_cfg_status_mcfe_error_serializer3_output_overflow_read(phy_addr_isp(p_hw_ctx->hw_id))) {
		acamera_faults_cfg_faults_cfg_status_mcfe_error_serializer3_output_overflow_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
	}
#endif

	acamera_faults_cfg_faults_cfg_status_mcfe_error_deserializer1_geometry_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
	wmb();
	geo_stats = acamera_faults_cfg_faults_cfg_status_mcfe_error_deserializer1_geometry_read(phy_addr_isp(p_hw_ctx->hw_id));

	LOG_PR_INFO("[hw%d] geo_stats=%#x", p_hw_ctx->hw_id, geo_stats);

	/* step-5: restore interrupt mask and cpu route mask */
#ifdef ISP_J6
	acamera_faults_cfg_faults_cfg_mask_interrupt_frame_check_isp_out_2_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
	acamera_faults_cfg_faults_cfg_mask_interrupt_frame_check_isp_out_1_fault_o_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
#else
	acamera_faults_cfg_faults_cfg_mask_interrupt_mcfe_error_serializer3_output_overflow_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);
#endif
	acamera_frontend_interrupts_stats_mask_write(phy_addr_isp(p_hw_ctx->hw_id), ACAMERA_FRONTEND_INTERRUPTS_FAULT_COLLECTOR_STATUS_FIELD_MASK);

	// Succeeded to queue up work.
	return IRQ_HANDLED;
}

int system_interrupts_init(uint32_t hw_id)
{
	struct platform_device *pdev;
	struct device *dev;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	int32_t i;
	int32_t rc;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	pdev = p_hw_ctx->pdev;
	dev = &(pdev->dev);

	if (p_hw_ctx->isp_irq.irq_request_status != ISP_IRQ_STATUS_DEINIT) {
		/* Interrupts are already initialized. */
		LOG(LOG_WARNING, "hw_id = %d, Interrupts are already init'd.", hw_id);
		return HB_SUCCESS;
	}

	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		LOG(LOG_WARNING, "system_interrupts_init: hw_id = %d, p_hw_ctx->irq_num[%d] = %d, irq_flags = %#x",
		    hw_id, i, p_hw_ctx->isp_irq.irq_num[i], p_hw_ctx->isp_irq.irq_flags);
		if(0 == i) {
			rc = devm_request_irq(dev, p_hw_ctx->isp_irq.irq_num[i], &system_interrupt_handler,
							p_hw_ctx->isp_irq.irq_flags,
							p_hw_ctx->isp_hw_name,
							(void *)p_hw_ctx);
#ifdef __QNX__
			qnx_drv_set_irq_priority(p_hw_ctx->isp_irq.irq_num[i], ISP_INTER_SCHED_PRIORITY);
#endif
		} else {
			snprintf(p_hw_ctx->isp_irq.isp_fusa_irq_name, ISP_FUSA_IRQ_NAME_LEN, ISP_FUSA_IRQ_NAME, hw_id);
			rc = devm_request_irq(dev, p_hw_ctx->isp_irq.irq_num[i], &system_interrupt_fusa_handler,
							IRQF_TRIGGER_HIGH,
							p_hw_ctx->isp_irq.isp_fusa_irq_name,
							(void *)p_hw_ctx);
		}

		if (rc != 0) {
			LOG(LOG_CRIT, "Failed to register IRQ.");
			/* Failed to request the irq, destroy the workqueue to avoid leaks. */
			return rc;
		}
	}

	system_interrupts_disable(hw_id);

	p_hw_ctx->isp_irq.irq_request_status = ISP_IRQ_STATUS_ENABLED;

	return HB_SUCCESS;
}

int32_t system_interrupts_half_button_thread_init(uint32_t hw_id)
{
	uint32_t i = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)HB_NULL;
	int32_t ret;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_work_item_init(hw_id);
	///for rt enable change wq to thread to set priority
	for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		osal_thread_attr_t thread_attr;
		memset(&thread_attr, 0, sizeof(thread_attr));

		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, i);
			return HB_FAILURE;
		}
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, i);
		osal_sema_init(&p_isp_ctx->interrupt_sem, 1);
		osal_raw_spin_init(&p_isp_ctx->isp_ctx_work_spinlock);

		ret = isp_ctx_work_item_init(p_hw_ctx->hw_id, i);
		if (HB_SUCCESS != ret) {
			LOG( LOG_ERR, "[hw%d][slot%d]Failed to init isp ctx work item", hw_id, i);
			return HB_FAILURE;
		}

		snprintf(thread_attr.name, sizeof(thread_attr.name), "hw%d_%d_isp_bm", hw_id, i);
		thread_attr.priority = ISP_INTER_BOTTON_HALF_SCHED_PRIORITY;
		thread_attr.sched_policy = OSAL_SCHED_FIFO;

		ret = osal_thread_init(&p_hw_ctx->isp_fw_interrupt_thread[i],
				&thread_attr, isp_button_half_thread, (HB_VOID *)acamera_isp_ctx_ptr);
		if (HB_SUCCESS != ret) {
			LOG( LOG_ERR, "[hw%d][slot%d]Failed to init %s thread.", hw_id, i, thread_attr.name);
			return HB_FAILURE;
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d]isp_fw_process_thread", hw_id, i);
		ret = osal_thread_start(&p_hw_ctx->isp_fw_interrupt_thread[i]);
		if (HB_SUCCESS != ret) {
			LOG( LOG_ERR, "[hw%d][slot%d]Failed to start %s thread.", hw_id, i, thread_attr.name);
			return HB_FAILURE;
		}
	}
	p_hw_ctx->last_isp_slot = ISP_MCFE_MAX_SLOT;
	return HB_SUCCESS;
}

void system_interrupts_deinit(uint32_t hw_id)
{
	int32_t i;
	struct device *dev;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return;
	}

	dev = &(p_hw_ctx->pdev->dev);
	if (p_hw_ctx->isp_irq.irq_request_status == ISP_IRQ_STATUS_DEINIT) {
		LOG(LOG_WARNING, "[hw%d]Interrupts are already deinit'd.", hw_id);
		return;
	}
	system_interrupts_disable(hw_id);

#ifndef HOBOT_MCU_CAMSYS
	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		devm_free_irq(dev, (uint32_t)p_hw_ctx->isp_irq.irq_num[i], (void *)p_hw_ctx);
	}
#endif
	p_hw_ctx->isp_irq.irq_request_status = ISP_IRQ_STATUS_DEINIT;
}

void system_interrupts_set_handler(uint32_t hw_id, system_interrupts_handler_t handler, void *param)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);

		return;
	}

	p_hw_ctx->isp_irq.irq_app_handler = handler;
	p_hw_ctx->isp_irq.irq_app_param = param;

	system_interrupts_enable(hw_id);
}

void system_interrupts_clear_handler(uint32_t hw_id)
{
	system_interrupts_disable(hw_id);
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i = 0;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);

		return;
	}

	for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, i);
			return;
		}

		if (osal_thread_id(&p_hw_ctx->isp_fw_interrupt_thread[i]) > 0) {
			osal_sema_up(&p_isp_ctx->interrupt_sem);
		}

		osal_mutex_lock(&p_isp_ctx->interrupt_ctx_mutex);
		if (osal_thread_id(&p_hw_ctx->isp_fw_interrupt_thread[i]) > 0) {
			osal_thread_destory(& p_hw_ctx->isp_fw_interrupt_thread[i]);
		}

		memset(&p_hw_ctx->isp_fw_interrupt_thread[i], 0, sizeof(osal_thread_t));
		osal_mutex_unlock(&p_isp_ctx->interrupt_ctx_mutex);

		(HB_VOID) isp_ctx_interrupt_work_clear_input_list(p_hw_ctx, p_isp_ctx);
	}

	p_hw_ctx->isp_irq.irq_app_handler = NULL;
	p_hw_ctx->isp_irq.irq_app_param = NULL;
}

void system_interrupts_enable(uint32_t hw_id)
{
	int32_t i;

	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);

		return;
	}

	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		osal_enable_irq(p_hw_ctx->isp_irq.irq_num[i]);
	}
}

void system_interrupts_disable(uint32_t hw_id)
{
	int32_t i;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);

		return;
	}

	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		osal_disable_irq(p_hw_ctx->isp_irq.irq_num[i]);
	}
}
