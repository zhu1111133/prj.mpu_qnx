/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "isp_stl_ecc.h"

#include "hb_comm_isp.h"
#include "acamera_logger.h"
#include "isp.h"
#include "isp_supply_driver.h"

#define ISP_SELFCHECK_NUM (30u)
#define ISP_SELFCHECK_ELELEMT (2u)

//offset value
static uint32_t selfcheck_array[ISP_SELFCHECK_NUM][ISP_SELFCHECK_ELELEMT] = {
	{0x6c + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*51*/
	{0x6c + ISP_ECC_MASK_OFFSET, 0xfffffffb}, /*52*/
	{0x6c + ISP_ECC_MASK_OFFSET, 0xfffffff7}, /*53*/
	{0x6c + ISP_ECC_MASK_OFFSET, 0xffffffef}, /*54*/
	{0x60 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*55*/
	{0x60 + ISP_ECC_MASK_OFFSET, 0xffffffef}, /*56*/
	{0x60 + ISP_ECC_MASK_OFFSET, 0xffffefff}, /*57*/
	{0x60 + ISP_ECC_MASK_OFFSET, 0xffefffff}, /*58*/
	{0x54 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*59*/
	{0x54 + ISP_ECC_MASK_OFFSET, 0xfffffffb}, /*60*/
	{0x54 + ISP_ECC_MASK_OFFSET, 0xffffffef}, /*61*/
	{0x48 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*62*/
	{0x48 + ISP_ECC_MASK_OFFSET, 0xfffffeff}, /*63*/
	{0x48 + ISP_ECC_MASK_OFFSET, 0xfffffbff}, /*64*/
	{0x9c + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*65*/
	{0x9c + ISP_ECC_MASK_OFFSET, 0xfffffffb}, /*66*/
	{0x9c + ISP_ECC_MASK_OFFSET, 0xfffffff7}, /*67*/
	{0x9c + ISP_ECC_MASK_OFFSET, 0xffffffef}, /*68*/
	{0x90 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*69*/
	{0x90 + ISP_ECC_MASK_OFFSET, 0xffffffef}, /*70*/
	{0x90 + ISP_ECC_MASK_OFFSET, 0xffffefff}, /*71*/
	{0x90 + ISP_ECC_MASK_OFFSET, 0xffefffff}, /*72*/
	{0x84 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*73*/
	{0x84 + ISP_ECC_MASK_OFFSET, 0xfffffffb}, /*74*/
	{0x84 + ISP_ECC_MASK_OFFSET, 0xfffffff7}, /*75*/
	{0x78 + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*76*/
	{0x78 + ISP_ECC_MASK_OFFSET, 0xfffffeff}, /*77*/
	{0x78 + ISP_ECC_MASK_OFFSET, 0xfffffbff}, /*78*/
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	{0x3c + ISP_ECC_MASK_OFFSET, 0xfffffffd}, /*79 revered, excluse injection and selftest, isp hardware ip*/
	{0x3c + ISP_ECC_MASK_OFFSET, 0xfffffffd}, /*80*/
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	{0x3c + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*79*/
	{0x3c + ISP_ECC_MASK_OFFSET, 0xfffffffe}, /*80 revered, excluse injection and selftest, isp hardware ip*/
#endif
};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static uint32_t selfcheck_array_top[1][ISP_SELFCHECK_ELELEMT] = {
	{0x3c + ISP_ECC_MASK_OFFSET, 0xfffffffd}, /*81*/
};
#endif

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_selftest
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
int32_t isp_stl_ecc_selftest(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_ipe_vir->password);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_top_vir->password);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	iowrite32(selfcheck_array_top[0][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
				             + (uint64_t)selfcheck_array_top[0][0]));

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	iowrite32(~selfcheck_array_top[0][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
				             + (uint64_t)(selfcheck_array_top[0][0] + sizeof(uint32_t))));
	if (0 != osal_sema_down_timeout(&p_hw_ctx->selftest_sem, ISP_SELFTEST_WAIT_MS)) {
		LOG(LOG_WARNING, "[hw%d]get selftest_sem timeout, axi chk", hw_id);
	}
	//unmask cpe sysreg fault
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	iowrite32(ISP_ECC_MISSION_INT_MASK0, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
							+ (uint64_t)selfcheck_array_top[0][0]));
#endif

	for (i = 0; i < (ISP_SELFCHECK_NUM - 1u) ; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(selfcheck_array[i][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
				             + (uint64_t)selfcheck_array[i][0]));

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(~selfcheck_array[i][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
				             + (uint64_t)(selfcheck_array[i][0] + sizeof(uint32_t))));

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		LOG(LOG_NOTICE, "[hw%d]selftest[%#x]u32Value = %#x, ~u32Value = %#x, i = %d", hw_id,
				(uint32_t)(((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
				+ (uint64_t)selfcheck_array[i][0]) & ISP_HALF_WORD_MASK),
				selfcheck_array[i][1],
				~selfcheck_array[i][1], i);

		if (0 != osal_sema_down_timeout(&p_hw_ctx->selftest_sem, ISP_SELFTEST_WAIT_MS)) {
			LOG(LOG_WARNING, "[hw%d]get selftest_sem timeout, i = %d", hw_id, i);
		}

		/*mask int*/
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		if (ISP_ECC_MISSION_INT_MASK0_OFFSET != selfcheck_array[i][0]) {
			iowrite32(ISP_WORD_MASK, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
							+ (uint64_t)selfcheck_array[i][0]));
		} else {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
			iowrite32(ISP_ECC_MISSION_INT_MASK0, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
						+ (uint64_t)selfcheck_array[i][0]));
		}
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_check_fault_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: bFault
* @param[in] TmpIn: enLog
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
int32_t isp_stl_ecc_check_fault_status(uint32_t hw_id, HB_BOOL *bFault, HB_BOOL enLog)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i;
	uint32_t u32Value;

	*bFault = HB_FALSE;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
#ifdef __linux__
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
#endif
		return HB_FAILURE;
	}

	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_ipe_vir->password);

	for(i = 0; i < ISP_ECC_CPE_TOP_STATUS_NUM; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		u32Value = ioread32((HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_status0)
			             + (uint64_t)REG_OFFSET * i * sizeof(uint32_t)));

		if (0u != u32Value) {
			*bFault = HB_TRUE;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
#ifdef __linux__
			LOG((enLog == HB_TRUE) ? LOG_WARNING : LOG_NOTICE, "[hw%d]status[%#x]:%#x", hw_id,
			    (uint32_t)(((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_status0)
			    + (uint64_t)REG_OFFSET * i * sizeof(uint32_t)) & ISP_HALF_WORD_MASK),
			    u32Value);
#endif

			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],	## violation reason SYSSW_V_18.1_03
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
			iowrite32(u32Value, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->isp_mission_int_status0)
				  + (uint64_t)REG_OFFSET * i * sizeof(uint32_t)));
		}
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_top_vir->password);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	u32Value = ioread32((HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->isp_mission_int_status0)));

	if (0u != u32Value) {
		*bFault = HB_TRUE;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
#ifdef __linux__
		LOG((enLog == HB_TRUE) ? LOG_WARNING : LOG_NOTICE, "[hw%d]status[%#x]:%#x", hw_id,
			    (uint32_t)(((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->isp_mission_int_status0)
			    + (uint64_t)REG_OFFSET * i * sizeof(uint32_t)) & ISP_HALF_WORD_MASK),
			    u32Value);
#endif

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],	## violation reason SYSSW_V_18.1_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(u32Value, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->isp_mission_int_status0)));
	}
#endif

	if (HB_TRUE == p_hw_ctx->inject_enable) {
		p_hw_ctx->inject_enable = HB_FALSE;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_injection
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: fchm_err_code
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
int32_t isp_stl_ecc_injection(uint32_t hw_id, uint16_t fchm_err_code)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint16_t index;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
#ifdef __linux__
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
#endif
		return HB_FAILURE;
	}

	if (fchm_err_code < ISP_FCHM_ERR_CODE_ANTIFOG_LATENT
	    || fchm_err_code > ISP_FCHM_ERR_CODE_AXI_CHK
	    || ISP_FCHM_ERR_CODE_FAULT == fchm_err_code) {
#ifdef __linux__
		LOG(LOG_ERR, "[hw%d]fchm_err_code = %d, is illegal param", hw_id, fchm_err_code);
#endif
		return HB_FAILURE;
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (fchm_err_code == ISP_FCHM_ERR_CODE_AXI_CHK) {
		iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_top_vir->password);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(selfcheck_array_top[0][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
			             + (uint64_t)selfcheck_array_top[0][0]));
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(~selfcheck_array_top[0][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
			             + (uint64_t)(selfcheck_array_top[0][0] + sizeof(uint32_t))));
		osal_udelay(500);
		//unmask cpe sysreg fault
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
		iowrite32(ISP_ECC_MISSION_INT_MASK0, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_top_vir->password)
				     + (uint64_t)selfcheck_array_top[0][0]));
		return HB_SUCCESS;
	}
#endif
	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_ipe_vir->password);

	index = fchm_err_code - (uint16_t)ISP_FCHM_ERR_CODE_ANTIFOG_LATENT;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	iowrite32(selfcheck_array[index][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
			             + (uint64_t)selfcheck_array[index][0]));

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	iowrite32(~selfcheck_array[index][1], (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
			             + (uint64_t)(selfcheck_array[index][0] + sizeof(uint32_t))));

#ifdef __linux__
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	LOG(LOG_NOTICE, "[hw%d]inject[%#x]u32Value = %#x, ~u32Value = %#x, index = %d", hw_id,
			(uint32_t)(((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
			+ (uint64_t)selfcheck_array[index][0]) & ISP_HALF_WORD_MASK),
			selfcheck_array[index][1],
			~selfcheck_array[index][1], index);
#endif
	osal_udelay(500);

	/*mask int*/
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_01
	if (ISP_ECC_MISSION_INT_MASK0_OFFSET != selfcheck_array[index][0]) {
		iowrite32(ISP_WORD_MASK, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
			             + (uint64_t)selfcheck_array[index][0]));
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
		iowrite32(ISP_ECC_MISSION_INT_MASK0, (HB_VOID *)((uint64_t)(&p_hw_ctx->isp_addr.isp_ipe_vir->password)
				     + (uint64_t)selfcheck_array[index][0]));
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_enable
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: ecc_enable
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
int32_t isp_stl_ecc_enable(uint32_t hw_id, uint8_t ecc_enable)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_fusa_ctrl_0_u isp_fusa_ctrl_0;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_ipe_vir->password);

	isp_fusa_ctrl_0.u32Value = 0;
	isp_fusa_ctrl_0.parity_decoder_enable = ecc_enable;
	iowrite32(isp_fusa_ctrl_0.u32Value, &p_hw_ctx->isp_addr.isp_ipe_vir->isp_fusa_ctrl_0);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	iowrite32(ISP_ECC_CPE_TOP_PWD, &p_hw_ctx->isp_addr.isp_top_vir->password);
	isp_fusa_ctrl_0.u32Value = 0;
	isp_fusa_ctrl_0.parity_decoder_enable = ecc_enable;
	iowrite32(isp_fusa_ctrl_0.u32Value, &p_hw_ctx->isp_addr.isp_top_vir->isp_fusa_ctrl_0);
#endif
	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_init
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
int32_t isp_stl_ecc_init(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if(0u != p_hw_ctx->isp_addr.phy_addr_ipe) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_hw_ctx->isp_addr.isp_ipe_vir = (isp_stl_ecc *)osal_iomap((uint64_t)p_hw_ctx->isp_addr.phy_addr_ipe
		                                  + ISP_ECC_CPE_TOP_OFFSET, 0x1000);
		if (HB_NULL == p_hw_ctx->isp_addr.isp_ipe_vir) {
			LOG(LOG_ERR, "[hw%d]isp_ipe_vir = %pK, is null", hw_id, p_hw_ctx->isp_addr.isp_ipe_vir);
			return HB_FAILURE;
		}
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if(0u != p_hw_ctx->isp_addr.phy_addr_top) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_hw_ctx->isp_addr.isp_top_vir = (isp_stl_ecc *)osal_iomap((uint64_t)p_hw_ctx->isp_addr.phy_addr_top
		                                  + ISP_ECC_CPE_TOP_OFFSET, 0x1000);
	}
	LOG_PR_INFO("[hw%d]isp_top_vir = %pK", hw_id, p_hw_ctx->isp_addr.isp_top_vir);
#endif

	LOG_PR_INFO("[hw%d]isp_ipe_vir = %pK", hw_id, p_hw_ctx->isp_addr.isp_ipe_vir);

	return HB_SUCCESS;
}

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for isp_stl_ecc_exit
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
int32_t isp_stl_ecc_exit(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (HB_NULL != p_hw_ctx->isp_addr.isp_ipe_vir) {
		osal_iounmap(p_hw_ctx->isp_addr.isp_ipe_vir);
		p_hw_ctx->isp_addr.isp_ipe_vir = HB_NULL;
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (HB_NULL != p_hw_ctx->isp_addr.isp_top_vir) {
		osal_iounmap(p_hw_ctx->isp_addr.isp_top_vir);
		p_hw_ctx->isp_addr.isp_top_vir = HB_NULL;
	}
#endif
	return HB_SUCCESS;
}
