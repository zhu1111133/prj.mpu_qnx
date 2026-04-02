//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt) "[vin hal]:" fmt

#include <errno.h>
#include "pym.h"
#include "hbn_vpf_interface.h"
#include "vpm_pipeline.h"
#include "vin.h"
#include "vin_vnode.h"
#include "hb_vpm_common.h"

/** 
 * @file: vin.c
 * @
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief init vin buffer manager
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[in] VIO_DATA_TYPE_E type: manage buffer type
 * @param[out] None
 *
 * @retval handle of buffer manager: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static buffer_mgr_t *vin_buf_mgr_init(const vin_entity_t *handle, VIO_DATA_TYPE_E type)
{
	buffer_mgr_t *buf_mgr;
	int32_t ret = 0;
	uint32_t buf_size;
	buf_offset_t buf_offset = { 0 };
	uint32_t buf_num;
	VIO_DATA_TYPE_E data_type;
	const vin_attr_t *vin_cfg;

	if (handle == NULL) {
		/*! <explain> vin handle was not created*/
		vio_err("vin handle was not created \n");
		return NULL;
	}
	vin_cfg = &handle->vin_cfg;

	switch (type) {
	case HB_VIO_CIM_FEEDBACK_SRC_DATA:
		data_type = HB_VIO_CIM_FEEDBACK_SRC_DATA;
		buf_num = 6;
		break;
	default:
		/*! <explain> invalid vin data type*/
		vio_err("invalid vin data type %d \n", (int32_t)type);
		ret = -1;
		break;
	}
	if (ret < 0) {
		/*! <explain> invalid vin data type*/
		vio_err("invalid vin data type%d \n", (int32_t)type);
		return NULL;
	}

	//vin_cim_get_buf_type(&handle->vin_cfg.cim_cfg, &buffer_type, &planeCount);
	//total_size = vin_cim_calc_buf_size(&handle->vin_cfg.cim_cfg, buffer_type, &offset);

#if 0 
	
	if (buffer_type == HB_VIO_CIM_YUV_DATA) {
		planeSize[0] = offset.offset[1];		 //y plane size
		planeSize[1] = total_size - offset.offset[1];//uv plane size
	} else if ((buffer_type == HB_VIO_CIM_RAW_DATA) ||
		(buffer_type == HB_VIO_CIM_YUV422_DATA)) {
		planeSize[0] = total_size;
	} else {
		vio_log("buffer type err.\n");
		return -HB_VIO_VIN_INIT_FAIL;
	}

#endif

	buf_size = vin_cfg->vin_ichn_attr.height * vin_cfg->vin_ichn_attr.width * 2u;
	if (buf_size == 0u) {
		/*! <explain> vin buffer size error: size is 0*/
		vio_err("vin buf size err . w x h= (%u x %u).\n", vin_cfg->vin_ichn_attr.width,
			vin_cfg->vin_ichn_attr.height);
		return NULL;
	}
	buf_offset.stride_size = vin_cfg->vin_ichn_attr.width * 2u;
	buf_offset.width = vin_cfg->vin_ichn_attr.width;
	buf_offset.height = vin_cfg->vin_ichn_attr.height;

	vio_log("vin buf size  =%d, stride %d, wxh= (%u x %u).\n", buf_size, buf_offset.stride_size,
		vin_cfg->vin_ichn_attr.width, vin_cfg->vin_ichn_attr.height);

	buf_mgr = buffer_mgr_create(handle->pipeline_id, data_type);
	if (buf_mgr != NULL) {
		ret = buffer_mgr_init(buf_mgr, buf_num);
		if (ret == 0) {
			buf_mgr->buffer_no_cached = (BOOL)1;

			ret = buffer_mgr_ion_alloc(buf_mgr, (void *)&buf_offset, (int32_t)MEM_PIX_FMT_RAW8);
			if (ret < 0) {
				/*! <explain> vin feedback src buffer_mgr_alloc failed*/
				vio_err("vin feedback src buffer_mgr_alloc failed . Do deinit\n");
				buffer_mgr_deinit(buf_mgr);
				buffer_mgr_destroy(buf_mgr);
				buf_mgr = NULL;
			}
		} else {
			buffer_mgr_destroy(buf_mgr);
			buf_mgr = NULL;
		}
	} else {
		/*! <explain> vin buf mgr create failed*/
		vio_err("pipe:%u vin buf mgr %d create failed.\n", handle->pipeline_id, (int32_t)type);
		return NULL;
	}

	return buf_mgr;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief release vin buffer to driver
 *
 * @param[in] const vin_entity_t *handle: vin entity handle
 * @param[in] const hb_vio_buffer_t *buf : buffer
 * @param[in] uint32_t ochn_id: output channel id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t vin_vnode_release_image(const vin_entity_t *handle, const hb_vio_buffer_t *buf, uint32_t ochn_id)
{
	vnode_entity_t *vnode;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_t *vnode_image_tmp;
	uint32_t buf_index;
	int32_t ret = 0;

	vnode = magic_fd_trans_vnode(handle->vin_vnode_fd);
	if (vnode != NULL) {
		vio_dbg("vnode != NULL\n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			if (buf_mgr->image == NULL) {
				/*! <explain> vin release failed*/
				vio_err("buf_mgr image is NULL");
				return -HB_VIO_VIN_FREE_BUF_FAIL;
			}
			buf_index = (uint32_t)buf->img_info.buf_index;
			if (buf_index >= buf_mgr->num_buffers) {
				vio_err("buffer index = %d, invaid, num_buffers =%d\n", buf_index, buf_mgr->num_buffers);
				return -HB_VIO_VIN_FREE_BUF_FAIL;
			}
			vio_dbg("buf_mgr != NULL,bufferindex = %d\n", buf_index);
			vnode_image_tmp = &(buf_mgr->image[buf_index]);
			ret = hbn_vnode_releaseframe(handle->vin_vnode_fd, ochn_id, vnode_image_tmp);
			if (ret < 0) {
				/*! <explain> vin release failed*/
				vio_err("hbn vnode release frame failed [ret=%d]", ret);
				return -HB_VIO_VIN_FREE_BUF_FAIL;
			}

		} else {
			/*! <explain> get vin vnode buffer manager is null*/
			vio_err("buf_mgr == NULL\n");
			return -HB_VIO_VIN_GET_VNODE_MGR_NULL;
		}
	} else {
		/*! <explain> get vin vnode is null*/
		vio_err("vnode == NULL\n");
		return -HB_VIO_VIN_GET_VNODE_NULL;
	}
	return 0;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief get vin feedback buffer
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[out] void *data: vin feedback buffer pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vin_entity_get_fb_buf(const vin_entity_t *handle, void *data)
{
	int32_t ret = 0;

	buf_node_t *buf_node;
	buffer_mgr_t *buf_mgr;
	uint32_t pipe_id;
	pipe_id = handle->pipeline_id;
	buf_mgr = handle->fb_src_mgr;
	if (buf_mgr != NULL) {
		(void)pthread_mutex_lock(&buf_mgr->lock);
		/*Cast pointer queue_node(First member of buf_node_t) as buf_node_t*/
		buf_node = (buf_node_t *)buffer_mgr_buf_dequeue(buf_mgr, BUFFER_AVAILABLE, MGR_NO_LOCK);
		if (buf_node != NULL) {
			ret = buffer_mgr_buf_enqueue(buf_mgr, &buf_node->node, BUFFER_USER, MGR_NO_LOCK);
			if (ret < 0) {
				/*! <explain> vin queue buffer fail*/
				vio_warn("pipe:%u Vin queue buf missing", pipe_id);
			}
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			(void)memcpy((void *)data, (const void *)&buf_node->vio_buf, sizeof(hb_vio_buffer_t));
			vio_log("vin_entity_get_fb_buf , success ,buffer index = %d ",
				buf_node->vio_buf.img_info.buf_index);

		} else {
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			ret = -HB_VIO_VIN_GET_BUF_FAIL;
			/*! <explain> can not get VIN avalible buf*/
			vio_err("pipe:%u can not get VIN avali buf", pipe_id);
		}

	} else {
		ret = -HB_VIO_VIN_BUF_MGR_NULL;
		/*! <explain> vin src buffer manager is null*/
		vio_err("pipe:%u vin src buffer manager = NULL\n", pipe_id);
	}

	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief process vin feedback
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[out] const hb_vio_buffer_t buf: vin feedback buffer pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vin_process_wrapper(const vin_entity_t *handle, const hb_vio_buffer_t *buf)
{
	int32_t ret = 0;
	buffer_mgr_t *buf_mgr;
	hbn_vnode_image_t src_img;

	if ((handle == NULL) || (buf == NULL)) {
		/*! <explain> null param set:vin handle or buffer is null*/
		vio_err("null param set.\n");
		hb_utils_send_sfmu_msg(EventIdPymProcessErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_VIN_NULL_POINTER;
		else
			return -HB_VIO_VIN_BUF_NULL;
	}

	ret = hb_utils_vio_buffer_to_vnode_image(&src_img, buf);
	if (ret < 0) {
		/*! <explain> gdc process failed*/
		vio_err("vio buffer to vnode image failed [ret=%d]", ret);
		return ret;
	}
	ret = hbn_vnode_sendframe(handle->vin_vnode_fd, 0, &src_img);
	if (ret < 0) {
		/*! <explain> gdc process failed*/
		vio_err("hbn vnode sendframe failed [ret=%d]", ret);
		return ret;
	}

	buf_mgr = handle->fb_src_mgr;
	if (buf_mgr != NULL) {
		ret = buffer_mgr_put_done_buf(buf_mgr, buf);
		if (ret < 0) {
			vio_err("Pipe:%u buffer mgr put done buf failed, ret = %d\n", handle->pipeline_id, ret);
			return ret;
		}
	} else {
		/*! <explain> vin src buffer manager is null*/
		vio_err("Pipe:%u  vin src buffer manager NULL\n", handle->pipeline_id);
		return -HB_VIO_VIN_BUF_NULL;
	}
	vio_dbg("Pipe:%u  vin Put fb src buf %d sucess.\n", handle->pipeline_id, buf->img_info.buf_index);

	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief get vin buffer 
 *
 * @param[in] const vin_entity_t *handle: vin entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: vin buffer type
 * @param[out] void *data: vin buffer pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t vin_entity_get_buf(const vin_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	uint32_t vin_id;
	uint32_t format;
	hbn_vnode_image_t out_img;
	hb_vio_buffer_t *vio_buf = NULL;
	uint32_t ochn_id = 0;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> null param set:vin handle or data is null*/
		vio_err("invaild param.\n");
		if (handle == NULL)
			return -HB_VIO_VIN_NULL_POINTER;
		else
			return -HB_VIO_VIN_BUF_NULL;
	}

	format = handle->vin_cfg.vin_ochn_attr[VIN_MAIN_FRAME].vin_basic_attr.format;
	if ((data_type == HB_VIO_CIM_RAW_DATA && format == VIN_FORMAT_YUV) ||
	    (data_type == HB_VIO_CIM_YUV_DATA && format == VIN_FORMAT_RAW)) {
		vio_err("mismatch data type and config format, type %d, format %d.\n", data_type, format);
		return -HB_VIO_VIN_TYPE_MISSMATCH;
	}

	pipe_id = handle->pipeline_id;
	vin_id = handle->vin_id;
	memset(&out_img, 0, sizeof(hbn_vnode_image_t));
	switch (data_type) {
	case HB_VIO_CIM_FEEDBACK_SRC_DATA:
		ret = vin_entity_get_fb_buf(handle, data);
		break;
	case HB_VIO_CIM_RAW_DATA:
	case HB_VIO_CIM_YUV_DATA:
		ochn_id = 0;
		break;
	case HB_VIO_CIM_ROI_DATA:
		ochn_id = 4;
		break;
	case HB_VIO_EMBED_DATA:
		ochn_id = 3;
		break;
	default:
		/*! <explain> vin wrong data type*/
		vio_err("Pipe:%u vin %d wrong data type:%d \n", pipe_id, vin_id, (int32_t)data_type);
		ret = -HB_VIO_VIN_INVALID_DATATYPE;
		break;
	}

	if (data_type != HB_VIO_CIM_FEEDBACK_SRC_DATA && ret >= 0) {
		ret = hbn_vnode_getframe(handle->vin_vnode_fd, ochn_id, HBN_GETFRAME_TIMEOUT, &out_img);
		if (ret < 0) {
			vio_err("pipe:%u vnode getframe fail ret=%d\n", pipe_id, ret);
			ret = -HB_VIO_VIN_GET_FRAME_FAIL;
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			vio_buf = (hb_vio_buffer_t *)data;
			ret = hb_utils_vnode_image_to_vio_buffer(vio_buf, &out_img, pipe_id, data_type);
			if (ret < 0) {
				vio_err("pipe:%u transfer buffer fail ret=%d\n", pipe_id, ret);
			}
			vio_buf->img_info.pipeline_id = pipe_id;
		}
	}
	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief release vin buffer
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: vin buffer type
 * @param[in] const hb_vio_buffer_t *data: vin buffer pointer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t vin_entity_put_buf(const vin_entity_t *handle, VIO_DATA_TYPE_E data_type, const hb_vio_buffer_t *data)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	uint32_t vin_id;
	uint32_t format;
	VIO_DATA_TYPE_E type;
	uint32_t ochn_id;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> null param set:vin handle or data is null*/
		vio_err("handle was null.\n");
		hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_19, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (handle == NULL)
			return -HB_VIO_VIN_NULL_POINTER;
		else
			return -HB_VIO_VIN_BUF_NULL;
	}

	format = handle->vin_cfg.vin_ochn_attr[VIN_MAIN_FRAME].vin_basic_attr.format;
	if ((data_type == HB_VIO_CIM_RAW_DATA && format == VIN_FORMAT_YUV) ||
	    (data_type == HB_VIO_CIM_YUV_DATA && format == VIN_FORMAT_RAW)) {
		vio_err("mismatch data type and config format, type %d, format %d.\n", data_type, format);
		return -HB_VIO_VIN_TYPE_MISSMATCH;
	}

	type = data->img_info.data_type;
	if (data_type != type) {
		vio_err("mismatch data type and free data type,type %d, free data type %d.\n", data_type, type);
		return -HB_VIO_VIN_TYPE_MISSMATCH;
	}

	pipe_id = handle->pipeline_id;
	vin_id = handle->vin_id;
	vio_dbg("pipe %d, vin put buf vin hw id = %d\n", pipe_id, vin_id);
	switch (data_type) {
	case HB_VIO_CIM_RAW_DATA:
	case HB_VIO_CIM_YUV_DATA:
		ochn_id = 0;
		break;
	case HB_VIO_CIM_ROI_DATA:
		ochn_id = 4;
		break;
	case HB_VIO_EMBED_DATA:
		ochn_id = 3;
		break;
	default:
		/*! <explain> invalid vin buf type*/
		vio_err("invalid vin buf type:%d \n", (int32_t)data_type);
		ret = -HB_VIO_VIN_INVALID_DATATYPE;
		break;
	}
	if (ret < 0) {
		return ret;
	}

	ret = vin_vnode_release_image(handle, data, ochn_id);
	if (ret < 0) {
		/*! <explain> vin_vnode_release_image failed*/
		vio_err("hbn vnode release frame failed [ret=%d]", ret);
		return ret;
	}
	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief init vin entity
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vin_entity_init(vin_entity_t *handle)
{
	vin_attr_t *p_cfg;
	uint32_t pipe_id;
	uint32_t vin_id;

	if (handle == NULL) {
		/*! <explain> Vin handle was not created*/
		vio_err("Vin handle was not created \n");
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_VIN_NULL_POINTER;
	}

	pipe_id = handle->pipeline_id;
	p_cfg = &handle->vin_cfg;
	vin_id = p_cfg->vin_node_attr.cim_attr.mipi_rx;
	handle->vin_id = vin_id;

	/*mutex will destroy in entity deinit*/
	(void)pthread_mutex_init(&handle->mutex, NULL);

#if 0
	handle->cap_mgr = vin_buf_mgr_init(handle, HB_VIO_CIM_RAW_DATA);
	if (handle->cap_mgr == NULL) {
		hbn_vnode_close(handle->vin_vnode_fd);
		vio_err("Pipe:%u  Vin buf mgr init failed\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_VIN_ALLOC_BUF_FAIL;
	}
	handle->emb_buf_mgr = vin_buf_mgr_init(handle, HB_VIO_EMBED_DATA);
	if (handle->emb_buf_mgr == NULL) {
		hbn_vnode_close(handle->vin_vnode_fd);
		vio_err("Pipe:%u  Vin buf mgr init failed\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_VIN_ALLOC_BUF_FAIL;
	}
	handle->roi_buf_mgr = vin_buf_mgr_init(handle, HB_VIO_CIM_RAW_DATA);
	if (handle->roi_buf_mgr == NULL) {
		hbn_vnode_close(handle->vin_vnode_fd);
		vio_err("Pipe:%u  Vin buf mgr init failed\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_VIN_ALLOC_BUF_FAIL;
	}

#endif

	if (p_cfg->vin_node_attr.cim_attr.rdma_input.rdma_en == 1u) {
		handle->fb_src_mgr = vin_buf_mgr_init(handle, HB_VIO_CIM_FEEDBACK_SRC_DATA);
		if (handle->fb_src_mgr == NULL) {
			hbn_vnode_close(handle->vin_vnode_fd);
			vio_err("Pipe:%u Vin %d vin buf mgr init fail\n", pipe_id, vin_id);
			return -HB_VIO_VIN_ALLOC_FEEDBACK_BUF_FAIL;
		}
		vio_log("Pipe:%u  Vin %d handle->fb_src_mgr = %p\n", pipe_id, vin_id, handle->fb_src_mgr);
	} else {
		handle->fb_src_mgr = NULL;
	}
	vio_log("Pipe:%u  Vin %d entity init done.\n", pipe_id, vin_id);

	return 0;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief deinit vin entity
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vin_entity_deinit(vin_entity_t *handle)
{
	int32_t ret = 0;

	uint32_t pipe_id;
	if (handle == NULL) {
		/*! <explain> vin handle was null*/
		vio_err("vin handle was null\n");
		return -HB_VIO_VIN_NULL_POINTER;
	}
	pipe_id = handle->pipeline_id;
	vio_log("Pipe:%u  vin entity deinit in.\n", pipe_id);

#if 0
	
	if (handle->cap_mgr != NULL) {
		ret = buffer_mgr_ion_free(handle->cap_mgr);
		if (ret < 0) {
			vio_err("Pipe:%u  Vin cap buf mgr free failed\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1, VPMC);
			ret = -HB_VIO_GDC_FREE_BUF_FAIL;
		}
		buffer_mgr_deinit(handle->cap_mgr);
		buffer_mgr_destroy(handle->cap_mgr);
		handle->cap_mgr = NULL;
	}
#endif
	if (handle->fb_src_mgr != NULL) {
		ret = buffer_mgr_ion_free(handle->fb_src_mgr);
		if (ret < 0) {
			/*! <explain> vin fb buf mgr free failed*/
			vio_err("Pipe:%u  Vin fb buf mgr free failed\n", pipe_id);
			ret = -HB_VIO_VIN_FREE_BUF_FAIL;
		}
		buffer_mgr_deinit(handle->fb_src_mgr);
		buffer_mgr_destroy(handle->fb_src_mgr);
		handle->fb_src_mgr = NULL;
	}
	(void)pthread_mutex_destroy(&handle->mutex);

	vio_log("Pipe:%u  vin entity_deinit done.\n", pipe_id);

	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief parse vin config
 *
 * @param[in] *root: point to root node;
 * @param[in] *vin_cfg: point to vin_cfg instance;

 * @param[out] None
 *
 * @retval handle of vin entity: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vin_entity_parser_config(const cJSON *root, vin_attr_t *vin_cfg)
{
	int32_t ret;
	ret = vin_node_parser_config(root, vin_cfg);
	if (ret < 0) {
		return -HB_VIO_VIN_INVALID_CONFIG;
	}
	return ret;
}

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief create vin entity
 *
 * @param[in] uint32_t pipeline_id: pipeline id
 * @param[out] None
 *
 * @retval handle of vin entity: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
vin_entity_t *vin_entity_create(uint32_t pipeline_id)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	vin_entity_t *me = (vin_entity_t *)osal_malloc(sizeof(vin_entity_t)); /*PRQA S 2707, 5118*/

	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(vin_entity_t));
		me->pipeline_id = pipeline_id;
		vio_log("pipe:%u  vin entity_create done \n", pipeline_id);
	} else {
		/*! <explain> vin entity create failed:no memory*/
		vio_err("pipe:%u  vin entity create failed \n", pipeline_id);
		return NULL;
	}

	return me;
}
/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief destroy vin entity
 *
 * @param[in] vin_entity_t *handle: vin entity handle
 * @param[out] None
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

void vin_entity_destroy(vin_entity_t *vin_handle)
{
	uint32_t pipeline_id;

	if (vin_handle == NULL) {
		vio_log("vin_entity_destroy in but null\n");
		return;
	}
	pipeline_id = vin_handle->pipeline_id;
	buffer_mgr_destroy(vin_handle->fb_src_mgr);
	vin_handle->fb_src_mgr = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)vin_handle); /*PRQA S 5118*/
	vio_log("pipe:%u vin_entity_destroy.\n", pipeline_id);
}
