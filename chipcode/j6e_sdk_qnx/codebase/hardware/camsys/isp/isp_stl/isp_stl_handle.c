/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "osal.h"

#include "acamera_logger.h"
#include "aid_module.h"
#include "isp.h"
#include "isp_supply_driver.h"

#include "aid_error.h"
#include "aid_mechanism.h"
#include "aid_wrapper.h"
#include "isp_stl_fault.h"
#include "isp_stl_common.h"
#include "isp_stl_handle.h"
#include "isp_stl_diag.h"

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief Description for isp_hw_fault_reg_check
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: module_id
* @param[in] TmpIn: fault_interrupt
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static HB_BOOL isp_hw_fault_reg_check(uint32_t hw_id, uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx,
					    module_id_t module_id , const uint32_t fault_interrupt[ISP_FUSA_ARRAY_NUM])
{
	int32_t ret;
	uint32_t status;
	uint8_t slot, slot_multiple;
	uint32_t status_value, slot_value;
	uint32_t i, j, n;
	HB_BOOL bFault = HB_FALSE;
	static const char *const module_id_name[number_of_module_ids + 1] = {
		"mcfe",
		"mcbe",
		"unknown"
	};

	if (number_of_module_ids <= module_id) {
		LOG(LOG_ERR, "[hw%d][slot%d] module_id(%d) is incorrect", hw_id, slot_id, module_id);
		return HB_FALSE;
	}

	for (i = 0, n = 0; i < ((ISP_FUSA_STATUS_NUM + WORD_BIT_NUM_31) >> SHIT_5); i++) {
		status_value =
			system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + FUSA_STATUS_ADDR_START + (i << SHIT_2));

		status_value &= fault_interrupt[i]; /* check interrupt mask*/

		/*clear the fault status*/
		system_isp_write_32(p_hw_ctx->isp_addr.regs_base_phy + FUSA_STATUS_ADDR_START + (i << SHIT_2),
				    status_value);

		for (j = 0; j <= WORD_BIT_NUM_31; j++) {
			if (0u != (status_value & ((uint32_t)1 << j))) {
				status = ((i << SHIT_5) + j);

				slot_value =
					system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + FUSA_SLOT_ADDR_START +
							   (status & ~FUSA_STATUS_SLOT_BIT_NUM));

				slot = (uint8_t)((slot_value >>
						  ((status & FUSA_STATUS_SLOT_BIT_NUM) << FUSA_STATUS_SLOT_BIT_NUM)) &
						 FUSA_STATUS_SLOT_MASK);
				slot_multiple = ((slot_value >>
						  ((status & FUSA_STATUS_SLOT_BIT_NUM) << FUSA_STATUS_SLOT_BIT_NUM)) &
						 FUSA_SLOT_MULTIPLE_MASK) > 0u ?
							      1u :
							      0u;

				/* if the slot is safety slot ,ignore it, safety slot can be coverage by DS code*/
				if (slot >= AID_SAFETY_SLOT_START_ID || ((module_id_mcbe == module_id) && (slot != slot_id))) {
					continue;
				}

				isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
				if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
					LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
					return HB_FALSE;
				}
				const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = get_ctx_ptr(hw_id, slot_id);
				if (HB_NULL == acamera_isp_ctx_ptr) {
					LOG(LOG_ERR, "acamera_isp_ctx_ptr = %pK", acamera_isp_ctx_ptr);
					return HB_FALSE;
				}

				if ((HB_FALSE == p_isp_ctx->slot_start ) || (p_isp_ctx->isp_cim_stop_state == HB_TRUE)){
					LOG_PR_INFO("[hw%d][slot%d] %s : status(slot_start= %d, lost_fe_end=%d), donot report fusa, fchm_err_code = %d,name:%-64s", hw_id, slot_id,
						module_id_name[module_id], p_isp_ctx->slot_start, p_isp_ctx->isp_cim_stop_state, p_hw_ctx->fchm_err_code, fault_status_to_str(status ));
					return HB_FALSE;
				}

				bFault = HB_TRUE;
				if (module_id_mcfe == module_id)
					p_isp_ctx->mcfe_fusa_occured = HB_TRUE;
				else
					acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_TRUE;

				ret = isp_stl_diag_report_fault(hw_id, slot_id, status, AID_MOD_INVALID);
				if (ret != 0) {
					LOG(LOG_ERR, "[hw%d][slot%d] %s:isp_stl_diag_report_fault fail ret = %d, status = %d",
					hw_id, slot_id, module_id_name[module_id], ret, status);
				}

				LOG(LOG_ERR, "[hw%d][slot%d][S%d]%s:index:%d, fault:%d, slot:%d--slot_id(%d), mult:%d, fchm_err_code = %d,name:%-64s", hw_id, slot_id,
					p_isp_ctx->flow_id, module_id_name[module_id], n, status, slot_id, slot, slot_multiple, p_hw_ctx->fchm_err_code, fault_status_to_str(status ));
				++n;
			}
		}
	}

	return bFault;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_hw_fault_status_check
*
* @param[in] TmpIn: hw_id
*
* @retval HB_SUCCESS: success
* @retval HB_FAILURE: fail
*
* @data_read None
* @data_updated None
* @compatibility None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
int32_t isp_hw_fault_status_check(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if ((SAFETY_STATUS_START != p_hw_ctx->power_bist_status) &&
	    (SAFETY_STATUS_START != p_hw_ctx->runtime_bist_status)) {
		LOG(LOG_NOTICE, "[hw%d]power_bist_status = %d, runtime_bist_status = %d, isp stl was down", hw_id,
		    p_hw_ctx->power_bist_status, p_hw_ctx->runtime_bist_status);

		return HB_FAILURE;
	}

	isp_hw_fault_reg_check(hw_id, 0, p_hw_ctx, module_id_mcbe, fault_interrupt_mask);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_hw_fault_status_mcfe_check
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: frameid
*
* @retval HB_SUCCESS: success
* @retval HB_FAILURE: fail
*
* @data_read None
* @data_updated None
* @compatibility None
*
* @callgraph
* @callergraph
* @design
*/
int32_t isp_hw_fault_status_mcfe_check(uint32_t hw_id, uint32_t slot_id, uint32_t frameid)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	HB_BOOL isp_status_fault = HB_FALSE;
	uint32_t flow_id;
	int32_t ret = 0;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if ( (SAFETY_STATUS_START != p_hw_ctx->runtime_bist_status)
		|| (SAFETY_STATUS_START == p_hw_ctx->power_bist_status)
		|| ((p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) && (frameid == 1u))) {
		return HB_SUCCESS;
	}

	//status_value &= fault_interrupt_mcfe_mask[i];/* check interrupt mask*/
	switch (slot_id) {
	case 0:
		isp_status_fault = isp_hw_fault_reg_check(hw_id, slot_id, p_hw_ctx, module_id_mcfe, fault_interrupt_input_0_mcfe_mask);/* check interrupt mask*/
		break;
	case 1:
		isp_status_fault = isp_hw_fault_reg_check(hw_id, slot_id, p_hw_ctx, module_id_mcfe, fault_interrupt_input_1_mcfe_mask);/* check interrupt mask*/
		break;
	case 2:
		isp_status_fault = isp_hw_fault_reg_check(hw_id, slot_id, p_hw_ctx, module_id_mcfe, fault_interrupt_input_2_mcfe_mask);/* check interrupt mask*/
		break;
	case 3:
		isp_status_fault = isp_hw_fault_reg_check(hw_id, slot_id, p_hw_ctx, module_id_mcfe, fault_interrupt_input_3_mcfe_mask);/* check interrupt mask*/
		break;
	default:
		LOG(LOG_INFO, "[hw%d][slot%d] is error", hw_id, slot_id);
		break;
	}

	if (HB_TRUE == isp_status_fault && SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode) {
		ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_get_isp_flow_id invaild", hw_id, slot_id);
			return HB_FAILURE;
		}

		vio_set_drop_info(flow_id, frameid);
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_hw_fault_status_mcbe_check
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: frameid
*
* @retval HB_SUCCESS: success
* @retval HB_FAILURE: fail
*
* @data_read None
* @data_updated None
* @compatibility None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t isp_hw_fault_status_mcbe_check(uint32_t hw_id, uint32_t slot_id, uint32_t frameid)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	int32_t ret = 0;
	HB_BOOL isp_status_fault = HB_FALSE, ecc_fault = HB_FALSE;
	uint32_t flow_id;
	uint64_t flags;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if ((SAFETY_STATUS_START != p_hw_ctx->runtime_bist_status)
		|| (SAFETY_STATUS_START == p_hw_ctx->power_bist_status)
		|| ((slot_id >= AID_SAFETY_SLOT_START_ID))
		|| ((p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) && (frameid == 1u))) {
		return HB_SUCCESS;
	}

	isp_status_fault = isp_hw_fault_reg_check(hw_id, slot_id, p_hw_ctx, module_id_mcbe, fault_interrupt_mcbe_mask);/* check interrupt mask*/

	osal_raw_spin_lock_irqsave(&p_hw_ctx->spinlock_inject, &flags);

	if (HB_TRUE != p_hw_ctx->inject_enable) {
		/* check status */
		ret = isp_stl_ecc_check_fault_status(hw_id, &ecc_fault, HB_TRUE);
		if (HB_SUCCESS != ret) {
			osal_raw_spin_unlock_irqrestore(&p_hw_ctx->spinlock_inject, &flags);
			LOG(LOG_ERR, "[hw%d]isp_stl_ecc_check_fault_status is fail", hw_id);
			return HB_FAILURE;
		}

		if (HB_TRUE == ecc_fault) {
			LOG(LOG_WARNING,"[hw%d][slot%d][ecc_fault%d][frameid%d]", hw_id, slot_id, ecc_fault, frameid);
			if (1u != frameid) {
				// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				ret = isp_stl_diag_report_fault(hw_id, slot_id, ISP_EVENT_ID_ECC, AID_MOD_INVALID);
				if (HB_SUCCESS != ret) {
					LOG(LOG_ERR, "[hw%d][slot%d] isp_stl_diag_report_fault fail status = %d",
						hw_id, slot_id, ISP_EVENT_ID_ECC);
				}
			}
		}
	}
	osal_raw_spin_unlock_irqrestore(&p_hw_ctx->spinlock_inject, &flags);

	if (HB_TRUE == isp_status_fault || (HB_TRUE == ecc_fault && 1u != frameid)) {
		ret = isp_get_isp_flow_id(hw_id, slot_id, &flow_id);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_get_isp_flow_id invaild", hw_id, slot_id);
			return HB_FAILURE;
		}

		vio_set_drop_info(flow_id, frameid);
	}

	return HB_SUCCESS;
}
