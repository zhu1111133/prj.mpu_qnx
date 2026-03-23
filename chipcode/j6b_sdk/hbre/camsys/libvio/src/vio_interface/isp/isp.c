//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include <dlfcn.h>
#include "isp.h"
#include "isp_vnode.h"
//#include "calib_func.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

/**
 * @file isp.c 
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert isp axi output mode to format
 *
 * @param[in] isp_axi_output_mode_e axi_output_mode: isp output mode
 * @param[out] hb_vio_buffer_t *dst_buf: isp buffer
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
osal_static int32_t isp_output_mode_to_buf_format(isp_axi_output_mode_e axi_output_mode, hb_vio_buffer_t *dst_buf)
{
	uint32_t mode_invalid = 0;
	if (dst_buf == NULL) {
		vio_err("dst_buf is NULL !.\n");
		return -HB_VIO_ISP_BUF_NULL;
	}

	switch (axi_output_mode) {
	case AXI_OUTPUT_MODE_RGB888:
		dst_buf->img_info.img_format = (int32_t)HB_RGB;
		break;
	case AXI_OUTPUT_MODE_YUV422:
		dst_buf->img_info.img_format = (int32_t)HB_YUV422;
		break;
	case AXI_OUTPUT_MODE_YUV420:
		dst_buf->img_info.img_format = (int32_t)HB_YUV420SP;
		break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case AXI_OUTPUT_MODE_YUV420_10_8_8:
		dst_buf->img_info.img_format = (int32_t)HB_YUV420SP_10_8_8;
		break;
	case AXI_OUTPUT_MODE_YUV420_12_8_8:
		dst_buf->img_info.img_format = (int32_t)HB_YUV420SP_12_8_8;
		break;
	case AXI_OUTPUT_MODE_YUV422_10_8_8:
		dst_buf->img_info.img_format = (int32_t)HB_YUV422_10_8_8;
		break;
	case AXI_OUTPUT_MODE_YUV422_12_8_8:
		dst_buf->img_info.img_format = (int32_t)HB_YUV422_12_8_8;
		break;
#endif
	case AXI_OUTPUT_MODE_YUV444:
		dst_buf->img_info.img_format = (int32_t)HB_YUV444;
		break;
	case AXI_OUTPUT_MODE_RAW8:
		dst_buf->img_info.img_format = (int32_t)HB_RAW;
		break;
	case AXI_OUTPUT_MODE_RAW10:
		dst_buf->img_info.img_format = (int32_t)HB_RAW10;
		break;
	case AXI_OUTPUT_MODE_RAW12:
		dst_buf->img_info.img_format = (int32_t)HB_RAW12;
		break;
	case AXI_OUTPUT_MODE_RAW16:
	case AXI_OUTPUT_MODE_RAW16_LSB:
		dst_buf->img_info.img_format = (int32_t)HB_RAW16;
		break;
	case AXI_OUTPUT_MODE_RAW24:
		dst_buf->img_info.img_format = (int32_t)HB_RAW24;
		break;
	case AXI_OUTPUT_MODE_YUV420_RAW12:
		dst_buf->img_info.img_format = (int32_t)HB_YUV420SP_RAW12;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW12:
		dst_buf->img_info.img_format = (int32_t)HB_YUV422_RAW12;
		break;
	case AXI_OUTPUT_MODE_YUV420_RAW16:
	case AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
		dst_buf->img_info.img_format = (int32_t)HB_YUV420SP_RAW16;
		break;
	case AXI_OUTPUT_MODE_YUV422_RAW16:
	case AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
		dst_buf->img_info.img_format = (int32_t)HB_YUV422_RAW16;
		break;
	case AXI_OUTPUT_MODE_IR8:
		dst_buf->img_info.img_format = (int32_t)HB_IR8;
		break;
	default:
		vio_err("invaild axi output mode %d.\n", axi_output_mode);
		dst_buf->img_info.img_format = (int32_t)HB_FORMAT_MAX;
		mode_invalid = 1u;
		break;
	}
	if (mode_invalid == 1u) {
		return -HB_VIO_ISP_IMAGE_FORMAT_INVALID;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert buffer type from group image to isp buffer
 *
 * @param[in] hbn_vnode_image_group_t * vnode_group_img: vnode group image
 * @param[out] hb_vio_buffer_t * isp_img_info: isp buffer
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
osal_static int32_t vnode_group_image_to_isp_buffer(isp_entity_t *handle, hb_vio_buffer_t *isp_img_info,
					       hbn_vnode_image_group_t *vnode_group_img, uint32_t pipeline_id,
					       VIO_DATA_TYPE_E data_type)
{
	int32_t ret;

	isp_cfg_t *isp_cfg;
	if (handle == NULL) {
		/*! <explain> isp handle is null*/
		vio_err("isp handle is null");
		return -HB_VIO_ISP_NULL_POINTER;
	}
	if ((isp_img_info == NULL) || (vnode_group_img == NULL)) {
		/*! <explain> isp input paramter null:isp_img_info is null or vnode_group_img is null*/
		vio_err("isp input paramter null.\n");
		return -HB_VIO_ISP_BUF_NULL;
	}

	memset(isp_img_info, 0, sizeof(hb_vio_buffer_t));
	isp_img_info->img_info.data_type = data_type;
	//isp_img_info->img_info.img_format = vnode_group_img->buf_group.graph_group[0].format;
	isp_img_info->img_info.planeCount = (uint32_t)vnode_group_img->buf_group.graph_group[0].plane_cnt;
	isp_img_info->img_info.buf_index = vnode_group_img->info.bufferindex;
	isp_img_info->img_info.time_stamp = vnode_group_img->info.timestamps;
	isp_img_info->img_info.tv = vnode_group_img->info.tv;
	isp_img_info->img_info.frame_id = vnode_group_img->info.frame_id;
	isp_img_info->img_info.fd[0] = vnode_group_img->buf_group.graph_group[0].fd[0];
	isp_img_info->img_info.fd[1] = vnode_group_img->buf_group.graph_group[0].fd[1];
	isp_img_info->img_addr.paddr[0] = vnode_group_img->buf_group.graph_group[0].phys_addr[0];
	isp_img_info->img_addr.paddr[1] = vnode_group_img->buf_group.graph_group[0].phys_addr[1];
	isp_img_info->img_addr.addr[0] = (char *)vnode_group_img->buf_group.graph_group[0].virt_addr[0];
	isp_img_info->img_addr.addr[1] = (char *)vnode_group_img->buf_group.graph_group[0].virt_addr[1];
	isp_img_info->img_addr.width = (uint16_t)vnode_group_img->buf_group.graph_group[0].width;
	isp_img_info->img_addr.height = (uint16_t)vnode_group_img->buf_group.graph_group[0].height;
	isp_img_info->img_addr.stride_size = (uint16_t)vnode_group_img->buf_group.graph_group[0].stride;

	isp_img_info->img_info.size[0] = (uint32_t)vnode_group_img->buf_group.graph_group[0].size[0];
	isp_img_info->img_info.size[1] = (uint32_t)vnode_group_img->buf_group.graph_group[0].size[1];

	if (vnode_group_img->buf_group.bit_map >> 1) {
		isp_img_info->img_info.fd[2] = vnode_group_img->buf_group.graph_group[1].fd[0];
		isp_img_info->img_addr.paddr[2] = vnode_group_img->buf_group.graph_group[1].phys_addr[0];
		isp_img_info->img_addr.addr[2] = (char *)vnode_group_img->buf_group.graph_group[1].virt_addr[0];
		isp_img_info->img_info.size[2] = (uint32_t)vnode_group_img->buf_group.graph_group[1].size[0];
		isp_img_info->img_info.planeCount = 3;
	}

	isp_img_info->img_addr.fd[0] = isp_img_info->img_info.fd[0];
	isp_img_info->img_addr.fd[1] = isp_img_info->img_info.fd[1];
	isp_img_info->img_addr.fd[2] = isp_img_info->img_info.fd[2];
	isp_img_info->img_info.pipeline_id = pipeline_id;

	//to do
	isp_img_info->img_info.water_mark_line = 8;

	isp_cfg = &handle->isp_cfg;
	ret = isp_output_mode_to_buf_format(isp_cfg->ochn_attr.axi_output_mode, isp_img_info);
	if (ret < 0) {
		return ret;
	}

	vio_dbg("pipe%d,image0,paddr0=0x%llx,vaddr0=0x%px,size0=%d,size1=%d,widthxheight=%dx%d,stride=%d\n",
		isp_img_info->img_info.pipeline_id, isp_img_info->img_addr.paddr[0], isp_img_info->img_addr.addr[0],
		isp_img_info->img_info.size[0], isp_img_info->img_info.size[1], isp_img_info->img_addr.width,
		isp_img_info->img_addr.height, isp_img_info->img_addr.stride_size);

	vio_dbg("pipe%d,image1,paddr2=0x%llx,vaddr2=0x%px,fd2=%d,size2=%d\n", isp_img_info->img_info.pipeline_id,
		isp_img_info->img_addr.paddr[2], isp_img_info->img_addr.addr[2], isp_img_info->img_info.fd[2],
		isp_img_info->img_info.size[2]);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief create isp entity
 *
 * @param[in] uint32_t pipeline_id: pipeline id 
 * @param[out] None
 *
 * @retval handle of isp entity: Success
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

isp_entity_t *isp_entity_create(uint32_t pipeline_id)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	isp_entity_t *me = (isp_entity_t *)osal_malloc(sizeof(isp_entity_t)); /*PRQA S 5118*/
	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(isp_entity_t));
		me->pipeline_id = pipeline_id;
	} else {
		/*! <explain> isp_entity_create failed:no memory*/
		vio_err("pipe%u isp_entity_create failed \n", pipeline_id);
	}

	return me;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief destroy isp entity
 *
 * @param[in] isp_entity_t *handle: isp entity handle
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

void isp_entity_destroy(isp_entity_t *handle)
{
	uint32_t pipeline_id;
	if (handle == NULL) {
		vio_log("isp_entity_destroy in but null\n");
		return;
	}
	pipeline_id = handle->pipeline_id;
	buffer_mgr_destroy(handle->fb_src_mgr);
	handle->fb_src_mgr = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	free((void *)handle); /*PRQA S 5118*/
	vio_log("pipe:%u isp_entity_destroy.\n", pipeline_id);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init isp buffer manager
 *
 * @param[in] isp_entity_t * handle: isp entity handle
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static buffer_mgr_t *isp_buf_mgr_init(isp_entity_t *handle, VIO_DATA_TYPE_E type)
{
	int32_t ret = 0;
	uint32_t buf_size;
	buf_offset_t buf_offset = { 0 };
	uint32_t buf_num;
	buffer_mgr_t *buf_mgr;
	VIO_DATA_TYPE_E data_type;
	isp_cfg_t *p_cfg;

	if (handle == NULL) {
		/*! <explain> isp handle was not created*/
		vio_err("isp handle was not created");
		return NULL;
	}
	p_cfg = &handle->isp_cfg;

	switch (type) {
	case HB_VIO_SIF_FEEDBACK_SRC_DATA:
		data_type = HB_VIO_SIF_FEEDBACK_SRC_DATA;
		buf_num = p_cfg->fb_buf_num;
		break;
	default:
		/*! <explain> invalid isp data type*/
		vio_err("invalid isp type %d", (int32_t)type);
		ret = -1;
		break;
	}
	if (ret < 0) {
		/*! <explain> invalid isp data type*/
		vio_err("invalid isp type mgr init,type=%d", (int32_t)type);
		return NULL;
	}

	buf_size = p_cfg->isp_attr.size.width * p_cfg->isp_attr.size.height * 3u;
	if (buf_size == 0u) {
		/*! <explain> isp buffer size is 0*/
		vio_err("isp buf size err, w x h= (%u x %u).", p_cfg->isp_attr.size.width, p_cfg->isp_attr.size.height);
		return NULL;
	}
	buf_offset.stride_size = p_cfg->isp_attr.size.width * 3u;
	buf_offset.width = p_cfg->isp_attr.size.width;
	buf_offset.height = p_cfg->isp_attr.size.height;

	vio_log("isp buf size =%d,stride %d, wxh= (%u x %u).\n", buf_size, buf_offset.stride_size, buf_offset.width,
		buf_offset.height);

	buf_mgr = buffer_mgr_create(handle->pipeline_id, data_type);
	if (buf_mgr != NULL) {
		ret = buffer_mgr_init(buf_mgr, buf_num);
		if (ret == 0) {
			if (p_cfg->ichn_attr.in_buf_noncached == 1u) {
				buf_mgr->buffer_no_cached = (BOOL)1;
			}
			ret = buffer_mgr_ion_alloc(buf_mgr, (void *)&buf_offset, (int32_t)MEM_PIX_FMT_RAW24);
			if (ret < 0) {
				/*! <explain> isp feedback src buffer_mgr_alloc failed*/
				vio_err("isp feedback src buffer_mgr_alloc failed.Do deinit\n");
				// buffer_mgr_ion_free(buf_mgr); NEED FREE IN ION ALLOC FAILED
				buffer_mgr_deinit(buf_mgr);
				buffer_mgr_destroy(buf_mgr);
				buf_mgr = NULL;
			}
		} else {
			buffer_mgr_destroy(buf_mgr);
			buf_mgr = NULL;
		}
	} else {
		/*! <explain> isp buffer manager create failed*/
		vio_err("pipe:%u isp buf mgr %d create failed.\n", handle->pipeline_id, (int32_t)type);
		return NULL;
	}

	return buf_mgr;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init isp entity
 *
 * @param[in] isp_entity_t *handle: isp entity handle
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

int32_t isp_entity_init(isp_entity_t *handle)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	isp_cfg_t *isp_cfg;
	uint32_t slot_id;

	if (handle == NULL) {
		/*! <explain> isp handle is null*/
		vio_err("isp handle is null");
		return -HB_VIO_ISP_NULL_POINTER;
	}

	pipe_id = handle->pipeline_id;
	isp_cfg = &handle->isp_cfg;
	slot_id = isp_cfg->isp_attr.channel.slot_id;
	(void)pthread_mutex_init(&handle->mutex, NULL);

	if (slot_id > 3u && isp_cfg->fb_buf_num != 0u) {
		handle->fb_src_mgr = isp_buf_mgr_init(handle, HB_VIO_SIF_FEEDBACK_SRC_DATA);
		if (handle->fb_src_mgr == NULL) {
			vio_err("Pipe:%u isp buf mgr init fail\n", pipe_id);
			hbn_vnode_close(handle->isp_vnode_fd);
			return -HB_VIO_ISP_ALLOC_FEEDBACK_BUF_FAIL;
		}
		vio_log("Pipe:%u  isp handle->fb_src_mgr = %p\n", pipe_id, handle->fb_src_mgr);
	}

	ret = set_isp_pipe(handle->pipeline_id, handle->isp_vnode_fd);
	if (ret < 0)
		return ret;

	vio_log("Pipe:%u  isp entity init done.\n", handle->pipeline_id);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief deinit isp entity
 *
 * @param[in] isp_entity_t *handle: isp entity handle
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

int32_t isp_entity_deinit(isp_entity_t *handle)
{
	int32_t ret = 0;

	if (handle == NULL) {
		/*! <explain> isp handle is null*/
		vio_err("isp handle was null\n");
		hb_utils_send_sfmu_msg(EventIdIspEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	uint32_t pipe_id = handle->pipeline_id;

	if (handle->fb_src_mgr != NULL) {
		ret = buffer_mgr_ion_free(handle->fb_src_mgr);
		if (ret < 0) {
			/*! <explain> isp fb buf mgr free failed*/
			vio_err("Pipe:%u  isp fb buf mgr free failed\n", pipe_id);
		}
		buffer_mgr_deinit(handle->fb_src_mgr);
		buffer_mgr_destroy(handle->fb_src_mgr);
		handle->fb_src_mgr = NULL;
	}

	ret = clear_isp_pipe(handle->pipeline_id, handle->isp_vnode_fd);
	if (ret < 0)
		return ret;
	(void)pthread_mutex_destroy(&handle->mutex);

	vio_log("Pipe:%u isp entity deinit done.\n", pipe_id);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release isp image to driver
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] const hb_vio_buffer_t * buf: isp buffer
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
osal_static int32_t isp_vnode_release_image(const isp_entity_t *handle, const hb_vio_buffer_t *buf)
{
	vnode_entity_t *vnode;
	uint32_t ochn_id = 0;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_group_t *vnode_image_group_tmp;
	uint32_t buf_index;
	int32_t ret = 0;

	vnode = magic_fd_trans_vnode(handle->isp_vnode_fd);
	if (vnode != NULL) {
		vio_dbg("vnode != NULL\n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			if (buf_mgr->image_group == NULL) {
				/*! <explain> isp buffer release failed*/
				vio_err("buf_mgr image_group is NULL");
				return -HB_VIO_ISP_FREE_BUF_FAIL;
			}
			buf_index = (uint32_t)buf->img_info.buf_index;
			if (buf_index >= buf_mgr->num_buffers) {
				vio_err("buffer index = %d, invaid, num_buffers =%d\n", buf_index, buf_mgr->num_buffers);
				return -HB_VIO_ISP_FREE_BUF_FAIL;
			}
			vio_dbg("buf_mgr != NULL,bufferindex = %d\n", buf_index);
			vnode_image_group_tmp = &(buf_mgr->image_group[buf_index]);
			ret = hbn_vnode_releaseframe_group(handle->isp_vnode_fd, 0, vnode_image_group_tmp);
			if (ret < 0) {
				/*! <explain> gdc process failed*/
				vio_err("hbn vnode release frame failed [ret=%d]", ret);
				return -HB_VIO_ISP_FREE_BUF_FAIL;
			}
		} else {
			/*! <explain> get isp vnode buffer manager is null*/
			vio_err("buf_mgr == NULL\n");
			return -HB_VIO_ISP_GET_VNODE_MGR_NULL;
		}

	} else {
		/*! <explain> get isp vnode is null*/
		vio_err("vnode == NULL\n");
		return -HB_VIO_ISP_GET_VNODE_NULL;
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release isp buffer to driver
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] const hb_vio_buffer_t * buf: isp buffer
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

int32_t isp_entity_put_buf(isp_entity_t *handle, const hb_vio_buffer_t *buf)
{
	int32_t ret = 0;
	//isp_hbn_frame_info_t frame_info;

	if ((handle == NULL) || (buf == NULL)) {
		/*! <explain> isp param null:isp handle or put buffer is null*/
		vio_err("isp param null.\n");
		hb_utils_send_sfmu_msg(EventIdIspPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_ISP_NULL_POINTER;
		else
			return -HB_VIO_ISP_BUF_NULL;
	}

	//const hb_vio_buffer_t *p_buf = buf;
	uint32_t pipe_id = handle->pipeline_id;

	ret = isp_vnode_release_image(handle, buf);
	if (ret < 0) {
		/*! <explain> isp_vnode_release_image failed*/
		vio_err("hbn vnode release frame failed [ret=%d]", ret);
		return ret;
	}

	(void)pthread_mutex_lock(&handle->mutex);
	handle->usr_got_num--;
	(void)pthread_mutex_unlock(&handle->mutex);

	if (HB_SUCCESS != ret) {
		/*! <explain> isp put buf failed*/
		vio_err("pipe%u isp put buf failed.\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdIspPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_ISP_FREE_BUF_FAIL;
	}

	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check parameters of getting isp buffer 
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: isp buffer type
 * @param[out] void *data: isp buffer pointer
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

osal_static int32_t isp_entity_get_buf_check(const isp_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data)
{
	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> isp param null:isp handle or buffer is null*/
		vio_err("isp param null.\n");
		hb_utils_send_sfmu_msg(EventIdIspPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_ISP_NULL_POINTER;
		else
			return -HB_VIO_ISP_BUF_NULL;
	}

	uint32_t pipe_id = handle->pipeline_id;

	if (data_type == HB_VIO_ISP_YUV_DATA) {
		if (handle->isp_cfg.ochn_attr.axi_output_mode < AXI_OUTPUT_MODE_YUV444) {
			/*! <explain> isp get buf type mismatch output mode*/
			vio_err("Pipe:%u isp get buf type %d mismatch output mode %u\n", pipe_id, (int32_t)data_type,
				handle->isp_cfg.ochn_attr.axi_output_mode);
			return -HB_VIO_ISP_INVALID_DATATYPE;
		}
	}

	if (data_type == HB_VIO_ISP_RAW_DATA) {
		if ((handle->isp_cfg.ochn_attr.axi_output_mode < AXI_OUTPUT_MODE_RGB888) ||
		    (handle->isp_cfg.ochn_attr.axi_output_mode > AXI_OUTPUT_MODE_RAW24 &&
		     handle->isp_cfg.ochn_attr.axi_output_mode < AXI_OUTPUT_MODE_IR8)) {
			/*! <explain> isp get buf type mismatch output mode*/
			vio_err("Pipe:%u isp get buf type %d mismatch output mode %u\n", pipe_id, (int32_t)data_type,
				handle->isp_cfg.ochn_attr.axi_output_mode);
			return -HB_VIO_ISP_INVALID_DATATYPE;
		}
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get isp feadback buffer 
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[out] void *data: isp buffer pointer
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

osal_static int32_t isp_entity_get_fb_buf(const isp_entity_t *handle, void *data)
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
				/*! <explain> isp queue buffer fail*/
				vio_warn("pipe:%u isp queue buf missing", pipe_id);
			}
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			(void)memcpy((void *)data, (const void *)&buf_node->vio_buf, sizeof(hb_vio_buffer_t));

			vio_log("isp_entity_get_fb_buf , success ,buffer index = %d ",
				buf_node->vio_buf.img_info.buf_index);

		} else {
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			ret = -HB_VIO_ISP_GET_BUF_FAIL;
			/*! <explain> */
			vio_err("pipe:%u can not get isp avaliable buf", pipe_id);
		}

	} else {
		ret = -HB_VIO_ISP_BUF_MGR_NULL;
		/*! <explain> isp src buffer manager is NULL*/
		vio_err("pipe:%u src buffer manager = NULL\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1, VPMC);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get isp buffer 
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: isp buffer type
 * @param[out] void *data: isp buffer pointer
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

int32_t isp_entity_get_buf(isp_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret;
	int32_t ret_status;
	uint32_t pipe_id;
	hb_vio_buffer_t *vio_buf = NULL;
	hbn_vnode_image_group_t out_img_group;

	ret = isp_entity_get_buf_check(handle, data_type, data);
	if (ret < 0) {
		return ret;
	}
	pipe_id = handle->pipeline_id;
	switch (data_type) {
	case HB_VIO_SIF_FEEDBACK_SRC_DATA:
		ret = isp_entity_get_fb_buf(handle, data);
		break;
	case HB_VIO_ISP_YUV_DATA:
	case HB_VIO_ISP_RAW_DATA:
		memset(&out_img_group, 0, sizeof(hbn_vnode_image_group_t));
		ret_status = hbn_vnode_getframe_group(handle->isp_vnode_fd, 0, HBN_GETFRAME_TIMEOUT, &out_img_group);
		if (ret_status == HBN_STATUS_SUCESS) {
			(void)pthread_mutex_lock(&handle->mutex);
			handle->usr_got_num++;
			(void)pthread_mutex_unlock(&handle->mutex);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			vio_buf = (hb_vio_buffer_t *)data;
			ret = vnode_group_image_to_isp_buffer(handle, vio_buf, &out_img_group, pipe_id, data_type);
			if (ret < 0) {
				vio_err("pipe:%u transfer buffer fail ret=%d\n", pipe_id, ret);
				break;
			}
			if (handle->isp_cfg.ochn_attr.out_buf_noinvalid == 0u &&
			    handle->isp_cfg.ochn_attr.out_buf_noncached == 0u) {
				ret = hb_utils_buf_cache_invalid(vio_buf);
				if (ret < 0) {
					/*! <explain> isp dst buf_cache_invalid failed*/
					vio_err("pipe:%u isp dst buf_cache_invalid failed\n", pipe_id);
					break;
				}
			}
		} else {
			ret = -HB_VIO_ISP_GET_BUF_FAIL;
			/*! <explain> get buffer failed*/
			vio_err("get buffer failed,pipe:%u user already got %d buffers,ret=%d\n", pipe_id,
				handle->usr_got_num, ret);
		}
		break;
	default:
		/*! <explain> isp wrong data type*/
		vio_err("Pipe:%u isp wrong data type:%d \n", pipe_id, (int32_t)data_type);
		ret = -HB_VIO_ISP_INVALID_DATATYPE;
		break;
	}
	return ret;
}

int32_t isp_entity_get_buf_cond(isp_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data, int32_t cond_time)
{
	int32_t ret;
	int32_t ret_status;
	uint32_t pipe_id;
	hb_vio_buffer_t *vio_buf = NULL;
	hbn_vnode_image_group_t out_img_group;

	ret = isp_entity_get_buf_check(handle, data_type, data);
	if (ret < 0) {
		return ret;
	}
	pipe_id = handle->pipeline_id;
	switch (data_type) {
	case HB_VIO_ISP_YUV_DATA:
	case HB_VIO_ISP_RAW_DATA:
		memset(&out_img_group, 0, sizeof(hbn_vnode_image_group_t));
		ret_status = hbn_vnode_getframe_group_cond(handle->isp_vnode_fd, 0, HBN_GETFRAME_TIMEOUT, cond_time,
				&out_img_group);
		if (ret_status == HBN_STATUS_SUCESS) {
			(void)pthread_mutex_lock(&handle->mutex);
			handle->usr_got_num++;
			(void)pthread_mutex_unlock(&handle->mutex);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			vio_buf = (hb_vio_buffer_t *)data;
			ret = vnode_group_image_to_isp_buffer(handle, vio_buf, &out_img_group, pipe_id, data_type);
			if (ret < 0) {
				vio_err("pipe:%u transfer buffer fail ret=%d\n", pipe_id, ret);
				break;
			}
			if (handle->isp_cfg.ochn_attr.out_buf_noinvalid == 0u &&
			    handle->isp_cfg.ochn_attr.out_buf_noncached == 0u) {
				ret = hb_utils_buf_cache_invalid(vio_buf);
				if (ret < 0) {
					/*! <explain> isp dst buf_cache_invalid failed*/
					vio_err("pipe:%u isp dst buf_cache_invalid failed\n", pipe_id);
					break;
				}
			}
		} else {
			ret = -HB_VIO_ISP_GET_BUF_FAIL;
			/*! <explain> get buffer failed*/
			vio_err("get buffer failed,pipe:%u user already got %d buffers,ret=%d\n", pipe_id,
				handle->usr_got_num, ret);
		}
		break;
	default:
		/*! <explain> isp wrong data type*/
		vio_err("Pipe:%u isp wrong data type:%d \n", pipe_id, (int32_t)data_type);
		ret = -HB_VIO_ISP_INVALID_DATATYPE;
		break;
	}
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check isp buffer information
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] const hb_vio_buffer_t *buf: isp buffer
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

osal_static int32_t isp_src_buf_check(const isp_entity_t *handle, const hb_vio_buffer_t *buf)
{
	const isp_cfg_t *p_cfg;
	p_cfg = &handle->isp_cfg;

	if (buf->img_info.img_format < (int32_t)HB_RAW || buf->img_info.img_format > (int32_t)HB_RAW24) {
		vio_err("pipe:%u isp img_format %d invalid\n", handle->pipeline_id, buf->img_info.img_format);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	if ((p_cfg->isp_attr.size.width * 3u != buf->img_addr.stride_size && buf->img_info.data_type == HB_VIO_SIF_FEEDBACK_SRC_DATA) ||
	    (p_cfg->isp_attr.size.width * 3u / 2u != buf->img_addr.stride_size && buf->img_info.data_type == HB_VIO_CIM_RAW_DATA) ||
	    p_cfg->isp_attr.size.width != buf->img_addr.width || p_cfg->isp_attr.size.height != buf->img_addr.height) {
		vio_err("pipe:%u isp invalid param,stide=%d, width=%d, height=%d, type=%d\n", handle->pipeline_id, buf->img_addr.stride_size,
			buf->img_addr.width, buf->img_addr.height, buf->img_info.data_type);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process isp buffer
 *
 * @param[in] const isp_entity_t *handle: isp entity handle
 * @param[in] const hb_vio_buffer_t *buf: isp buffer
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
int32_t isp_process_wrapper(const isp_entity_t *handle, const hb_vio_buffer_t *buf)
{
	int32_t ret = 0;
	buffer_mgr_t *buf_mgr;
	hbn_vnode_image_t src_img;

	if ((handle == NULL) || (buf == NULL)) {
		/*! <explain> isp param null:isp handle or buffer is null*/
		vio_err("isp null param set.\n");
		if (handle == NULL)
			return -HB_VIO_ISP_NULL_POINTER;
		else
			return -HB_VIO_ISP_BUF_NULL;
	}

	if (handle->isp_cfg.ichn_attr.in_buf_noclean == 0u && handle->isp_cfg.ichn_attr.in_buf_noncached == 0u) {
		ret = hb_utils_buf_cache_flush(buf);
		if (ret < 0) {
			/*! <explain> isp src buf_cache_flush failed*/
			vio_err("pipe:%u isp src buf_cache_flush failed\n", handle->pipeline_id);
			return ret;
		}
	}

	ret = isp_src_buf_check(handle, buf);
	if (ret < 0) {
		return ret;
	}

	ret = hb_utils_vio_buffer_to_vnode_image(&src_img, buf);
	if (ret < 0) {
		/*! <explain> hb_utils_vio_buffer_to_vnode_image failed*/
		vio_err("vio buffer to vnode image failed [ret=%d]", ret);
		return ret;
	}
	ret = hbn_vnode_sendframe(handle->isp_vnode_fd, 0, &src_img);
	if (ret < 0) {
		/*! <explain> hbn_vnode_sendframe failed*/
		vio_err("hbn vnode sendframe failed [ret=%d]", ret);
		return -HB_VIO_ISP_RPOCESS_FAIL;
	}

	if (buf->img_info.data_type == HB_VIO_SIF_FEEDBACK_SRC_DATA) {
		buf_mgr = handle->fb_src_mgr;
		if (buf_mgr != NULL) {
			ret = buffer_mgr_put_done_buf(buf_mgr, buf);
			if (ret < 0) {
				vio_err("Pipe:%u buffer mgr put done buf failed, ret = %d\n", handle->pipeline_id, ret);
				return ret;
			}
		} else {
			/*! <explain> isp src buffer manager NULL*/
			vio_err("Pipe:%u isp src buffer manager is NULL\n", handle->pipeline_id);
			return -HB_VIO_ISP_BUF_MANAGER_NULL;
		}
		vio_dbg("Pipe:%u isp Put fb src buf %d sucess.\n", handle->pipeline_id, buf->img_info.buf_index);
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief parse isp config from json file
 *
 * @param[in] const void *root: json root node
 * @param[out] isp_cfg_t *cfg: isp config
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

int32_t isp_entity_parser_config(const cJSON *root, isp_cfg_t *cfg)
{
	int32_t ret;
	ret = isp_node_parser_config(root, cfg);
	if (ret < 0) {
		return -HB_VIO_ISP_INVALID_CONFIG;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get isp image size
 *
 * @param[in] const isp_entity_t * handle: isp entity handle
 * @param[out] chn_img_info_t *img_info: isp image information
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
int32_t isp_get_img_size(const isp_entity_t *handle, chn_img_info_t *img_info)
{
	if ((handle == NULL) || (img_info == NULL)) {
		/*! <explain> isp param null:isp handle or image information is null*/
		vio_err("isp param null.\n");
		hb_utils_send_sfmu_msg(EventIdIspGetParameterErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (handle == NULL)
			return -HB_VIO_ISP_NULL_POINTER;
		else
			return -HB_VIO_ISP_IMAGE_INFO_NULL;
	}

	const isp_attr_t *isp_attr = &(handle->isp_cfg.isp_attr);
	const isp_ochn_attr_t *ochn_attr = &(handle->isp_cfg.ochn_attr);
	const isp_ichn_attr_t *ichn_attr = &(handle->isp_cfg.ichn_attr);

	if (ochn_attr->output_crop_cfg.enable) {
		img_info->width = (uint16_t)ochn_attr->output_crop_cfg.rect.width;
		img_info->height = (uint16_t)ochn_attr->output_crop_cfg.rect.height;
	} else if (ichn_attr->input_crop_cfg.enable) {
		img_info->width = (uint16_t)ichn_attr->input_crop_cfg.rect.width;
		img_info->height = (uint16_t)ichn_attr->input_crop_cfg.rect.height;
	} else {
		img_info->width = (uint16_t)isp_attr->size.width;
		img_info->height = (uint16_t)isp_attr->size.height;
	}

	img_info->buf_count = ISP_IMAGE_BUF_COUNT;
	img_info->format = (uint16_t)ochn_attr->axi_output_mode;
	vio_log("Pipe%u isp w x h: %ux%u. buf_count:%d format:%u\n", handle->pipeline_id, img_info->width,
		img_info->height, img_info->buf_count, img_info->format);
	return 0;
}
