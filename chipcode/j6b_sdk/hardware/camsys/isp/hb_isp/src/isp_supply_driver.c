/**
 * @file: isp_supply_driver.c
 * @
 * @NO{S08E01C07}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include "acamera_logger.h"


#include "isp_supply_driver.h"
#include "hb_comm_isp.h"
#include "acamera_command_api.h"
#include "isp_drv.h"
#include "acamera_command_api_impl.h"
#include "awb_statistics.h"
#include "ae_statistics.h"
#include "ae5bin_statistics.h"
#include "isp_context.h"
#include "isp_frameid.h"
#include "module_ctrl.h"
#include "hobot_sensor_iq_api.h"
#include "pixel_consistency.h"
#include "acamera_frontend_config.h"
#include "system_chardev.h"

isp_fw_ctx_t g_isp_fw_ctx = { 0 };

#define RUN_AE_ALOG_COMMAND_ID_NUM (5u)
static struct application_command_impl_with_id_s application_run_ae_alog[RUN_AE_ALOG_COMMAND_ID_NUM] = {
	{ (uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_EXPOSURE, "TSYSTEM SYSTEM_MANUAL_EXPOSURE" },
	{ (uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_INTEGRATION_TIME, "TSYSTEM SYSTEM_MANUAL_INTEGRATION_TIME" },
	{ (uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_SENSOR_ANALOG_GAIN, "TSYSTEM SYSTEM_MANUAL_SENSOR_ANALOG_GAIN" },
	{ (uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_SENSOR_DIGITAL_GAIN, "TSYSTEM SYSTEM_MANUAL_SENSOR_DIGITAL_GAIN" },
	{ (uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_ISP_DIGITAL_GAIN, "TSYSTEM SYSTEM_MANUAL_ISP_DIGITAL_GAIN" },
};

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp isp pipe check function
 *
 * @param[in] uint32_t *isp_pipe: isp pipe id num;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_drv_check_flow_and_pipe(const uint32_t flow_pipe_id)
{
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	if (flow_pipe_id >= (uint32_t)ISP_SOC_SLOTS_MAX) {
		LOG(LOG_ERR, "isp flow_pipe_id %d is invaild ", flow_pipe_id); /*PRQA S 3335*/
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp isp pipe check function
 *
 * @param[in] uint32_t *isp_pipe: isp pipe id num;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_drv_check_sensor_slot(const uint32_t slot_id)
{
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	if (slot_id >= (uint32_t)ISP_IP_SENSOR_SLOTS) {
		LOG(LOG_ERR, "isp slot_id %d is invaild,must be less than ISP_IP_SENSOR_SLOTS(%d)",
			slot_id, ISP_IP_SENSOR_SLOTS);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}


/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp isp pipe check function
 *
 * @param[in] uint32_t *isp_pipe: isp pipe id num;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
HB_BOOL isp_get_start_status(uint32_t flow_id)
{
	int32_t ret;
	uint32_t hw_id, slot_id;
	isp_ctx_t *p_isp_ctx;

	ret = isp_get_hw_id_slot_id(flow_id, &hw_id, &slot_id);
	if (HB_SUCCESS != ret) {
		return HB_FALSE;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		return HB_FALSE;
	}

	return p_isp_ctx->slot_start;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp ctx object via hw_id and isp slot
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
isp_ctx_t *isp_drv_get_ctx(uint32_t hw_id, uint32_t slot_id)
{
	if (hw_id >= (uint32_t)ISP_IP_MAX) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id); /*PRQA S 3335*/
		return (isp_ctx_t *)HB_NULL;
	}

	if (ISP_IP_SLOTS <= slot_id) {
		LOG(LOG_ERR, "[hw%d]slot = %d is invaild, must be less than ISP_IP_SLOTS (%d)",
		    hw_id, slot_id, ISP_IP_SLOTS);
		return (isp_ctx_t *)HB_NULL;
	}

	return (&g_isp_fw_ctx.hw_ctx[hw_id].isp_ctx[slot_id]);
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp fw ctx
 *
 * @param[in] None;
 * @param[out] None;
 *
 * @retval isp_fw_ctx_t: point to isp fw ctx
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
isp_fw_ctx_t *isp_drv_get_fw_ctx(void)
{
	return (&g_isp_fw_ctx);
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp hw ctx via hw id
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[out] None
 *
 * @retval isp_fw_ctx_t: point to isp hw ctx
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
isp_hw_ctx_t *isp_drv_get_hw_ctx(uint32_t hw_id)
{
	if (hw_id >= (uint32_t)ISP_IP_MAX) {
		LOG(LOG_ERR, "[hw%d]Err isp hw_id", hw_id);
		return (isp_hw_ctx_t *)HB_NULL;
	}
	return (&g_isp_fw_ctx.hw_ctx[hw_id]);
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp hw id and isp pipe via flow_id
 *
 * @param[in] uint32_t flow_id: pipeline id;
 * @param[in] uint32_t *isp_pipe: isp pipe id num;
 * @param[out] uint32_t *hw_id: isp hw id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_get_ctx_id(uint32_t isp_pipe, uint32_t *ctx_id)
{
	uint32_t hw_id, slot_id;
	uint32_t max_ctx;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = HB_NULL;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if (HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[isp_pipe%d]p_fw_ctx is = %pK null", isp_pipe, p_fw_ctx);
		return HB_FAILURE;
	}

	hw_id = isp_pipe / ISP_IP_SLOTS;
	slot_id = isp_pipe % ISP_IP_SLOTS;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null pointer", hw_id, slot_id);
		return HB_FAILURE;
	}

	*ctx_id = p_fw_ctx->attach.pipe_attach[isp_pipe].ctx_id;
	max_ctx = p_hw_ctx->vps_device[0].max_ctx;
	if (*ctx_id >= max_ctx) {
		LOG(LOG_DEBUG, "[S%d][C%d]get incorrect", isp_pipe, *ctx_id);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp hw id and slot id via flow_id
 *
 * @param[in] uint32_t flow_id: isp pipeline id;
 * @param[out] uint32_t hw_id: isp hw id num;
 * @param[out] uint32_t slot_id: isp slot id num;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_get_hw_id_slot_id(uint32_t flow_id, uint32_t *hw_id, uint32_t *slot_id)
{
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	int32_t ret;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null", p_fw_ctx);
		return HB_FAILURE;
	}

	ret = isp_drv_check_flow_and_pipe(flow_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "flow_id %d, is invalid", flow_id);
		return ret;
	}

	*hw_id = p_fw_ctx->attach.logic_attach[flow_id].hw_id;
	*slot_id = p_fw_ctx->attach.logic_attach[flow_id].slot_id;

	if (((*hw_id) == (uint32_t)ISP_INVAILD_VALUE) || ((*slot_id) == (uint32_t)ISP_INVAILD_VALUE)) {
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]get failed", *hw_id, *slot_id, flow_id);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get isp hw id and slot id via flow_id
 *
 * @param[in] uint32_t flow_id: isp pipeline id;
 * @param[out] uint32_t hw_id: isp hw id num;
 * @param[out] uint32_t slot_id: isp slot id num;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_get_ctxid_by_flow_id(uint32_t flow_id, uint32_t *ctx_id)
{
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[S%d]p_fw_ctx is = %pK null", flow_id, p_fw_ctx);

		return HB_FAILURE;
	}

	*ctx_id = p_fw_ctx->attach.logic_attach[flow_id].ctx_id;
	if ((*ctx_id) == (uint32_t)ISP_INVAILD_VALUE) {
		LOG_PR_INFO("[S%d][C%d]get incorrect", flow_id, *ctx_id);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get isp pipeline id via isp hw id ctx
 *
 * @param[in] isp_hw_ctx_t *p_hw_ctx: point to isp hw global data;
 * @param[out] uint32_t isp_pipe: isp pipe id;
 * @param[out] uint32_t *flow_id: pipeline id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_get_isp_flow_id(uint32_t hw_id, uint32_t slot_id, uint32_t *flow_id)
{
	int32_t ret;
	uint32_t isp_pipe;
	isp_fw_ctx_t *p_fw_ctx = isp_drv_get_fw_ctx();
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_fw_ctx is = %pK null", hw_id, slot_id, p_fw_ctx);
		return HB_FAILURE;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if ((uint32_t *)HB_NULL == flow_id) {
		LOG(LOG_ERR, "[hw%d][slot%d]flow_id = %pK is null pointer ", hw_id, slot_id, flow_id);
		return -HB_VIO_ISP_NULL_POINTER;
	}
	*flow_id = (uint32_t)ISP_INVAILD_VALUE;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	isp_pipe = hw_id * ((uint32_t)(ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + slot_id;

	ret = isp_drv_check_flow_and_pipe(isp_pipe);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp_pipe = %d, is invaild", hw_id, slot_id, isp_pipe);
		return ret;
	}

	*flow_id = p_fw_ctx->attach.pipe_attach[isp_pipe].flow_id;
	if ((*flow_id) == (uint32_t)ISP_INVAILD_VALUE) {
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]get failed", hw_id, slot_id, *flow_id);
		return HB_FAILURE;
	}
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set isp algo auto mode
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_algo_type_e algo_tpye: alog control type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_algo(uint32_t hw_id, uint32_t slot_id, isp_aglo_info_t *algo_info)
{
	uint8_t u8ret;
	uint32_t ret_value = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t i;

	if ((algo_info->algo_type >= ISP_ALGO_TYPE_BUTT) || (algo_info->opt_mode >= OPT_MODE_BUTT)) {
		LOG(LOG_ERR, "[hw%d][slot%d]not support algo type = %d", hw_id, slot_id, algo_info->algo_type);
		return HB_FAILURE;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	if (algo_info->algo_type == ISP_ALGO_AE) {
		for (i = 0u; i < RUN_AE_ALOG_COMMAND_ID_NUM; i++) {
			u8ret = application_command_impl_with_id(hw_id, slot_id,
								 application_run_ae_alog[i].command_type,
								 application_run_ae_alog[i].command, (uint32_t)algo_info->opt_mode,
								 COMMAND_SET, &ret_value);
			if (u8ret != (uint8_t)HB_SUCCESS) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl algo_info->opt_mode :%d", hw_id,
				    slot_id, p_isp_ctx->flow_id, algo_info->opt_mode);
				return HB_FAILURE;
			}
		}
	} else {
		u8ret = application_command_impl_with_id(hw_id, slot_id, TSYSTEM, SYSTEM_MANUAL_AWB,
							 (uint32_t)algo_info->opt_mode, COMMAND_SET, &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl algo_info->opt_mode :%d", hw_id,
			    slot_id, p_isp_ctx->flow_id, algo_info->opt_mode);
			return HB_FAILURE;
		}
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	p_isp_ctx->run_algo = algo_info->opt_mode;
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get isp algo manual mode
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] isp_algo_type_e algo_tpye: alog control type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_get_algo(uint32_t hw_id, uint32_t slot_id, isp_aglo_info_t *algo_info)
{
	uint32_t i;
	uint8_t u8ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	if ((algo_info->algo_type >= ISP_ALGO_TYPE_BUTT)) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]not support algo type = %d",
			hw_id, slot_id, p_isp_ctx->flow_id, algo_info->algo_type);
		return HB_FAILURE;
	}

	if (algo_info->algo_type == ISP_ALGO_AE) {
		for (i = 0u; i < RUN_AE_ALOG_COMMAND_ID_NUM; i++) {
			u8ret = application_command_impl_with_id(hw_id, slot_id,
								 application_run_ae_alog[i].command_type,
								 application_run_ae_alog[i].command, 0, COMMAND_GET,
								 &algo_info->opt_mode);
			if (u8ret != (uint8_t)HB_SUCCESS) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl algo_info->opt_mode :%d",
				    hw_id, slot_id, p_isp_ctx->flow_id, algo_info->opt_mode);
				return HB_FAILURE;
			}
		}
	} else {
		u8ret = application_command_impl_with_id(hw_id, slot_id, TSYSTEM, SYSTEM_MANUAL_AWB, 0,
							 COMMAND_GET, &algo_info->opt_mode);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl algo_info->opt_mode :%d", hw_id,
			    slot_id, p_isp_ctx->flow_id, algo_info->opt_mode);
			return HB_FAILURE;
		}
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief isp set commnal
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_cmd_api_t *cmd_api: cmd struct, include id and value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_command(uint32_t hw_id, uint32_t slot_id, isp_cmd_api_t *cmd_api)
{
	uint8_t u8ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, (uint8_t)cmd_api->cmd_type, (uint8_t)cmd_api->cmd,
						 (uint32_t)cmd_api->set_value, (uint8_t)cmd_api->dir,
						 &cmd_api->ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error :cmd_type = %d, cmd = %#x", hw_id,
		    slot_id, p_isp_ctx->flow_id, cmd_api->cmd_type, cmd_api->cmd);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set is mod status for isp pipeline
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] const isp_module_ctrl_u *mod_ctrl: mod control value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_module_control(uint32_t hw_id, uint32_t slot_id, const isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id,p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	ret = isp_drv_set_module_control(hw_id, slot_id, mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	p_isp_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key = mod_ctrl->isp_module_ctrl_reg1.u32Key;
	p_isp_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key = mod_ctrl->isp_module_ctrl_reg2.u32Key;

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get is mod status for isp pipeline
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] const isp_module_ctrl_u *mod_ctrl: mod control value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_get_module_control(uint32_t hw_id, uint32_t slot_id, isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	ret = isp_drv_get_module_control(hw_id, slot_id, mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	p_isp_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key &= ISP_MODULE_CONTROL_REG1_RSV_MASK;
	p_isp_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key |= (mod_ctrl->isp_module_ctrl_reg1.u32Key
								& (~ISP_MODULE_CONTROL_REG1_RSV_MASK));

	p_isp_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key &= ISP_MODULE_CONTROL_REG2_RSV_MASK;
	p_isp_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key |= (mod_ctrl->isp_module_ctrl_reg2.u32Key
							     & (~ISP_MODULE_CONTROL_REG2_RSV_MASK));

	mod_ctrl->isp_module_ctrl_reg1.u32Key = p_isp_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key;
	mod_ctrl->isp_module_ctrl_reg2.u32Key = p_isp_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key;

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get ae statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] isp_ae_time_statistics_t *ae_time_statistics: ae statistics struct value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t isp_get_ae_statistics(uint32_t hw_id, uint32_t slot_id, isp_ae_time_statistics_t *ae_time_statistics)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	int32_t ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx != (isp_ctx_t *)HB_NULL) {
		if (HB_FALSE == p_isp_ctx->slot_start) {
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, p_isp_ctx->flow_id);
			return HB_FAILURE;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0u == p_isp_ctx->isp_ae_stat.u32BusyNum) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_02
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		ret = osal_wait_event_interruptible_timeout(p_isp_ctx->isp_ae_stat.stat_wait,
						       (p_isp_ctx->isp_ae_stat.u32BusyNum > 0u),
						       ae_time_statistics->time_out);
		if (ret <= 0) {
			if (0 == ret) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]wait ae u32BusyNum > 0, timeout", hw_id, slot_id, p_isp_ctx->flow_id);
				return -HB_VIO_ISP_TIMEOUT;
			} else {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]interrupted by singal", hw_id, slot_id, p_isp_ctx->flow_id);
				return -ERESTARTSYS;
			}
		}
	}

	osal_spin_lock(&p_isp_ctx->isp_ae_stat.stat_list_spinlock);
	ret = ae_get_stat(p_isp_ctx, ae_time_statistics);
	osal_spin_unlock(&p_isp_ctx->isp_ae_stat.stat_list_spinlock);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]get ae statistics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief release ae statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_stat_info_t *stat_info: isp stat info;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_release_ae_statistics(uint32_t hw_id, uint32_t slot_id, isp_stat_info_t *stat_info)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (stat_info == HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_stat_info_t is null", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	osal_spin_lock(&p_isp_ctx->isp_ae_stat.stat_list_spinlock);
	ret = ae_release_stat(p_isp_ctx, stat_info);
	osal_spin_unlock(&p_isp_ctx->isp_ae_stat.stat_list_spinlock);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]ae release statisics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get awb statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] isp_awb_time_statistics_t *awb_time_statistics: ae statistics struct value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS]
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t isp_get_awb_statistics(uint32_t hw_id, uint32_t slot_id, isp_awb_time_statistics_t *awb_time_statistics)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	int32_t ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx != (isp_ctx_t *)HB_NULL) {
		if (HB_FALSE == p_isp_ctx->slot_start) {
			LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
			return HB_FAILURE;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0u == p_isp_ctx->isp_awb_stat.u32BusyNum) {
		// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		ret = osal_wait_event_interruptible_timeout(p_isp_ctx->isp_awb_stat.stat_wait,
						       p_isp_ctx->isp_awb_stat.u32BusyNum > 0u,
						       (uint32_t)awb_time_statistics->time_out);
		//PRQA S 4460,4434,2996 --
		if (ret <= 0) {
			if (0 == ret) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]wait awb u32BusyNum > 0, timeout", hw_id, slot_id, p_isp_ctx->flow_id);
				return -HB_VIO_ISP_TIMEOUT;
			} else {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]interrupted by singal", hw_id, slot_id, p_isp_ctx->flow_id);
				return -ERESTARTSYS;
			}
		}
	}

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	ret = awb_get_stat(p_isp_ctx, awb_time_statistics);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]get awb statistics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief release awb statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_stat_info_t *stat_info: isp stat info;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_release_awb_statistics(uint32_t hw_id, uint32_t slot_id, isp_stat_info_t *stat_info)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	ret = awb_release_stat(p_isp_ctx, stat_info);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]ae release statisics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get ae5bin statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_stat_info_t *stat_info: isp stat info;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS]
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_get_ae5bin_statistics(uint32_t hw_id, uint32_t slot_id,
					 isp_ae5bin_time_statistics_t *ae5bin_time_statistics, int32_t time_out)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;
	int32_t ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx != (isp_ctx_t *)HB_NULL) {
		if (HB_FALSE == p_isp_ctx->slot_start) {
			LOG(LOG_WARNING, "[hw%d][slot%d]it was not inited", hw_id, slot_id);
			return HB_FAILURE;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0u == p_isp_ctx->isp_ae5bin_stat.u32BusyNum) {
		// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_04
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		ret = osal_wait_event_interruptible_timeout(p_isp_ctx->isp_ae5bin_stat.stat_wait,
						       (p_isp_ctx->isp_ae5bin_stat.u32BusyNum > 0u),
						       (uint32_t)time_out);
		if (ret <= 0) {
			if (0 == ret) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]wait ae5bin u32BusyNum(%d), timeout",
					hw_id, slot_id, p_isp_ctx->flow_id, p_isp_ctx->isp_ae5bin_stat.u32BusyNum);
				return -HB_VIO_ISP_TIMEOUT;
			} else {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]interrupted by singal", hw_id, slot_id, p_isp_ctx->flow_id);
				return -ERESTARTSYS;
			}
		}
	}

	osal_spin_lock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);

	pstNode = ae5bin_get_busy_node(p_isp_ctx);
	if (pstNode == (HB_VOID *)HB_NULL) {
		osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
		osal_sema_up(&p_isp_ctx->slot_sem);
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]busy list empty", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	(HB_VOID) system_memcpy((HB_VOID *)&ae5bin_time_statistics->stat_info, (HB_VOID *)&pstNode->stStatInfo,
				(uint32_t)sizeof(isp_stat_info_t));
	ae5bin_time_statistics->ion_share_id = pstNode->ion_share_id;
	(void)ae5bin_put_user_node(p_isp_ctx, pstNode);

	osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief release ae5bin statistics data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_stat_info_t *stat_info: isp stat info;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_release_ae5bin_statistics(uint32_t hw_id, uint32_t slot_id, isp_stat_info_t *stat_info)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	struct list_head *plist;
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;
	HB_BOOL bValid = HB_FALSE;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	osal_spin_lock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	osal_list_for_each(plist, &p_isp_ctx->isp_ae5bin_stat.stUserList) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		pstNode = osal_list_entry(plist, isp_stat_node_t, list); /*PRQA S 0497,2810*/
		if (pstNode == (HB_VOID *)HB_NULL) {
			osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
			osal_sema_up(&p_isp_ctx->slot_sem);
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]pstNode is null,err", hw_id, slot_id, p_isp_ctx->flow_id);
			return HB_FAILURE;
		}

		if (pstNode->stStatInfo.buf_idx == stat_info->buf_idx) {
			stat_info->phy_addr = pstNode->stStatInfo.phy_addr;

			bValid = HB_TRUE;
			break;
		}
	}

	if (HB_FALSE == bValid) {
		osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
		osal_sema_up(&p_isp_ctx->slot_sem);

		LOG(LOG_ERR, "[hw%d][slot%d][S%d]invalid stat info, buf_idx %#x", hw_id, slot_id, stat_info->buf_idx, p_isp_ctx->flow_id);

		return HB_FAILURE;
	}

	/* del user */
	if (plist == (HB_VOID *)HB_NULL) {
		osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
		osal_sema_up(&p_isp_ctx->slot_sem);

		LOG(LOG_ERR, "[hw%d][slot%d][S%d]plist is null,err", hw_id, slot_id, p_isp_ctx->flow_id);

		return HB_FAILURE;
	}
	osal_list_del(plist);
	p_isp_ctx->isp_ae5bin_stat.u32UserNum--;

	/* put free */
	(void)ae5bin_put_free_node(p_isp_ctx, pstNode);
	osal_spin_unlock(&p_isp_ctx->isp_ae5bin_stat.stat_list_spinlock);
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get ae pixel_consistency data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] isp_ae_time_statistics_t *ae_time_statistics: ae statistics struct value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS]
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_06
#ifdef ISP_PIXEL_CONSIS
static int32_t isp_get_pixel_consistency(uint32_t hw_id, uint32_t slot_id, isp_pixel_consistency_time_t *pixel_consistency_time)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	int32_t ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx != (isp_ctx_t *)HB_NULL) {
		if (HB_FALSE == p_isp_ctx->slot_start) {
			LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
			return HB_FAILURE;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0u == p_isp_ctx->pixel_consistency.u32BusyNum) {
		// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_03
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
		ret = osal_wait_event_interruptible_timeout(p_isp_ctx->pixel_consistency.stat_wait,
						       (p_isp_ctx->pixel_consistency.u32BusyNum > 0u),
						       (uint32_t)pixel_consistency_time->time_out);
		//PRQA S 4460,4434,2996 --

		if (ret <= 0) {
			if (0 == ret) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]wait ae u32BusyNum > 0, timeout", hw_id, slot_id, p_isp_ctx->flow_id);
				return -HB_VIO_ISP_TIMEOUT;
			} else {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]interrupted by singal", hw_id, slot_id, p_isp_ctx->flow_id);
				return -ERESTARTSYS;
			}
		}
	}

	osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	ret = pixel_consistency_get(p_isp_ctx, pixel_consistency_time);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]get ae statistics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief release ae pixel_consistency data
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] isp_stat_info_t *stat_info: isp stat info;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_release_pixel_consistency(uint32_t hw_id, uint32_t slot_id, isp_stat_info_t *stat_info)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (stat_info == HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_stat_info_t is null", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	ret = pixel_consistency_release(p_isp_ctx, stat_info);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]ae release statisics failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	return ret;
}
#endif
/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set ae info value
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] const ae_info_t *ae_info: ae info value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
#define SET_AE_INFO_COMMAND_ID_NUM (5u)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_set_ae_info(uint32_t hw_id, uint32_t slot_id, const ae_info_t *ae_info)
{
	uint32_t ret_value = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint8_t u8ret;

	static struct application_command_impl_with_id_s application_set_ae[SET_AE_INFO_COMMAND_ID_NUM] = {
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_ISP_DIGITAL_GAIN, "TSYSTEM SYSTEM_ISP_DIGITAL_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_SENSOR_ANALOG_GAIN, "TSYSTEM SYSTEM_SENSOR_ANALOG_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_SENSOR_DIGITAL_GAIN, "TSYSTEM SYSTEM_SENSOR_DIGITAL_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_EXPOSURE, "TSYSTEM SYSTEM_EXPOSURE"},
		{(uint8_t)TSYSTEM, (uint8_t)AE_EXPOSURE, "TSYSTEM AE_EXPOSURE"},
	};

	struct application_command_impl_with_id_value_s application_set_ae_value[SET_AE_INFO_COMMAND_ID_NUM] = {
		{ (uint32_t)0, (uint8_t)COMMAND_SET }, { (uint32_t)0, (uint8_t)COMMAND_SET },
		{ (uint32_t)0, (uint8_t)COMMAND_SET }, { (uint32_t)0, (uint8_t)COMMAND_SET },
		{ (uint32_t)0, (uint8_t)COMMAND_SET },
	};

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		osal_sema_up(&p_isp_ctx->slot_sem);
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (OPT_MODE_AUTO == p_isp_ctx->run_algo) {
		osal_sema_up(&p_isp_ctx->slot_sem);
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]p_isp_ctx->run_algo = %d, please set the algo manual", hw_id, slot_id,
		    p_isp_ctx->flow_id, p_isp_ctx->run_algo);
		return HB_FAILURE;
	}

	application_set_ae_value[0].value = ae_info->ispgain;
	application_set_ae_value[1].value = ae_info->again;
	application_set_ae_value[2].value = ae_info->dgain;
	application_set_ae_value[3].value = ae_info->sys_exposure;
	application_set_ae_value[4].value = ae_info->ae_exposure;
	uint32_t i;
	for (i = 0u; i < SET_AE_INFO_COMMAND_ID_NUM; i++) {
		u8ret = application_command_impl_with_id(hw_id, slot_id, application_set_ae[i].command_type,
							 application_set_ae[i].command,
							 application_set_ae_value[i].value,
							 application_set_ae_value[i].direction, &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error :%s", hw_id, slot_id,
			    p_isp_ctx->flow_id, application_set_ae[i].name);
			osal_sema_up(&p_isp_ctx->slot_sem);
			return HB_FAILURE;
		}
	}

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get ae info value
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] const ae_info_t *ae_info: ae info value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
#define GET_AE_INFO_COMMAND_ID_NUM (7u)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_get_ae_info(uint32_t hw_id, uint32_t slot_id, ae_info_t *ae_info)
{
	uint8_t u8ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	static struct application_command_impl_with_id_s application_get_ae[GET_AE_INFO_COMMAND_ID_NUM] = {
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_SENSOR_ANALOG_GAIN, "TSYSTEM SYSTEM_SENSOR_ANALOG_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_SENSOR_DIGITAL_GAIN, "TSYSTEM SYSTEM_SENSOR_DIGITAL_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_ISP_DIGITAL_GAIN, "TSYSTEM SYSTEM_ISP_DIGITAL_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_EXPOSURE, "TSYSTEM SYSTEM_EXPOSURE"},
		{(uint8_t)TSYSTEM, (uint8_t)AE_EXPOSURE, "TSYSTEM AE_EXPOSURE"},
		{(uint8_t)TSTATUS, (uint8_t)STATUS_INFO_EXPOSURE_LOG2_ID, "TSTATUS STATUS_INFO_EXPOSURE_LOG2_ID"},
		{(uint8_t)TSTATUS, (uint8_t)SYSTEM_LUX_ID, "TSTATUS SYSTEM_LUX_ID"},
	};

	struct application_command_impl_with_id_value_s application_get_ae_value[GET_AE_INFO_COMMAND_ID_NUM] = {
		{ (uint32_t)0, (uint8_t)COMMAND_GET }, { (uint32_t)0, (uint8_t)COMMAND_GET },
		{ (uint32_t)0, (uint8_t)COMMAND_GET }, { (uint32_t)0, (uint8_t)COMMAND_GET },
		{ (uint32_t)0, (uint8_t)COMMAND_GET }, { (uint32_t)0, (uint8_t)COMMAND_GET },
		{ (uint32_t)0, (uint8_t)COMMAND_GET },
	};

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	uint32_t i;
	for (i = 0u; i < GET_AE_INFO_COMMAND_ID_NUM; i++) {
		u8ret = application_command_impl_with_id(hw_id, slot_id, application_get_ae[i].command_type,
							 application_get_ae[i].command, (uint32_t)0,
							 application_get_ae_value[i].direction,
							 &application_get_ae_value[i].value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error :%s", hw_id, slot_id,
			    p_isp_ctx->flow_id, application_get_ae[i].name);
			return HB_FAILURE;
		}
	}
	ae_info->again = application_get_ae_value[0].value;
	ae_info->dgain = application_get_ae_value[1].value;
	ae_info->ispgain = application_get_ae_value[2].value;
	ae_info->sys_exposure = application_get_ae_value[3].value;
	ae_info->ae_exposure = application_get_ae_value[4].value;
	ae_info->status_info_exp_log2 = application_get_ae_value[5].value;
	ae_info->cur_lux = application_get_ae_value[6].value;

	return HB_SUCCESS;
}

#define SET_AWB_INFO_COMMAND_ID_NUM (4u)
/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief check set awb info data is valid or not
 *
 * @param[in] uint32_t isp_pipe: isp slot id value;
 * @param[in] const awb_info_t *awb_info: awb info value;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_awb_info_parameter_check(uint32_t hw_id, uint32_t slot_id, const awb_info_t *awb_info,
						isp_ctx_t *p_isp_ctx)
{
	if ((awb_info->rgain > ISP_AWB_MAX_R_GAIN) || (awb_info->bgain > ISP_AWB_MAX_B_GAIN) ||
	    (awb_info->cct > ISP_AWB_MAX_CCT)) {
		LOG(LOG_ERR, "[hw%d][slot%d]rgain = %d, bgain = %d, cct = %d", hw_id, slot_id, awb_info->rgain,
		    awb_info->bgain, awb_info->cct);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set awb info value
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[in] const awb_info_t *awb_info: awb info value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_awb_info(uint32_t hw_id, uint32_t slot_id, const awb_info_t *awb_info)
{
	int32_t ret;
	uint32_t ret_value = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint8_t u8ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	static struct application_command_impl_with_id_s application_set_awb[SET_AWB_INFO_COMMAND_ID_NUM] = {
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_MANUAL_AWB, "TSYSTEM SYSTEM_MANUAL_AWB"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_AWB_RED_GAIN_ACTUAL, "TSYSTEM SYSTEM_AWB_RED_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_AWB_BLUE_GAIN_ACTUAL, "TSYSTEM SYSTEM_AWB_BLUE_GAIN"},
		{(uint8_t)TSYSTEM, (uint8_t)SYSTEM_AWB_CCT, "TSYSTEM SYSTEM_AWB_CCT"},
	};

	struct application_command_impl_with_id_value_s application_set_awb_value[SET_AWB_INFO_COMMAND_ID_NUM] = {
		{ (uint32_t)OPT_MODE_MANUAL, (uint8_t)COMMAND_SET },
		{ (uint32_t)0, (uint8_t)COMMAND_SET },
		{ (uint32_t)0, (uint8_t)COMMAND_SET },
		{ (uint32_t)0, (uint8_t)COMMAND_SET },
	};

	ret = isp_set_awb_info_parameter_check(hw_id, slot_id, awb_info, p_isp_ctx);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	if (OPT_MODE_AUTO == p_isp_ctx->run_algo) {
		osal_sema_up(&p_isp_ctx->slot_sem);
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]p_isp_ctx->run_algo = %d, please set the algo manual",
		    hw_id, slot_id, p_isp_ctx->flow_id, p_isp_ctx->run_algo);
		return HB_FAILURE;
	}

	osal_sema_up(&p_isp_ctx->slot_sem);

	application_set_awb_value[1].value = awb_info->rgain;
	application_set_awb_value[2].value = awb_info->bgain;
	application_set_awb_value[3].value = awb_info->cct;

	uint32_t i;
	for (i = 0; i < SET_AWB_INFO_COMMAND_ID_NUM; i++) {
		u8ret = application_command_impl_with_id(hw_id, slot_id, application_set_awb[i].command_type,
							 application_set_awb[i].command,
							 application_set_awb_value[i].value,
							 application_set_awb_value[i].direction, &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error :%s", hw_id, slot_id,
			    p_isp_ctx->flow_id, application_set_awb[i].name);
			return HB_FAILURE;
		}
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get awb info value
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] awb_info_t *awb_info: awb info value;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_get_awb_info(uint32_t hw_id, uint32_t slot_id, awb_info_t *wb_info)
{
	uint32_t ret_value = 0;
	uint32_t invaild_param = 0;
	uint8_t u8ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, TSYSTEM, SYSTEM_AWB_RED_GAIN_ACTUAL, invaild_param,
						 COMMAND_GET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error: SYSTEM_AWB_RED_GAIN", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}
	wb_info->rgain = ret_value;

	u8ret = application_command_impl_with_id(hw_id, slot_id, TSYSTEM, SYSTEM_AWB_BLUE_GAIN_ACTUAL, invaild_param,
						 COMMAND_GET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error: SYSTEM_AWB_BLUE_GAIN", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}
	wb_info->bgain = ret_value;

	u8ret = application_command_impl_with_id(hw_id, slot_id, TSYSTEM, SYSTEM_AWB_CCT, invaild_param, COMMAND_GET,
						 &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]application_command_impl error: SYSTEM_AWB_BLUE_GAIN", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}
	wb_info->cct = ret_value;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief get isp current slot context buffer
 *
 * @param[in] uint32_t hw_id: isp hw id num;
 * @param[in] uint32_t slot_id: isp slot id num;
 * @param[out] isp_context_info_t *isp_context_info: isp context info buffer;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_get_context(uint32_t hw_id, uint32_t slot_id, isp_context_info_t *isp_context_info)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_context_node_t *p_isp_context_node = (isp_context_node_t *)HB_NULL;

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr = %pK, is null pointer", hw_id, slot_id,
		    acamera_isp_ctx_ptr);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	p_isp_context_node = isp_get_context_timeout(hw_id, slot_id, (int32_t)CONTEXT_TIMEOUT,
						     isp_context_info->isp_context.frame_id);
	if (p_isp_context_node == (isp_context_node_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]get context node failed", hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}
	isp_context_info->isp_base = p_isp_context_node->phy_addr;
	isp_context_info->isp_context.frame_id = p_isp_context_node->frame_id;
	isp_context_info->isp_context.timestamp = p_isp_context_node->timestamp;
	isp_context_info->ion_share_id = p_isp_context_node->ion_share_id;
	isp_context_info->offset = p_isp_context_node->offset;
	return HB_SUCCESS;
}


/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief get isp attach status info from flowid
 *
 * @param[in] struct vio_video_ctx *vctx: vctx;
 * @param[out] uint32_t slot_id: isp slot id num;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_get_slot_by_ctx(struct vio_video_ctx *vctx, uint32_t *slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_attach_pipe_t *ctx_attach = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[ctx%d]p_hw_ctx is = %pK null", vctx->ctx_id, p_hw_ctx);
		return HB_FAILURE;
	}

	ctx_attach = &(p_hw_ctx->ctx_attach)[vctx->ctx_id];

	*slot_id = ctx_attach->slot_id;
	return HB_SUCCESS;
}

static int32_t isp_calib_ctrl(uint32_t hw_id, uint32_t slot_id, const isp_calib_lut_t *calib_api, void *ptr)
{
	uint8_t u8ret;
	uint32_t ret_value = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return -HB_VIO_ISP_NOT_INIT;
	}

	u8ret = acamera_api_calibration(hw_id, slot_id, 0, calib_api->id, (uint8_t)calib_api->dir, ptr, calib_api->len,
					&ret_value); /*PRQA S 4461*/
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]acamera_api_calibration error :u8ret = %d, cmd_id = %d", hw_id, slot_id,
		    p_isp_ctx->flow_id, u8ret, calib_api->id);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

static inline uint32_t BIT_FIELD_MASK(uint8_t m, uint8_t n)
{
	return ((~(uint32_t)0 >> (uint32_t)(ISP_MAGIC_32 - (uint32_t)((uint32_t)n - (uint32_t)m + (uint32_t)1)))
		<< (uint32_t)m);
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set algo statue interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_set_algo(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_aglo_info_t algo_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&algo_info, (void __user *)arg, sizeof(isp_aglo_info_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_set_algo(hw_id, slot_id, &algo_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get algo statue interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_algo(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_aglo_info_t algo_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&algo_info, (void __user *)arg, sizeof(isp_aglo_info_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_get_algo(hw_id, slot_id, &algo_info);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&algo_info, sizeof(isp_aglo_info_t));

	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set module control interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_set_module_control(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_module_ctrl_u unModCtrl;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&unModCtrl, (void __user *)arg, sizeof(isp_module_ctrl_u));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_set_module_control(hw_id, slot_id, &unModCtrl);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get module control interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_module_control(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_module_ctrl_u unModCtrl = {0};
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	ret = isp_get_module_control(hw_id, slot_id, &unModCtrl);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&unModCtrl, sizeof(isp_module_ctrl_u));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get ae statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_ae_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_ae_time_statistics_t ae_time_statistics = {0};
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ae_time_statistics, (void *)arg, sizeof(isp_ae_time_statistics_t));
	if(ret_u64 != (uint64_t)HB_SUCCESS)
	{
		LOG(LOG_ERR, "[S%d]copy_from_user error", vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	ret = isp_get_ae_statistics(hw_id, slot_id, &ae_time_statistics);
	if (ret == HB_SUCCESS) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&ae_time_statistics,
					    sizeof(isp_ae_time_statistics_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply release ae statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_release_ae_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_ae_time_statistics_t ae_time_statistics;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 =
		osal_copy_from_app((void *)&ae_time_statistics, (void __user *)arg, sizeof(isp_ae_time_statistics_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_release_ae_statistics(hw_id, slot_id, &ae_time_statistics.stat_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get awb statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_awb_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_awb_time_statistics_t awb_time_statistics = {0};
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&awb_time_statistics, (void *)arg, sizeof(isp_awb_time_statistics_t));
	if(ret_u64 != (uint64_t)HB_SUCCESS)
	{
		LOG(LOG_ERR, "[S%d]copy_from_user error", vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	ret = isp_get_awb_statistics(hw_id, slot_id, &awb_time_statistics);
	if (ret == HB_SUCCESS) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&awb_time_statistics,
					    sizeof(isp_awb_time_statistics_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

			ret = -EFAULT;
			return ret;
		}
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply release awb statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_release_awb_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	isp_awb_time_statistics_t awb_time_statistics;
	uint32_t hw_id, slot_id;
	uint64_t ret_u64;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&awb_time_statistics, (void __user *)arg,
				      sizeof(isp_awb_time_statistics_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_release_awb_statistics(hw_id, slot_id, &awb_time_statistics.stat_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get ae5bin statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_ae5bin_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_ae5bin_time_statistics_t ae5bin_time_statistics;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ae5bin_time_statistics, (void *)arg, sizeof(isp_ae5bin_time_statistics_t));
	if(ret_u64 != (uint64_t)HB_SUCCESS)
	{
		LOG(LOG_ERR, "[S%d]copy_from_user error", vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	ret = isp_get_ae5bin_statistics(hw_id, slot_id, &ae5bin_time_statistics, ae5bin_time_statistics.time_out);
	if (ret == HB_SUCCESS) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&ae5bin_time_statistics,
					    sizeof(isp_awb_time_statistics_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply release awb statistics interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_release_ae5bin_statistics(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	isp_ae5bin_time_statistics_t ae5bin_time_statistics;
	uint32_t hw_id, slot_id;
	uint64_t ret_u64;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ae5bin_time_statistics, (void __user *)arg,
				      sizeof(isp_awb_time_statistics_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_release_ae5bin_statistics(hw_id, slot_id, &ae5bin_time_statistics.stat_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get pixel consistency interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef ISP_PIXEL_CONSIS
static int32_t isp_supply_get_pixel_consistency(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_pixel_consistency_time_t isp_pixel_consistency_time = {0};
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	ret = isp_get_pixel_consistency(hw_id, slot_id, &isp_pixel_consistency_time);
	if (ret == HB_SUCCESS) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_pixel_consistency_time,
					    sizeof(isp_pixel_consistency_time_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}
	}

	return ret;
}


/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply release pixel consistency interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_release_pixel_consistency(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_pixel_consistency_time_t isp_pixel_consistency_time;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 =
		osal_copy_from_app((void *)&isp_pixel_consistency_time, (void __user *)arg, sizeof(isp_pixel_consistency_time_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_release_pixel_consistency(hw_id, slot_id, &isp_pixel_consistency_time.stat_info);
	return ret;
}
#endif

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set cmd interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_command_api(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_cmd_api_t cmd_api;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&cmd_api, (void __user *)arg, sizeof(isp_cmd_api_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_command(hw_id, slot_id, &cmd_api);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&cmd_api, sizeof(isp_cmd_api_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set ae info interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_set_ae_info(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	ae_info_t ae_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ae_info, (void __user *)arg, sizeof(ae_info_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_set_ae_info(hw_id, slot_id, &ae_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set ae info interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_ae_info(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	ae_info_t ae_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	ret = isp_get_ae_info(hw_id, slot_id, &ae_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&ae_info, sizeof(ae_info_t));

	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set awb info interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_set_wb_info(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	awb_info_t awb_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&awb_info, (void __user *)arg, sizeof(awb_info_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	ret = isp_set_awb_info(hw_id, slot_id, &awb_info);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get awb info interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_wb_info(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	awb_info_t awb_info;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	ret = isp_get_awb_info(hw_id, slot_id, &awb_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&awb_info, sizeof(awb_info_t));

	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get context interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_context(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	isp_context_info_t isp_context_info = {0};
	uint32_t hw_id, slot_id;
	uint64_t ret_u64;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&isp_context_info, (void __user *)arg, sizeof(isp_context_info_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_from_app error", hw_id, slot_id, vctx->flow_id);
		return -EFAULT;
	}

	ret = isp_get_context(hw_id, slot_id, &isp_context_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_context_info, sizeof(isp_context_info_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
		return -EFAULT;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get context nocache interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_id_get_cdma_base(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_context_info_t isp_context_info = {0};
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr = %pK, is null pointer", hw_id, slot_id,
		    acamera_isp_ctx_ptr);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return -HB_VIO_ISP_NULL_POINTER;;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	isp_context_info.isp_base = acamera_isp_ctx_ptr->settings.isp_base_u64;
	isp_context_info.ion_share_id = acamera_isp_ctx_ptr->settings.ion_share_id;
	isp_context_info.offset = LEN_ADDR_ISP;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_context_info, sizeof(isp_context_info_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	return ret;
}


/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply write reg interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_write_reg(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_reg_t isp_reg;
	uint32_t hw_id, slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = HB_NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr = %pK, is null pointer", hw_id, slot_id,
		    acamera_isp_ctx_ptr);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&isp_reg, (void __user *)arg, sizeof(isp_reg_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + isp_reg.addr, isp_reg.value);
	ret = HB_SUCCESS;
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply read reg interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_read_reg(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint64_t ret_u64;
	isp_reg_t isp_reg;
	uint32_t hw_id, slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = HB_NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d]it was not start", hw_id, slot_id);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr = %pK, is null pointer", hw_id, slot_id,
		    acamera_isp_ctx_ptr);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&isp_reg, (void __user *)arg, sizeof(isp_reg_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}

	isp_reg.value = system_isp_read_32(acamera_isp_ctx_ptr->settings.isp_base + isp_reg.addr);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_reg, sizeof(isp_reg_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);

		ret = -EFAULT;
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply freec context buffer interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_free_context(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint32_t hw_id, slot_id;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	isp_free_context(hw_id, slot_id);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set/get calibration_param interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_supply_calibration_param(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	uint32_t hw_id, slot_id;
	isp_calib_lut_t isp_calib_info;
	void *lut_ptr = NULL;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&isp_calib_info, (void __user *)arg, sizeof(isp_calib_lut_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return ret;
	}
#if defined __QNX__
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	isp_calib_info.ptr = ((isp_calib_lut_t*)arg)->data;
#endif
	if ( isp_calib_info.len == 0u ) {
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}


	if (LEN_ADDR_ISP < isp_calib_info.len) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_calib_info.len = %d is illegal,must less than %d ",
		    hw_id,
		    slot_id,
		    vctx->flow_id,
		    isp_calib_info.len,
		    LEN_ADDR_ISP);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	lut_ptr = osal_malloc(isp_calib_info.len);
	if (lut_ptr == NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]malloc %d mem error", hw_id, slot_id, vctx->flow_id,
		    isp_calib_info.len);

		return ret;
	}

	// copy data from use
	if (isp_calib_info.dir == ISP_CMD_DIR_SET) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_from_app((void *)lut_ptr, (void *)isp_calib_info.ptr, isp_calib_info.len);
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			osal_free(lut_ptr);
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
			    vctx->flow_id, ret_u64);

			return ret;
		}
	}

	// get calib param
	ret = isp_calib_ctrl(hw_id, slot_id, &isp_calib_info, lut_ptr);
	if (ret != HB_SUCCESS) {
		osal_free(lut_ptr);
		return ret;
	}

	// copy data to use
	if (isp_calib_info.dir == ISP_CMD_DIR_GET) {
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void *)isp_calib_info.ptr, (void *)lut_ptr, isp_calib_info.len);
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			osal_free(lut_ptr);
			return ret;
		}
	}

	osal_free(lut_ptr);
	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply set/get lut reg read/write interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_supply_lut_reg_wr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	uint32_t hw_id, slot_id;
	isp_lut_reg_t isp_reg_info;
	isp_reg_mask_t *rg_m;
	uint32_t i = 0;
	void *lut_ptr = NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t isp_base;

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&isp_reg_info, (void __user *)arg, sizeof(isp_lut_reg_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		return -EFAULT;
	}
#if defined __QNX__
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS],	## violation reason SYSSW_V_11.4_01
	isp_reg_info.ptr = ((isp_lut_reg_t*)arg)->data;
#endif
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]p_hw_ctx is null", hw_id, slot_id, vctx->flow_id);

		return HB_FAILURE;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]p_isp_ctx is null", hw_id, slot_id, vctx->flow_id);
		ret = HB_FAILURE;
		return ret;
	}

	if (HB_FALSE == p_isp_ctx->slot_start) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]it was not start", hw_id, slot_id, vctx->flow_id);
		ret = HB_FAILURE;
		return ret;
	}

	if ( ISP_LUT_MAX_ELEM < isp_reg_info.elem) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_reg_info.elem = %d is illegal,must less than %d ",
		    hw_id,
		    slot_id,
		    vctx->flow_id,
		    isp_reg_info.elem,
		    ISP_LUT_MAX_ELEM);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	lut_ptr = osal_malloc(isp_reg_info.elem * sizeof(isp_reg_mask_t));
	if (lut_ptr == NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]malloc %d mem error", hw_id, slot_id, vctx->flow_id,
		    isp_reg_info.elem);
		ret = -EFAULT;
		return ret;
	}

	// copy data from user
	ret_u64 = osal_copy_from_app((void *)lut_ptr, (void *)isp_reg_info.ptr,
				      isp_reg_info.elem * sizeof(isp_reg_mask_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		osal_free(lut_ptr);
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]failed to copy from user, ret = %lld", hw_id, slot_id,
		    vctx->flow_id, ret_u64);
		ret = -EFAULT;
		return ret;
	}

	// reg param ctrl
	isp_base = p_hw_ctx->acamera_isp.acamera_isp_ctx[slot_id].settings.isp_base;
	if (isp_reg_info.dir == ISP_CMD_DIR_SET) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		rg_m = (isp_reg_mask_t *)lut_ptr;
		for (i = 0; i < isp_reg_info.elem; i++) {
			uint32_t addr = rg_m[i].addr + isp_base;
			uint32_t data = system_isp_read_32(addr);
			uint32_t mask = BIT_FIELD_MASK(rg_m[i].s, rg_m[i].e);
			data = (data & ~mask) | (rg_m[i].value << rg_m[i].s);
			system_isp_write_32(addr, data);
		}
	} else if (isp_reg_info.dir == ISP_CMD_DIR_GET) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		rg_m = (isp_reg_mask_t *)lut_ptr;
		for (i = 0; i < isp_reg_info.elem; i++) {
			uint32_t addr = rg_m[i].addr + isp_base;
			uint32_t mask = BIT_FIELD_MASK(rg_m[i].s, rg_m[i].e);
			uint32_t data = system_isp_read_32(addr);
			data &= mask;
			rg_m[i].value = data >> rg_m[i].s;
		}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void *)isp_reg_info.ptr, (void *)lut_ptr,
					    isp_reg_info.elem * sizeof(isp_reg_mask_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			osal_free(lut_ptr);
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_reg_info.dir parameter error", hw_id, slot_id,
		    vctx->flow_id);
	}

	osal_free(lut_ptr);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get algo statue interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_supply_get_ctx_id(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	isp_attach_pipe_t attach_pipe = { 0 };
	uint32_t hw_id, slot_id;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&attach_pipe, (void __user *)arg, sizeof(isp_attach_pipe_t));
	if (ret_u64 != 0u) {
		LOG(LOG_ERR, "failed to copy from user, ret = %lld", ret_u64);
		return -EFAULT;
	}

	ret = isp_drv_check_flow_and_pipe(attach_pipe.flow_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]attach_pipe.flow_id = %d, is invaild",
		    attach_pipe.hw_id,
		    attach_pipe.slot_id,
		    attach_pipe.flow_id);
		return ret;
	}

	ret = isp_get_ctxid_by_flow_id(attach_pipe.flow_id, &attach_pipe.ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_NOTICE, "[hw%d][slot%d][s%d]isp_get_ctxid_by_flow_id incorrect",
		    attach_pipe.hw_id,
		    attach_pipe.slot_id,
		    attach_pipe.flow_id);
		return ret;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		ret = isp_get_hw_id_slot_id(attach_pipe.flow_id, &hw_id, &slot_id);
		if (ret != 0) {
			LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
			return -EFAULT;
		}
		attach_pipe.hw_id = hw_id;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&attach_pipe, sizeof(isp_attach_pipe_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", attach_pipe.hw_id, attach_pipe.slot_id,
		    vctx->flow_id);

		return -EFAULT;
	}

	return ret;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief supply get algo statue interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[out] arg: variable argument arg depends on cmd to specify the length and type;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_supply_get_calib_ver(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint32_t hw_id, slot_id;
	uint64_t ret_u64;
	char calib_ver[100] = { 0 };
	isp_ctx_t *p_isp_ctx = HB_NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	struct sensor_iq_ops_s *isp_iq_cb_ops = (isp_module_iq_func_ops())->cops;

	if (vctx == (struct vio_video_ctx *)HB_NULL) {
		LOG(LOG_ERR, "vctx is null");
		return HB_FAILURE;
	}

	ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
		return -EFAULT;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]p_isp_ctx is null", hw_id, slot_id, vctx->flow_id);
		return HB_FAILURE;
	}

	if (HB_FALSE == p_isp_ctx->not_self_feedback) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]isp work on only isp mode feedback ", hw_id, slot_id,
		    vctx->flow_id);
		strcpy(calib_ver, "defaut_calib_ver");
	} else {
		if (NULL != isp_iq_cb_ops) {
			ret = isp_iq_cb_ops->p_sensor_iq_calib_name(vctx->flow_id, calib_ver, sizeof(calib_ver));
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_ops is null", hw_id, slot_id, vctx->flow_id);
			ret = HB_FAILURE;
		}
	}
	if (ret == HB_SUCCESS) {
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)calib_ver, sizeof(calib_ver));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]osal_copy_to_app error", hw_id, slot_id, vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]get version failed ret = %d ", hw_id, slot_id, vctx->flow_id,
		    ret);
	}

	return ret;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply set ctrl all interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] *cmd: cmd value;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_supply_s_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	struct vio_subdev *vdev;
	vdev = vctx->vdev;

	if (vdev->id == VNODE_ID_SRC) {
		switch (cmd) {
		case (uint32_t)supply_id_set_algo:
			ret = isp_supply_set_algo(vctx, arg);
			break;
		case (uint32_t)supply_id_set_module_control:
			ret = isp_supply_set_module_control(vctx, arg);
			break;
		case (uint32_t)supply_id_release_ae_statistics:
			ret = isp_supply_release_ae_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_release_awb_statistics:
			ret = isp_supply_release_awb_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_release_ae5bin_statistics:
			ret = isp_supply_release_ae5bin_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_command:
			ret = isp_supply_command_api(vctx, arg);
			break;
		case (uint32_t)supply_id_set_exposure:
			ret = isp_supply_set_ae_info(vctx, arg);
			break;
		case (uint32_t)supply_id_set_wb:
			ret = isp_supply_set_wb_info(vctx, arg);
			break;
		case (uint32_t)supply_id_free_context:
			ret = isp_supply_free_context(vctx, arg);
			break;
		case (uint32_t)supply_id_write_reg:
			ret = isp_supply_write_reg(vctx, arg);
			break;
		case (uint32_t)supply_id_calibration_param:
			ret = isp_supply_calibration_param(vctx, arg);
			break;
		case (uint32_t)supply_id_lut_reg_wr:
			ret = isp_supply_lut_reg_wr(vctx, arg);
			break;
#ifdef ISP_PIXEL_CONSIS
		case (uint32_t)supply_id_release_pixel_consistency:
			ret = isp_supply_release_pixel_consistency(vctx, arg);
			break;
#endif
		default:
			LOG(LOG_WARNING, "[S%d]wrong command 0x%x", vctx->flow_id, cmd);
			ret = -EFAULT;
			break;
		}
	}
	return ret;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply get ctrl all interface
 *
 * @param[in] struct vio_video_ctx *vctx: point to struct vio_video_ctx instance;
 * @param[in] *cmd: cmd value;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_07
int32_t isp_supply_g_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	struct vio_subdev *vdev;
	vdev = vctx->vdev;
	if (vdev->id == VNODE_ID_SRC) {
		switch (cmd) {
		case (uint32_t)supply_id_get_algo:
			ret = isp_supply_get_algo(vctx, arg);
			break;
		case (uint32_t)supply_id_get_module_control:
			ret = isp_supply_get_module_control(vctx, arg);
			break;
		case (uint32_t)supply_id_get_ae_statistics:
			ret = isp_supply_get_ae_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_get_awb_statistics:
			ret = isp_supply_get_awb_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_get_ae5bin_statistics:
			ret = isp_supply_get_ae5bin_statistics(vctx, arg);
			break;
		case (uint32_t)supply_id_get_cdma_base:
			ret = isp_supply_id_get_cdma_base(vctx, arg);
			break;
		case (uint32_t)supply_id_get_context:
			ret = isp_supply_get_context(vctx, arg);
			break;
		case (uint32_t)supply_id_get_exposure:
			ret = isp_supply_get_ae_info(vctx, arg);
			break;
		case (uint32_t)supply_id_get_wb:
			ret = isp_supply_get_wb_info(vctx, arg);
			break;
		case (uint32_t)supply_id_read_reg:
			ret = isp_supply_read_reg(vctx, arg);
			break;
		case (uint32_t)supply_id_get_ctx_id:
			ret = isp_supply_get_ctx_id(vctx, arg);
			break;
		case (uint32_t)supply_id_get_calib_ver:
			ret = isp_supply_get_calib_ver(vctx, arg);
			break;
#ifdef ISP_PIXEL_CONSIS
		case (uint32_t)supply_id_get_pixel_consistency:
			ret = isp_supply_get_pixel_consistency(vctx, arg);
			break;
#endif
		default:
			LOG(LOG_WARNING, "[S%d]wrong command 0x%x", vctx->flow_id, cmd);
			ret = -EFAULT;
			break;
		}
	}
	return ret;
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply cim to call isp when lost fe date
 *
 * @param[in] struct vio_node *vnode: vnode point
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_ipi_lost_fe_state(struct vio_node *vnode)
{
	int32_t ret = HB_SUCCESS;
	uint32_t slot_id = 0;
	uint32_t hw_id = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	struct vio_subdev *vdev;

	vdev = vnode->ich_subdev[0];
	if (vdev->id == VNODE_ID_SRC) {
		ret = isp_get_hw_id_slot_id(vnode->flow_id, &hw_id, &slot_id);
		if (HB_SUCCESS != ret) {
			return;
		}

		p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
			return;
		}

		if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
			return;
		}
		p_isp_ctx->isp_cim_stop_state = HB_TRUE;
		osal_sema_up(&p_isp_ctx->slot_sem);

		return;
	}
}

/**
 * @NO{S08E01C07I}
 * @ASIL{B}
 * @brief supply cim to call isp when lost fe date
 *
 * @param[in] struct vio_node *vnode: vnode point
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_cim_trans_raw_frameid(struct vio_node *vnode)
{
	uint32_t slot_id = 0;
	uint32_t hw_id = 0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	struct vio_subdev *vdev;
	int32_t ret = HB_SUCCESS;

	vdev = vnode->ich_subdev[0];

	if (vdev->id == VNODE_ID_SRC) {
		ret = isp_get_hw_id_slot_id(vnode->flow_id, &hw_id, &slot_id);
		if ((ret != HB_SUCCESS) || (slot_id >= (uint32_t)ISP_MCFE_MAX_INPUT)) {
			return;
		}

		p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
			return;
		}

		if (HB_FALSE == p_isp_ctx->slot_start)
			return;
		else
			isp_update_frameid_via_cim_frame_start(hw_id, slot_id, p_isp_ctx, &(vnode->frameid));

		return;
	}
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
void switch_crossbar(uint32_t hw_id, uint32_t switch_slot)
{
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if(p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_WARNING, "[hw%d]switch_crossbar p_hw_ctx is null", hw_id);
		return;
	}

	switch (switch_slot) {
		case 0:
			acamera_frontend_stream_crossbar_stream1_select_write(phy_addr_isp(hw_id), 1u);
			acamera_frontend_stream_crossbar_stream1_source_write(phy_addr_isp(hw_id), 0u);
			acamera_frontend_stream_crossbar_stream2_select_write(phy_addr_isp(hw_id), 0u);
			acamera_frontend_stream_crossbar_stream2_source_write(phy_addr_isp(hw_id), 1u);
			p_hw_ctx->passthru_checked_slot = 1u;
			LOG(LOG_NOTICE, "[hw%d]Switch to slot0", hw_id);
			break;
		case 1:
			acamera_frontend_stream_crossbar_stream1_select_write(phy_addr_isp(hw_id), 0u);
			acamera_frontend_stream_crossbar_stream1_source_write(phy_addr_isp(hw_id), 1u);
			acamera_frontend_stream_crossbar_stream2_select_write(phy_addr_isp(hw_id), 1u);
			acamera_frontend_stream_crossbar_stream2_source_write(phy_addr_isp(hw_id), 0u);
			p_hw_ctx->passthru_checked_slot = 0u;
			LOG(LOG_NOTICE, "[hw%d]Switch to slot1", hw_id);
			break;
		default:
			LOG(LOG_WARNING, "[hw%d]Invalid switch_slot, only suport 0,1", hw_id);
			break;
	}
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_switch_crossbar(struct vio_node *vnode, uint32_t switch_slot)
{
	int32_t ret = 0;
	uint32_t hw_id;
	uint32_t slot_id;
	uint32_t sched_slot;
	uint32_t slot0_status, slot1_status;
	uint32_t status;
	int32_t iterations = 1* 100; //1ms
	isp_hw_ctx_t * p_hw_ctx = HB_NULL;

	ret = isp_get_hw_id_slot_id(vnode->flow_id, &hw_id, &slot_id);
	if (HB_SUCCESS != ret) {
		LOG(LOG_WARNING, "[S%d]isp_get_hw_id_slot_id failed", vnode->flow_id);
		return ret;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if(p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_WARNING, "[hw%d]p_hw_ctx is null", hw_id);
		return HB_FAILURE;
	}

	if (p_hw_ctx->dual_passthru_flag == 0u) {
		LOG(LOG_WARNING, "[hw%d]Only dual passthru support switch crossbar", hw_id);
		return HB_FAILURE;
	}

	if (passthru_delay != 0u) {
		LOG_PR_INFO("switch_slot delay %dms+++", passthru_delay);
		while (passthru_delay) {
			osal_mdelay(1);
			passthru_delay--;
		}
		LOG_PR_INFO("switch_slot delay %dms---", passthru_delay);
	}

	while (iterations) {
		status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), p_hw_ctx->passthru_checked_slot);
		if(status == 4u) {
			break;
		}
		osal_udelay(10);
		iterations--;
	}

	if (iterations == 0) {
		sched_slot = acamera_frontend_mcfe_current_slot_read(phy_addr_isp(hw_id));
		slot0_status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), 0);
		slot1_status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), 1);
		LOG(LOG_WARNING, "check status failed slot0_status=%d, slot1_status=%d, sched_slot=%d, switch_slot=%d",
		    slot0_status, slot1_status, sched_slot, switch_slot);
	}

	sched_slot = acamera_frontend_mcfe_current_slot_read(phy_addr_isp(hw_id));
	switch_crossbar(hw_id, sched_slot);
	if (sched_slot != switch_slot) {
		LOG(LOG_WARNING, "cim switch_slot%d mismatch isp sched_slot%d", switch_slot, sched_slot);
		return HB_FAILURE;
	}
	return HB_SUCCESS;
}
#endif
