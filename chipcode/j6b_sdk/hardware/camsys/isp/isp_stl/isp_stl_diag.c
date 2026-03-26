/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <hobot_diag_id.h>
#include <hobot_diag.h>

#include "acamera_logger.h"
#include "isp.h"
#include "isp_supply_driver.h"

#include "isp_stl_diag.h"
#include "isp_stl_common.h"
#include "isp_stl_handle.h"
#include "isp_stl_init.h"

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief check hw id
*
* @param[in] hw_id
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
static int32_t isp_stl_check_hw(uint32_t hw_id)
{
	if (hw_id >= (uint32_t)ISP_IP_MAX) {
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

static uint16_t isp_stl_get_fchm_id(uint32_t hw_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
uint16_t default_fchm_id = ISP_HW3_FCHM_ID;
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
uint16_t default_fchm_id = ISP_HW1_FCHM_ID;
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
uint16_t default_fchm_id = ISP_HW0_FCHM_ID;
#endif

	switch (vio_get_hw_id(hw_id)) {
		case ISP_HW0:
			return ISP_HW0_FCHM_ID;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
		case ISP_HW1:
			return ISP_HW1_FCHM_ID;
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case ISP_HW2:
			return ISP_HW2_FCHM_ID;
		case ISP_HW3:
			return ISP_HW3_FCHM_ID;
#endif
		default:
			LOG(LOG_ERR, "hw_id %d, is invaild, it must below ISP_IP_MAX %d", hw_id, ISP_IP_MAX);
			return default_fchm_id;
	}
}
#ifdef __linux__
static uint16_t isp_stl_get_module_id(uint32_t hw_id)
#elif defined(__QNX__)
uint16_t isp_stl_get_module_id(uint32_t hw_id)
#endif
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	uint16_t default_module_id = (uint16_t)ModuleId_Isp3;
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	uint16_t default_module_id = (uint16_t)ModuleId_Isp1;
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	uint16_t default_module_id = (uint16_t)ModuleId_Isp0;
#endif

#ifdef __linux__
	switch (vio_get_hw_id(hw_id)) {
#elif defined(__QNX__)
	switch (hw_id) {
#endif
		case ISP_HW0:
			return (uint16_t)ModuleId_Isp0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
		case ISP_HW1:
			return (uint16_t)ModuleId_Isp1;
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		case ISP_HW2:
			return (uint16_t)ModuleId_Isp2;
		case ISP_HW3:
			return (uint16_t)ModuleId_Isp3;
#endif
		default:
			LOG(LOG_ERR, "hw_id %d, is invaild, it must below ISP_IP_MAX %d", hw_id, ISP_IP_MAX);
			return default_module_id;
	}
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief diag report fault
*
* @param[in] hw_id
* @param[in] slot_id
* @param[in] isp_fault
* @param[in] module_id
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
int32_t isp_stl_diag_report_fault(uint32_t hw_id, uint32_t slot_id, uint32_t isp_fault, aid_module_t module_id)
{
	int32_t ret;
	struct fchm_info info = {0};
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	payload[0] = (uint8_t)slot_id;
	payload[1] = (uint8_t)module_id;
	payload[2] = (uint8_t)(isp_fault / 100u);
	payload[3] = (uint8_t)(isp_fault % 100u);

#ifdef __linux__
	LOG(LOG_WARNING, "[hw%d][slot%d]isp_fault = %d, name:%-64s", hw_id, slot_id, isp_fault,
	    fault_status_to_str(isp_fault));
#endif

	info.fchm_id = isp_stl_get_fchm_id(hw_id);
	info.fchm_err_code = ISP_FCHM_ERR_CODE_FAULT;
	ret = diag_send_event_hardware_payload(isp_stl_get_module_id(hw_id), (uint16_t)EventId_HardwareStatusErr,
				   (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info, payload);
	if (ret != 0) {
#ifdef __linux__
		LOG(LOG_ERR, "[hw%d][slot%d]diagnose_send_event fail ret = %d, isp_fault = %d", hw_id,
		    slot_id, ret, isp_fault);
#endif
	}

	ret = diag_send_event_hardware(isp_stl_get_module_id(hw_id), (uint16_t)EventId_HardwareStatusErr,
				   (uint8_t)NCF_LEVEL, (uint8_t)EventStaSuccess, &info);
	if (ret != 0) {
#ifdef __linux__
		LOG(LOG_ERR, "[hw%d][slot%d]diagnose send EventStaSuccess fail ret = %d, isp_fault = %d", hw_id,
		    slot_id, ret, isp_fault);
#endif
	}

	return HB_SUCCESS;
}


/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief diag selfcheck cb
*
* @param[in] dev
* @param[in] cb_info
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
static int32_t isp_stl_diag_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	uint32_t hw_id;
	int32_t ret;
	HB_BOOL bFault;
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	hw_id = *(uint32_t *)dev;
	ret = isp_stl_check_hw(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return HB_FAILURE;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}
	osal_sema_init(&p_hw_ctx->selftest_sem, 0);

	ret = vio_hw_resource_get(p_hw_ctx->vps_device[0].vresource);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]vio_hw_resource_get fail, ret = %d", hw_id, ret);
		return HB_FAILURE;
	}

	(HB_VOID)isp_stl_ecc_check_fault_status(hw_id, &bFault, HB_TRUE);
	if(HB_TRUE == bFault) {
		LOG(LOG_NOTICE, "[hw%d]bFault = %d", hw_id, bFault);
	}

	ret = isp_stl_ecc_selftest(hw_id);
	if ( HB_SUCCESS != ret) {
		vio_hw_resource_put(p_hw_ctx->vps_device[0].vresource);
		LOG(LOG_ERR, "[hw%d]isp_stl_ecc_selftest is fail", hw_id);
		return HB_FAILURE;
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	vio_reset_control(ISP_MODULE, hw_id, "isp_rst");
#endif

	(HB_VOID)isp_stl_post_tests(hw_id);

	vio_hw_resource_put(p_hw_ctx->vps_device[0].vresource);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief diag selfcheck clear cb
*
* @param[in] dev
* @param[in] cb_info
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
static int32_t isp_stl_diag_selfcheck_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	uint32_t hw_id;
	int32_t ret;
	struct fchm_info info;
	HB_BOOL bFault;
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	hw_id = *(uint32_t *)dev;
	ret = isp_stl_check_hw(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return HB_FAILURE;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	ret = isp_stl_ecc_check_fault_status(hw_id, &bFault, HB_FALSE);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]isp_stl_ecc_check_fault_status is fail", hw_id);
		return HB_FAILURE;
	}

	LOG(LOG_NOTICE, "[hw%d]selfcheck_clear[fchm_id%d][fchm_err_code%d][fchm_fault_sequence%d][bFault%d]",
			  hw_id,
			  cb_info->fchm_err.fchm_id,
			  cb_info->fchm_err.fchm_err_code,
			  cb_info->fchm_err.fchm_fault_sequence,
			  bFault);

	if (HB_FALSE == bFault) {
		info.fchm_id = cb_info->fchm_err.fchm_id;
		info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
		info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
		ret = diag_send_event_hardware(isp_stl_get_module_id(hw_id),
						  (uint16_t)EventId_HardwareStatusErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info);
	}

	osal_sema_up(&p_hw_ctx->selftest_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief isp_stl_diag_fusa_handler_cb
*
* @param[in] dev
* @param[in] cb_info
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
static int32_t isp_stl_diag_fusa_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info info;
	int32_t ret = 0;
	uint32_t hw_id;
	HB_BOOL bFault;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	hw_id = *(uint32_t *)dev;
	ret = isp_stl_check_hw(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return HB_FAILURE;
	}

	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	/* send EventStaFail */
	ret = diag_send_event_hardware(isp_stl_get_module_id(hw_id),
	      (uint16_t)EventId_HardwareStatusErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info);
	if (HB_SUCCESS != ret) {
		LOG( LOG_ERR,"[hw%d]Sample stl send event fail", hw_id);
	}

	/* clear status */
	ret = isp_stl_ecc_check_fault_status(hw_id, &bFault, HB_FALSE);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]isp_stl_ecc_check_fault_status is fail", hw_id);
		return HB_FAILURE;
	}

	LOG(LOG_NOTICE,"[hw%d]fusa_handler[fchm_id%d][fchm_err_code%d][fchm_fault_sequence%d][bFault%d]",
			  hw_id,
			  cb_info->fchm_err.fchm_id,
			  cb_info->fchm_err.fchm_err_code,
			  cb_info->fchm_err.fchm_fault_sequence,
			  bFault);

	/* send EventStaSuccess */
	ret = diag_send_event_hardware(isp_stl_get_module_id(hw_id),
	      (uint16_t)EventId_HardwareStatusErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaSuccess, &info);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR,"[hw%d]stl send event fail bFault = %d", hw_id, bFault);
	}

	return ret;
}

/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief isp_stl_diag_inject_cb
*
* @param[in] dev
* @param[in] cb_info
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
static int32_t isp_stl_diag_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret;
	uint32_t hw_id;
	HB_BOOL bFault;
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;
	uint32_t cnt = 3;
	uint64_t flags;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	hw_id = *(uint32_t *)dev;
	ret = isp_stl_check_hw(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return HB_FAILURE;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	ret = vio_hw_resource_get(p_hw_ctx->vps_device[0].vresource);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]vio_hw_resource_get fail, ret = %d", hw_id, ret);
		return HB_FAILURE;
	}

	(HB_VOID)isp_stl_ecc_check_fault_status(hw_id, &bFault, HB_TRUE);
	if(HB_TRUE == bFault) {
		LOG(LOG_NOTICE, "[hw%d]bFault = %d", hw_id, bFault);
	}

	while (HB_FALSE != p_hw_ctx->inject_enable) {
		if (0u == cnt) {
			LOG(LOG_ERR, "[hw%d] wait pre inject over timeout", hw_id);
			break;
		}
		osal_usleep(500);
		cnt--;
	}

	osal_raw_spin_lock_irqsave(&p_hw_ctx->spinlock_inject, &flags);

	p_hw_ctx->inject_enable = HB_TRUE;
	ret = isp_stl_ecc_injection(hw_id, cb_info->fchm_err.fchm_err_code);
	if (HB_SUCCESS != ret){
		p_hw_ctx->inject_enable = HB_FALSE;
		osal_raw_spin_unlock_irqrestore(&p_hw_ctx->spinlock_inject, &flags);
		vio_hw_resource_put(p_hw_ctx->vps_device[0].vresource);
		LOG(LOG_ERR, "[hw%d]fchm_err_code = %d, isp_stl_ecc_injection fail",
				  hw_id,
				  cb_info->fchm_err.fchm_err_code);
		return ret;
	}
	osal_raw_spin_unlock_irqrestore(&p_hw_ctx->spinlock_inject, &flags);

	vio_hw_resource_put(p_hw_ctx->vps_device[0].vresource);

	return HB_SUCCESS;
}

/** @Requirement ID {SYSSW-S61E04C01-0061} */
/**
* @NO{S08E05C01U}
* @ASIL{B}
* @brief isp_stl_diag_periodic_check_cb
*
* @param[in] dev
* @param[in] cb_info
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t isp_stl_diag_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret;
	uint32_t hw_id;
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;
	uint32_t isp_version;
#ifdef __QNX__
	uint32_t mask[ISP_ECC_CPE_TOP_STATUS_NUM];
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	uint32_t mask_default[ISP_ECC_CPE_TOP_STATUS_NUM] = {0x1eu, 0x1fffu, 0xffffffffu, 0xffffffffu,
		0xffffffffu, 0x1fffu, 0xffffffffu, 0xffffffffu, 0xffffffffu};
#else
	uint32_t mask_default[ISP_ECC_CPE_TOP_STATUS_NUM] = {0x0u, 0x1fffu, 0xffffffffu, 0xffffffffu,
		0xffffffffu, 0x1fffu, 0xffffffffu, 0xffffffffu, 0xffffffffu};
#endif
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_02
	hw_id = *(uint32_t *)dev;
	ret = isp_stl_check_hw(hw_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return HB_FAILURE;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_sem, SOFT_OPEN_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d]get hw_sem is timeout", hw_id);
		return HB_FAILURE;
	}

	if (0 == osal_atomic_read(&p_hw_ctx->isp_open_cnt)) {
		osal_sema_up(&p_hw_ctx->hw_sem);
		return HB_SUCCESS;
	}

	isp_version = acamera_isp_id_version_read(phy_addr_isp(hw_id));
	if (ISP_VERSION != isp_version) {
		osal_sema_up(&p_hw_ctx->hw_sem);
		LOG(LOG_ERR, "[hw%d]isp_stl_diag_periodic_check_cb fail", hw_id);
		return HB_FAILURE;
	} else {
		LOG(LOG_NOTICE, "[hw%d]isp_stl_diag_periodic_check_cb is ok", hw_id);
	}
#ifdef __QNX__
	mask[0] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask0));
	mask[1] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask1));
	mask[2] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask2));
	mask[3] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask3));
	mask[4] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask4));
	mask[5] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask5));
	mask[6] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask6));
	mask[7] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask7));
	mask[8] = ioread32((HB_VOID *)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_mask8));
	for (uint32_t i = 0u; i < ISP_ECC_CPE_TOP_STATUS_NUM; i++) {
		if (mask[i] != mask_default[i]) {
			osal_sema_up(&p_hw_ctx->hw_sem);
			LOG(LOG_ERR, "[hw%d]isp_stl_diag_periodic_check_cb mask%u fail, mask=0x%x default=0x%x",
					hw_id, i, mask[i], mask_default[i]);
			diag_send_event_software(isp_stl_get_module_id(hw_id), (uint16_t)EventId_MaskRegErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
			return DIAG_PERIODIC_CHECK_MASK_INVALID;
		}
	}
#endif

	osal_sema_up(&p_hw_ctx->hw_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_diagnose_register
* @param[in] hw_id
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
int32_t isp_stl_diagnose_register(uint32_t hw_id)
{
	int32_t ret = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	struct diag_fusa_register register_info;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	register_info.module_id = isp_stl_get_module_id(hw_id);
	register_info.selfcheck_cb = isp_stl_diag_selfcheck_cb;
	register_info.clear_cb = isp_stl_diag_selfcheck_clear_cb;
	register_info.fusa_handler_cb = isp_stl_diag_fusa_handler_cb;
	register_info.inject_cb = isp_stl_diag_inject_cb;
	register_info.periodic_check_cb = isp_stl_diag_periodic_check_cb;
	register_info.data = &p_hw_ctx->hw_id;

	(void)diag_set_stl_location(isp_stl_get_module_id(hw_id), (int8_t)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&register_info);
	if (ret) {
		LOG(LOG_ERR, "[hw%d]diag_fusa_func_register fail, ret = %d", hw_id, ret);
		return HB_FAILURE;
	}

	LOG_PR_INFO("[hw%d]hobot isp diagnose register", hw_id);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_diagnose_unregister
*
* @param[in] hw_id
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
int32_t isp_stl_diagnose_unregister(uint32_t hw_id)
{
	int32_t ret = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	ret = diag_fusa_func_unregister(isp_stl_get_module_id(hw_id));
	if (ret < 0) {
		LOG(LOG_ERR, "[hw%d]isp diag_fusa_func_unregister fail, ret(%d)", hw_id, ret);
		return ret;
	}

	return HB_SUCCESS;
}
