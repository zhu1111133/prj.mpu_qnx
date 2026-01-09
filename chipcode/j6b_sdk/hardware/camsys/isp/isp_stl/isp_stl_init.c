/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "acamera_logger.h"
#include "isp.h"
#include "isp_supply_driver.h"

#include "aid_mechanism.h"
#include "aid_wrapper.h"
#include "isp_stl_handle.h"
#include "init.h"
#include "isp_stl_init.h"
#include "isp_stl_ecc.h"
#include "isp_stl_diag.h"
#include "acamera_frontend_config.h"

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief Description for aid_fault_callback
*
* @param[in] TmpIn:hw_id
* @param[in] TmpIn:slot_id
* @param[in] TmpIn:fault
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
static void aid_fault_callback(uint32_t hw_id, uint8_t slot_id, aid_fault_t fault)
{
	int32_t ret;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return;
	}

	#if 0
	LOG(LOG_NOTICE, "[hw%d]isp_fault = %d, name:%-64s", hw_id, fault, fault_status_to_str(fault));
	#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
	ret = isp_stl_diag_report_fault(hw_id, (uint32_t)slot_id, fault, AID_MOD_INVALID);
	if (ret != 0) {
		LOG(LOG_ERR, "[hw%d]isp_stl_diag_report_fault fail ret = %d, fault = %d\n", hw_id, ret,
		    fault); /*PRQA S 3335*/
	}
	#endif

	return;
}

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief Description for aid_status_callback
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: module_id
* @param[in] TmpIn: status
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
static void aid_status_callback(uint32_t hw_id, aid_module_t module_id, aid_fault_t status)
{
	int32_t ret;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return;
	}

	if ((AID_MODSTATUS_TEST_DONE != status) && (AID_MODSTATUS_STARTED != status)) {
		ret = isp_stl_diag_report_fault(hw_id, ISP_INVAILD_VALUE, (uint32_t)status, module_id);
		if (ret != 0) {
			LOG(LOG_ERR, "[hw%d]isp_stl_diag_report_fault fail ret = %d, status = %d", hw_id, ret,
			    status);
		}
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t aid_safety_powerbist_buffer_alloc(uint32_t hw_id)
{
	int32_t ret;
	struct vbuf_group_info *p_group_info;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is null", hw_id);
		return HB_FAILURE;
	}

	p_hw_ctx->aid_mec.cdma_buffer.ion_cached = 0;
	p_hw_ctx->aid_mec.cdma_buffer.ion_mmap = 1;
	p_group_info = &p_hw_ctx->aid_mec.cdma_buffer.vgroup_info;
	p_group_info->bit_map = 1;
	p_group_info->is_alloc = 1;
	p_group_info->vbuf_type_mask = ISP_CDMA_BUFFER_TYPE;
	p_group_info->info[0].planeSize[0] = ISP_STL_ION_TOTAL_SIZE;
	p_group_info->info[0].buf_attr.planecount = 1;

	ret = vio_ion_alloc(&p_hw_ctx->aid_mec.cdma_buffer);
	if (ret < 0) {
		LOG(LOG_ERR, "[hw%d]vio_ion_alloc fail, ret = %d", hw_id, ret);
		return ret;
	}

	ret = vio_iommu_map(&p_hw_ctx->pdev->dev, &p_hw_ctx->aid_mec.cdma_buffer);
	if (ret < 0) {
		if (p_hw_ctx->aid_mec.cdma_buffer.ion_alloced != 0u) {
			vio_ion_free(&p_hw_ctx->aid_mec.cdma_buffer);
		}
		LOG(LOG_ERR, "[hw%d]ion_iommu_map_ion_phys fail, ret = %d", hw_id, ret);
		return ret;
	}
	p_hw_ctx->aid_mec.phy_addr_u64 = p_group_info->info[0].paddr[0];
	p_hw_ctx->aid_mec.phy_addr_map_u32 = p_hw_ctx->aid_mec.cdma_buffer.iommu_paddr[0][0];
	p_hw_ctx->aid_mec.raw_buffer_base_addr = (uint32_t)p_hw_ctx->aid_mec.phy_addr_map_u32;
	p_hw_ctx->aid_mec.out_buffer_base_addr =
	((uint32_t)p_hw_ctx->aid_mec.phy_addr_map_u32 + (ISP_STL_ION_TOTAL_SIZE / 2u));
	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for aid_safety_config_init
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t aid_safety_config_init(uint32_t hw_id)
{
	int32_t ret;
	uint8_t i;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	ret = isp_stl_ecc_init(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]isp_stl_ecc_init fail, ret = %d", hw_id, ret);
		return ret;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is null", hw_id);
		return HB_FAILURE;
	}

	(HB_VOID) memset((HB_VOID *)&p_hw_ctx->aid_mec, 0x00, sizeof(aid_mechanism_config_t));
	(HB_VOID) memset((HB_VOID *)&p_hw_ctx->aid_wrapper, 0x00, sizeof(aid_wrapper_config_t));

	//init aid_mec

	p_hw_ctx->aid_mec.common.callback_fault = aid_fault_callback;
	p_hw_ctx->aid_mec.common.callback_status = aid_status_callback;
	p_hw_ctx->aid_mec.ref_slot_id = TEST_RUNNER_REFERENCE_SLOT_ID;
	p_hw_ctx->aid_mec.isp_base_vaddr = p_hw_ctx->isp_addr.reg_base_vir;
	for (i = 0; i < AID_SAFETY_SLOT_MAX_NUM; i++) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, aid_get_safety_slot_id(i));

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
		p_hw_ctx->aid_mec.slots[i].slot_cdma_vaddr = p_hw_ctx->isp_addr.cdma_slot_start_vir
							     + (aid_get_safety_slot_id(i)
							          * (LEN_ADDR_ISP + LEN_ADDR_META));

		p_hw_ctx->aid_mec.slots[i].slot_cdma_phy_addr = p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32
								+ LEN_ADDR_ISP
								+ (aid_get_safety_slot_id(i)
								    * (LEN_ADDR_ISP + LEN_ADDR_META));
	}
	p_hw_ctx->aid_mec.aid_mec_init = (bool)HB_TRUE;

	//init aid_wrapper
	p_hw_ctx->aid_wrapper.common.callback_fault = aid_fault_callback;
	p_hw_ctx->aid_wrapper.common.callback_status = aid_status_callback;
	p_hw_ctx->aid_wrapper.reg_base_addr = p_hw_ctx->isp_addr.reg_base_vir;
	p_hw_ctx->aid_wrapper.aid_wrapper_cfg_init = (bool)HB_TRUE;

	p_hw_ctx->power_bist_status = SAFETY_STATUS_BUTT;
	p_hw_ctx->runtime_bist_status = SAFETY_STATUS_BUTT;

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for aid_safety_config_deinit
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
int32_t aid_safety_config_deinit(uint32_t hw_id)
{
	int32_t ret;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	ret = isp_stl_ecc_exit(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]isp_stl_ecc_exit fail, ret = %d", hw_id, ret);
		return ret;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	vio_iommu_unmap(&p_hw_ctx->pdev->dev, &p_hw_ctx->aid_mec.cdma_buffer);

	if (p_hw_ctx->aid_mec.cdma_buffer.ion_alloced != 0u)
		vio_ion_free(&p_hw_ctx->aid_mec.cdma_buffer);

	memset(&p_hw_ctx->aid_mec, 0x00, sizeof(aid_mechanism_config_t));
	memset(&p_hw_ctx->aid_wrapper, 0x00, sizeof(aid_wrapper_config_t));

	p_hw_ctx->power_bist_status = SAFETY_STATUS_BUTT;
	p_hw_ctx->runtime_bist_status = SAFETY_STATUS_BUTT;

	LOG_PR_INFO("[hw%d]aid_safety_config_deinit", hw_id);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief Description for aid_wrapper_mec_config
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: ref_slot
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t aid_wrapper_mec_config(uint32_t hw_id, uint32_t ref_slot)
{
	aid_error_t res;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	p_hw_ctx->aid_mec.ref_slot_id = ref_slot;
	p_hw_ctx->handshake_loop = 0;
	if (SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status) {
		LOG(LOG_WARNING, "[hw%d]runtime_bist_status was started", hw_id);

		p_hw_ctx->runtime_bist_status = SAFETY_STATUS_DOWN;
		isp_stl_deinit(hw_id);
	}

	if (((bool)HB_FALSE == p_hw_ctx->aid_wrapper.aid_wrapper_cfg_init) ||
	    ((bool)HB_FALSE == p_hw_ctx->aid_mec.aid_mec_init)) {
		LOG(LOG_ERR, "[hw%d]aid_wrapper_cfg_init = %d aid_mec_init = %d", hw_id,
		    p_hw_ctx->aid_wrapper.aid_wrapper_cfg_init, p_hw_ctx->aid_mec.aid_mec_init);

		return HB_FAILURE;
	}

	res = aid_wrp_reg_start(hw_id, &p_hw_ctx->aid_wrapper);
	if (AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_wrp_reg_start fail res = %d", hw_id, res);

		return HB_FAILURE;
	}

	res = aid_mec_init(hw_id, &p_hw_ctx->aid_mec);
	if (AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_mec_init fail res = %d", hw_id, res);

		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_post_tests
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_stl_post_tests(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	int32_t res = HB_SUCCESS;
	uint32_t mcfe_status;
	uint32_t sched_status;
	uint32_t iterations = 0u;
	aid_event_data_t evt_data;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (aid_safety_powerbist_buffer_alloc(hw_id) != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d]aid_safety_powerbist_buffer_alloc failed", hw_id);
		return HB_FAILURE;
	}

	mcfe_status = acamera_frontend_interrupts_mcfe_status_read(phy_addr_isp(hw_id));
	acamera_frontend_interrupts_mcfe_clear_write(phy_addr_isp(hw_id), mcfe_status);

	res = aid_wrapper_mec_config(hw_id, DS_REF_SAFETY_SLOT_ID);
	if ((int32_t)AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_wrapper_mec_config fail res = %d", hw_id, res);
		aid_mec_post_stop(hw_id);
		aid_wrp_reg_stop(hw_id);
		aid_mec_deinit(hw_id);

		while (iterations < ISP_MAGIC_6) {
			sched_status = acamera_frontend_mcfe_scheduler_status_read(phy_addr_isp(hw_id));
			if (sched_status == (uint32_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_IDLE) {
				break;
			}
			osal_msleep(1);
			iterations++;
		}
		LOG_PR_INFO("[hw%d]sched_status=%#x, cnt=%d", p_hw_ctx->hw_id, sched_status, iterations);
		if (p_hw_ctx->aid_mec.cdma_buffer.ion_alloced != 0u && iterations != ISP_MAGIC_6) {
			vio_ion_free(&p_hw_ctx->aid_mec.cdma_buffer);
		}

		return res;
	}

	res = (int32_t)aid_mec_post_start(hw_id, (1u << (uint32_t)AID_MOD_CPC) | (1u << (uint32_t)AID_MOD_MOB) | (1u << (uint32_t)AID_MOD_FIT));
	if ((int32_t)AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_mec_post_start: %d, is fail", hw_id, res);
		aid_mec_post_stop(hw_id);
		aid_wrp_reg_stop(hw_id);
		aid_mec_deinit(hw_id);
		return res;
	}

	osal_msleep(1);

	mcfe_status = acamera_frontend_interrupts_mcfe_status_read(phy_addr_isp(hw_id));
	acamera_frontend_interrupts_mcfe_clear_write(phy_addr_isp(hw_id), mcfe_status);
	LOG_PR_INFO("[hw%d]mcfe_status= %#x", p_hw_ctx->hw_id, mcfe_status);

	if (ISP_SLOT_12_FIELD_MASK == (mcfe_status & ISP_SLOT_12_FIELD_MASK)) {
		evt_data.port_id = 0;
		res = (int32_t)aid_mec_process_event(hw_id, AID_EVT_EOF_BE, aid_get_safety_slot_id(ISP_MOB_POST_SAFETY_SLOT_INDEX), &evt_data);
		if (HB_SUCCESS != res) {
			LOG_PR_INFO("[hw%d][slot%d]aid_mec_process_event res = %d",
				    hw_id, aid_get_safety_slot_id(ISP_MOB_POST_SAFETY_SLOT_INDEX), res);
		}
	}

	aid_mec_post_stop(hw_id);
	aid_wrp_reg_stop(hw_id);
	aid_mec_deinit(hw_id);
	return res;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_deinit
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
int32_t isp_stl_deinit(uint32_t hw_id)
{
	uint32_t i;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	for (i = AID_SAFETY_SLOT_START_ID; i < (AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM); i++) {

		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null", hw_id, i);

			return HB_FAILURE;
		}

		p_isp_ctx->slot_init = HB_FALSE;
		p_isp_ctx->slot_start = HB_FALSE;
	}

	aid_wrp_reg_stop(hw_id);
	aid_mec_deinit(hw_id);

	(HB_VOID)isp_stl_ecc_enable(hw_id, 0);

	p_hw_ctx->handshake_loop = 0;
	p_hw_ctx->runtime_bist_status = SAFETY_STATUS_DOWN;

	LOG_PR_INFO("[hw%d] isp_stl_deinit done", hw_id);

	return HB_SUCCESS;
}


/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_init
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: ref_slot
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
void isp_stl_init(uint32_t hw_id, uint32_t ref_slot)
{
	uint32_t i;
	int32_t res;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	HB_BOOL bFault = HB_FALSE;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return;
	}

	res = aid_wrapper_mec_config(hw_id, ref_slot);
	if ((int32_t)AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_wrapper_mec_config fail res = %d", hw_id, res);

		return;
	}

	res = (int32_t)aid_mec_runtime_start(hw_id, (1u << (uint32_t)AID_MOD_TLB) | ( 1u << (uint32_t)AID_MOD_MOB ) | (1u << (uint32_t)AID_MOD_MCC));
	if ((int32_t)AID_SUCCESS != res) {
		LOG(LOG_ERR, "[hw%d]aid_mec_runtime_start fail res = %d", hw_id, res);

		return;
	}

	for (i = AID_SAFETY_SLOT_START_ID; i < (AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM); i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null", hw_id, i);

			return;
		}

		p_isp_ctx->slot_init = HB_TRUE;
		p_isp_ctx->slot_start = HB_TRUE;
	}

	isp_stl_ecc_check_fault_status(hw_id, &bFault, HB_TRUE);
	if (HB_TRUE == bFault) {
		LOG(LOG_WARNING, "[hw%d] fault was happened", hw_id);
	}

	(HB_VOID)isp_stl_ecc_enable(hw_id, 1u);

	p_hw_ctx->runtime_bist_status = SAFETY_STATUS_START;
}
