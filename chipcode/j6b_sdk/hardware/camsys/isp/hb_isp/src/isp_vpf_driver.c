/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/

#include "hb_comm_isp.h"

#include "osal.h"

#include "isp_buffer.h"
#include "isp_context.h"
#include "acamera_command_api.h"

#include "awb_statistics.h"
#include "ae_statistics.h"
#include "ae5bin_statistics.h"
#include "isp_drv.h"
#include "interlock.h"
#include "acamera_out_format.h"
#include "acamera_command_api_impl.h"
#include "isp_frameid.h"
#include "isp_interrupt_work.h"
#include "isp_supply_driver.h"
#include "acamera_frontend_config.h"
#include "module_ctrl.h"
#include "output_formatter_fsm.h"
#include "hobot_sensor_iq_api.h"
#include "common_camera.h"
#include "isp_debug.h"
#include "module_ctrl.h"
#include "acamera_faults_cfg_config.h"
#include "../cam_subsys/hobot_camsys_ops.h"
#include "acamera.h"

#ifdef ISP_STL
#include "isp_stl_init.h"
#endif


static int32_t check_isp_status(uint32_t hw_id)
{
#if 0
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	LOG(LOG_WARNING, "[hw%d]----------check_isp_status------start-------------------", hw_id);
	osal_msleep(1);

	LOG(LOG_WARNING, "[%#x]:%#x", p_hw_ctx->isp_addr.regs_base_phy + 0x1f0u,
	    system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + 0x1f0u));
	osal_msleep(1);

	LOG(LOG_WARNING, "[%#x]:%#x", p_hw_ctx->isp_addr.regs_base_phy + 0x414u,
	    system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + 0x414u));
	osal_msleep(1);

	LOG(LOG_WARNING, "[%#x]:%#x", p_hw_ctx->isp_addr.regs_base_phy + 0x41cu,
	    system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + 0x41cu));
	osal_msleep(1);

	for(i = 0; i < 4u; i++) {
		LOG(LOG_WARNING, "[%#x]:%#x", p_hw_ctx->isp_addr.regs_base_phy + 0x430u + i * 4u,
		    system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + 0x430u + i * 4u));
		osal_msleep(1);
	}

	for(i = 0; i < 4u; i++) {
		LOG(LOG_WARNING, "[%#x]:%#x", p_hw_ctx->isp_addr.regs_base_phy + 0x440u + i * 4u,
		    system_isp_read_32(p_hw_ctx->isp_addr.regs_base_phy + 0x440u + i * 4u));
		osal_msleep(1);
	}

	LOG(LOG_WARNING, "[%#x]: %#x", phy_addr_isp(hw_id) + 0x4b0u,
	    system_isp_read_32(phy_addr_isp(hw_id) + 0x4b0u));
	osal_msleep(1);

	LOG(LOG_WARNING, "[%#x]: %#x", phy_addr_isp(hw_id) + 0x728u,
	    system_isp_read_32(phy_addr_isp(hw_id) + 0x728u));
	osal_msleep(1);

	LOG(LOG_WARNING, "[hw%d]--------check_isp_status--------end-------------------", hw_id);
#endif
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_set_fsmgr_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: isp_pipe
* @param[in] TmpIn: event_id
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
int32_t isp_get_version(struct vio_version_info *version)
{
	int32_t ret = HB_SUCCESS;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null", p_fw_ctx);
		return HB_FAILURE;
	}

	memcpy(version, &p_fw_ctx->isp_ko_version, (uint32_t)sizeof(struct vio_version_info));

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_fsmgr_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: isp_pipe
* @param[in] TmpIn: event_id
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
static int32_t isp_set_attach_by_flow(uint32_t flow_id, isp_attach_pipe_t *ctx_attach)
{
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	uint32_t isp_pipe;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[S%d]p_fw_ctx is = %pK null", flow_id, p_fw_ctx);

		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	isp_pipe = ctx_attach->hw_id * (((uint32_t)ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + ctx_attach->slot_id;

	p_fw_ctx->attach.logic_attach[flow_id].hw_id = ctx_attach->hw_id;
	p_fw_ctx->attach.logic_attach[flow_id].slot_id = ctx_attach->slot_id;
	p_fw_ctx->attach.logic_attach[flow_id].ctx_id = ctx_attach->ctx_id;
	p_fw_ctx->attach.logic_attach[flow_id].flow_id = flow_id;
	p_fw_ctx->attach.logic_attach[flow_id].isp_pipe = isp_pipe;

	p_fw_ctx->attach.pipe_attach[isp_pipe].hw_id = ctx_attach->hw_id;
	p_fw_ctx->attach.pipe_attach[isp_pipe].slot_id = ctx_attach->slot_id;
	p_fw_ctx->attach.pipe_attach[isp_pipe].ctx_id = ctx_attach->ctx_id;
	p_fw_ctx->attach.pipe_attach[isp_pipe].flow_id = flow_id;
	p_fw_ctx->attach.pipe_attach[isp_pipe].isp_pipe = isp_pipe;

	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(
		p_fw_ctx->attach.logic_attach[flow_id].hw_id, p_fw_ctx->attach.logic_attach[flow_id].slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	sensor_private_t *priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	sensor_param_t *cfg = &priv->param;
	if ((sensor_param_t *)HB_NULL == cfg) {
		LOG(LOG_ERR, "[hw%d][slot%d]cfg = %pK ", ctx_attach->hw_id, ctx_attach->slot_id, cfg);
		return HB_FAILURE;
	}
	LOG_PR_INFO("[hw%d][slot%d][flow%d][ctx%d]isp_pipe = %d, set_attach success", ctx_attach->hw_id,
	    ctx_attach->slot_id, flow_id, ctx_attach->ctx_id, isp_pipe);

	cfg->flow_id = p_fw_ctx->attach.logic_attach[flow_id].flow_id;

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_set_fsmgr_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: event_id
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
int32_t isp_set_fsmgr_status(uint32_t hw_id, uint32_t slot_id, uint32_t event_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}
	p_isp_ctx->fsmgr_status = event_id;
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_set_cmd_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: hobot_api
* @param[in] TmpIn: isp_cmd_status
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
int32_t isp_set_cmd_status(uint32_t hw_id, uint32_t slot_id, isp_hobot_api_e hobot_api, isp_cmd_status_e isp_cmd_status)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	if (ISP_HOBOT_API_PUB_ATTR == hobot_api) {
		p_isp_ctx->pub_attr_dealing = isp_cmd_status;
	}

	if (ISP_HOBOT_API_STOP == hobot_api) {
		p_isp_ctx->stop_dealing = isp_cmd_status;
	}

	if (ISP_HOBOT_API_DEINIT == hobot_api) {
		p_isp_ctx->deinit_dealing = isp_cmd_status;
	}

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_get_cmd_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: hobot_api
* @param[in] TmpIn: isp_cmd_status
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
int32_t isp_get_cmd_status(uint32_t hw_id, uint32_t slot_id, isp_hobot_api_e hobot_api,
			   isp_cmd_status_e *isp_cmd_status)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	if (ISP_HOBOT_API_PUB_ATTR == hobot_api) {
		*isp_cmd_status = p_isp_ctx->pub_attr_dealing;
	}

	if (ISP_HOBOT_API_STOP == hobot_api) {
		*isp_cmd_status = p_isp_ctx->stop_dealing;
	}

	if (ISP_HOBOT_API_DEINIT == hobot_api) {
		*isp_cmd_status = p_isp_ctx->deinit_dealing;
	}

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for convert_axi_output_mode
*
* @param[in] TmpIn: axi_output_mode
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_08
static int32_t convert_axi_output_mode(isp_ctx_t *p_isp_ctx, const isp_axi_output_mode_e axi_output_mode)
{
	int32_t ret;
	switch (axi_output_mode) {
	case AXI_OUTPUT_MODE_DISABLE:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE;
		break;

	case AXI_OUTPUT_MODE_RGB888:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RGB888;
		break;
	case AXI_OUTPUT_MODE_RAW8:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RAW8;
		p_isp_ctx->output_raw_width = RAW_WIDTH_8;
		break;
	case AXI_OUTPUT_MODE_RAW10:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RAW10;
		p_isp_ctx->output_raw_width = RAW_WIDTH_10;
		break;
	case AXI_OUTPUT_MODE_RAW12:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RAW12;
		p_isp_ctx->output_raw_width = RAW_WIDTH_12;
		break;
	case AXI_OUTPUT_MODE_RAW16:
	case AXI_OUTPUT_MODE_RAW16_LSB:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RAW16;
		p_isp_ctx->output_raw_width = RAW_WIDTH_16;
		break;
	case AXI_OUTPUT_MODE_RAW24:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_RAW24;
		p_isp_ctx->output_raw_width = RAW_WIDTH_24;
		break;
	case AXI_OUTPUT_MODE_YUV444:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88;
		break;
	case AXI_OUTPUT_MODE_YUV422:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case AXI_OUTPUT_MODE_YUV422_10_8_8:
	case AXI_OUTPUT_MODE_YUV422_12_8_8:
#endif
		// modify 10/12bit in arm fw
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1;
		break;
	case AXI_OUTPUT_MODE_YUV420:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case AXI_OUTPUT_MODE_YUV420_10_8_8:
	case AXI_OUTPUT_MODE_YUV420_12_8_8:
#endif
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2;
		break;
	case AXI_OUTPUT_MODE_IR8:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_IR8;
		break;
	case AXI_OUTPUT_MODE_YUV420_RAW12:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW12;
		p_isp_ctx->output_raw_width = RAW_WIDTH_12;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW12:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW12;
		p_isp_ctx->output_raw_width = RAW_WIDTH_12;
		break;
	case AXI_OUTPUT_MODE_YUV420_RAW16:
	case AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW16;
		p_isp_ctx->output_raw_width = RAW_WIDTH_16;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW16:
	case AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
		ret = (int32_t)OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW16;
		p_isp_ctx->output_raw_width = RAW_WIDTH_16;
		break;
	default:
		ret = HB_FAILURE;
		break;
	}

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief execution axi mode cmd
*
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: ctx_attach
* @param[in] TmpIn: ochn_attr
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
static int32_t isp_execution_axi_mode_cmd(isp_hw_ctx_t *p_hw_ctx, isp_ctx_t *p_isp_ctx,
						 isp_attach_pipe_t *ctx_attach, isp_ochn_attr_t *ochn_attr)
{
	int32_t ret;
	uint8_t u8ret;
	uint32_t ret_value;
	int32_t axi_mode = -1;

	if (AXI_OUTPUT_MODE_DISABLE != ochn_attr->axi_output_mode) {
		axi_mode = convert_axi_output_mode(p_isp_ctx, ochn_attr->axi_output_mode);
		if (HB_FAILURE == axi_mode) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d]convert_axi_output_mode: ochn_attr->axi_output_mode = %d, is err",
			    ctx_attach->hw_id, ctx_attach->slot_id, ochn_attr->axi_output_mode);
			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}

		if (p_isp_ctx->output_raw_width > 0u) {
			ret = isp_drv_set_raw_pos(p_hw_ctx->hw_id, ctx_attach->slot_id, p_isp_ctx, ochn_attr);
			if (ret != HB_SUCCESS) {
				return HB_FAILURE;
			}
		}

		u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TIMAGE,
							 OUTPUT_AXI_MODE_ID, (uint32_t)axi_mode, COMMAND_SET,
							 &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			return HB_FAILURE;
		}
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]ochn_attr->axi_output_mode = %d", ctx_attach->hw_id,
		    ctx_attach->slot_id, ochn_attr->axi_output_mode);
		u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
							 OUTPUT_AXI_MODE_ID,
							 (uint32_t)OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE, COMMAND_SET,
							 &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :TGENERAL ACTIVE_CONTEXT",
			    ctx_attach->hw_id, ctx_attach->slot_id);
			return HB_FAILURE;
		}
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_ochn_attr
*
* @param[in] TmpIn: vctx
* @param[out] TmpOut: ochn_attr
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
static int32_t isp_set_output_attr(struct vio_video_ctx *vctx, isp_ochn_attr_t *ochn_attr)
{
	uint8_t u8ret;
	int32_t ret = HB_SUCCESS;
	uint32_t ret_value;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_attach_pipe_t *ctx_attach = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	ctx_attach = &p_hw_ctx->ctx_attach[vctx->ctx_id];

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, ctx_attach->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", ctx_attach->hw_id, ctx_attach->slot_id);
		return HB_FAILURE;
	}

	ret = isp_drv_check_output_attr(p_hw_ctx->hw_id, ctx_attach->slot_id, ochn_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_execution_axi_mode_cmd(p_hw_ctx, p_isp_ctx, ctx_attach, ochn_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if (STREAM_OUTPUT_MODE_DISABLE != ochn_attr->stream_output_mode) {
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
						 OUTPUT_STREAMING_MODE_ID,
						 (uint32_t)OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X2,
						 COMMAND_SET, &ret_value);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
		u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
						 OUTPUT_STREAMING_MODE_ID,
						 (uint32_t)OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X1,
						 COMMAND_SET, &ret_value);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		if (p_hw_ctx->hw_id == ISP_HW0) {
			u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
								 OUTPUT_STREAMING_MODE_ID,
								 (uint32_t)OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X1,
								 COMMAND_SET, &ret_value);
		} else if (p_hw_ctx->hw_id == ISP_HW1) {
			u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
								 OUTPUT_STREAMING_MODE_ID,
								 (uint32_t)OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X2,
								 COMMAND_SET, &ret_value);
		} else {
			LOG(LOG_ERR, "wrong hw id = %d", p_hw_ctx->hw_id);
		}
#endif

	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]ochn_attr->stream_output_mode = %d", ctx_attach->hw_id,
		    ctx_attach->slot_id, ochn_attr->axi_output_mode);
		u8ret = application_command_impl_with_id(p_hw_ctx->hw_id, ctx_attach->slot_id, TGENERAL,
							 OUTPUT_STREAMING_MODE_ID,
							 (uint32_t)OUT_FORMAT_STREAMING_OUTPUT_MODE_DISABLE,
							 COMMAND_SET, &ret_value);
	}

	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :TGENERAL ACTIVE_CONTEXT",
				ctx_attach->hw_id, ctx_attach->slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	(HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->ochn_attr, (const void *)ochn_attr, (uint32_t)sizeof(isp_ochn_attr_t));
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_pipe_exit_manual_mode
*
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
* @param[out] TmpOut: trigger_fail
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
static int32_t isp_pipe_exit_manual_mode(uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx, isp_ctx_t *p_isp_ctx)
{
	uint32_t count = ISP_MAGIC_40;
	uint16_t available;
	uint16_t ack_value;
	uint32_t hw_id = p_hw_ctx->hw_id;

	if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
		available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(p_hw_ctx->hw_id));
		ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(p_hw_ctx->hw_id));

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]Exit manual mode", hw_id, slot_id, p_isp_ctx->flow_id);
		while ((available & ((uint16_t)1 << slot_id)) != (ack_value & ((uint16_t)1 << slot_id))) {
			(void)system_timer_usleep(ISP_MAGIC_1000);
			available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(p_hw_ctx->hw_id));
			ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(p_hw_ctx->hw_id));
			count--;
			if (count == 0u) {
				LOG(LOG_ERR, "[hw%d][slot%d][S%d]Exit manual modei failed", hw_id, slot_id, p_isp_ctx->flow_id);
				break;
			}
		}
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]Exit manual mode success", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_pipe_exit_internal
*
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_isp_ctx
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
static int32_t isp_pipe_exit_internal(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx)
{
	uint32_t time_ms = ISP_MAGIC_40;

	if (0 != osal_sema_down_timeout(&p_isp_ctx->slot_sem, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d][slot%d]osal_sema_down_timeout err", hw_id, slot_id);
		return -ERESTARTSYS;
	}
	p_isp_ctx->stop_dealing = ISP_CMD_DOING;
	osal_sema_up(&p_isp_ctx->slot_sem);

	acamera_stop_ctx(hw_id, slot_id);
	if (ISP_CMD_DOING == p_isp_ctx->stop_dealing) /*PRQA S 2991,2995*/
	{
		while (ISP_CMD_DONE != p_isp_ctx->stop_dealing) /*PRQA S 2990*/
		{
			(void)system_timer_usleep(ISP_MAGIC_1000);

			if (0u == time_ms) {
				LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]cmd api stop, timeout", hw_id, slot_id, p_isp_ctx->flow_id);
				break;
			}
			time_ms--;
		}
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_pipe_exit_update_isp_fw_ctx_t
*
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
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
static int32_t isp_pipe_exit_update_isp_fw_ctx_t(isp_hw_ctx_t *p_hw_ctx, const uint32_t slot_id)
{
	uint32_t isp_pipe;
	int32_t ret;
	isp_fw_ctx_t *p_fw_ctx = isp_drv_get_fw_ctx();
	uint32_t flow_id = 0;

	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_fw_ctx is = %pK null", p_hw_ctx->hw_id, slot_id, p_fw_ctx);

		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	isp_pipe = p_hw_ctx->hw_id * (((uint32_t)ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + slot_id;
	ret = isp_get_isp_flow_id(p_hw_ctx->hw_id, slot_id, &flow_id);
	if (ret < 0)
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]flow_id is error", p_hw_ctx->hw_id, slot_id, flow_id);
	else
		p_fw_ctx->attach.logic_attach[flow_id].ctx_id = ISP_INVAILD_VALUE;

	p_fw_ctx->attach.pipe_attach[isp_pipe].hw_id = ISP_INVAILD_VALUE;
	p_fw_ctx->attach.pipe_attach[isp_pipe].slot_id = ISP_INVAILD_VALUE;
	p_fw_ctx->attach.pipe_attach[isp_pipe].ctx_id = ISP_INVAILD_VALUE;
	p_fw_ctx->attach.pipe_attach[isp_pipe].flow_id = ISP_INVAILD_VALUE;
	p_fw_ctx->attach.pipe_attach[isp_pipe].isp_pipe = ISP_INVAILD_VALUE;

	if ((p_hw_ctx->slot_actives > 0u) && (p_hw_ctx->slot_actives <= ISP_SOC_SLOTS_MAX)) {
		p_hw_ctx->slot_actives -= 1u;
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]slot_actives = %d, is error", p_hw_ctx->hw_id, slot_id,
		     flow_id, p_hw_ctx->slot_actives);
		p_hw_ctx->slot_actives = 0;
	}

#ifdef ISP_STL
	if (0u == p_hw_ctx->slot_actives) {
		isp_stl_deinit(p_hw_ctx->hw_id);
	}
#endif

	return HB_SUCCESS;
}

static int32_t isp_stat_buf_deinit(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret;
	int32_t retval = HB_SUCCESS;

	ret = ae_stat_buf_deinit(hw_id, slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d] stat ae buf deinit failed", hw_id, slot_id);
		retval = ret;
	}
	ret = awb_stat_buf_deinit(hw_id, slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d] stat awb buf deinit failed", hw_id, slot_id);
		retval = ret;
	}
	ret = ae5bin_stat_buf_deinit(hw_id, slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d] stat ae5bin buf deinit failed", hw_id, slot_id);
		retval = ret;
	}
	isp_context_mem_free(hw_id, slot_id);

	return retval;
}
/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_pipe_exit_update_isp_fw_ctx_t
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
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
static int32_t isp_slot_exit(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret;
	uint32_t isp_pipe;

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	sensor_private_t *priv;
	sensor_param_t *cfg = (sensor_param_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = isp_drv_get_hw_ctx(hw_id);

	ret = isp_drv_check_flow_and_pipe(isp_pipe);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d][slot%d]exit check isp_pipe = %d failed", hw_id, slot_id, isp_pipe);
		return HB_FAILURE;
	}

	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}
	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	cfg = &priv->param;

	if (HB_FALSE == p_isp_ctx->slot_init) {
		LOG(LOG_ERR, "[hw%d][slot%d]slot_init was disabled", hw_id, slot_id);
		sbuf_deinit(&acamera_isp_ctx_ptr->fsmgr.sbuf_fsm);
		return HB_SUCCESS;
	}

	if (0 != osal_sema_down_timeout(&p_isp_ctx->slot_sem, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d][slot%d]osal_sema_down_timeout err", hw_id, slot_id);
		return -ERESTARTSYS;
	}

	if (0 != osal_sema_down_timeout(&p_isp_ctx->close_sem, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d][slot%d]osal_sema_down_timeout err", hw_id, slot_id);
		osal_sema_up(&p_isp_ctx->slot_sem);
		return -ERESTARTSYS;
	}

	ret = isp_stat_buf_deinit(hw_id, slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Exit buf deinit failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}

	(HB_VOID) system_memset((HB_VOID *)&cfg->modes_table[isp_pipe], 0x00, (uint32_t)sizeof(sensor_mode_t));
	(HB_VOID) system_memset((HB_VOID *)&p_isp_ctx->isp_attr, 0x00, (uint32_t)sizeof(isp_attr_t));
	p_isp_ctx->slot_init = HB_FALSE;
	p_isp_ctx->slot_start = HB_FALSE;
	p_isp_ctx->isp_cim_stop_state = HB_FALSE;
	p_isp_ctx->isp_mcfe_start = HB_FALSE;
	p_isp_ctx->slot_filp = HB_NULL;
	p_isp_ctx->is_sensor = HB_FALSE;
	p_isp_ctx->cimdma_crc_drop = HB_FALSE;
	osal_sema_up(&p_isp_ctx->close_sem);
	osal_sema_up(&p_isp_ctx->slot_sem);

	if ((p_isp_ctx->is_remote == HB_FALSE) && (SCHED_MODE_MANUAL != p_hw_ctx->sched_mode)) {
		ret = isp_put_clear_input_list(p_isp_ctx);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]isp_put_clear_input_list fail", hw_id, slot_id, p_isp_ctx->flow_id);
		}
	}
	acamera_isp_ctx_ptr->mcfe_err_return = 0;


	ret = isp_pipe_exit_manual_mode(slot_id, p_hw_ctx, p_isp_ctx);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Exit manual mode failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}

	ret = isp_pipe_exit_internal(hw_id, slot_id, p_isp_ctx);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Exit internal failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}

	ret = isp_pipe_exit_update_isp_fw_ctx_t(p_hw_ctx, slot_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Exit fw failed", hw_id, slot_id, p_isp_ctx->flow_id);
	}
	memset(&(p_hw_ctx->isp_ctx[slot_id].ochn_attr), 0x00, (uint32_t)sizeof(isp_ochn_attr_t));
	memset(&(p_hw_ctx->isp_ctx[slot_id].isp_attr), 0x00, (uint32_t)sizeof(isp_attr_t));
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for hb_isp_release_internal
*
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: i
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
static int32_t hb_isp_release_internal(isp_hw_ctx_t *p_hw_ctx, uint32_t i)
{
	uint32_t counter = 0;
	uint32_t deinit_time_ms = ISP_MAGIC_5000;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_ctx_t *p_isp_ctx ;

	if(HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[slot%d]p_hw_ctx pointer is null", i);
		return HB_VIO_ISP_NULL_POINTER;
	}

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, i);
	if(HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx pointer is null", p_hw_ctx->hw_id, i);
		return HB_VIO_ISP_NULL_POINTER;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, i);
	if(HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]acamera_isp_ctx_ptr pointer is null", p_hw_ctx->hw_id, i, p_isp_ctx->flow_id);
		return HB_VIO_ISP_NULL_POINTER;
	}

	if (HB_FALSE == p_isp_ctx->is_remote) {
		//slot0~3,use the hw counter
		(void)isp_drv_get_input_port_counter(p_hw_ctx->hw_id, i, &counter);
		p_hw_ctx->frame_monitor.input_counter[i] = counter;
	}

	p_hw_ctx->frame_monitor.input_frame[i] = 0;
	p_hw_ctx->frame_monitor.slot_mcbe_frame[i] = 0;

	if (acamera_isp_ctx_ptr->pipe_release == HB_FALSE) {
		sbuf_deinit(&acamera_isp_ctx_ptr->fsmgr.sbuf_fsm);
	} else {
		acamera_start_ctx(p_hw_ctx->hw_id, i);
		acamera_stop_ctx(p_hw_ctx->hw_id, i);
		if (0 != osal_sema_down_timeout(&p_isp_ctx->slot_sem, SOFT_SEM_TIMER_OUT_MS)) {
			LOG(LOG_ERR, "[hw%d][slot%d]osal_sema_down_timeout err", p_hw_ctx->hw_id, i);
			return -ERESTARTSYS;
		}
		p_isp_ctx->deinit_dealing = ISP_CMD_DOING;
		osal_sema_up(&p_isp_ctx->slot_sem);

		acamera_deinit_ctx(p_hw_ctx->hw_id, i);

		if (ISP_CMD_DOING == p_isp_ctx->deinit_dealing) {
			while (ISP_CMD_DONE != p_isp_ctx->deinit_dealing) {
				(void)system_timer_usleep(ISP_MAGIC_1000);
				if (0u == deinit_time_ms) {
					LOG(LOG_ERR, "[hw%d][slot%d][S%d]wait deinit timeout, status = %d",
					    p_hw_ctx->hw_id, i, p_isp_ctx->flow_id, p_isp_ctx->fsmgr_status);
					break;
				}
				deinit_time_ms--;
			}
		}
	}
	return 0;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for check_raw_buffer_status
*
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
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
static void check_raw_buffer_status(isp_hw_ctx_t *p_hw_ctx, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	module_mcfe_bufset_t *bufset;
	uint32_t buf0_status = 0, buf1_status = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr =
		(acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);
	aframe_t *filled_frame = NULL;

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, (uint32_t)slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_WARNING, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return;
	}

	if (SCHED_MODE_PASS_THRU == p_isp_ctx->isp_attr.sched_mode) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]pastthru do not need check", p_hw_ctx->hw_id, slot_id);
		return;
	}

	if ((module_mcfe_bufset_t *)HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		LOG(LOG_WARNING, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (HB_FALSE == p_isp_ctx->is_remote) {
		if ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0] ||
		    (module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0]) {
			LOG(LOG_WARNING,
			    "[hw%d][slot%d]bufset->buffs.buff[0][0] = %pK, bufset->buffs.buff[1][0] = %pK",
			    p_hw_ctx->hw_id, slot_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
			return;
		}

		buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
							bufset->buffs.buff[0][0]->index);
		buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type,
							bufset->buffs.buff[1][0]->index);

		if (ISP_BUFFER_STATUS_FILLED == buf0_status)
			mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
						  bufset->buffs.buff[0][0]->index, 0);
		if (ISP_BUFFER_STATUS_FILLED == buf1_status)
			mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type,
						  bufset->buffs.buff[1][0]->index, 0);

		(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[0], 0, (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
		(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[1], 0, (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[1]));
	} else {
		if ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) {
			LOG(LOG_WARNING, "[hw%d][slot%d]bufset->buffs.buff[0][0] = %pK", p_hw_ctx->hw_id, slot_id,
			    bufset->buffs.buff[0][0]);
			return;
		}

		buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
							bufset->buffs.buff[0][0]->index);

		if (ISP_BUFFER_STATUS_FILLED == buf0_status) {
			if (frame_stream_get_frame(p_hw_ctx->hw_id, (uint32_t)slot_id, AFRAME_TYPE_RAW,
						   AFRAME_STATE_EMPTY, &filled_frame)) {
				LOG(LOG_WARNING, "[hw%d][slot%d]Failed to get raw empty frame.", p_hw_ctx->hw_id,
				    slot_id);
				filled_frame = (aframe_t *)HB_NULL;
			}
			mcfe_hwif_buff_status_set(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
						  bufset->buffs.buff[0][0]->index, 0);
		}
	}
}
/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_pipe_stop
*
* @param[in] TmpIn: vctx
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
static int32_t isp_pipe_stop(struct vio_video_ctx *vctx)
{
	int32_t ret;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t slot_id;
	uint32_t hw_id;
	uint32_t iterations = 0;
	uint32_t counter_demosaic;
	uint32_t counter_sensor;
	uint8_t status;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}
	hw_id = p_hw_ctx->hw_id;
	ret = isp_get_slot_by_ctx(vctx, &slot_id);
	if(ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d]isp_get_slot_by_ctx fail", hw_id);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (vctx->ctx_id >= p_hw_ctx->vps_device[0].max_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]vctx->ctx_id = %d is invaild, must be less than max_ctx(%d)",
		    hw_id, slot_id, vctx->ctx_id, p_hw_ctx->vps_device[0].max_ctx);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) {
		while (iterations < 100u) {
			counter_demosaic = acamera_frontend_frame_counter_isp_demosaic_frame_count_read(phy_addr_isp(hw_id));
			counter_sensor = acamera_frontend_frame_counter_sensor_1_frame_count_read(phy_addr_isp(hw_id));
			if (counter_sensor - counter_demosaic == 0u) {
				LOG_PR_INFO("[hw%d][slot%d]wait idle after %d ms, counter_sensor=%d, counter_demosaic=%d",
				    hw_id, slot_id, iterations, counter_sensor, counter_demosaic);
				break;
			}
			system_timer_usleep(1000u);
			iterations++;
		}

		if (iterations >= 100u) {
			LOG_PR_INFO("[hw%d][slot%d]Wait idle timeout after %d ms, counter_sensor=%d, counter_demosaic=%d",
				    hw_id, slot_id, iterations, counter_sensor, counter_demosaic);
		}
	} else {
		while (iterations < 100u) {
			status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), slot_id);
			if (status == (uint8_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_IDLE) {
				LOG_PR_INFO("[hw%d][slot%d]wait idle after %d ms, slot_statue = %d",
				    hw_id, slot_id, iterations, status);
				break;
			}
			system_timer_usleep(1000u);
			iterations++;
		}

		if (iterations >= 100u) {
			LOG_PR_INFO("[hw%d][slot%d]Wait idle timeout after %d ms, status=%d.", hw_id, slot_id, iterations,
				acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), slot_id));
		}
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}
	p_isp_ctx->slot_start = HB_FALSE;
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_video_streamoff
*
* @param[in] TmpIn: vctx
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
static int32_t isp_video_streamoff(struct vio_video_ctx *vctx)
{
	int32_t ret = HB_SUCCESS;
	uint32_t slot_id;
	struct vio_subdev *vdev;
	vdev = vctx->vdev;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;


	if (vdev->id == VNODE_ID_SRC) {
		ret = isp_pipe_stop(vctx);
		isp_get_slot_by_ctx(vctx, &slot_id);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_hw_ctx = vctx->device;
		LOG_PR_INFO("[hw%d][slot%d][S%d]isp_video_streamoff", p_hw_ctx->hw_id, slot_id, vctx->flow_id);
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_slot_stat_init(struct vio_video_ctx *vctx)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t slot_id;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	ret = ae_stat_buf_init(p_hw_ctx->hw_id, slot_id);
	if (HB_SUCCESS != ret) {
		osal_sema_up(&p_isp_ctx->slot_sem);
		return ret;
	}

	ret = awb_stat_buf_init(p_hw_ctx->hw_id, slot_id);
	if (HB_SUCCESS != ret) {
		(HB_VOID) ae_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		osal_sema_up(&p_isp_ctx->slot_sem);
		return ret;
	}

	ret = ae5bin_stat_buf_init(p_hw_ctx->hw_id, slot_id);
	if (HB_SUCCESS != ret) {
		(HB_VOID) ae_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		(HB_VOID) awb_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		osal_sema_up(&p_isp_ctx->slot_sem);
		return ret;
	}
	ret = isp_context_mem_init(p_hw_ctx->hw_id, slot_id);
	if (HB_SUCCESS != ret) {
		(HB_VOID) ae_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		(HB_VOID) awb_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		(HB_VOID) ae5bin_stat_buf_deinit(p_hw_ctx->hw_id, slot_id);
		osal_sema_up(&p_isp_ctx->slot_sem);
		return ret;
	}
	osal_sema_up(&p_isp_ctx->slot_sem);

	LOG_PR_INFO("[hw%d][slot%d] stat buf init done", p_hw_ctx->hw_id, slot_id);
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_video_streamoff
*
* @param[in] TmpIn: vctx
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
static int32_t isp_slot_start(struct vio_video_ctx *vctx)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t slot_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	p_isp_ctx->slot_start = HB_TRUE;
	p_isp_ctx->isp_cim_stop_state = HB_FALSE;

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_output_buf_attr
*
* @param[in] TmpIn: group_attr
* @param[in] TmpIn: axi_output_mode
* @param[in] TmpIn: ochn_data_width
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_09
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static void isp_set_output_buf_attr(struct vbuf_group_info *group_attr, isp_axi_output_mode_e axi_output_mode,
					      uint32_t *ochn_data_width)
{
	switch (axi_output_mode) {
	case AXI_OUTPUT_MODE_RGB888:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RGB24;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 24;
		break;
	case AXI_OUTPUT_MODE_RAW8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW8;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_RAW10:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW10;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 10;
		break;
	case AXI_OUTPUT_MODE_RAW12:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW12;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 12;
		break;
	case AXI_OUTPUT_MODE_RAW16:
	case AXI_OUTPUT_MODE_RAW16_LSB:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW16;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 16;
		break;
	case AXI_OUTPUT_MODE_RAW24:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW24;
		group_attr->info[0].buf_attr.planecount = 1;
		*ochn_data_width = 24;
		break;
	case AXI_OUTPUT_MODE_YUV444:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV24;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_YUV422:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV16;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_YUV420:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV12;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 8;
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case AXI_OUTPUT_MODE_YUV420_10_8_8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV12_10_8_8;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 16;
		break;
	case AXI_OUTPUT_MODE_YUV420_12_8_8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV12_12_8_8;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 16;
		break;
	case AXI_OUTPUT_MODE_YUV422_10_8_8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV16_10_8_8;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 16;
		break;
	case AXI_OUTPUT_MODE_YUV422_12_8_8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV16_12_8_8;
		group_attr->info[0].buf_attr.planecount = 2;
		*ochn_data_width = 16;
		break;
#endif
	case AXI_OUTPUT_MODE_YUV420_RAW12:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV12;
		group_attr->info[0].buf_attr.planecount = 2;
		group_attr->info[1].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW12;
		group_attr->info[1].buf_attr.planecount = 1;
		group_attr->info[1].buf_attr.width = group_attr->info[0].buf_attr.width;
		group_attr->info[1].buf_attr.height = group_attr->info[0].buf_attr.height;
		group_attr->info[1].buf_attr.wstride =
			AFRAME_ALIGN_PLANE(group_attr->info[1].buf_attr.width * 3u / 2u);
		group_attr->info[1].buf_attr.vstride = group_attr->info[1].buf_attr.height;
		group_attr->bit_map |= (1u << 1);
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW12:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV16;
		group_attr->info[0].buf_attr.planecount = 2;
		group_attr->info[1].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW12;
		group_attr->info[1].buf_attr.planecount = 1;
		group_attr->info[1].buf_attr.width = group_attr->info[0].buf_attr.width;
		group_attr->info[1].buf_attr.height = group_attr->info[0].buf_attr.height;
		group_attr->info[1].buf_attr.wstride =
			AFRAME_ALIGN_PLANE(group_attr->info[1].buf_attr.width * 3u / 2u);
		group_attr->info[1].buf_attr.vstride = group_attr->info[1].buf_attr.height;
		group_attr->bit_map |= (1u << 1);
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_YUV420_RAW16:
	case AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV12;
		group_attr->info[0].buf_attr.planecount = 2;
		group_attr->info[1].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW16;
		group_attr->info[1].buf_attr.planecount = 1;
		group_attr->info[1].buf_attr.width = group_attr->info[0].buf_attr.width;
		group_attr->info[1].buf_attr.height = group_attr->info[0].buf_attr.height;
		group_attr->info[1].buf_attr.wstride =
			AFRAME_ALIGN_PLANE(group_attr->info[1].buf_attr.width * 2u);
		group_attr->info[1].buf_attr.vstride = group_attr->info[1].buf_attr.height;
		group_attr->bit_map |= (1u << 1);
		*ochn_data_width = 8;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW16:
	case AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NV16;
		group_attr->info[0].buf_attr.planecount = 2;
		group_attr->info[1].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW16;
		group_attr->info[1].buf_attr.planecount = 1;
		group_attr->info[1].buf_attr.width = group_attr->info[0].buf_attr.width;
		group_attr->info[1].buf_attr.height = group_attr->info[0].buf_attr.height;
		group_attr->info[1].buf_attr.wstride =
			AFRAME_ALIGN_PLANE(group_attr->info[1].buf_attr.width * 2u);
		group_attr->info[1].buf_attr.vstride = group_attr->info[1].buf_attr.height;
		group_attr->bit_map |= (1u << 1);
		*ochn_data_width = 8;
		break;
	default:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NONE;
		group_attr->info[0].buf_attr.planecount = 0;
		group_attr->is_alloc = 0;
		group_attr->bit_map = 0;
		*ochn_data_width = 0;
		break;
	}
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_video_reqbufs_src
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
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
static int32_t isp_video_reqbufs_src(struct vio_video_ctx *vctx, uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx,
					   isp_ctx_t *p_isp_ctx, struct vbuf_group_info *group_attr)
{
	acamera_isp_ctx_ptr_t p_acamera_ctx;
	sensor_fsm_t* p_fsm;

	if (p_isp_ctx->is_sensor ) {
		p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);
		p_fsm = &p_acamera_ctx->fsmgr.sensor_fsm;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		sensor_private_t *priv = (sensor_private_t *)p_acamera_ctx->fsmgr.sensor_fsm.drv_priv;
		sensor_param_t *cfg = &priv->param;
		if ((sensor_param_t *)HB_NULL == cfg) {
			LOG(LOG_ERR, "[hw%d][slot%d]cfg = %pK ", p_hw_ctx->hw_id, slot_id, cfg);
			return HB_FAILURE;
		}
		cfg->flow_id = vctx->flow_id;

		p_fsm->s_param = p_fsm->ctrl.get_parameters(p_fsm->drv_priv);
		if (p_fsm->s_param != NULL) {
			LOG_PR_INFO("[hw%d][slot%d]sensor data width is %d", p_hw_ctx->hw_id, slot_id,
			    p_fsm->s_param->data_width);
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]isp sensor ops is null", p_hw_ctx->hw_id, slot_id);
			return HB_FAILURE;
		}
		p_isp_ctx->ichn_data_width = p_fsm->s_param->data_width;
		if (!p_isp_ctx->is_remote) {
			group_attr->is_alloc = 1u;
			group_attr->buffers_num = 2u;
			p_isp_ctx->alloc_src_flag = HB_TRUE;
		} else {
			group_attr->is_alloc = 0;
		}
	} else {
		p_isp_ctx->ichn_data_width = DEFAULT_RAW_WIDTH;
		if (!p_isp_ctx->is_remote && p_isp_ctx->isp_attr.work_mode != ISP_WORK_MODE_NOMAL) {
			group_attr->is_alloc = 1u;
			group_attr->buffers_num = 2u;
			p_isp_ctx->alloc_src_flag = HB_TRUE;
		} else {
			group_attr->is_alloc = 0;
		}
	}

	group_attr->bit_map = 1;
	group_attr->is_contig = 1;
	group_attr->vbuf_type_mask = ISP_RAW_BUFFER_MASK;
	group_attr->info[0].buf_attr.planecount = 1;

	switch (p_isp_ctx->ichn_data_width) {
	case 8:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW8;
		break;
	case 10:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW10;
		break;
	case 12:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW12;
		break;
	case 16:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW16;
		break;
	case 20:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW20;
		break;
	case 24:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_RAW24;
		break;
	default:
		group_attr->info[0].buf_attr.format = (int32_t)MEM_PIX_FMT_NONE;
		LOG(LOG_WARNING, "[hw%d][slot%d]Invalid data width %d", p_hw_ctx->hw_id, slot_id,
		    p_isp_ctx->ichn_data_width);
		break;
	}
	p_isp_ctx->ichn_format = group_attr->info[0].buf_attr.format;
	p_isp_ctx->ichn_wstride = AFRAME_ALIGN_PLANE(p_isp_ctx->isp_attr.size.width * p_isp_ctx->ichn_data_width / 8u);
	if (p_isp_ctx->ichn_attr.input_crop_cfg.enable) {
		group_attr->info[0].buf_attr.width = p_isp_ctx->ichn_attr.input_crop_cfg.rect.width;
		group_attr->info[0].buf_attr.height = p_isp_ctx->ichn_attr.input_crop_cfg.rect.height;
	} else {
		group_attr->info[0].buf_attr.width = p_isp_ctx->isp_attr.size.width;
		group_attr->info[0].buf_attr.height = p_isp_ctx->isp_attr.size.height;
	}
	group_attr->info[0].buf_attr.wstride =
		AFRAME_ALIGN_PLANE(group_attr->info[0].buf_attr.width * p_isp_ctx->ichn_data_width / 8u);
	group_attr->info[0].buf_attr.vstride = p_isp_ctx->isp_attr.size.height;

	return HB_SUCCESS;
}


/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_video_reqbufs
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: group_attr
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
static int32_t isp_video_reqbufs(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr)
{
	int32_t ret = HB_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	isp_hw_ctx_t *p_hw_ctx = vctx->device;
	uint32_t slot_id;
	uint32_t ochn_data_width;

	isp_get_slot_by_ctx(vctx, &slot_id);
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d], p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (p_isp_ctx->is_sensor && p_isp_ctx->isp_attr.work_mode != ISP_WORK_MODE_NOMAL) {
		LOG(LOG_ERR, "[hw%d][slot%d]Don't allow enable tpg in sensor mode", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	LOG_PR_INFO("[hw%d][slot%d][S%d]Entry isp reqbuf func,sensor=%d, tpg=%d", p_hw_ctx->hw_id, slot_id,
	    vctx->flow_id, p_isp_ctx->is_sensor, p_isp_ctx->isp_attr.work_mode);
	if (vctx->id == VNODE_ID_SRC) {
		ret = isp_video_reqbufs_src(vctx, slot_id, p_hw_ctx, p_isp_ctx, group_attr);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_video_reqbufs_src fail", p_hw_ctx->hw_id,
			    slot_id);
			return ret;
		}

		if ((HB_TRUE == p_isp_ctx->is_sensor) && (1u == p_isp_ctx->bind_cim)) {
			if (p_isp_ctx->ichn_wstride != p_isp_ctx->cim_wstride) {
				LOG(LOG_ERR, "[hw%d][slot%d]bind check stride failed, isp wstride=%d, cim wstride%d",
				    p_hw_ctx->hw_id, slot_id, p_isp_ctx->ichn_wstride, p_isp_ctx->cim_wstride);
				return HB_FAILURE;
			}

			if (p_isp_ctx->ichn_format != p_isp_ctx->cim_format) {
				LOG(LOG_ERR, "[hw%d][slot%d]bind check format failed, isp format=%d, cim format=%d",
				    p_hw_ctx->hw_id, slot_id, p_isp_ctx->ichn_format, p_isp_ctx->cim_format);
				return HB_FAILURE;
			}
			LOG(LOG_WARNING, "[hw%d][slot%d]cim bind check finished", p_hw_ctx->hw_id, slot_id);
		}
	} else {
		if (p_isp_ctx->ochn_attr.output_crop_cfg.enable) {
			group_attr->info[0].buf_attr.width = p_isp_ctx->ochn_attr.output_crop_cfg.rect.width;
			group_attr->info[0].buf_attr.height = p_isp_ctx->ochn_attr.output_crop_cfg.rect.height;
		} else if (p_isp_ctx->ichn_attr.input_crop_cfg.enable) {
			group_attr->info[0].buf_attr.width = p_isp_ctx->ichn_attr.input_crop_cfg.rect.width;
			group_attr->info[0].buf_attr.height = p_isp_ctx->ichn_attr.input_crop_cfg.rect.height;
		} else {
			group_attr->info[0].buf_attr.width = p_isp_ctx->isp_attr.size.width;
			group_attr->info[0].buf_attr.height = p_isp_ctx->isp_attr.size.height;
		}
		group_attr->bit_map = 1;
		group_attr->is_contig = 1;
		group_attr->vbuf_type_mask = ISP_YUV_BUFFER_MASK;

		isp_set_output_buf_attr(group_attr, p_isp_ctx->ochn_attr.axi_output_mode, &ochn_data_width);

		group_attr->info[0].buf_attr.wstride =
			AFRAME_ALIGN_PLANE(group_attr->info[0].buf_attr.width * ochn_data_width / 8u);
		group_attr->info[0].buf_attr.vstride = group_attr->info[0].buf_attr.height;

		if (p_isp_ctx->ochn_attr.stream_output_mode == STREAM_OUTPUT_MODE_DISABLE) {
			p_isp_ctx->ochn_format = group_attr->info[0].buf_attr.format;
		} else {
			//J6E ISP-otf-YNR-otf-PYM format YUV420 or ISP-otf-PYM YUV422
			//J6P ISP-otf-YNR-otf-PYM format YUV420
			//J6B ISP-otf-PYM format YUV422_y12bit
			p_isp_ctx->ochn_format = (int32_t)MEM_PIX_FMT_NV12;
		}
		p_isp_ctx->ochn_wstride = group_attr->info[0].buf_attr.wstride;
	}

	LOG(LOG_NOTICE,
	    "[hw%d][slot%d]vctx->id = %d, group_attr->info[0].buf_attr.width = %d, height = %d, wstride = %d, vstride= %d",
	    p_hw_ctx->hw_id, slot_id, vctx->id, group_attr->info[0].buf_attr.width,
	    group_attr->info[0].buf_attr.height, group_attr->info[0].buf_attr.wstride,
	    group_attr->info[0].buf_attr.vstride);

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_get_pub_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: isp_attr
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
static int32_t isp_get_pub_attr(struct vio_video_ctx *vctx, isp_attr_t *isp_attr)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx;
	int32_t ret;
	uint32_t slot_id;
	uint32_t hw_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);
	if (slot_id == (uint32_t)ISP_INVAILD_VALUE) {
		ret = isp_get_hw_id_slot_id(vctx->flow_id, &hw_id, &slot_id);
		if (ret != 0) {
			LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", vctx->flow_id, ret);
			return -EFAULT;
		}
		LOG_PR_INFO("[S%d][ctx%d][hw%d][slot%d]subprocess get stats scenario", vctx->flow_id, vctx->ctx_id, hw_id, slot_id);
	}

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	(HB_VOID) system_memcpy((HB_VOID *)isp_attr, (HB_VOID *)&p_isp_ctx->isp_attr, (uint32_t)sizeof(isp_attr_t));
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_get_ochn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: ochn_attr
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
static int32_t isp_get_ochn_attr(struct vio_video_ctx *vctx, isp_ochn_attr_t *ochn_attr)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx;
	uint32_t slot_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	(HB_VOID) system_memcpy((HB_VOID *)ochn_attr, (HB_VOID *)&p_isp_ctx->ochn_attr, (uint32_t)sizeof(isp_ochn_attr_t));
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_get_ichn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: ichn_attr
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
static int32_t isp_get_ichn_attr(struct vio_video_ctx *vctx, isp_ichn_attr_t *ichn_attr)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx;
	uint32_t slot_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	(HB_VOID) system_memcpy((HB_VOID *)ichn_attr, (HB_VOID *)&p_isp_ctx->ichn_attr, (uint32_t)sizeof(isp_ichn_attr_t));
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}
/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_get_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_get_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint64_t ret_u64;
	struct vio_subdev *vdev;
	isp_attr_t isp_attr;
	vdev = vctx->vdev;

	if (vdev->id == VNODE_ID_SRC) {
		ret = isp_get_pub_attr(vctx, &isp_attr);
		if (ret != HB_SUCCESS) {
			return ret;
		}

		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_to_app((void *)arg, (void *)&isp_attr, (uint32_t)sizeof(isp_attr_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[flow%d]osal_copy_to_app error", vctx->flow_id);
			ret = -EFAULT;
		}
	}

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_output_crop_enable
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: output_crop_cfg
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
static int32_t isp_set_output_crop_enable(uint32_t hw_id, uint32_t slot_id, const crop_cfg_t *output_crop_cfg)
{
	uint8_t u8ret;
	uint32_t ret_value;
	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_WIDTH_ID,
						 output_crop_cfg->rect.width, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_WIDTH_ID", hw_id, slot_id);
		return HB_FAILURE;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_HEIGHT_ID,
						 output_crop_cfg->rect.height, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_HEIGHT_ID", hw_id, slot_id);
		return HB_FAILURE;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_XOFFSET_ID,
						 (uint32_t)output_crop_cfg->rect.x, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_XOFFSET_ID", hw_id, slot_id);
		return HB_FAILURE;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_YOFFSET_ID,
						 (uint32_t)output_crop_cfg->rect.y, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_YOFFSET_ID", hw_id, slot_id);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS],  ## violation reason SYSSW_V_10.5_01
	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_ENABLE_ID,
						 (uint32_t)output_crop_cfg->enable, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_ENABLE_ID", hw_id, slot_id);
		return HB_FAILURE;
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_output_crop
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: output_crop_cfg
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
static int32_t isp_set_output_crop(uint32_t hw_id, uint32_t slot_id, const crop_cfg_t *output_crop_cfg)
{
	uint8_t u8ret = HB_SUCCESS;
	uint32_t ret_value;
	int32_t ret = HB_SUCCESS;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS],	## violation reason SYSSW_V_10.5_01
	u8ret = application_command_impl_with_id(hw_id, slot_id, TIMAGE, IMAGE_CROP_ENABLE_ID,
						 (uint32_t)output_crop_cfg->enable, COMMAND_SET, &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :IMAGE_CROP_ENABLE_ID", hw_id,
			slot_id);
		return HB_FAILURE;
	}
	if ( HB_TRUE == output_crop_cfg->enable )
		ret = isp_set_output_crop_enable(hw_id, slot_id, output_crop_cfg);

	return ret;

}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_preset_mode
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: sensor_mode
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
static int32_t isp_set_preset_mode(uint32_t hw_id, uint32_t slot_id, const sensor_mode_t *sensor_mode,
				  const isp_ichn_attr_t *ichn_attr)
{
	uint8_t u8ret;
	int32_t ret;
	uint32_t ret_value;
	uint32_t isp_pipe;
	uint32_t invaild_param = 0;

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)HB_NULL;
	sensor_private_t *priv = (sensor_private_t *)HB_NULL;
	sensor_param_t *cfg = (sensor_param_t *)HB_NULL;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	cfg = &priv->param;

	ret = isp_drv_check_flow_and_pipe(isp_pipe);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp_pipe = %d, is invaild", hw_id, slot_id, isp_pipe);
		return ret;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	//get preset value
	u8ret = application_command_impl_with_id(hw_id, slot_id, TSENSOR, SENSOR_PRESET, invaild_param, COMMAND_GET,
						 &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error : SENSOR_PRESET", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}
	(void)memcpy((void *)&(cfg->modes_table[isp_pipe]), (const void *)sensor_mode, (uint32_t)sizeof(sensor_mode_t));
	p_isp_ctx->pub_attr_dealing = ISP_CMD_DOING;
	LOG_PR_INFO("[hw%d][slot%d]Processing event: %d", hw_id, slot_id, p_isp_ctx->pub_attr_dealing);
	osal_sema_up(&p_isp_ctx->slot_sem);

	/* only input0~input3 is supported input crop.*/
	if (HB_TRUE == ichn_attr->input_crop_cfg.enable) {
		cfg->modes_table[isp_pipe].resolution.width = (uint16_t)ichn_attr->input_crop_cfg.rect.width;
		cfg->modes_table[isp_pipe].resolution.height = (uint16_t)ichn_attr->input_crop_cfg.rect.height;
	}

	u8ret = application_command_impl_with_id(hw_id, slot_id, TSENSOR, SENSOR_PRESET, isp_pipe, COMMAND_SET,
						 &ret_value);
	if (u8ret != (uint8_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error :SENSOR_PRESET", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (HB_TRUE == ichn_attr->input_crop_cfg.enable) {
		(HB_VOID) isp_drv_set_input_crop(hw_id, slot_id, &ichn_attr->input_crop_cfg);
		LOG_PR_INFO("[hw%d][slot%d]set input crop", hw_id, slot_id);
	}
	return HB_SUCCESS;
}


/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for convert_sensor_mode
*
* @param[in] TmpIn: isp_attr
* @param[in] TmpIn: sensor_mode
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
static int32_t convert_sensor_mode(isp_attr_t *isp_attr, sensor_mode_t *sensor_mode)
{
	int32_t ret = HB_SUCCESS;
	uint32_t hw_id;
	uint32_t slot_id;

	if (((isp_attr_t *)HB_NULL == isp_attr) || ((sensor_mode_t *)HB_NULL == sensor_mode)) {
		LOG(LOG_ERR, "isp_attr = %pK or sensor_mode = %pK is null", isp_attr, sensor_mode);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	hw_id = isp_attr->channel.hw_id;
	slot_id = isp_attr->channel.slot_id;

	sensor_mode->fps = (uint32_t)isp_attr->frame_rate;
	sensor_mode->resolution.width = (uint16_t)isp_attr->size.width;
	sensor_mode->resolution.height = (uint16_t)isp_attr->size.height;
	switch (isp_attr->hdr_mode) {
	case HDR_MODE_LINEAR:
		sensor_mode->wdr_mode = WDR_MODE_LINEAR;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_ONE;
		sensor_mode->channel_info.channel_desc[0].exposure_bit_width = ISP_EXPOSURE_WIDTH_12;
		sensor_mode->channel_info.channel_desc[0].data_type = DATA_TYPE_LINEAR;
		sensor_mode->channel_info.channel_desc[0].cv = CAP_NATIVE_PASS_THROUGH;
		break;

	case HDR_MODE_NATIVE:
		sensor_mode->wdr_mode = WDR_MODE_NATIVE;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_ONE;
		sensor_mode->channel_info.channel_desc[0].exposure_bit_width = ISP_EXPOSURE_WIDTH_12;
		sensor_mode->channel_info.channel_desc[0].data_type = DATA_TYPE_WDR_NATIVE;
		sensor_mode->channel_info.channel_desc[0].cv = CAP_CHANNEL_PASS_THROUGH;
		break;

	case HDR_MODE_2To1_LINE:
		sensor_mode->wdr_mode = WDR_MODE_FS_LIN;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_TWO;
		// TODO
		sensor_mode->channel_info.channel_desc[0].exposure_bit_width = ISP_EXPOSURE_WIDTH_12;
		sensor_mode->channel_info.channel_desc[0].data_type = DATA_TYPE_WDR_NATIVE;
		sensor_mode->channel_info.channel_desc[0].cv = CAP_CHANNEL_PASS_THROUGH;
		sensor_mode->channel_info.channel_desc[1].exposure_bit_width = ISP_EXPOSURE_WIDTH_12;
		sensor_mode->channel_info.channel_desc[1].data_type = DATA_TYPE_WDR_NATIVE;
		sensor_mode->channel_info.channel_desc[1].cv = CAP_CHANNEL_PASS_THROUGH;
		break;

	case HDR_MODE_2To1_FRAME:
		sensor_mode->wdr_mode = WDR_MODE_FS_HDR;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_TWO;
		// TODO
		break;

	case HDR_MODE_3To1_LINE:
		sensor_mode->wdr_mode = WDR_MODE_FS_LIN;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_THREE;
		// TODO
		break;

	case HDR_MODE_3To1_FRAME:
		sensor_mode->wdr_mode = WDR_MODE_FS_HDR;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_THREE;
		// TODO
		break;

	case HDR_MODE_4To1_LINE:
		sensor_mode->wdr_mode = WDR_MODE_FS_LIN;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_FOUR;
		// TODO
		break;

	case HDR_MODE_4To1_FRAME:
		sensor_mode->wdr_mode = WDR_MODE_FS_HDR;
		sensor_mode->num_channels = ISP_CHANNELS_NUM_USED_FOUR;
		// TODO
		break;

	default:
		LOG(LOG_ERR, "[hw%d][slot%d]isp_attr->hdr_mode = %d is error", hw_id, slot_id, isp_attr->hdr_mode);
		ret = -HB_VIO_ISP_ILLEGAL_PARAM;
		break;
	}

	if (ret == HB_SUCCESS) {
		sensor_mode->exposures = sensor_mode->num_channels;
		sensor_mode->channel_info.exposure_max_bit_width =
			ISP_EXPOSURE_WIDTH_24; // c71 bits is 24, the param will be eidt by sensor driver.
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_flag = (bool)HB_FALSE;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_val = 0;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_short_flag = (bool)HB_FALSE;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_short_val = 0;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_medium_flag = (bool)HB_FALSE;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_medium_val = 0;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_medium2_flag = (bool)HB_FALSE;
		sensor_mode->channel_info.locked_exp_info.locked_exp_ratio_medium2_val = 0;
	}

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_execution_preset_mode_cmd
*
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: ichn_attr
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
static int32_t isp_execution_preset_mode_cmd(isp_ctx_t *p_isp_ctx, const isp_ichn_attr_t *ichn_attr)
{
	int32_t ret;
	uint32_t time_ms;
	sensor_mode_t sensor_mode = { 0 };

	ret = convert_sensor_mode(&(p_isp_ctx->isp_attr), &sensor_mode);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_set_preset_mode(p_isp_ctx->isp_attr.channel.hw_id, p_isp_ctx->isp_attr.channel.slot_id, &sensor_mode,
				  ichn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	time_ms = ISP_MAGIC_5000;
	if (ISP_CMD_DOING == p_isp_ctx->pub_attr_dealing) {
		while (ISP_CMD_DONE != p_isp_ctx->pub_attr_dealing) /*PRQA S 2990*/
		{
			(void)system_timer_usleep(ISP_MAGIC_1000);

			if (0u == time_ms) {
				LOG(LOG_ERR,
				    "[hw%d][slot%d]SENSOR_PRESET timeout, p_isp_ctx->fsmgr_status = %d",
				    p_isp_ctx->isp_attr.channel.hw_id, p_isp_ctx->isp_attr.channel.slot_id,
				    p_isp_ctx->fsmgr_status);
				break;
			}
			time_ms--;
		}
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_streamon_fsm_cfg_start_save_param
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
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
static int32_t isp_streamon_fsm_cfg_start_save_param(struct vio_video_ctx *vctx, isp_hw_ctx_t *p_hw_ctx,
								isp_ctx_t *p_isp_ctx)
{
	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	p_isp_ctx->slot_init = HB_TRUE;
	p_isp_ctx->isp_mcfe_start = HB_TRUE;
	p_isp_ctx->flow_id = vctx->flow_id;

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_streamon_fsm_cfg_start_stl_init
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_hw_ctx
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
static int32_t isp_streamon_fsm_cfg_start_stl_init(uint32_t hw_id, uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx)
{
	if (0 != osal_sema_down_interruptible(&p_hw_ctx->hw_sem)) {
		return -ERESTARTSYS;
	}

#ifdef ISP_STL
	if (HB_TRUE != p_hw_ctx->isp_tpg_inited) {
		if (0u == p_hw_ctx->slot_actives) {
			isp_stl_init(p_hw_ctx->hw_id, slot_id);
			LOG(LOG_NOTICE, "[hw%d][slot%d]DS init done", hw_id, slot_id);
		}
	} else {
		if (SAFETY_STATUS_START == p_hw_ctx->runtime_bist_status) {
			isp_stl_deinit(p_hw_ctx->hw_id);
			LOG(LOG_WARNING, "[hw%d][slot%d]isp_tpg_inited = %d, isp_stl_deinit done",
			    hw_id,
			    slot_id,
			    p_hw_ctx->isp_tpg_inited);
		}
	}
#endif

	p_hw_ctx->slot_actives += 1u;
	osal_sema_up(&p_hw_ctx->hw_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_streamon_crossbar_cfg
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: slot_id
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
static int32_t isp_streamon_crossbar_cfg(struct vio_video_ctx *vctx, isp_hw_ctx_t *p_hw_ctx, isp_ctx_t *p_isp_ctx, uint32_t slot_id)
{
	if (SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode) {
		if (p_isp_ctx->isp_attr.channel.slot_id != p_isp_ctx->cim_channel) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS],	## violation reason SYSSW_V_10.7_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_01
			camsys_set_wt_ctrl(p_hw_ctx->hw_id, WT_CFG(slot_id, p_isp_ctx->cim_channel));

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
			acamera_frontend_stream_crossbar_stream1_source_write(phy_addr_isp(p_hw_ctx->hw_id),
									      p_isp_ctx->cim_channel);
		} else {
			acamera_frontend_stream_crossbar_stream1_source_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
		}
		acamera_frontend_stream_crossbar_stream1_select_write(phy_addr_isp(p_hw_ctx->hw_id), 1u);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		//slot input
		if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_sem, SOFT_OPEN_SEM_TIMER_OUT_MS)) {
			LOG(LOG_ERR, "[hw%d][slot%d]get hw_sem is timeout", p_hw_ctx->hw_id, slot_id);
			return HB_FAILURE;
		}

		if (p_isp_ctx->isp_attr.channel.slot_id == 0u) {
			p_hw_ctx->passthru_main_flow = vctx->flow_id;
			LOG_PR_INFO("[hw%d][slot%d]passthru_main_flow=%d", p_hw_ctx->hw_id, slot_id, vctx->flow_id);
		}
		//channel switch
		acamera_isp_ctx_ptr_t acamera_ctx;
		acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);
		acamera_isp_pipeline_channel1_select_write(acamera_ctx->settings.isp_base, (uint8_t)slot_id);
		acamera_isp_pipeline_bypass_channel_switch_write(acamera_ctx->settings.isp_base, (uint8_t)0);
		if (osal_atomic_read(&p_hw_ctx->isp_open_cnt) == 2) {
			//slot input0 0xffffff00
			//slot input1 0xffff01ff
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(p_hw_ctx->hw_id), 0, 0, 0);
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(p_hw_ctx->hw_id), 1, 0, 0xff);
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(p_hw_ctx->hw_id), 1, 1, 1);
			//cross bar to 0 as dfefult
			switch_crossbar(p_hw_ctx->hw_id,
					acamera_frontend_mcfe_current_slot_read(phy_addr_isp(p_hw_ctx->hw_id)));
			p_hw_ctx->dual_passthru_flag = 1u;
		}
		osal_sema_up(&p_hw_ctx->hw_sem);
#endif
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_streamon_fsm_cfg_start
*
* @param[in] TmpIn: vctx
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_streamon_fsm_cfg_start(struct vio_video_ctx *vctx)
{
	int32_t ret;
	uint32_t hw_id;
	uint32_t slot_id;
	uint64_t flags = 0;
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	struct vio_frame *vframe;
	struct vio_framemgr *framemgr;
	isp_hw_ctx_t *p_hw_ctx;
	isp_ctx_t *p_isp_ctx;
	acamera_isp_ctx_ptr_t p_acamera_ctx;
	isp_attach_pipe_t *ctx_attach = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	vdev = vctx->vdev;
	vnode = vdev->vnode;
	framemgr = &vdev->framemgr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	hw_id = p_hw_ctx->hw_id;
	isp_get_slot_by_ctx(vctx, &slot_id);
	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	if (p_isp_ctx->ichn_data_width != DEFAULT_RAW_WIDTH && p_isp_ctx->isp_attr.work_mode == ISP_WORK_MODE_TPG) {
		LOG(LOG_ERR, "[hw%d][slot%d]TPG only support raw%d", hw_id, slot_id, DEFAULT_RAW_WIDTH);
		return HB_FAILURE;
	}

	p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);

	if (p_isp_ctx->isp_mcfe_start == HB_FALSE) {
		if (p_isp_ctx->slot_filp == HB_NULL) {
			LOG(LOG_DEBUG, "[hw%d][slot%d]orgin pid(%pK)- first init pid(%pK) ", hw_id, slot_id,
			    p_isp_ctx->slot_filp, vctx->file);
			p_isp_ctx->slot_filp = vctx->file;
		} else {
			if (vctx->file != p_isp_ctx->slot_filp) {
				LOG(LOG_ERR,
				    "[hw%d][slot%d] mutliprocess is NOT_PERMITTED orgin pid(%ps)- new pid(%pK) ",
				    hw_id, slot_id, p_isp_ctx->slot_filp, vctx->file);
				return HB_FAILURE;
			}
		}

		ctx_attach = &p_hw_ctx->ctx_attach[vctx->ctx_id];
		ctx_attach->flow_id = vnode->flow_id;
		isp_set_attach_by_flow(vnode->flow_id, ctx_attach);

		// init reload calib flag
		ret = isp_calib_flag_init(p_isp_ctx->isp_attr.channel.hw_id, p_isp_ctx->isp_attr.channel.slot_id);
		if (HB_SUCCESS != ret) {
			return ret;
		}

		ret = isp_execution_preset_mode_cmd(p_isp_ctx, &p_isp_ctx->ichn_attr);
		if (HB_SUCCESS != ret) {
			return ret;
		}

		isp_drv_set_stream_output_mode(
			p_hw_ctx->hw_id, p_isp_ctx->isp_attr.channel.slot_id,
			p_hw_ctx->isp_ctx[p_isp_ctx->isp_attr.channel.slot_id].ochn_attr.stream_output_mode);

		ret = isp_drv_set_tpg_mode(p_hw_ctx->hw_id, p_isp_ctx->isp_attr.channel.slot_id);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_drv_set_tpg_mode fail", hw_id,
			    slot_id);
			return HB_FAILURE;
		}
		acamera_isp_pipeline_output_tag_write(p_acamera_ctx->settings.isp_base, (uint8_t)slot_id);

		(HB_VOID)isp_streamon_fsm_cfg_start_stl_init(hw_id, slot_id, p_hw_ctx);

		ret = isp_slot_stat_init(vctx);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]slot_ctx_init failed,ret = %d", p_hw_ctx->hw_id, slot_id, ret);
			return ret;
		}

		ret = isp_streamon_fsm_cfg_start_save_param(vctx, p_hw_ctx, p_isp_ctx);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_streamon_fsm_cfg_start_save_param signal", hw_id, slot_id);
			return ret;
		}

		ret = isp_streamon_crossbar_cfg(vctx, p_hw_ctx, p_isp_ctx, slot_id);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_streamon_crossbar_cfg failed", hw_id, slot_id);
			return ret;
		}

		if (p_acamera_ctx->mcfe_err_return < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]mcfe_err_return = %d, is err", hw_id, slot_id,
			    p_acamera_ctx->mcfe_err_return);
			return p_acamera_ctx->mcfe_err_return;
		}
	} else {
		LOG_PR_INFO("[hw%d][slot%d]isp restart after stop", hw_id, slot_id);
		if (HB_FALSE == p_isp_ctx->is_remote && p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
			vio_e_barrier_irqs(framemgr, flags);
			vframe = peek_frame(framemgr, FS_FREE);
			trans_frame(framemgr, vframe, FS_USED);
			vio_x_barrier_irqr(framemgr, flags);
			framemgr_print_queues(framemgr);
		}
		(void)check_raw_buffer_status(p_hw_ctx, slot_id);

		ret = refresh_bufset(hw_id, slot_id);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]failed to refresh out bufset.full count=%d,empty count=%d",
			    hw_id, slot_id,
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_FULL),
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_EMPTY));
			framemgr_print_queues(framemgr);
			return ret;
		}

		if(p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU) {
			module_mcfe_usecase_config_t* config;
			config = &p_acamera_ctx->fsmgr.mcfe_fsm.usecase_cfg;
			config->swap_failed = false;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			if (p_hw_ctx->dual_passthru_flag != 0u) {
				switch_crossbar(p_hw_ctx->hw_id,acamera_frontend_mcfe_current_slot_read(phy_addr_isp(p_hw_ctx->hw_id)));
			}
#endif
		}
	}
	return 0;
}


/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_video_streamon
*
* @param[in] TmpIn: vctx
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
static int32_t isp_video_streamon(struct vio_video_ctx *vctx)
{
	int32_t ret = 0;
	uint32_t slot_id;
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx;
	if (vctx->id == VNODE_ID_SRC) {
		vdev = vctx->vdev;
		vnode = vdev->vnode;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_hw_ctx = vctx->device;
		if (p_hw_ctx == HB_NULL) {
			LOG(LOG_ERR, "[flow%d][ctx%d]p_hw_ctx is null", vctx->flow_id, vctx->ctx_id);
			return HB_FAILURE;
		}
		slot_id = p_hw_ctx->ctx_attach[vctx->ctx_id].slot_id;
		p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx = %pK, is null", p_hw_ctx->hw_id, slot_id, p_isp_ctx);
			return HB_FAILURE;
		}

		if (p_isp_ctx->alloc_src_flag == HB_FALSE && p_isp_ctx->is_remote == HB_FALSE) {
			LOG(LOG_ERR, "[hw%d][slot%d]No src_buffer alloced, check isp work_mode if use cim_tpg",
			    p_hw_ctx->hw_id, slot_id);
			return HB_FAILURE;
		}

		ret = isp_streamon_fsm_cfg_start(vctx);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]fsm_config_start failed,ret = %d", p_hw_ctx->hw_id, slot_id, ret);
			return ret;
		}
		ret = isp_slot_start(vctx);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]slot_start failed,ret = %d", p_hw_ctx->hw_id, slot_id, ret);
			return ret;
		}

		if (p_isp_ctx->isp_attr.work_mode == ISP_WORK_MODE_TPG) {
			isp_drv_tpg_trigger(p_hw_ctx->hw_id, slot_id);
		}

		osal_set_bit((s32)VIO_NODE_DMA_OUTPUT, &vnode->state);

		isp_drv_get_module_control(p_hw_ctx->hw_id, slot_id, &p_isp_ctx->unModCtrl);


		LOG_PR_INFO("[hw%d][slot%d][S%d][ctx%d]isp_video_streamon", p_hw_ctx->hw_id, slot_id, vnode->flow_id, vctx->ctx_id);
	} else {
		vctx->event = VIO_FRAME_NONE;
	}

	return ret;
}
/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_attr_update_cached_status
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: isp_attr
* @param[in] TmpIn: cfg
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
static int32_t isp_set_ochn_attr_check(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx,
				       const isp_ochn_attr_t *ochn_attr)
{
	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	osal_sema_up(&p_isp_ctx->slot_sem);
	return HB_SUCCESS;
}

/** 
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief set sched mode
 *
 * @param[in] *p_hw_ctx
 * @param[in] *p_isp_ctx
 * @param[in] *isp_attr
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_sched_mode(isp_hw_ctx_t *p_hw_ctx, const isp_attr_t *isp_attr)
{
	uint16_t available;
	uint16_t ack_value;

	if (p_hw_ctx->sched_mode_inited == HB_FALSE) {
		if ((SCHED_MODE_TDMF == isp_attr->sched_mode) || (SCHED_MODE_PASS_THRU == isp_attr->sched_mode)) {
			acamera_frontend_mcfe_slot_cfg_no_ack_write(phy_addr_isp(p_hw_ctx->hw_id),
								    ISP_NO_INTERLOCK_VALUE);
			acamera_frontend_mcfe_slot_cfg_available_write(phy_addr_isp(p_hw_ctx->hw_id), 0u);
		} else {
			acamera_frontend_mcfe_slot_cfg_no_ack_write(phy_addr_isp(p_hw_ctx->hw_id), ISP_INTERLOCK_VALUE);
			available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(p_hw_ctx->hw_id));
			ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(p_hw_ctx->hw_id));
			if (available != ack_value) {
				acamera_frontend_mcfe_slot_cfg_available_write(phy_addr_isp(p_hw_ctx->hw_id),
									       ack_value);
			}
		}
	} else {
		if (p_hw_ctx->sched_mode != isp_attr->sched_mode) {
			LOG(LOG_ERR, "[hw%d][slot%d]current mode = %d, isp_attr->sched_mode = %d, is error", p_hw_ctx->hw_id,
			    isp_attr->channel.slot_id, p_hw_ctx->sched_mode, isp_attr->sched_mode);
			return HB_FAILURE;
		}
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_attr_save_param
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: p_hw_ctx
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: isp_attr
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
static int32_t isp_set_attr_save_param(struct vio_video_ctx *vctx, isp_hw_ctx_t *p_hw_ctx,
					      isp_ctx_t *p_isp_ctx, const isp_attr_t *isp_attr)
{
	isp_attach_pipe_t *ctx_attach = HB_NULL;

	if (0 != osal_sema_down_interruptible(&p_hw_ctx->hw_sem)) {
		return -ERESTARTSYS;
	}

	if (p_hw_ctx->sched_mode_inited == HB_FALSE) {
		p_hw_ctx->sched_mode = isp_attr->sched_mode;
		p_hw_ctx->sched_mode_inited = HB_TRUE;
	}


	ctx_attach = &p_hw_ctx->ctx_attach[vctx->ctx_id];
	ctx_attach->hw_id = isp_attr->channel.hw_id;
	ctx_attach->slot_id = isp_attr->channel.slot_id;
	ctx_attach->ctx_id = vctx->ctx_id;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	ctx_attach->isp_pipe =
		isp_attr->channel.hw_id * ((uint32_t)(ISP_SOC_SLOTS_MAX / ISP_IP_MAX)) + isp_attr->channel.slot_id;

	osal_sema_up(&p_hw_ctx->hw_sem);

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}

	(HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->isp_attr, isp_attr, (uint32_t)sizeof(isp_attr_t));

	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: isp_attr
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
static int32_t isp_set_attr(struct vio_video_ctx *vctx, const isp_attr_t *isp_attr)
{
	int32_t ret;
	int32_t ret_value;
	uint32_t hw_id;
	uint32_t slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx;
	uint8_t u8ret;

	ret = isp_drv_check_set_attr(isp_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d][ctx%d]p_hw_ctx is = %pK null", vctx->flow_id, vctx->ctx_id, p_hw_ctx);
		return HB_FAILURE;
	}
	hw_id = p_hw_ctx->hw_id;
	slot_id = isp_attr->channel.slot_id;

	if (vctx->ctx_id >= p_hw_ctx->vps_device[0].max_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]vctx->ctx_id = %d is invaild, must be less than max_ctx(%d)",
		    hw_id, slot_id, vctx->ctx_id, p_hw_ctx->vps_device[0].max_ctx);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, isp_attr->channel.slot_id);
	acamera_isp_ctx_ptr->pipe_release = HB_FALSE;
	if (HB_TRUE == p_isp_ctx->slot_init) {
		LOG(LOG_WARNING, "[hw%d][slot%d] was inited, can't init again", hw_id, slot_id);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr->isp_combine.isp_channel_mode = isp_attr->isp_combine.isp_channel_mode;
	acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_hw_id = isp_attr->isp_combine.bind_channel.bind_hw_id;
	acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_slot_id = isp_attr->isp_combine.bind_channel.bind_slot_id;

	if (isp_attr->channel.slot_id < (uint32_t)MODULE_MCFE_INPUT_PORT_MAX) {
		(HB_VOID) system_memset((HB_VOID *)&p_isp_ctx->frameid_sets.fs_start_frameid, 0x00,
					(uint32_t)sizeof(struct frame_id_desc));
	}

	ret = isp_set_sched_mode(p_hw_ctx, isp_attr);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]set sched mode failed", hw_id, slot_id);
		return ret;
	}

	ret = isp_set_attr_save_param(vctx, p_hw_ctx, p_isp_ctx, isp_attr);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp_set_attr_save_param signal", hw_id, slot_id);
		return ret;
	}

	vctx->vdev->leader = 1;
	vctx->vdev->vnode->leader = 1;

	// Use for md5case
	if (isp_attr->clear_record) {
		u8ret = application_command_impl_with_id(hw_id, slot_id, TGENERAL, CLEAR_RECORD, 1,
						 COMMAND_SET, &ret_value);
		if (u8ret != (uint8_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d]application_command_impl error: CLEAR_RECORD", hw_id, slot_id);
			return HB_FAILURE;
		}
	}

	return ret;
}

/** 
 * @NO{S08E01C02U}
 * @ASIL{B}
 * @brief set ichn attr
 *
 * @param[in] *vctx
 * @param[in] *isp_attr
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_set_ichn_attr(struct vio_video_ctx *vctx, const isp_ichn_attr_t *ichn_attr)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_hw_ctx_t *p_hw_ctx;
	isp_ctx_t *p_isp_ctx;
	uint32_t slot_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);
	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", p_hw_ctx->hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_interruptible(&p_isp_ctx->slot_sem)) {
		return -ERESTARTSYS;
	}
	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, p_isp_ctx->isp_attr.channel.slot_id);
	(HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->ichn_attr, (const void *)ichn_attr, (uint32_t)sizeof(isp_ichn_attr_t));
	osal_sema_up(&p_isp_ctx->slot_sem);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_get_ichn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_get_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint64_t ret_u64;
	struct vio_subdev *vdev;
	isp_ichn_attr_t ichn_attr;

	vdev = vctx->vdev;

	ret = isp_get_ichn_attr(vctx, &ichn_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void *)arg, (void *)&ichn_attr, (uint32_t)sizeof(isp_ichn_attr_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[flow%d]osal_copy_to_app error", vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}
	return ret;
}
/** 
 * @NO{S08E01C02U}
 * @ASIL{B}
 * @brief set ochn attr
 *
 * @param[in] *vctx
 * @param[in] *isp_attr
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_set_ochn_attr(struct vio_video_ctx *vctx, isp_ochn_attr_t *ochn_attr)
{
	int32_t ret;
	isp_hw_ctx_t *p_hw_ctx;
	isp_ctx_t *p_isp_ctx;
	uint32_t slot_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[ctx%d]p_hw_ctx is = %pK null", vctx->ctx_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);
	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", p_hw_ctx->hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	ret = isp_drv_check_ichn_attr(&(p_isp_ctx->isp_attr), &(p_isp_ctx->ichn_attr), ochn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_set_ochn_attr_check(p_hw_ctx->hw_id, slot_id, p_isp_ctx, ochn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_set_output_crop(p_isp_ctx->isp_attr.channel.hw_id, p_isp_ctx->isp_attr.channel.slot_id,
				  &(ochn_attr->output_crop_cfg));
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_drv_set_isp_output_check(p_hw_ctx->hw_id, p_isp_ctx->isp_attr.channel.slot_id,
					   &(p_isp_ctx->ichn_attr), ochn_attr);
	if (HB_SUCCESS != ret) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp_drv_set_isp_output_check is error", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	LOG_PR_INFO("[hw%d][slot%d]chn_attr(%d*%d), enable(%d-%d)", p_hw_ctx->hw_id,
		    p_isp_ctx->isp_attr.channel.slot_id, p_isp_ctx->isp_attr.size.height,
		    p_isp_ctx->isp_attr.size.width, p_isp_ctx->ichn_attr.input_crop_cfg.enable,
		    p_isp_ctx->ochn_attr.output_crop_cfg.enable);
	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_set_ichn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_set_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	struct vio_subdev *vdev;
	isp_ichn_attr_t ichn_attr;

	vdev = vctx->vdev;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ichn_attr, (void *)arg, (uint32_t)sizeof(isp_ichn_attr_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[flow%d]osal_copy_from_app error", vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}

	ret = isp_set_ichn_attr(vctx, &ichn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}
	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_set_ochn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_set_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret;
	uint64_t ret_u64;
	struct vio_subdev *vdev;
	isp_ochn_attr_t ochn_attr;

	vdev = vctx->vdev;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_from_app((void *)&ochn_attr, (void *)arg, (uint32_t)sizeof(isp_ochn_attr_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[flow%d]osal_copy_from_app error", vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}

	ret = isp_set_output_attr(vctx, &ochn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_set_ochn_attr(vctx, &ochn_attr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_get_ochn_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_get_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint64_t ret_u64;
	struct vio_subdev *vdev;
	isp_ochn_attr_t ochn_attr;

	vdev = vctx->vdev;

	ret = isp_get_ochn_attr(vctx, &ochn_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ret_u64 = osal_copy_to_app((void *)arg, (void *)&ochn_attr, (uint32_t)sizeof(isp_ochn_attr_t));
	if (ret_u64 != (uint64_t)HB_SUCCESS) {
		LOG(LOG_ERR, "[flow%d]osal_copy_to_app error", vctx->flow_id);
		ret = -EFAULT;
		return ret;
	}
	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_set_attr
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_set_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = HB_SUCCESS;
	uint64_t ret_u64;
	isp_attr_t isp_attr;

	if (vctx->vdev->id == VNODE_ID_SRC) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret_u64 = osal_copy_from_app((void *)&isp_attr, (void *)arg, (uint32_t)sizeof(isp_attr_t));
		if (ret_u64 != (uint64_t)HB_SUCCESS) {
			LOG(LOG_ERR, "[flow%d]osal_copy_from_app error", vctx->flow_id);
			ret = -EFAULT;
			return ret;
		}

		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS],## violation reason SYSSW_V_4.14_01
		ret = isp_set_attr(vctx, &isp_attr);
		if (HB_SUCCESS != ret) {
			return ret;
		}
	}
	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_ochn_check_param
*
* @param[in] TmpIn: vctx
* @param[in] TmpIn: arg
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
static int32_t isp_vpf_set_inter_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	isp_ctx_t* p_isp_ctx;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_attach_pipe_t *ctx_attach = HB_NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	vdev = vctx->vdev;
	vnode = vdev->vnode;
	ctx_attach = &p_hw_ctx->ctx_attach[vctx->ctx_id];
	ctx_attach->flow_id = vnode->flow_id;

	LOG_PR_INFO("[hw%d][slot%d]Entry isp_set_inter_attr func", p_hw_ctx->hw_id, ctx_attach->slot_id);
	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, ctx_attach->slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", p_hw_ctx->hw_id, ctx_attach->slot_id, p_isp_ctx);
		return HB_FAILURE;
	}
	p_isp_ctx->is_sensor = HB_TRUE;
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_ochn_check_param
*
* @param[in] TmpIn: vdev
* @param[in] TmpIn: p_isp_ctx
* @param[in] TmpIn: bind_type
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
static int32_t isp_ochn_check_param(struct vio_subdev *vdev, isp_ctx_t* p_isp_ctx, enum vio_bind_type bind_type)
{
	int32_t ret;
	uint32_t hw_id;
	uint32_t slot_id;
	isp_attr_t isp_attr;

	ret = isp_get_pub_attr(vdev->vctx[0], &isp_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}
	slot_id = isp_attr.channel.slot_id;
	hw_id = isp_attr.channel.hw_id;

	vdev->chn_attr.slot_id = isp_attr.channel.slot_id;
	vdev->chn_attr.work_mode = (uint32_t)isp_attr.sched_mode;
	vdev->chn_attr.width = isp_attr.size.width;
	vdev->chn_attr.height = isp_attr.size.height;
	if (p_isp_ctx->ochn_attr.output_crop_cfg.enable) {
		vdev->chn_attr.width = p_isp_ctx->ochn_attr.output_crop_cfg.rect.width;
		vdev->chn_attr.height = p_isp_ctx->ochn_attr.output_crop_cfg.rect.height;
	} else if (p_isp_ctx->ichn_attr.input_crop_cfg.enable) {
		vdev->chn_attr.width = p_isp_ctx->ichn_attr.input_crop_cfg.rect.width;
		vdev->chn_attr.height = p_isp_ctx->ichn_attr.input_crop_cfg.rect.height;
	} else {
		vdev->chn_attr.width = p_isp_ctx->isp_attr.size.width;
		vdev->chn_attr.height = p_isp_ctx->isp_attr.size.height;
	}
	vdev->chn_attr.wstride = p_isp_ctx->ochn_wstride;
	vdev->chn_attr.vstride = vdev->chn_attr.height;
	vdev->chn_attr.format = p_isp_ctx->ochn_format;
	LOG_PR_INFO("[hw%d][slot%d]ochn_vdev format=%d width=%d wstride=%d", hw_id, slot_id,
						p_isp_ctx->ochn_format, vdev->chn_attr.width, vdev->chn_attr.wstride);

	if (bind_type == CHN_BIND_OTF && p_isp_ctx->ochn_attr.stream_output_mode == STREAM_OUTPUT_MODE_DISABLE) {
		LOG(LOG_ERR, "[hw%d][slot%d]bind check steam output mode failed", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (bind_type == CHN_BIND_M2M && p_isp_ctx->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_DISABLE) {
		LOG(LOG_ERR, "[hw%d][slot%d]bind check axi output mode failed", hw_id, slot_id);
		return HB_FAILURE;
	}
	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_ichn_check_param
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: vdev
* @param[in] TmpIn: pre_vdev
* @param[in] TmpIn: bind_type
* @param[in] TmpIn: format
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t isp_ichn_check_param(uint32_t hw_id, uint32_t slot_id, struct vio_subdev *vdev,
				    struct vio_subdev *pre_vdev, enum vio_bind_type bind_type, int32_t format)
{
	int32_t ret;
	isp_attr_t isp_attr;
	isp_ichn_attr_t ichn_attr;
	isp_ctx_t *p_isp_ctx = HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;


	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	ret = isp_get_pub_attr(vdev->vctx[0], &isp_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_get_ichn_attr(vdev->vctx[0], &ichn_attr);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (bind_type == CHN_BIND_OTF) {
		p_isp_ctx->cim_channel = pre_vdev->chn_attr.slot_id;
		if (isp_attr.channel.slot_id != pre_vdev->chn_attr.slot_id) {
			if (SCHED_MODE_PASS_THRU != p_hw_ctx->sched_mode) {
				LOG(LOG_ERR, "[hw%d][slot%d]bind check slot failed, isp slot id=%d, cim index =%d",
				    hw_id, slot_id, isp_attr.channel.slot_id, pre_vdev->chn_attr.slot_id);
				return HB_FAILURE;
			} else {
				if (0u != isp_attr.channel.slot_id
				    || MODULE_MCFE_INPUT_PORT_MAX <= pre_vdev->chn_attr.slot_id) {
					LOG(LOG_ERR, "[hw%d][slot%d]passthru mode, isp slot=%d or cim index=%d, is err",
					    hw_id, slot_id, isp_attr.channel.slot_id, pre_vdev->chn_attr.slot_id);
					return HB_FAILURE;
				}
			}
		}

		if (hw_id != pre_vdev->vnode->hw_id) {
			LOG(LOG_ERR, "[hw%d][slot%d]bind check hw_id failed, isp hw_id=%d, cim hw_id=%d", hw_id,
			    slot_id, hw_id, pre_vdev->vnode->hw_id);
			return HB_FAILURE;
		}
	} else if (bind_type == CHN_BIND_M2M) {
		if (isp_attr.channel.slot_id < 4u) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d]bind check slot failed, offline_mode isp slot shouldn't be less than 4",
			    hw_id, slot_id);
			return HB_FAILURE;
		}

	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Illegal online mode %d", hw_id, slot_id, bind_type);
		return HB_FAILURE;
	}

	if (pre_vdev->vnode->id != VIN_MODULE) {
		LOG(LOG_ERR, "[hw%d][slot%d]bind check module failed, src_node=%d, dst_node=%d", hw_id, slot_id, pre_vdev->vnode->id, vdev->vnode->id);
		return HB_FAILURE;
	}

	if (isp_attr.size.height != pre_vdev->chn_attr.height || isp_attr.size.width != pre_vdev->chn_attr.width) {
		LOG(LOG_ERR, "[hw%d][slot%d]bind check size failed, isp height=%d width=%d, cim height=%d width=%d", hw_id, slot_id,
		    isp_attr.size.height, isp_attr.size.width, pre_vdev->chn_attr.height, pre_vdev->chn_attr.width);
		return HB_FAILURE;
	}
	p_isp_ctx->cim_format = pre_vdev->chn_attr.format;
	p_isp_ctx->cim_wstride = pre_vdev->chn_attr.wstride;
	p_isp_ctx->bind_cim = 1;
	LOG(LOG_NOTICE, "[hw%d][slot%d]cim_format=%d, cim_wstride=%d", hw_id, slot_id, p_isp_ctx->cim_format,
	    p_isp_ctx->cim_wstride);

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_allow_bind
*
* @param[in] TmpIn: vdev
* @param[in] TmpIn: remote_vdev
* @param[in] TmpIn: bind_type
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
static int32_t isp_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	int32_t ret = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx = HB_NULL;
	struct vio_video_ctx *vctx;
	uint32_t slot_id;

	vctx = vdev->vctx[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[slot%d]p_hw_ctx is = %pK null", slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);
	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d]vdev->id is = %d, bind_type = %d, module = %d, chn =%d", p_hw_ctx->hw_id,
	    slot_id, vdev->id, bind_type, remote_vdev->vnode->id, remote_vdev->id);

	if (vdev->id == VNODE_ID_SRC) {
		p_isp_ctx->not_self_feedback = HB_TRUE;
		if (isp_ichn_check_param(p_hw_ctx->hw_id, slot_id, vdev, remote_vdev, bind_type, p_isp_ctx->ichn_format) != HB_SUCCESS) {
			ret = HB_FAILURE;
		}
	} else {
		if (isp_ochn_check_param(vdev, p_isp_ctx, bind_type) != HB_SUCCESS) {
			ret = HB_FAILURE;
		}
	}
	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_open
*
* @param[in] TmpIn: vctx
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
static int32_t isp_vpf_open(struct vio_video_ctx *vctx)
{
	int32_t ret = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	if (vctx->id == VNODE_ID_CAP) {
		return HB_SUCCESS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}

	if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_sem, SOFT_OPEN_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[flow%d]get hw_sem is timeout", vctx->flow_id);
		return HB_FAILURE;
	}

	if (osal_atomic_inc_return(&p_hw_ctx->isp_open_cnt) == 1) {
		ret = isp_fw_init_func(p_hw_ctx->hw_id);
		if (HB_SUCCESS != ret) {
			isp_fw_deinit_func(p_hw_ctx->hw_id);
			osal_atomic_set(&p_hw_ctx->isp_open_cnt, 0);
			osal_sema_up(&p_hw_ctx->hw_sem);
			LOG(LOG_ERR, "[hw%d]isp_fw_init_func fail", p_hw_ctx->hw_id);
			return HB_FAILURE;
		}

		osal_timer_init(&p_hw_ctx->timer, timer_handler_frame_rate_stat, p_hw_ctx);
		osal_timer_start(&p_hw_ctx->timer, SOFT_TIMER_PIT_10S);//interval 10s
	}
	LOG_PR_INFO("[hw%d][flow%d]isp_vpf_open finish, ret = %d, isp_open_cnt = %d", p_hw_ctx->hw_id,
		    vctx->flow_id, ret, osal_atomic_read(&p_hw_ctx->isp_open_cnt));

	osal_sema_up(&p_hw_ctx->hw_sem);

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_slot_close
*
* @param[in] TmpIn: slot_id
* @param[in] TmpIn: vctx
* @param[in] TmpIn: p_hw_ctx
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
static int32_t isp_slot_close(uint32_t slot_id, struct vio_video_ctx *vctx, isp_hw_ctx_t *p_hw_ctx)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_attach_pipe_t *ctx_attach = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", p_hw_ctx->hw_id, slot_id);
		return HB_FAILURE;
	}

	if (vctx->file == p_isp_ctx->slot_filp) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);

		LOG_PR_INFO("[hw%d][slot%d][S%d]close done, isp_open_cnt = %d", p_hw_ctx->hw_id, slot_id, vctx->flow_id,
			 osal_atomic_read(&p_hw_ctx->isp_open_cnt));

		acamera_isp_ctx_ptr->pipe_release = HB_TRUE;
		(void)isp_slot_exit(p_hw_ctx->hw_id, slot_id);

		ctx_attach = &p_hw_ctx->ctx_attach[vctx->ctx_id];
		ctx_attach->hw_id = ISP_INVAILD_VALUE;
		ctx_attach->slot_id = ISP_INVAILD_VALUE;
		ctx_attach->ctx_id = ISP_INVAILD_VALUE;
		ctx_attach->isp_pipe = ISP_INVAILD_VALUE;

		check_isp_status(p_hw_ctx->hw_id);
	} else {
		if (p_isp_ctx->is_sensor )
			p_isp_ctx->is_sensor = HB_FALSE;
		LOG_PR_INFO("[hw%d][slot%d]vctx->file = %pK, p_isp_ctx->slot_filp = %pK", p_hw_ctx->hw_id, slot_id,
			    vctx->file, p_isp_ctx->slot_filp);
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_vpf_close
*
* @param[in] TmpIn: vctx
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
static int32_t isp_vpf_close(struct vio_video_ctx *vctx)
{
	uint32_t i;
	int32_t ret = HB_SUCCESS;
	uint32_t hw_id;
	uint32_t slot_id;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	if (vctx->id == VNODE_ID_CAP) {
		return HB_SUCCESS;
	}

	isp_get_slot_by_ctx(vctx, &slot_id);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	p_hw_ctx = vctx->device;
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[flow%d]p_hw_ctx is = %pK null", vctx->flow_id, p_hw_ctx);
		return HB_FAILURE;
	}
	hw_id = p_hw_ctx->hw_id;

	if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_sem, SOFT_OPEN_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d][slot%d]get hw_sem is timeout", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (slot_id < ISP_IP_SLOTS) {
		ret = isp_slot_close(slot_id, vctx, p_hw_ctx);
		if(ret != HB_SUCCESS) {
			osal_sema_up(&p_hw_ctx->hw_sem);
			return ret;
		}
	}

	if (osal_atomic_dec_return(&p_hw_ctx->isp_open_cnt) == 0) {
		p_hw_ctx->frame_monitor.safety_slot_mcbe_frame = 0;

		for (i = 0; i < FIRMWARE_SENSOR_NUMBER; i++) {
			ret = hb_isp_release_internal(p_hw_ctx, i);
			if (ret < 0) {
				osal_sema_up(&p_hw_ctx->hw_sem);
				return ret;
			}
		}

		p_hw_ctx->sched_mode_inited = HB_FALSE;
		p_hw_ctx->isp_tpg_inited = HB_FALSE;

		osal_timer_stop(&p_hw_ctx->timer);
		osal_timer_destroy(&p_hw_ctx->timer);

		(void)isp_fw_deinit_func(p_hw_ctx->hw_id);
		// system_isp_write_32(phy_addr_isp(hw_id) + 0xe160, 0); //skip tpg

		check_isp_status(p_hw_ctx->hw_id);

		camsys_set_wt_ctrl(p_hw_ctx->hw_id, DEFAULT_WT_CTRL);

		LOG_PR_INFO("[hw%d][slot%d]isp release end", hw_id, slot_id);
	}

	osal_sema_up(&p_hw_ctx->hw_sem);

	return ret;
}

void isp_passthru_recovery(struct vio_node *vnode);
/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for hobot_isp_device_node_init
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
int32_t hobot_isp_device_node_init(uint32_t hw_id)
{
	int32_t ret = 0;
	uint32_t i;
	char name[32];
	struct vio_node *vnode;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	vnode = p_hw_ctx->vnode;
	for (i = 0; i < ISP_IP_SENSOR_SLOTS; i++) {
		vnode[i].id = ISP_MODULE;
		vnode[i].hw_id = p_hw_ctx->hw_id;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		vnode[i].ich_subdev[0] = &p_hw_ctx->src_subdev[i].vdev;
		vnode[i].active_ich = 1;
		vnode[i].och_subdev[0] = &p_hw_ctx->cap_subdev[i].vdev;
		vnode[i].active_och = 1;
		p_hw_ctx->src_subdev[i].vdev.vnode = &vnode[i];
		p_hw_ctx->src_subdev[i].vdev.multi_process = 1;
		p_hw_ctx->cap_subdev[i].vdev.vnode = &vnode[i];
		p_hw_ctx->cap_subdev[i].vdev.multi_process = 1;
		vnode[i].gtask = &p_hw_ctx->gtask;
		vnode[i].allow_bind = isp_allow_bind;
		vnode[i].frame_work = isp_frame_work;
		vnode[i].set_recovery = isp_passthru_recovery;
	}

#ifndef HOBOT_MCU_CAMSYS

	static struct vio_common_ops isp_vops = {
		.open = isp_vpf_open,
		.close = isp_vpf_close,
		.video_set_attr = isp_vpf_set_attr,
		.video_get_attr = isp_vpf_get_attr,
		.video_set_ichn_attr = isp_vpf_set_ichn_attr,
		.video_set_ochn_attr = isp_vpf_set_ochn_attr,
		.video_set_attr_ex = NULL,
		.video_get_buf_attr = isp_video_reqbufs,
		.video_s_ctrl = isp_supply_s_ctrl,
		.video_g_ctrl = isp_supply_g_ctrl,
		.video_start = isp_video_streamon,
		.video_stop = isp_video_streamoff,
		.video_get_ochn_attr = isp_vpf_get_ochn_attr,
		.video_get_ichn_attr = isp_vpf_get_ichn_attr,
		.video_get_version = isp_get_version,
		.video_set_inter_attr = isp_vpf_set_inter_attr,
	};

	p_hw_ctx->vps_device[0].vps_ops = &isp_vops;
	p_hw_ctx->vps_device[0].ip_dev = p_hw_ctx;
	p_hw_ctx->vps_device[0].vid = VNODE_ID_SRC;
	p_hw_ctx->vps_device[0].vnode = vnode;
	p_hw_ctx->vps_device[0].max_ctx = (int32_t)ISP_IP_SENSOR_SLOTS;
	p_hw_ctx->vps_device[0].iommu_dev = &p_hw_ctx->pdev->dev;
#ifdef __linux__
	p_hw_ctx->vps_device[0].osdev.owner = THIS_MODULE;
#endif
#ifdef __QNX__
	p_hw_ctx->vps_device[0].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, (uint32_t)sizeof(name), "isp%d_src", hw_id);
	vio_register_device_node(name, &p_hw_ctx->vps_device[0]);

	p_hw_ctx->vps_device[1].vps_ops = &isp_vops;
	p_hw_ctx->vps_device[1].ip_dev = p_hw_ctx;
	p_hw_ctx->vps_device[1].vid = VNODE_ID_CAP;
	p_hw_ctx->vps_device[1].vnode = vnode;
	p_hw_ctx->vps_device[1].max_ctx = (int32_t)ISP_IP_SENSOR_SLOTS;
	p_hw_ctx->vps_device[1].iommu_dev = &p_hw_ctx->pdev->dev;
#ifdef __linux__
	p_hw_ctx->vps_device[1].osdev.owner = THIS_MODULE;
#endif
#ifdef __QNX__
	p_hw_ctx->vps_device[1].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, (uint32_t)sizeof(name), "isp%d_cap", hw_id);
	vio_register_device_node(name, &p_hw_ctx->vps_device[1]);

#endif

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_all_ctx_init_internal
*
* @param[in] TmpIn: hw_id
* @param[in] TmpIn: i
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
static int32_t isp_all_ctx_init_internal(uint32_t hw_id, uint32_t i)
{
	int32_t ret;

	ret = isp_frameid_init(hw_id, i);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_all_ctx_init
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
int32_t isp_all_ctx_init(uint32_t hw_id)
{
	uint32_t i;
	int32_t ret;
	isp_ctx_t *p_isp_ctx;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_fw_ctx_t *p_fw_ctx = isp_drv_get_fw_ctx();

	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_fw_ctx is = %pK null", hw_id, p_fw_ctx);

		return HB_FAILURE;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	for (i = (uint32_t)(hw_id * ISP_IP_SLOTS); i < (uint32_t)((hw_id * ISP_IP_SLOTS) + ISP_IP_SLOTS); i++) {
		p_fw_ctx->attach.pipe_attach[i].hw_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].slot_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].ctx_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].flow_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].isp_pipe = ISP_INVAILD_VALUE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	for (i = 0; i < (uint32_t)ISP_SOC_SLOTS_MAX; i++) {
		if ((hw_id == p_fw_ctx->attach.logic_attach[i].hw_id)
		     || ((p_fw_ctx->attach.logic_attach[i].isp_pipe >= (uint32_t)(hw_id * ISP_IP_SLOTS))
		         && (p_fw_ctx->attach.logic_attach[i].isp_pipe < (uint32_t)((hw_id * ISP_IP_SLOTS) + ISP_IP_SLOTS))))
		{
			p_fw_ctx->attach.logic_attach[i].hw_id = ISP_INVAILD_VALUE;
			p_fw_ctx->attach.logic_attach[i].slot_id = ISP_INVAILD_VALUE;
			p_fw_ctx->attach.logic_attach[i].ctx_id = ISP_INVAILD_VALUE;
			p_fw_ctx->attach.logic_attach[i].flow_id = ISP_INVAILD_VALUE;
			p_fw_ctx->attach.logic_attach[i].isp_pipe = ISP_INVAILD_VALUE;
		}
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	for (i = 0u; i < ISP_IP_SLOTS; i++) {
		p_fw_ctx->attach.ctx_attach[hw_id][i].hw_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].slot_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].ctx_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].flow_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].isp_pipe = ISP_INVAILD_VALUE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	(HB_VOID) system_memset((HB_VOID *)p_hw_ctx->isp_ctx, 0x00,
				(uint32_t)((uint32_t)ISP_IP_SLOTS * (uint32_t)sizeof(isp_ctx_t)));

	(HB_VOID) system_memset((HB_VOID *)&p_hw_ctx->frame_monitor, 0x00, (uint32_t)sizeof(isp_frame_rate_monitor_t));


	for (i = 0; i < (uint32_t)FIRMWARE_SENSOR_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d]p_isp_ctx = %pK, is null", hw_id, p_isp_ctx);
			return HB_FAILURE;
		}

		//sema init
		osal_sema_init(&p_isp_ctx->slot_sem, 1);
		osal_sema_init(&p_isp_ctx->close_sem, 1);

		//spin lock init
		osal_raw_spin_init(&p_isp_ctx->isp_frameid_spinlock);

		//mutex lock init
		osal_mutex_init(&p_isp_ctx->interrupt_ctx_mutex); /* [0, 11] */
		osal_mutex_init(&p_isp_ctx->interlock_mutex); /* [0, 11] */

		p_isp_ctx->run_algo = OPT_MODE_AUTO;
		ret = isp_all_ctx_init_internal(hw_id, i);
		if (ret != HB_SUCCESS) {
			return ret;
		}
		if (i >= ISP_MCFE_MAX_INPUT)
			p_isp_ctx->is_remote = HB_TRUE;
		else
			p_isp_ctx->is_remote = HB_FALSE;
	}

	for (i = FIRMWARE_SENSOR_NUMBER; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d], p_isp_ctx is null", hw_id, i);
			return HB_FAILURE;
		}

		osal_mutex_init(&p_isp_ctx->interrupt_ctx_mutex); /* [12, 15] */
		osal_sema_init(&p_isp_ctx->close_sem, 1); /*[12, 15] */
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02I}
* @ASIL{B}
* @brief Description for isp_all_ctx_deinit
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
int32_t isp_all_ctx_deinit(uint32_t hw_id)
{
	uint32_t i;
	isp_ctx_t *p_isp_ctx;

	for (i = 0; i < (uint32_t)FIRMWARE_SENSOR_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d], p_isp_ctx is null", hw_id, i);
			return HB_FAILURE;
		}
		(HB_VOID) isp_frameid_deinit(hw_id, i);
		//sema deinit
		osal_sema_destroy(&p_isp_ctx->slot_sem);
		osal_sema_destroy(&p_isp_ctx->close_sem);
	}

	for (i = FIRMWARE_SENSOR_NUMBER; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		p_isp_ctx = isp_drv_get_ctx(hw_id, i);
		if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d], p_isp_ctx is null", hw_id, i);
			return HB_FAILURE;
		}
		//sema deinit
		osal_sema_destroy(&p_isp_ctx->close_sem); /*[12, 15] */
	}

	isp_work_item_deinit(hw_id);
	return HB_SUCCESS;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void isp_recover_cfg(uint32_t regs_base_phy, uint32_t cnt, isp_hw_ctx_t *p_hw_ctx)
#else
static void isp_recover_cfg(uint32_t regs_base_phy, uint32_t cnt)
#endif
{
	uint32_t slot_id = 0u;

	acamera_frontend_mcfe_slot_mode_write(regs_base_phy, slot_id, 1);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(p_hw_ctx->dual_passthru_flag != 0u)
		acamera_frontend_mcfe_slot_mode_write(regs_base_phy, 1, 1);
#endif
#ifdef ISP_STL
	if (0u == cnt) {
		for (uint32_t i = AID_SAFETY_SLOT_START_ID; i < (AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM); i++) {
			acamera_frontend_mcfe_slot_mode_write(regs_base_phy, i, 3);
		}
	}
#endif
	wmb();
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void isp_cancel_and_clear(uint32_t regs_base_phy, uint32_t cnt, isp_hw_ctx_t *p_hw_ctx)
#else
static void isp_cancel_and_clear(uint32_t regs_base_phy, uint32_t cnt)
#endif
{
	uint32_t slot_id = 0;

	acamera_frontend_mcfe_slot_mode_write(regs_base_phy, slot_id, 6);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(p_hw_ctx->dual_passthru_flag != 0u)
		acamera_frontend_mcfe_slot_mode_write(regs_base_phy, 1, 6);
#endif
#ifdef ISP_STL
	if (0u == cnt) {
		for (uint32_t i = AID_SAFETY_SLOT_START_ID; i < (AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM); i++) {
			acamera_frontend_mcfe_slot_mode_write(regs_base_phy, i, 6);
		}
	}
#endif
	wmb();
}

static void isp_global_reset(uint32_t regs_base_phy)
{
	acamera_frontend_pipeline_frontend_global_fsm_reset_write(regs_base_phy, 1);
	wmb();
	acamera_frontend_pipeline_frontend_global_fsm_reset_write(regs_base_phy, 0);
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void isp_disable_slots(uint32_t regs_base_phy, uint32_t cnt, isp_hw_ctx_t *p_hw_ctx)
#else
static void isp_disable_slots(uint32_t regs_base_phy, uint32_t cnt)
#endif
{
	uint32_t slot_id = 0;

#ifdef ISP_STL
	if (0u == cnt) {
		for (uint32_t i = AID_SAFETY_SLOT_START_ID; i < (AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM); i++) {
			acamera_frontend_mcfe_slot_mode_write(regs_base_phy, i, 0);
		}
	}
#endif
	acamera_frontend_mcfe_slot_mode_write(regs_base_phy, slot_id, 0);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(p_hw_ctx->dual_passthru_flag != 0u)
		acamera_frontend_mcfe_slot_mode_write(regs_base_phy, 1, 0);
#endif
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void isp_reset(uint32_t hw_id, uint32_t cnt, isp_hw_ctx_t *p_hw_ctx)
#else
static void isp_reset(uint32_t hw_id, uint32_t cnt)
#endif
{
	uint32_t regs_base_phy = phy_addr_isp(hw_id);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	isp_disable_slots(regs_base_phy, cnt, p_hw_ctx);
	isp_global_reset(regs_base_phy);
	isp_cancel_and_clear(regs_base_phy, cnt, p_hw_ctx);
	isp_recover_cfg(regs_base_phy, cnt, p_hw_ctx);
#else
	isp_disable_slots(regs_base_phy, cnt);
	isp_global_reset(regs_base_phy);
	isp_cancel_and_clear(regs_base_phy, cnt);
	isp_recover_cfg(regs_base_phy, cnt);
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void isp_passthru_recovery(struct vio_node *vnode)
{
	uint32_t hw_id;
	uint16_t available, ack_value;
	uint32_t cnt;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	void *virt_base;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	hw_id = vnode->hw_id;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if(p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is null", hw_id);
		return;
	}

	if (SCHED_MODE_PASS_THRU != p_hw_ctx->sched_mode) {
		vio_recovery_done(vnode);
		LOG(LOG_WARNING, "[hw%d]sched_mode = %d, mismatch SCHED_MODE_PASS_THRU", hw_id, p_hw_ctx->sched_mode);
		return;
	}

	if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_recovery, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw%d]get hw_recovery is timeout", hw_id);
		return;
	}

	available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(hw_id));
	ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(hw_id));

	cnt = 10u;
	while (available != ack_value) {
		if (0u == cnt) {
			LOG(LOG_WARNING, "[hw%d]available = %#x, ack_value = %#x", hw_id, available, ack_value);
			break;
		}

		(HB_VOID)osal_udelay(ISP_MAGIC_200);
		available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(hw_id));
		ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(hw_id));

		cnt--;
	}

	//reset iridix stat
	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, 0u);
	virt_base = (void *)acamera_isp_ctx_ptr->settings.virt_isp_base;
	memcpy(virt_base, (void*)acamera_isp_ctx_ptr->settings.cmda_iridix, 0x2000u);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (p_hw_ctx->dual_passthru_flag != 0u) {
		acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, 1u);
		virt_base = (void *)acamera_isp_ctx_ptr->settings.virt_isp_base;
		memcpy(virt_base, (void*)acamera_isp_ctx_ptr->settings.cmda_iridix, 0x2000u);
	}
	isp_reset(hw_id, cnt, p_hw_ctx);
	if (p_hw_ctx->dual_passthru_flag != 0u) {
		camsys_set_wt_reset(hw_id, 0x3u);
		switch_crossbar(hw_id, acamera_frontend_mcfe_current_slot_read(phy_addr_isp(hw_id)));
	} else {
		camsys_set_wt_reset(hw_id, 0x1u);
	}
#else
	isp_reset(hw_id, cnt);
	camsys_set_wt_reset(hw_id, 0x1u);
#endif
	vio_recovery_done(vnode);
	osal_sema_up(&p_hw_ctx->hw_recovery);

	LOG(LOG_WARNING, "[hw%d]cnt=%d, passthru recovery", hw_id, cnt);
}
