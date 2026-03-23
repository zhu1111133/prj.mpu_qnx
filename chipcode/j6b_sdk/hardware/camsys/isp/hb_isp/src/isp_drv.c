/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "isp_drv.h"
#include "hb_comm_isp.h"
#include "isp_reg.h"
#include "acamera_frontend_config.h"
#include "acamera_command_api.h"
#include "acamera_out_format.h"
#include "acamera_command_api_impl.h"
#include "acamera.h"
#include "acamera_faults_cfg_config.h"
#include "system_isp_io.h"

#ifdef ISP_STL
#include "isp_stl_fault.h"
#include "hobot_diag_id.h"
#include "hobot_diag.h"
#include "isp_stl_diag.h"
#endif

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] isp_attr: isp attr param
* @param[in] ochn_attr: isp output attr param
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
static int32_t isp_drv_check_crop_axi_output(isp_attr_t *isp_attr, isp_ochn_attr_t *ochn_attr)
{
	if ((ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW8) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW10) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW12) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW16) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW16_LSB) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_RAW24) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW12) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW12) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW16) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV420_RAW16_LSB) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW16_LSB) ||
	    (ochn_attr->axi_output_mode == AXI_OUTPUT_MODE_YUV422_RAW16)) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp not support both raw output and out crop,axi_mode = %d",
					isp_attr->channel.hw_id, isp_attr->channel.slot_id, ochn_attr->axi_output_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] isp_attr: isp attr param
* @param[in] ichn_attr: isp input attr param
* @param[in] ochn_attr: isp output attr param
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
static int32_t isp_drv_check_input_crop_fmt(isp_attr_t *isp_attr, const isp_ichn_attr_t *ichn_attr, isp_ochn_attr_t *ochn_attr)
{
	if (HB_FALSE == ichn_attr->input_crop_cfg.enable) {
		if (((ochn_attr->output_crop_cfg.rect.width + (uint32_t)ochn_attr->output_crop_cfg.rect.x) >
		     isp_attr->size.width) ||
		    ((ochn_attr->output_crop_cfg.rect.height + (uint32_t)ochn_attr->output_crop_cfg.rect.y) >
		     isp_attr->size.height) ||
		    ((uint32_t)ochn_attr->output_crop_cfg.rect.x > isp_attr->size.width) ||
		    (ochn_attr->output_crop_cfg.rect.width > isp_attr->size.width) ||
		    ((uint32_t)ochn_attr->output_crop_cfg.rect.y > isp_attr->size.height) ||
		    (ochn_attr->output_crop_cfg.rect.height > isp_attr->size.height)) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d] output crop coordinate (x, y) = (%d, %d), (width, height) = (%d, %d), with size is not match the original size",
			    isp_attr->channel.hw_id, isp_attr->channel.slot_id,
			    ochn_attr->output_crop_cfg.rect.x, ochn_attr->output_crop_cfg.rect.y,
			    ochn_attr->output_crop_cfg.rect.width, ochn_attr->output_crop_cfg.rect.height);

			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	} else {
		if (((ochn_attr->output_crop_cfg.rect.width + (uint32_t)ochn_attr->output_crop_cfg.rect.x) >
		     ichn_attr->input_crop_cfg.rect.width) ||
		    ((ochn_attr->output_crop_cfg.rect.height + (uint32_t)ochn_attr->output_crop_cfg.rect.y) >
		     ichn_attr->input_crop_cfg.rect.height) ||
		    ((uint32_t)ochn_attr->output_crop_cfg.rect.x > ichn_attr->input_crop_cfg.rect.width) ||
		    (ochn_attr->output_crop_cfg.rect.width > ichn_attr->input_crop_cfg.rect.width) ||
		    ((uint32_t)ochn_attr->output_crop_cfg.rect.y > ichn_attr->input_crop_cfg.rect.height) ||
		    (ochn_attr->output_crop_cfg.rect.height > ichn_attr->input_crop_cfg.rect.height)) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d] output crop (x, y, width, height) = (%d, %d, %d, %d), is not match input crop(x, y, width, height) = (%d, %d, %d, %d)",
			    isp_attr->channel.hw_id, isp_attr->channel.slot_id,
			    ochn_attr->output_crop_cfg.rect.x, ochn_attr->output_crop_cfg.rect.y,
			    ochn_attr->output_crop_cfg.rect.width, ochn_attr->output_crop_cfg.rect.height,
			    ichn_attr->input_crop_cfg.rect.x, ichn_attr->input_crop_cfg.rect.y,
			    ichn_attr->input_crop_cfg.rect.width, ichn_attr->input_crop_cfg.rect.height);

			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] isp_attr: isp attr param
* @param[in] ichn_attr: isp input attr param
* @param[in] ochn_attr: isp output attr param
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
int32_t isp_drv_check_ichn_attr(isp_attr_t *isp_attr, const isp_ichn_attr_t *ichn_attr, isp_ochn_attr_t *ochn_attr)
{
	int32_t ret;

	if (HB_TRUE == ochn_attr->output_crop_cfg.enable) {
		ret = isp_drv_check_crop_axi_output(isp_attr, ochn_attr);
		if(ret != HB_SUCCESS) {
			return ret;
		}

		ret = isp_drv_check_input_crop_fmt(isp_attr, ichn_attr, ochn_attr);
		if(ret != HB_SUCCESS) {
			return ret;
		}

		if ((((ochn_attr->output_crop_cfg.rect.width % 2u) != 0u) || ((ochn_attr->output_crop_cfg.rect.height % 2u) != 0u)) ||
		    (((ochn_attr->output_crop_cfg.rect.width < 32u) == HB_TRUE) || ((ochn_attr->output_crop_cfg.rect.height < 32u) == HB_TRUE))) {
			LOG(LOG_ERR, "[hw%d][slot%d] crop size is illegal(%d*%d),not support",
			    isp_attr->channel.hw_id, isp_attr->channel.slot_id, ochn_attr->output_crop_cfg.rect.width,
			    ochn_attr->output_crop_cfg.rect.height);

			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}

	if (HB_TRUE == ichn_attr->input_crop_cfg.enable) {
		if ((((ichn_attr->input_crop_cfg.rect.width % 2u)  != 0u) || ((ichn_attr->input_crop_cfg.rect.height % 2u) != 0u)) ||
		    (((ichn_attr->input_crop_cfg.rect.width < 32u)  == HB_TRUE) || ((ichn_attr->input_crop_cfg.rect.height < 32u) == HB_TRUE))) {
			LOG(LOG_ERR, "[hw%d][slot%d] crop size is illegal(%d*%d),not support",
			    isp_attr->channel.hw_id, isp_attr->channel.slot_id, ichn_attr->input_crop_cfg.rect.width,
			    ichn_attr->input_crop_cfg.rect.height);

			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}

	if ((HB_TRUE == ichn_attr->input_crop_cfg.enable) &&
	    (isp_attr->channel.slot_id >= (uint32_t)MODULE_MCFE_INPUT_PORT_MAX)) {
		LOG(LOG_ERR, "[hw%d][slot%d] input crop Only support input0 ~ input3, slot_id is illegal param",
		    isp_attr->channel.hw_id, isp_attr->channel.slot_id);

		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_work_and_sched_mode
*
* @param[in] isp_attr: isp attr param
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
static int32_t isp_drv_check_work_and_sched_mode(const isp_attr_t *isp_attr)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(isp_attr->channel.hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is null",
		    isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id);
		return HB_FAILURE;
	}

	if (isp_attr->work_mode >= ISP_WORK_MODE_BUTT) {
		LOG(LOG_ERR, "[hw%d][slot%d] isp_attr->work_mode = %d, is err", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->work_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (ISP_WORK_MODE_NOMAL != isp_attr->work_mode && ISP_MCFE_MAX_INPUT <= isp_attr->channel.slot_id) {
		LOG(LOG_ERR, "[hw%d][slot%d] tpg only support slot0-3, work_mode=%d",
		    isp_attr->channel.hw_id, isp_attr->channel.slot_id, isp_attr->work_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (0 != osal_sema_down_interruptible(&p_hw_ctx->hw_sem)) {
		LOG(LOG_ERR, "[hw%d][slot%d] down hw_sem timeout",
				isp_attr->channel.hw_id, isp_attr->channel.slot_id);
		return -ERESTARTSYS;
	}

	if (p_hw_ctx->isp_tpg_inited == HB_TRUE) {
		LOG(LOG_ERR, "[hw%d][slot%d] isp tpg slot has inited, don't allow other slot, work_mode %d",
		    isp_attr->channel.hw_id, isp_attr->channel.slot_id, isp_attr->work_mode);
		osal_sema_up(&p_hw_ctx->hw_sem);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (isp_attr->work_mode == ISP_WORK_MODE_TPG) {
		if (osal_atomic_read(&p_hw_ctx->isp_open_cnt) == 1) {
			p_hw_ctx->isp_tpg_inited = HB_TRUE;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d] isp tpg only support one slot",
				isp_attr->channel.hw_id, isp_attr->channel.slot_id);
			osal_sema_up(&p_hw_ctx->hw_sem);
			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}
	osal_sema_up(&p_hw_ctx->hw_sem);

	if (isp_attr->sched_mode >= SCHED_MODE_BUTT) {
		LOG(LOG_ERR, "[hw%d][slot%d] sched_mode = %d, is invaild", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->sched_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (SCHED_MODE_PASS_THRU == isp_attr->sched_mode &&
	    ((HDR_MODE_LINEAR != isp_attr->hdr_mode) && (HDR_MODE_NATIVE != isp_attr->hdr_mode))) {
		LOG(LOG_ERR, "[hw%d][slot%d] sched_mode (%d) is not support hdr mode (%d) ", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->sched_mode, isp_attr->hdr_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_set_attr
*
* @param[in] isp_attr: isp attr param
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
int32_t isp_drv_check_set_attr(const isp_attr_t *isp_attr)
{
	int32_t ret;

	if (isp_attr->channel.hw_id >= ISP_IP_MAX) {
		LOG(LOG_ERR, "hw_id = %d, is invaild ", isp_attr->channel.hw_id);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	ret = isp_drv_check_sensor_slot(isp_attr->channel.slot_id);
	if(ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d]slot_id = %d, is invaild", isp_attr->channel.hw_id, isp_attr->channel.slot_id);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	ret = isp_drv_check_work_and_sched_mode(isp_attr);
	if(ret != HB_SUCCESS) {
		return ret;
	}

	if ((isp_attr->size.width > (uint32_t)MAX_WIDTH) || (isp_attr->size.height > (uint32_t)MAX_HEIGHT) ||
	    (isp_attr->size.width < 480u) || (isp_attr->size.height < 240u)) {
		LOG(LOG_ERR, "[hw%d][slot%d] size.width = %d, size.height = %d, is invaild ",
		    isp_attr->channel.hw_id, isp_attr->channel.slot_id, isp_attr->size.width, isp_attr->size.height);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	//isp ip cannot support odd size,return error
	if (((isp_attr->size.width % 2u) != 0u) || ((isp_attr->size.height % 2u) != 0u)) {
		LOG(LOG_ERR, "[hw%d][slot%d] size is odd(%d*%d), not support", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->size.width, isp_attr->size.height);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if ((isp_attr->frame_rate > (uint32_t)MAX_FRAME_RATE) || (isp_attr->frame_rate <= 0u)) {
		LOG(LOG_ERR, "[hw%d][slot%d] frame_rate = %d, is invaild ", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->frame_rate);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (isp_attr->hdr_mode >= HDR_MODE_BUTT) {
		LOG(LOG_ERR, "[hw%d][slot%d] hdr_mode = %d, is invaild ", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->hdr_mode);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (isp_attr->hdr_mode >= HDR_MODE_2To1_LINE) {
		LOG(LOG_ERR, "[hw%d][slot%d] hdr_mode = %d, is not support ", isp_attr->channel.hw_id,
		    isp_attr->channel.slot_id, isp_attr->hdr_mode);
		return -HB_VIO_ISP_NOT_SUPPORT;
	}

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[in] ochn_attr: isp output attr param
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
static int32_t isp_drv_check_streaming_and_axi_output_mode(uint32_t hw_id, uint32_t slot_id, const isp_ochn_attr_t *ochn_attr)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if(ochn_attr->stream_output_mode == STREAM_OUTPUT_MODE_ENABLE) {
		if((AXI_OUTPUT_MODE_RGB888 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV444 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV422 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV422_RAW12 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV422_RAW16_LSB == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV422_RAW16 == ochn_attr->axi_output_mode))
		{
			LOG(LOG_ERR, "[hw%d][slot%d]if stream_output_mode = %d, so axi_output_mode = %d,is illegal",\
				hw_id, slot_id, ochn_attr->stream_output_mode, ochn_attr->axi_output_mode);
			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if(ochn_attr->stream_output_mode == STREAM_OUTPUT_MODE_ENABLE) {
		if((AXI_OUTPUT_MODE_RGB888 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV444 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420_RAW12 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420_RAW16_LSB == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420_10_8_8 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420_12_8_8 == ochn_attr->axi_output_mode)\
			|| (AXI_OUTPUT_MODE_YUV420_RAW16 == ochn_attr->axi_output_mode))
		{
			LOG(LOG_ERR, "[hw%d][slot%d]if stream_output_mode = %d, so axi_output_mode = %d,is illegal",\
				hw_id, slot_id, ochn_attr->stream_output_mode, ochn_attr->axi_output_mode);
			return -HB_VIO_ISP_ILLEGAL_PARAM;
		}
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	if (hw_id == ISP_HW0) {
		if(ochn_attr->stream_output_mode == STREAM_OUTPUT_MODE_ENABLE) {
			if((AXI_OUTPUT_MODE_RGB888 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV444 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV420 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV420_RAW12 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV420_RAW16_LSB == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV420_RAW16 == ochn_attr->axi_output_mode))
			{
				LOG(LOG_ERR, "[hw%d][slot%d]for hw0 if stream_output_mode = %d, so axi_output_mode = %d,is illegal",\
					hw_id, slot_id, ochn_attr->stream_output_mode, ochn_attr->axi_output_mode);
				return -HB_VIO_ISP_ILLEGAL_PARAM;
			}
		}
	} else if (hw_id == ISP_HW1) {
		if(ochn_attr->stream_output_mode == STREAM_OUTPUT_MODE_ENABLE) {
			if((AXI_OUTPUT_MODE_RGB888 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV444 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV422 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV422_RAW12 == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV422_RAW16_LSB == ochn_attr->axi_output_mode)\
				|| (AXI_OUTPUT_MODE_YUV422_RAW16 == ochn_attr->axi_output_mode))
			{
				LOG(LOG_ERR, "[hw%d][slot%d]for hw1 if stream_output_mode = %d, so axi_output_mode = %d,is illegal",\
					hw_id, slot_id, ochn_attr->stream_output_mode, ochn_attr->axi_output_mode);
				return -HB_VIO_ISP_ILLEGAL_PARAM;
			}
		}
	} else {
		LOG(LOG_ERR, "wrong hw id = %d", hw_id);
		return HB_FAILURE;
	}
#endif

	return HB_SUCCESS;
}


/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[in] ochn_attr: isp output attr param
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
int32_t isp_drv_check_output_attr(uint32_t hw_id, uint32_t slot_id, const isp_ochn_attr_t *ochn_attr)
{
	int32_t ret;

	if (ochn_attr->stream_output_mode >= STREAM_OUTPUT_MODE_BUTT) {
		LOG(LOG_ERR, "[hw%d][slot%d] ochn_attr->stream_output_mode = %d, is err", hw_id, slot_id,
		    ochn_attr->stream_output_mode);

		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if (ochn_attr->axi_output_mode >= AXI_OUTPUT_MODE_BUTT) {
		LOG(LOG_ERR, "[hw%d][slot%d] ochn_attr->axi_output_mode = %d, is err", hw_id, slot_id,
		    ochn_attr->axi_output_mode);

		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	ret = isp_drv_check_streaming_and_axi_output_mode(hw_id, slot_id, ochn_attr);
	if (HB_SUCCESS !=ret) {
		return ret;
	}

	if(ochn_attr->buf_num > FRAME_STREAM_OUT_FRAME_COUNT) {
		LOG(LOG_ERR, "[hw%d][slot%d]buf_num %u more than %u is illegal",
				hw_id, slot_id, ochn_attr->buf_num, FRAME_STREAM_OUT_FRAME_COUNT);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief Description for isp_drv_set_raw_pos
 *
 * @param[in] hw_id: isp hw id num;
 * @param[in] slot_id: isp slot id num;
 * @param[in] p_isp_ctx: the slot ctx param of isp;
 * @param[in] ochn_attr: isp output attr param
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
int32_t isp_drv_set_raw_pos(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx, isp_ochn_attr_t *ochn_attr)
{
	int32_t ret = HB_SUCCESS;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, slot_id);
		return HB_FAILURE;
	}

	if ((ochn_attr->output_raw_level >= ISP_OUTPUT_RAW_LEVEL_BUTT) ||
	    (ochn_attr->output_raw_level == ISP_OUTPUT_RAW_LEVEL_FRAME_STITCH)) {
		LOG(LOG_ERR, "[hw%d][slot%d]ochn_attr->output_raw_level is %d not support", hw_id, slot_id,
		    ochn_attr->output_raw_level);
		return HB_FAILURE;
	}

	if (((ochn_attr->output_raw_level == ISP_OUTPUT_RAW_LEVEL_GAMMA_FE) &&
	     (p_isp_ctx->output_raw_width != RAW_WIDTH_16)) ||
	    ((ochn_attr->output_raw_level == ISP_OUTPUT_RAW_LEVEL_TONE_MAPPED) &&
	     (p_isp_ctx->output_raw_width != RAW_WIDTH_16)) ||
	    ((ochn_attr->output_raw_level == ISP_OUTPUT_RAW_LEVEL_POST_GAMMA_FE_LUT) &&
	     (p_isp_ctx->output_raw_width != RAW_WIDTH_24)) ||
	    ((ochn_attr->output_raw_level == ISP_OUTPUT_RAW_LEVEL_POST_SHADING) &&
	     (p_isp_ctx->output_raw_width != RAW_WIDTH_24))) {
		LOG(LOG_ERR,
		    "[hw%d][slot%d]ochn_attr->output_raw_level is %d or p_isp_ctx->output_raw_width = %d setting is wrong",
		    hw_id, slot_id, ochn_attr->output_raw_level, p_isp_ctx->output_raw_width);
		return HB_FAILURE;
	}

	acamera_isp_pipeline_isp_raw_output_data_select_write(acamera_isp_ctx_ptr->settings.isp_base,
							      (uint8_t)ochn_attr->output_raw_level);

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_check_ichn_attr
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[in] input_crop_cfg: isp input crop param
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
int32_t isp_drv_set_input_crop(uint32_t hw_id, uint32_t slot_id, const crop_cfg_t *input_crop_cfg)
{
	mcfe_hwif_input_port_crop(hw_id, (uint8_t)slot_id, (uint16_t)input_crop_cfg->rect.x,
				  (uint16_t)input_crop_cfg->rect.width, (uint16_t)input_crop_cfg->rect.x,
				  (uint16_t)input_crop_cfg->rect.width, (uint16_t)input_crop_cfg->rect.y,
				  (uint16_t)input_crop_cfg->rect.height);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief Description for isp_drv_set_module_control
 *
 * @param[in] hw_id: isp hw id num;
 * @param[in] slot_id: isp slot id num;
 * @param[out] mod_ctrl: module control value;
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
int32_t isp_drv_set_module_control(uint32_t hw_id, uint32_t slot_id, const isp_module_ctrl_u *mod_ctrl)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	uint32_t val = 0;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, slot_id);
		return HB_FAILURE;
	}

	val = system_isp_read_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_PIPE_BYPASS_OFFSET);
	val &= ISP_MODULE_CONTROL_REG1_RSV_MASK;
	val |= (mod_ctrl->isp_module_ctrl_reg1.u32Key & (~ISP_MODULE_CONTROL_REG1_RSV_MASK));
	system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_PIPE_BYPASS_OFFSET, val);

	val = system_isp_read_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_PIPE_RAW_BYPASS_OFFSET);
	val &= ISP_MODULE_CONTROL_REG2_RSV_MASK;
	val |= (mod_ctrl->isp_module_ctrl_reg2.u32Key & (~ISP_MODULE_CONTROL_REG2_RSV_MASK));
	system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_PIPE_RAW_BYPASS_OFFSET, val);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C07U}
 * @ASIL{B}
 * @brief Description for isp_drv_get_module_control
 *
 * @param[in] hw_id: isp hw id num;
 * @param[in] slot_id: isp slot id num;
 * @param[out] mod_ctrl: module control value;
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
int32_t isp_drv_get_module_control(uint32_t hw_id, uint32_t slot_id, isp_module_ctrl_u *mod_ctrl)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, slot_id);
		return HB_FAILURE;
	}

	mod_ctrl->isp_module_ctrl_reg1.u32Key = system_isp_read_32(acamera_isp_ctx_ptr->settings.isp_base
								   + ISP_REG_PIPE_BYPASS_OFFSET);

	mod_ctrl->isp_module_ctrl_reg2.u32Key = system_isp_read_32(acamera_isp_ctx_ptr->settings.isp_base
								   + ISP_REG_PIPE_RAW_BYPASS_OFFSET);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_tpg_trigger
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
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
void isp_drv_tpg_trigger(uint32_t hw_id, uint32_t slot_id)
{
	acamera_isp_video_test_gen_frame_request_write(phy_addr_isp(hw_id), 0);
	wmb();
	acamera_isp_video_test_gen_frame_request_write(phy_addr_isp(hw_id), 1);
	LOG(LOG_NOTICE, "[hw%d][slot%d]tpg trigger", hw_id, slot_id);
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_set_tpg_mode
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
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
int32_t isp_drv_set_tpg_mode(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret = HB_SUCCESS;
	uint32_t isp_base;
	uint16_t hblanking = 14550; //14550->30FPS
	uint16_t vblanking = 0x3FFF; //3FFF
	uint32_t isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_work_mode_e work_mode;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is null", hw_id);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	sensor_private_t *priv = (sensor_private_t *)HB_NULL;
	sensor_param_t *cfg = (sensor_param_t *)HB_NULL;

	if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, slot_id);
		return HB_FAILURE;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	isp_base = acamera_isp_ctx_ptr->settings.isp_base;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	cfg = &priv->param;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	work_mode = p_isp_ctx->isp_attr.work_mode;
	switch (work_mode) {
	case ISP_WORK_MODE_NOMAL:
	case ISP_WORK_MODE_CIM_TPG:
		acamera_isp_video_test_gen_test_pattern_off_on_write(isp_base, 0);
		acamera_isp_pipeline_bypass_video_test_gen_write(isp_base, 1);
		break;

	case ISP_WORK_MODE_TPG:
		system_isp_write_32(phy_addr_isp(hw_id) + 0x000cu, 9);
		system_isp_write_32(isp_base + 0xe160u, 0x331);
		system_isp_write_32(phy_addr_isp(hw_id) + 0xe160u, 0x331);
		acamera_isp_top_active_width_write(phy_addr_isp(hw_id), cfg->modes_table[isp_pipe].resolution.width);
		acamera_isp_top_active_height_write(phy_addr_isp(hw_id),cfg->modes_table[isp_pipe].resolution.height);
		acamera_isp_pipeline_bypass_video_test_gen_write(isp_base, 0);
		acamera_isp_pipeline_bypass_video_test_gen_write(phy_addr_isp(hw_id), 0);
		acamera_isp_video_test_gen_horizontal_blanking_write(isp_base, hblanking);
		acamera_isp_video_test_gen_horizontal_blanking_write(phy_addr_isp(hw_id), hblanking);
		acamera_isp_video_test_gen_vertical_blanking_write(isp_base, vblanking);
		acamera_isp_video_test_gen_vertical_blanking_write(phy_addr_isp(hw_id), vblanking);
		break;
	default:
		LOG(LOG_ERR, "[hw%d][slot%d]work_mode = %d is error", hw_id, slot_id, work_mode);
		ret = HB_FAILURE;
		break;
	}

	return ret;
}

/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_set_stream_output_mode
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[in] stream_output_mode: the streaming output mode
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
int32_t isp_drv_set_stream_output_mode(uint32_t hw_id, uint32_t slot_id,
				       const isp_stream_output_mode_e stream_output_mode)
{
	int32_t ret = HB_SUCCESS;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if ((HB_VOID *)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	switch (stream_output_mode) {
	case STREAM_OUTPUT_MODE_DISABLE:
		system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT1, 0);
		system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT2, 0);
		system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT3, 0);
		break;

	case STREAM_OUTPUT_MODE_ENABLE:
		#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
			system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT1, 0x884);
			system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT2, 0x87);
		#endif
		system_isp_write_32(acamera_isp_ctx_ptr->settings.isp_base + ISP_REG_OUT_FORMAT_OUTPUT3, 0);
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
* @brief Description for isp_drv_get_input_port_counter
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[out] p_counter: the counter of frame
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
int32_t isp_drv_get_input_port_counter(uint32_t hw_id, uint32_t i, uint32_t *p_counter)
{
	int32_t ret = HB_SUCCESS;
	switch (i) {
	case 0:
		*p_counter = acamera_frontend_frame_counter_sensor_1_frame_count_read(phy_addr_isp(hw_id));
		break;
	case 1:
		*p_counter = acamera_frontend_frame_counter_sensor_2_frame_count_read(phy_addr_isp(hw_id));
		break;
	case 2:
		*p_counter = acamera_frontend_frame_counter_sensor_3_frame_count_read(phy_addr_isp(hw_id));
		break;
	case 3:
		*p_counter = acamera_frontend_frame_counter_sensor_4_frame_count_read(phy_addr_isp(hw_id));
		break;
	default:
		LOG(LOG_ERR, "[hw%d][slot%d]port is error", hw_id, i);
		ret = -HB_VIO_ISP_ILLEGAL_PARAM;
		break;
	}

	return ret;
}

static int32_t isp_drv_clear_status(uint32_t hw_id)
{
	uint32_t i;

	for (i = 0; i < 16u; i++) {
		if (0u != system_isp_read_32(phy_addr_isp(hw_id) + 0x1c40u + (4u * i))) {
			system_isp_write_32(phy_addr_isp(hw_id) + 0x1c40u + (4u * i), 0xffffffff);
		}
	}

	return HB_SUCCESS;
}

int32_t isp_drv_set_fault_enable(uint32_t hw_id)
{
	isp_drv_clear_status(hw_id);

	return HB_SUCCESS;
}

uint8_t isp_drv_get_axi_frame_drop_status(uint32_t hw_id, uint32_t slot_id)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	switch (slot_id) {
	case 0:
		value = acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer1_frame_dropped_read(
											    phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer1_frame_dropped_write(
											    phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)mcfe_error_axi_writer1_frame_dropped;
			#endif
		}
		break;
	case 1:
		value = acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer2_frame_dropped_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer2_frame_dropped_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)mcfe_error_axi_writer2_frame_dropped;
			#endif
		}
		break;
	case 2:
		value = acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer3_frame_dropped_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer3_frame_dropped_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)mcfe_error_axi_writer3_frame_dropped;
			#endif
		}
		break;
	case 3:
		value = acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer4_frame_dropped_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_mcfe_error_axi_writer4_frame_dropped_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)mcfe_error_axi_writer4_frame_dropped;
			#endif
		}
		break;
	default:
		LOG(LOG_ERR, "[hw%d][slot%d]slot_id is error", hw_id, slot_id);
		break;
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
uint8_t isp_drv_check_rsf_error_status(uint32_t hw_id, uint32_t slot_id)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	switch (slot_id) {
	case 0:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_1_repeating_frame_error_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_1_repeating_frame_error_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_1_repeating_frame_error;
			#endif
		}
		break;
	case 1:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_2_repeating_frame_error_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_2_repeating_frame_error_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_2_repeating_frame_error;
			#endif
		}
		break;
	case 2:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_3_repeating_frame_error_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_3_repeating_frame_error_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_3_repeating_frame_error;
			#endif
		}
		break;
	case 3:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_4_repeating_frame_error_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_4_repeating_frame_error_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_4_repeating_frame_error;
			#endif
		}
		break;
	default:
		LOG(LOG_ERR, "[hw%d][slot%d]slot is error", hw_id, slot_id);
		break;
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
uint8_t isp_drv_check_rsf_warning_status(uint32_t hw_id, uint32_t slot_id)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	switch (slot_id) {
	case 0:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_1_repeating_frame_warning_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_1_repeating_frame_warning_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_1_repeating_frame_warning;
			#endif
		}
		break;
	case 1:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_2_repeating_frame_warning_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_2_repeating_frame_warning_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_2_repeating_frame_warning;
			#endif
		}
		break;
	case 2:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_3_repeating_frame_warning_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_3_repeating_frame_warning_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_3_repeating_frame_warning;
			#endif
		}
		break;
	case 3:
		value = acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_4_repeating_frame_warning_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_repeat_sensor_4_repeating_frame_warning_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_repeat_sensor_4_repeating_frame_warning;
			#endif
		}
		break;
	default:
		LOG(LOG_ERR, "[hw%d][slot%d]slot_id is error", hw_id, slot_id);
		break;
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}

#ifdef ISP_STL
static uint8_t isp_drv_check_repeat_isp_frame_warning_status(uint32_t hw_id, uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	value = acamera_faults_cfg_faults_cfg_status_frame_repeat_isp_repeating_frame_warning_read(phy_addr_isp(hw_id));
	if (value == 1u) {
		acamera_faults_cfg_faults_cfg_status_frame_repeat_isp_repeating_frame_warning_write(phy_addr_isp(hw_id),
												    1);
		#ifdef ISP_STL
		isp_fault = (uint32_t)frame_repeat_isp_repeating_frame_warning;
		#endif
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}

static uint8_t isp_drv_check_repeat_isp_frame_error_status(uint32_t hw_id, uint32_t slot_id, isp_hw_ctx_t *p_hw_ctx)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	value = acamera_faults_cfg_faults_cfg_status_frame_repeat_isp_repeating_frame_error_read(phy_addr_isp(hw_id));
	if (value == 1u) {
		acamera_faults_cfg_faults_cfg_status_frame_repeat_isp_repeating_frame_error_write(phy_addr_isp(hw_id),
												  1);

		#ifdef ISP_STL
		isp_fault = (uint32_t)frame_repeat_isp_repeating_frame_error;
		#endif
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}
#endif
uint8_t isp_drv_get_sensor_error_extra_field_status(uint32_t hw_id, uint8_t slot_id)
{
	uint8_t value = 0u;

	#ifdef ISP_STL
	uint32_t isp_fault;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return value;
	}
	#endif

	switch (slot_id) {
	case 0:
		value = acamera_faults_cfg_faults_cfg_status_frame_check_sensor_1_error_extra_field_during_vblanking_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_check_sensor_1_error_extra_field_during_vblanking_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_check_sensor_1_error_extra_field_during_vblanking;
			#endif
		}
		break;
	case 1:
		value = acamera_faults_cfg_faults_cfg_status_frame_check_sensor_2_error_extra_field_during_vblanking_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_check_sensor_2_error_extra_field_during_vblanking_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_check_sensor_2_error_extra_field_during_vblanking;
			#endif
		}
		break;
	case 2:
		value = acamera_faults_cfg_faults_cfg_status_frame_check_sensor_3_error_extra_field_during_vblanking_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_check_sensor_3_error_extra_field_during_vblanking_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_check_sensor_3_error_extra_field_during_vblanking;
			#endif
		}
		break;
	case 3:
		value = acamera_faults_cfg_faults_cfg_status_frame_check_sensor_4_error_extra_field_during_vblanking_read(
			phy_addr_isp(hw_id));
		if (value == 1u) {
			acamera_faults_cfg_faults_cfg_status_frame_check_sensor_4_error_extra_field_during_vblanking_write(
				phy_addr_isp(hw_id), 1);

			#ifdef ISP_STL
			isp_fault = (uint32_t)frame_check_sensor_4_error_extra_field_during_vblanking;
			#endif
		}
		break;
	default:
		LOG(LOG_INFO, "[hw%d][slot%d]slot_id is error", hw_id, slot_id);
		break;
	}

	#ifdef ISP_STL
	if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
		if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
			    slot_id, value, isp_fault);
		}
	}
	#endif

	return value;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_drv_get_scoreboard_crc_mismatch_status(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret = HB_SUCCESS;
	uint8_t value = 0;
	uint32_t scoreboard_slot = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	#ifdef ISP_STL
	uint32_t isp_fault = (uint32_t)mcfe_error_scoreboard_crc_mismatch_0;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}
	#endif

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	value = acamera_faults_cfg_faults_cfg_status_mcfe_error_scoreboard_crc_mismatch_0_read(phy_addr_isp(hw_id));
	if (value == 1u) {
		acamera_faults_cfg_faults_cfg_status_mcfe_error_scoreboard_crc_mismatch_0_write(phy_addr_isp(hw_id), 1);
		scoreboard_slot = acamera_faults_cfg_faults_cfg_slot_mcfe_error_scoreboard_crc_mismatch_0_read(
			phy_addr_isp(hw_id));
		LOG(LOG_WARNING, "[hw%d][slot%d]BE_END scoreboard_crc_mismatch scoreboard_slot (%d)", hw_id, slot_id,
		    scoreboard_slot);
		acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_TRUE;

		#ifdef ISP_STL
		if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
			if (HB_SUCCESS != isp_stl_diag_report_fault(hw_id, slot_id, isp_fault, AID_MOD_INVALID)) {
				LOG(LOG_ERR, "[hw%d][slot%d]isp_stl_diag_report_fault fail ret = %d, isp_fault = %d", hw_id,
				    slot_id, value, isp_fault);
			}
		}
		#endif

		ret = HB_FAILURE;
	} else {
		value = isp_drv_get_sensor_error_extra_field_status(hw_id, (uint8_t)slot_id);
		if (value == 1u) {
			LOG(LOG_WARNING, "[hw%d][slot%d]BE_END:extra value = (%d)", hw_id, slot_id, value);
			acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_TRUE;
			ret = HB_FAILURE;
		}

		#ifdef ISP_STL
		if ((p_hw_ctx->isp_stl_repeat_frame_en == HB_TRUE)) {
			value = isp_drv_check_repeat_isp_frame_error_status(hw_id,
									    (uint8_t)acamera_isp_ctx_ptr->slot_id, p_hw_ctx);
			if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
				acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_TRUE;
				ret = HB_FAILURE;
			}
			value = isp_drv_check_repeat_isp_frame_warning_status(hw_id,
									      (uint8_t)acamera_isp_ctx_ptr->slot_id , p_hw_ctx);
			if (value == 1u && (p_isp_ctx->isp_cim_stop_state == HB_FALSE)) {
				acamera_isp_ctx_ptr->mcbe_fusa_occured = HB_TRUE;
				ret = HB_FAILURE;
			}
		}
		#endif

		if (HB_TRUE == acamera_isp_ctx_ptr->mcbe_fusa_occured) {
			LOG(LOG_WARNING, "[hw%d][slot%d]BE_END: mcbe_fusa_occured = (%d), need drop frame", hw_id,
			    slot_id, acamera_isp_ctx_ptr->mcbe_fusa_occured);
			ret = HB_FAILURE;
		}
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_drv_get_local_sensor_raw_buffer_status(uint32_t hw_id, uint32_t slot_id, uint32_t *buf0_status,
						   uint32_t *buf1_status, uint32_t *buf0_idx, uint32_t *buf1_idx)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	sensor_private_t *priv;
	sensor_param_t *cfg;
	module_mcfe_bufset_t *bufset;

	if (slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		LOG(LOG_ERR, "[hw%d][slot%d]slot_id is larger than MODULE_MCFE_INPUT_PORT_MAX ", hw_id,
		    slot_id);

		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if ((uint32_t *)HB_NULL == buf0_status || (uint32_t *)HB_NULL == buf1_status) {
		LOG(LOG_ERR, "[hw%d][slot%d]buf0_status = %pK, buf1_status = %pK", hw_id, slot_id, buf0_status,
		    buf1_status);

		return -HB_VIO_ISP_NULL_POINTER;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	cfg = &priv->param;

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0] ||
	    (module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0]) {
		LOG(LOG_ERR, "[hw%d][slot%d]buff[0][0] = %pK, buff[1][0] = %pK", hw_id, slot_id,
		    bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);

		return -HB_VIO_ISP_NULL_POINTER;
	} else {
		*buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
							 bufset->buffs.buff[0][0]->index);
		*buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type,
							 bufset->buffs.buff[1][0]->index);
		*buf0_idx = bufset->buffs.buff[0][0]->index;
		*buf1_idx = bufset->buffs.buff[1][0]->index;
	}

	return HB_SUCCESS;
}


/**
* @NO{S08E01C02U}
* @ASIL{B}
* @brief Description for isp_drv_set_isp_output_check
*
* @param[in] hw_id: the isp hardware id
* @param[in] slot_id: the slot id of the isp hardware
* @param[in] ichn_attr: the input attr of slot
* @param[in] ochn_attr: the output attr of slot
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
int32_t isp_drv_set_isp_output_check(uint32_t hw_id, uint32_t slot_id, isp_ichn_attr_t *ichn_attr,
				     const isp_ochn_attr_t *ochn_attr)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_ctx_t *p_isp_ctx;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	if (((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) || ((isp_ichn_attr_t *)HB_NULL == ichn_attr) ||
	    ((isp_ochn_attr_t *)HB_NULL == ochn_attr)) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr = %pK or ochn_attr = %pK, is null", hw_id, slot_id,
		    acamera_isp_ctx_ptr, ochn_attr);

		return -HB_VIO_ISP_NULL_POINTER;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if ((isp_ctx_t *)HB_NULL == p_isp_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is = %pK null", hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}

	if (HB_TRUE == ochn_attr->output_crop_cfg.enable) {
		acamera_isp_frame_check_isp_out_1_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ochn_attr->output_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_out_1_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								      ochn_attr->output_crop_cfg.rect.height);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
									 ochn_attr->output_crop_cfg.rect.width/2u);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								      ochn_attr->output_crop_cfg.rect.height/2u);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								ochn_attr->output_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								ochn_attr->output_crop_cfg.rect.height);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		if (acamera_isp_ctx_ptr->hw_id == ISP_HW0) {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
										 ochn_attr->output_crop_cfg.rect.width);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									      ochn_attr->output_crop_cfg.rect.height);
		} else {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
										 ochn_attr->output_crop_cfg.rect.width/2u);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									      ochn_attr->output_crop_cfg.rect.height/2u);
		}
#endif

		acamera_isp_frame_check_isp_crop_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								    ochn_attr->output_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_crop_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ochn_attr->output_crop_cfg.rect.height);
	} else if (HB_TRUE == ichn_attr->input_crop_cfg.enable) {
		acamera_isp_frame_check_isp_out_1_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ichn_attr->input_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_out_1_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								      ichn_attr->input_crop_cfg.rect.height);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								 ichn_attr->input_crop_cfg.rect.width/2u);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									  ichn_attr->input_crop_cfg.rect.height/2u);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ichn_attr->input_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									      ichn_attr->input_crop_cfg.rect.height);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		if (acamera_isp_ctx_ptr->hw_id == ISP_HW0) {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ichn_attr->input_crop_cfg.rect.width);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									      ichn_attr->input_crop_cfg.rect.height);
		} else {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
									 ichn_attr->input_crop_cfg.rect.width/2u);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
										  ichn_attr->input_crop_cfg.rect.height/2u);
		}
#endif

		acamera_isp_frame_check_isp_crop_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								    ichn_attr->input_crop_cfg.rect.width);
		acamera_isp_frame_check_isp_crop_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								     ichn_attr->input_crop_cfg.rect.height);
	} else {
		acamera_isp_frame_check_isp_out_1_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     p_isp_ctx->isp_attr.size.width);
		acamera_isp_frame_check_isp_out_1_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								      p_isp_ctx->isp_attr.size.height);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								 p_isp_ctx->isp_attr.size.width/2u);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
							      p_isp_ctx->isp_attr.size.height/2u);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
		acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								 p_isp_ctx->isp_attr.size.width);
		acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
							      p_isp_ctx->isp_attr.size.height);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		if (acamera_isp_ctx_ptr->hw_id == ISP_HW0) {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								     p_isp_ctx->isp_attr.size.width);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
									  p_isp_ctx->isp_attr.size.height);
		} else {
			acamera_isp_frame_check_isp_out_2_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
									 p_isp_ctx->isp_attr.size.width/2u);
			acamera_isp_frame_check_isp_out_2_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								      p_isp_ctx->isp_attr.size.height/2u);
		}
#endif

		acamera_isp_frame_check_isp_crop_active_width_write(acamera_isp_ctx_ptr->settings.isp_base,
								    p_isp_ctx->isp_attr.size.width);
		acamera_isp_frame_check_isp_crop_active_height_write(acamera_isp_ctx_ptr->settings.isp_base,
								     p_isp_ctx->isp_attr.size.height);
	}

	return HB_SUCCESS;
}
