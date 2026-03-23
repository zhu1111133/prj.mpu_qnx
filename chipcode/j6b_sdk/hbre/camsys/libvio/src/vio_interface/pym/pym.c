//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <errno.h>
#include "pym.h"
#include "hbn_vpf_interface.h"
#include "vpm_pipeline.h"
#include "pym_vnode.h"

#define HB_VPM_MEASURE_TIME 1

#ifdef HB_VPM_MEASURE_TIME
static int32_t g_measure_fps_start[HB_VIO_PIPELINE_MAX] = { 0 };
#endif

/**
 * @file pym.c 
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert buffer type from group image to pym buffer
 *
 * @param[in] hbn_vnode_image_group_t * vnode_group_img: vnode group image
 * @param[out] pym_buffer_v3_t * pym_img_info: pym buffer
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
osal_static int32_t vnode_group_image_to_pym_buffer(pym_buffer_v3_t *pym_img_info, hbn_vnode_image_group_t *vnode_group_img,
					       uint32_t pipe_id)
{
	int32_t ret;
	if ((pym_img_info == NULL) || (vnode_group_img == NULL)) {
		/*! <explain> pym input paramter null:pym_img_info is null or vnode_group_img is null*/
		vio_err("pym input paramter null.\n");
		return -HB_VIO_PYM_BUF_NULL;
	}

	memset(pym_img_info, 0, sizeof(pym_buffer_v3_t));
	pym_img_info->pym_img_info.data_type = HB_VIO_PYM_DATA_V3;

	ret = hb_utils_format_convert_to_vps(&pym_img_info->pym_img_info.img_format);
	if (ret < 0) {
		return ret;
	}

	for (int32_t i = 0; i < (int32_t)HB_VIO_PYM_DS_LAYER; i++) {
		if ((uint32_t)1 << (uint32_t)i & vnode_group_img->buf_group.bit_map) {
			pym_img_info->pym_img_info.planeCount = (uint32_t)vnode_group_img->buf_group.graph_group[i].plane_cnt;
			pym_img_info->pym_img_info.buf_index = vnode_group_img->info.bufferindex;
			pym_img_info->pym_img_info.time_stamp = vnode_group_img->info.timestamps;
			pym_img_info->pym_img_info.tv = vnode_group_img->info.tv;
			pym_img_info->pym_img_info.trig_tv = vnode_group_img->info.trig_tv;
			pym_img_info->pym_img_info.frame_id = vnode_group_img->info.frame_id;
			//to do
			pym_img_info->pym_img_info.water_mark_line = 8;
			pym_img_info->pym_img_info.fd[0] = vnode_group_img->buf_group.graph_group[i].fd[0];
			pym_img_info->pym_img_info.fd[1] = vnode_group_img->buf_group.graph_group[i].fd[1];
			pym_img_info->pym_img_info.img_format = vnode_group_img->buf_group.graph_group[i].format;

			pym_img_info->ds_out[i].paddr[0] = vnode_group_img->buf_group.graph_group[i].phys_addr[0];
			pym_img_info->ds_out[i].paddr[1] = vnode_group_img->buf_group.graph_group[i].phys_addr[1];
			pym_img_info->ds_out[i].addr[0] = (char *)vnode_group_img->buf_group.graph_group[i].virt_addr[0];
			pym_img_info->ds_out[i].addr[1] = (char *)vnode_group_img->buf_group.graph_group[i].virt_addr[1];
			pym_img_info->ds_out[i].width = (uint16_t)vnode_group_img->buf_group.graph_group[i].width;
			pym_img_info->ds_out[i].height = (uint16_t)vnode_group_img->buf_group.graph_group[i].height;
			pym_img_info->ds_out[i].stride_size = (uint16_t)vnode_group_img->buf_group.graph_group[i].stride;
			pym_img_info->ds_out[i].fd[0] = vnode_group_img->buf_group.graph_group[i].fd[0];
			pym_img_info->ds_out[i].fd[1] = vnode_group_img->buf_group.graph_group[i].fd[1];
			pym_img_info->pym_img_info.size[0] = (uint32_t)pym_img_info->ds_out[i].stride_size * (uint32_t)pym_img_info->ds_out[i].height;
			pym_img_info->pym_img_info.size[1] = pym_img_info->pym_img_info.size[0]/2u;
		}
	}
	pym_img_info->pym_img_info.pipeline_id = pipe_id;

	vio_dbg("pipe%d,image0,paddr0=0x%llx,vaddr0=%p,widthxheight=%dx%d,stride=%d\n",
		pym_img_info->pym_img_info.pipeline_id, pym_img_info->ds_out[0].paddr[0],
		pym_img_info->ds_out[0].addr[0], pym_img_info->ds_out[0].width, pym_img_info->ds_out[0].height,
		pym_img_info->ds_out[0].stride_size);

	vio_dbg("pipe%d,image1,paddr0=0x%llx,vaddr0=%p,widthxheight=%dx%d,stride=%d\n",
		pym_img_info->pym_img_info.pipeline_id, pym_img_info->ds_out[1].paddr[0],
		pym_img_info->ds_out[1].addr[0], pym_img_info->ds_out[1].width, pym_img_info->ds_out[1].height,
		pym_img_info->ds_out[1].stride_size);

	vio_dbg("pipe%d,image4,paddr0=0x%llx,vaddr0=%p,widthxheight=%dx%d,stride=%d\n",
		pym_img_info->pym_img_info.pipeline_id, pym_img_info->ds_out[4].paddr[0],
		pym_img_info->ds_out[4].addr[0], pym_img_info->ds_out[4].width, pym_img_info->ds_out[4].height,
		pym_img_info->ds_out[4].stride_size);
	vio_dbg("pipe%d,image5,paddr0=0x%llx,vaddr0=%p,widthxheight=%dx%d,stride=%d\n",
		pym_img_info->pym_img_info.pipeline_id, pym_img_info->ds_out[5].paddr[0],
		pym_img_info->ds_out[5].addr[0], pym_img_info->ds_out[5].width, pym_img_info->ds_out[5].height,
		pym_img_info->ds_out[5].stride_size);
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release pym buffer to driver
 *
 * @param[in] const pym_entity_t *handle: pym entity handle
 * @param[in] pym_buffer_v3_t * pym_img_info: pym buffer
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
osal_static int32_t pym_vnode_release_group_image(const pym_entity_t *handle, pym_buffer_v3_t *pym_img_info)
{
	vnode_entity_t *vnode;
	uint32_t ochn_id = 0;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_group_t *vnode_group_tmp;
	uint32_t buf_index;
	int32_t ret = 0;

	if ((pym_img_info == NULL) || (handle == NULL)) {
		/*! <explain> input is null:handl is null or pym image information is null*/
		vio_err("input is null.\n");
		return -HB_VIO_PYM_BUF_NULL;
	}

	vnode = magic_fd_trans_vnode(handle->pym_vnode_fd);
	if (vnode != NULL) {
		vio_dbg("vnode != NULL\n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			if (buf_mgr->image_group == NULL) {
				/*! <explain> pym buffer release failed*/
				vio_err("buf_mgr image_group is NULL");
				return -HB_VIO_PYM_FREE_BUF_FAIL;
			}
			buf_index = (uint32_t)pym_img_info->pym_img_info.buf_index;
			if (buf_index >= buf_mgr->num_buffers) {
				vio_err("buffer index = %d, invaid, num_buffers =%d\n", buf_index, buf_mgr->num_buffers);
				return -HB_VIO_PYM_FREE_BUF_FAIL;
			}
			vio_dbg("buf_mgr != NULL,bufferindex = %d\n", buf_index);
			vnode_group_tmp = &(buf_mgr->image_group[buf_index]);
			ret = hbn_vnode_releaseframe_group(handle->pym_vnode_fd, 0, vnode_group_tmp);
			if (ret < 0) {
				/*! <explain> hbn_vnode_releaseframe_group failed*/
				vio_err("hbn vnode releaseframe group failed [ret=%d]", ret);
				return -HB_VIO_PYM_FREE_BUF_FAIL;
			}
		} else {
			/*! <explain> get pym vnode buffer manager is null*/
			vio_err("buf_mgr == NULL\n");
			return -HB_VIO_PYM_GET_VNODE_MGR_NULL;
		}
	} else {
		/*! <explain> get pym vnode is null*/
		vio_err("vnode == NULL\n");
		return -HB_VIO_PYM_GET_VNODE_NULL;
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief create pym entity
 *
 * @param[in] uint32_t pipeline_id: pipeline id 
 * @param[out] None
 *
 * @retval handle of pym entity: Success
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

pym_entity_t *pym_entity_create(uint32_t pipeline_id)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	pym_entity_t *me = (pym_entity_t *)osal_malloc(sizeof(pym_entity_t)); /*PRQA S 2707, 5118*/

	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(pym_entity_t));
		me->pipeline_id = pipeline_id;
		vio_log("pipe:%u  pym entity_create done \n", pipeline_id);
	} else {
		/*! <explain> pym entity create failed*/
		vio_err("pipe:%u  pym entity create failed \n", pipeline_id);
		hb_utils_send_sfmu_msg(EventIdPymInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	return me;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief destroy pym entity
 *
 * @param[in] pym_entity_t *handle: pym entity handle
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

void pym_entity_destroy(pym_entity_t *pym_handle)
{
	uint32_t pipeline_id;

	if (pym_handle == NULL) {
		vio_log("pym_entity_destroy in but null\n");
		return;
	}
	pipeline_id = pym_handle->pipeline_id;
	buffer_mgr_destroy(pym_handle->fb_src_mgr);
	pym_handle->fb_src_mgr = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)pym_handle); /*PRQA S 5118*/

	vio_log("pipe:%u pym_entity_destroy.\n", pipeline_id);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init pym buffer manager
 *
 * @param[in] pym_entity_t *handle: pym entity handle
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
osal_static buffer_mgr_t *pym_buf_mgr_init(pym_entity_t *handle, VIO_DATA_TYPE_E type)
{
	int32_t ret = 0;
	buf_offset_t buf_offset = { 0 };
	uint32_t buf_num;
	buffer_mgr_t *buf_mgr;
	VIO_DATA_TYPE_E data_type;
	pym_cfg_t *p_cfg;
	int32_t format;

	if (handle == NULL) {
		/*! <explain> pym handle was not created*/
		vio_err("pym handle was not created \n");
		return NULL;
	}
	p_cfg = &handle->pym_cfg;

	switch (type) {
	case HB_VIO_PYM_FEEDBACK_SRC_DATA:
		data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
		buf_num = p_cfg->fb_buf_num;
		break;
	default:
		/*! <explain> invalid pym data type*/
		vio_err("invalid pym data type %d \n", (int32_t)type);
		ret = -1;
		break;
	}
	if (ret < 0) {
		/*! <explain> invalid pym data type*/
		vio_err("invalid pym data type%d \n", (int32_t)type);
		return NULL;
	}

	if (p_cfg->chn_ctrl.src_in_stride_y == 0u || p_cfg->chn_ctrl.src_in_height == 0u) {
		/*! <explain> pym buffer size is 0*/
		vio_err("pym buffer size error . w x h= (%u x %u).\n", p_cfg->chn_ctrl.src_in_stride_y,
			p_cfg->chn_ctrl.src_in_height);
		return NULL;
	}
	buf_offset.stride_size = p_cfg->chn_ctrl.src_in_stride_y;
	buf_offset.width = p_cfg->chn_ctrl.src_in_width;
	buf_offset.height = p_cfg->chn_ctrl.src_in_height;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(p_cfg->indata_type == PYM_SIGIB_10BIT_FORMAT)
		format = (int32_t)MEM_PIX_FMT_NV12_10_8_8;
	else if(p_cfg->indata_type == PYM_SIGIB_12BIT_FORMAT)
		format = (int32_t)MEM_PIX_FMT_NV12_12_8_8;
	else
		format = (int32_t)MEM_PIX_FMT_NV12;
#else
	format = (int32_t)MEM_PIX_FMT_NV12;
#endif
	vio_log("pym buf size stride=%u, wxh=(%u x %u), buf_num=%u \n", p_cfg->chn_ctrl.src_in_stride_y,
		p_cfg->chn_ctrl.src_in_width, p_cfg->chn_ctrl.src_in_height, buf_num);

	buf_mgr = buffer_mgr_create(handle->pipeline_id, data_type);
	if (buf_mgr != NULL) {
		ret = buffer_mgr_init(buf_mgr, buf_num);
		if (ret == 0) {
			if (p_cfg->in_buf_noncached == 1u) {
				buf_mgr->buffer_no_cached = (BOOL)1;
			}
			ret = buffer_mgr_ion_alloc(buf_mgr, (void *)&buf_offset, format);
			if (ret < 0) {
				/*! <explain> pym feedback src buffer_mgr_alloc failed*/
				vio_err("pym feedback src buffer_mgr_alloc failed . Do deinit\n");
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
		/*! <explain> pym buf mgr create failed*/
		vio_err("pipe:%u pym buf mgr %d create failed.\n", handle->pipeline_id, (int32_t)type);
		return NULL;
	}

	return buf_mgr;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init pym entity
 *
 * @param[in] pym_entity_t *handle: pym entity handle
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

int32_t pym_entity_init(pym_entity_t *handle)
{
	int32_t ret = 0;
	pym_cfg_t *p_cfg;
	uint32_t pipe_id;
	//j6_pym_cfg_t cfg;

	if (handle == NULL) {
		/*! <explain> pym handle is null*/
		vio_err("Try to init NULL pym.\n");
		hb_utils_send_sfmu_msg(EventIdPymInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_10, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PYM_NULL_POINTER;
	}
	pipe_id = handle->pipeline_id;
	p_cfg = &handle->pym_cfg;

	uint32_t hw_id = p_cfg->hw_id;
	handle->hw_id = hw_id;
	(void)pthread_mutex_init(&handle->mutex, NULL);

	if (p_cfg->pym_mode == PYM_M2M_MODE) {
		handle->fb_src_mgr = pym_buf_mgr_init(handle, HB_VIO_PYM_FEEDBACK_SRC_DATA);
		if (handle->fb_src_mgr == NULL) {
			vio_err("Pipe:%u Pym %d pym buf mgr init fail\n", pipe_id, hw_id);
			hbn_vnode_close(handle->pym_vnode_fd);
			return -HB_VIO_PYM_ALLOC_FEEDBACK_BUF_FAIL;
		}
		vio_log("Pipe:%u Pym %d handle->fb_src_mgr = %p\n", pipe_id, hw_id, handle->fb_src_mgr);
	} else {
		handle->fb_src_mgr = NULL;
	}

	vio_log("Pipe:%u Pym %d entity init done.\n", pipe_id, hw_id);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief deinit pym entity
 *
 * @param[in] pym_entity_t *handle: pym entity handle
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

int32_t pym_entity_deinit(pym_entity_t *handle)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	uint32_t hw_id;
	if (handle == NULL) {
		/*! <explain> pym handle was null*/
		vio_err("pym handle was null\n");
		hb_utils_send_sfmu_msg(EventIdPymInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_17, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_PYM_NULL_POINTER;
	}
	pipe_id = handle->pipeline_id;
	hw_id = handle->hw_id;
	vio_log("Pipe:%u  Pym %u entity deinit in.\n", pipe_id, hw_id);

	if (handle->fb_src_mgr != NULL) {
		ret = buffer_mgr_ion_free(handle->fb_src_mgr);
		if (ret < 0) {
			/*! <explain> pyn fb buf mgr free failed*/
			vio_err("Pipe:%u  pyn fb buf mgr free failed\n", pipe_id);
		}
		buffer_mgr_deinit(handle->fb_src_mgr);
		buffer_mgr_destroy(handle->fb_src_mgr);
		handle->fb_src_mgr = NULL;
	}
	(void)pthread_mutex_destroy(&handle->mutex);

	vio_log("Pipe:%u  Pym %u entity_deinit done.\n", pipe_id, hw_id);

#ifdef HB_VPM_MEASURE_TIME
	for (int32_t i = 0; i < (int32_t)HB_VIO_PIPELINE_MAX; i++) {
		g_measure_fps_start[i] = 0;
	}
#endif

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief calculate oym fps
 *
 * @param[in] int32_t startFlag: start process flag
 * @param[in] uint32_t pipe_id: pipe id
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

#ifdef HB_VPM_MEASURE_TIME
osal_static void hb_utils_calculate_fps(int32_t startFlag, uint32_t pipe_id)
{
	static float fps[HB_VIO_PIPELINE_MAX] = { 0.0f };
	static struct timeval lastTime[HB_VIO_PIPELINE_MAX];
	struct timeval curTime;
	static float frameCount[HB_VIO_PIPELINE_MAX] = { 0.0f };

	if (1 == startFlag) {
		(void)gettimeofday(&(lastTime[pipe_id]), NULL);
		fps[pipe_id] = 0.0f;
		frameCount[pipe_id] = 0.0f;
		vio_dbg("Pipe:%u Time cost fps measure start\n", pipe_id);
	} else {
		frameCount[pipe_id]++;
		//vio_dbg("Pipe:%u fps measure ing %0.1f\n", pipe_id, frameCount[pipe_id]);
	}

	(void)gettimeofday(&curTime, NULL);

	int64_t time_measure_gap = hb_utils_get_cost_time_ms(&(lastTime[pipe_id]), &curTime);
	float real_fps = 0.0f;
	float real_gap = (float)time_measure_gap / (float)1000.0;

	if (time_measure_gap >= 1000) {
		fps[pipe_id] = frameCount[pipe_id];
		frameCount[pipe_id] = 0.0f;
		lastTime[pipe_id] = curTime;
		real_fps = fps[pipe_id] / real_gap;
		vio_dbg("Pipe:%u  time_measure_gap(%ld)ms Real fps %0.1f = frame count %0.1f in %0.3fs.\n", pipe_id,
			time_measure_gap, real_fps, fps[pipe_id], real_gap);
	}
	//return fps[pipe_id];
}
#endif

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym feedback buffer
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[out] void *data: pym feedback buffer pointer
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

osal_static int32_t pym_entity_get_fb_buf(const pym_entity_t *handle, void *data)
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
				/*! <explain> pym queue buffer fail*/
				vio_warn("pipe:%u pym queue buf missing", pipe_id);
			}
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			(void)memcpy((void *)data, (const void *)&buf_node->vio_buf, sizeof(hb_vio_buffer_t));

		} else {
			(void)pthread_mutex_unlock(&buf_mgr->lock);
			ret = -HB_VIO_PYM_GET_BUF_FAIL;
			/*! <explain> can not get PYM avalible buffer*/
			vio_err("pipe:%u can not get PYM available buf", pipe_id);
		}

	} else {
		ret = -HB_VIO_PYM_BUF_MGR_NULL;
		/*! <explain> pym src buffer manager is null*/
		vio_err("pipe:%u src buffer manager = NULL\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_7, EVENT_ERROR_LEVEL_1, VPMC);
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process pym feedback
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[out] void *data: pym feedback buffer pointer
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

int32_t pym_process_wrapper(const pym_entity_t *handle, const hb_vio_buffer_t *src_buf)
{
	int32_t ret = 0;
	hbn_vnode_image_t src_img;

	if ((handle == NULL) || (src_buf == NULL)) {
		/*! <explain> param is null:pym handle is null or src buffer is null*/
		vio_err("param is null");
		hb_utils_send_sfmu_msg(EventIdPymProcessErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_BUF_NULL;
	}

	if (handle->pym_cfg.in_buf_noclean == 0u && handle->pym_cfg.in_buf_noncached == 0u) {
		ret = hb_utils_buf_cache_flush(src_buf);
		if (ret < 0) {
			/*! <explain> pym src buf_cache_flush failed*/
			vio_err("pipe:%u pym src buf_cache_flush failed\n", handle->pipeline_id);
			return ret;
		}
	}

	ret = hb_utils_vio_buffer_to_vnode_image(&src_img, src_buf);
	if (ret < 0) {
		/*! <explain> vio buffer to vnode_image failed*/
		vio_err("vio buffer to vnode_image failed");
		return ret;
	}
	ret = hbn_vnode_sendframe(handle->pym_vnode_fd, 0, &src_img);
	if (ret < 0) {
		/*! <explain> hbn vnode sendframe failed*/
		vio_err("hbn vnode sendframe failed");
		return -HB_VIO_PYM_SEND_FRAME_FAIL;
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief invalid  buffer
 *
 * @param[in] const hb_vio_buffer_t *buf:  buffer to be invalid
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
osal_static int32_t pym_buf_cache_invalid(const pym_buffer_v3_t *buf)
{
	int32_t ret;
	uint32_t planeCount;
	uint32_t size[HB_VIO_BUFFER_MAX_PLANES];
	uint32_t offset;

	if (buf == NULL) {
		/*! <explain>  buf is null*/
		vio_err(" buf is null.\n");
		return -HB_VIO_BUF_NULL;
	}
	planeCount = buf->pym_img_info.planeCount;
	if (planeCount >= HB_VIO_BUFFER_MAX_PLANES) {
		/*! <explain> invaild buf plane count */
		vio_err("invaild buf plane count %u\n", planeCount);
		return -HB_VIO_BUF_PLANE_COUNT_INVALID;
	}

	for (int32_t i = 0; i < (int32_t)HB_VIO_PYM_DS_LAYER; i++) {
		for (uint32_t j = 0; j < planeCount; j++) {
			if (buf->ds_out[i].fd[j] != 0) {
				offset = (uint32_t)1 << j;
				size[j] = ((uint32_t)buf->ds_out[i].stride_size * (uint32_t)buf->ds_out[i].height) / offset;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
				ret = buffer_mgr_ion_buffer_cache_invalid((uint64_t)buf->ds_out[i].addr[j], (uint64_t)size[j]);
				vio_dbg("buf plane %u vaddr %p size %u cache_invalid ret:%d\n", i,
					buf->ds_out[i].addr[j], size[j], ret);
				if (ret < 0) {
					/*! <explain> cache flush failed*/
					vio_err("buf plane %u vaddr %p size %u cache invalid fail ret:%d\n", i,
						buf->ds_out[i].addr[j], size[j], ret);
					return ret;
				}
			}
		}
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym buffer
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: pym buffer type
 * @param[out] void *data: pym buffer pointer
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
int32_t pym_entity_get_buf(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	uint32_t hw_id;
	int32_t ret_status;
	hbn_vnode_image_group_t out_img_group;
	pym_buffer_v3_t pym_buf;
	uint32_t timeout;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> invaild parameter:pym handle is null or data is null*/
		vio_err("invaild param.\n");
		hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_BUF_NULL;
	}
	pipe_id = handle->pipeline_id;
	hw_id = handle->hw_id;

	switch (data_type) {
	case HB_VIO_PYM_FEEDBACK_SRC_DATA:
		ret = pym_entity_get_fb_buf(handle, data);
		break;
	case HB_VIO_PYM_DATA_V3:

#ifdef HB_VPM_MEASURE_TIME
		if (g_measure_fps_start[pipe_id] == 0) {
			hb_utils_calculate_fps(1, pipe_id);
			g_measure_fps_start[pipe_id] = 1;
		}
#endif
		timeout = handle->pym_cfg.timeout;
		if (timeout == 0u) {
			timeout = HBN_GETFRAME_TIMEOUT;
		}
		vio_dbg("pipe:%u pym start get frame, vnodefd = 0x%lx, timeout=%u\n", pipe_id, handle->pym_vnode_fd, timeout);
		ret_status = hbn_vnode_getframe_group(handle->pym_vnode_fd, 0, timeout, &out_img_group);
		vio_dbg("pipe:%u pym end get frame, vnodefd = 0x%lx\n", pipe_id, handle->pym_vnode_fd);
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		(void)vnode_group_image_to_pym_buffer(&pym_buf, &out_img_group, pipe_id);
		(void)memcpy(data, (void *)(&pym_buf), sizeof(pym_buffer_v3_t));

		if (ret_status == (int32_t)HBN_STATUS_SUCESS) {
			if (handle->pym_cfg.out_buf_noinvalid == 0u && handle->pym_cfg.out_buf_noncached == 0u) {
				ret = pym_buf_cache_invalid(&pym_buf);
			}
			(void)pthread_mutex_lock(&handle->mutex);
			handle->usr_got_num++;
			(void)pthread_mutex_unlock(&handle->mutex);
			vio_dbg("pipe:%u pym get buffer done, number = %d\n", pipe_id, handle->usr_got_num);
		} else {
			if (handle->pipe_state == (uint32_t)PIPELINE_STATE_STOP ||
			    ret_status == (-HBN_STATUS_NODE_POLL_HUP)) {
				ret = HB_VIO_PYM_GET_BUF_FAIL; // this return val for pym poll fail when stop
				vio_warn("Pipe(%u)Pym %d stop %d\n", pipe_id, hw_id, handle->pipe_state);
			} else {
				ret = -HB_VIO_PYM_GET_BUF_FAIL;
				/*! <explain> get buffer failed*/
				vio_err("pipe:%u user already got %d buffers\n", pipe_id, handle->usr_got_num);
				vio_err("Pipe(%u)Pym %d get cap buf failed pipe_state:%d\n", pipe_id, hw_id,
					handle->pipe_state);
				hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_8,
						       EVENT_ERROR_LEVEL_1, VPMC);
			}
		}
#ifdef HB_VPM_MEASURE_TIME
		hb_utils_calculate_fps(0, pipe_id);
#endif
		break;
	default:
		/*! <explain> pym wrong data type*/
		vio_err("Pipe:%u Pym %d wrong data type:%d \n", pipe_id, hw_id, (int32_t)data_type);
		ret = -HB_VIO_PYM_INVALID_DATATYPE;
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get pyramid buffer with time and conditions
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: pym buffer type
 * @param[in] int32_t cond_time: Specified time range
 * @param[out] void *data: pym buffer pointer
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
int32_t pym_entity_get_buf_cond(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data, int32_t cond_time)
{
	int32_t ret = 0;
	int32_t ret_status;
	uint32_t pipe_id;
	hbn_vnode_image_group_t out_img_group;
	pym_buffer_v3_t pym_buf;
	uint32_t hw_id;
	uint32_t timeout;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> invaild parameter:pym handle is null or data is null*/
		vio_err("invaild param.\n");
		if (handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_BUF_NULL;
	}

	pipe_id = handle->pipeline_id;
	hw_id = handle->hw_id;

	switch (data_type) {
	case HB_VIO_PYM_DATA_V3:
		timeout = handle->pym_cfg.timeout;
		if (timeout == 0u) {
			timeout = HBN_GETFRAME_TIMEOUT;
		}
		vio_dbg("pipe:%u pym start get frame, vnodefd = 0x%lx\n", pipe_id, handle->pym_vnode_fd);
		memset(&out_img_group, 0, sizeof(hbn_vnode_image_group_t));
		ret_status = hbn_vnode_getframe_group_cond(handle->pym_vnode_fd, 0, timeout, cond_time,
							   &out_img_group);
		vio_dbg("pipe:%u pym end get frame, vnodefd = 0x%lx\n", pipe_id, handle->pym_vnode_fd);
		(void)vnode_group_image_to_pym_buffer(&pym_buf, &out_img_group, pipe_id);
		(void)memcpy(data, (void *)(&pym_buf), sizeof(pym_buffer_v3_t));

		if (ret_status == (int32_t)HBN_STATUS_SUCESS) {
			if (handle->pym_cfg.out_buf_noinvalid == 0u && handle->pym_cfg.out_buf_noncached == 0u) {
				ret = pym_buf_cache_invalid(&pym_buf);
			}
			(void)pthread_mutex_lock(&handle->mutex);
			handle->usr_got_num++;
			(void)pthread_mutex_unlock(&handle->mutex);
			vio_dbg("pipe:%u pym get buffer done, number = %d\n", pipe_id, handle->usr_got_num);
		} else {
			if (handle->pipe_state == (uint32_t)PIPELINE_STATE_STOP ||
			    ret_status == (-HB_VIO_PYM_PULL_HUP)) {
				ret = HB_VIO_PYM_GET_BUF_FAIL; // this return val for pym poll fail when stop
				vio_warn("Pipe(%u)Pym %d stop %d\n", pipe_id, hw_id, handle->pipe_state);
			} else {
				ret = ret_status;
				/*! <explain> get buffer failed*/
				vio_err("pipe:%u user already got %d buffers\n", pipe_id, handle->usr_got_num);
				vio_err("Pipe(%u)Pym %d get cap buf failed pipe_state:%d\n", pipe_id, hw_id,
					handle->pipe_state);
				hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_8,
						       EVENT_ERROR_LEVEL_1, VPMC);
			}
		}
		break;
	default:
		ret = -HB_VIO_PYM_INVALID_DATATYPE;
		/*! <explain> invaild data type*/
		vio_err("pipe:%u  invaild data type:%d \n", pipe_id, data_type);
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release pym buffer
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: pym buffer type
 * @param[in] void *data: pym buffer pointer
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

int32_t pym_entity_put_buf(pym_entity_t *handle, VIO_DATA_TYPE_E data_type, const void *data)
{
	int32_t ret;
	int32_t buf_index;
	buffer_mgr_t *buf_mgr;
	const hb_vio_buffer_t *vio_buf;
	uint32_t pipe_id;
	uint32_t hw_id;

	pym_buffer_v3_t *pym_img_info;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> invaild parameter:pym handle is null or data is null*/
		vio_err("handle was null.\n");
		hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_19, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_BUF_NULL;
	}

	pipe_id = handle->pipeline_id;
	hw_id = handle->hw_id;

	switch (data_type) {
	case HB_VIO_PYM_FEEDBACK_SRC_DATA:
		buf_mgr = handle->fb_src_mgr;
		if (buf_mgr != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			vio_buf = (const hb_vio_buffer_t *)data;
			buf_index = vio_buf->img_info.buf_index;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			ret = buffer_mgr_put_done_buf(buf_mgr, data);
		} else {
			/*! <explain> src buffer manager is null*/
			vio_err("Pipe:%u Pym %d src buffer manager NULL\n", pipe_id, hw_id);
			hb_utils_send_sfmu_msg(EventIdPymPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_21,
					       EVENT_ERROR_LEVEL_1, VPMC);
			return -HB_VIO_PYM_BUF_MGR_NULL;
		}
		vio_dbg("Pipe:%u Pym %d Put fb src buf %d sucess.\n", pipe_id, hw_id, buf_index);
		break;
	case HB_VIO_PYM_DATA_V3:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		pym_img_info = (pym_buffer_v3_t *)data;
		ret = pym_vnode_release_group_image(handle, pym_img_info);
		if (ret < 0) {
			vio_err("Pipe:%u Pym %d Put pym buf index %d fail.\n", pipe_id, hw_id,
				pym_img_info->pym_img_info.buf_index);
		} else {
			(void)pthread_mutex_lock(&handle->mutex);
			handle->usr_got_num--;
			(void)pthread_mutex_unlock(&handle->mutex);
		}

		break;
	default:
		/*! <explain> pym invaild data type*/
		vio_err("Pipe:%u Pym %d invaild type %d\n", pipe_id, hw_id, (int32_t)data_type);
		ret = -HB_VIO_PYM_INVALID_DATATYPE;
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief parse pym config from json file
 *
 * @param[in] const void *root: json root node
 * @param[out] pym_cfg_t *p_ctrl:pym config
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

int32_t pym_entity_parser_config(const void *root, pym_cfg_t *p_ctrl)
{
	int32_t ret;
	ret = pym_node_parser_config(root, p_ctrl);
	if (ret < 0) {
		return -HB_VIO_PYM_INVALID_CONFIG;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym src img format
 *
 * @param[in] uint8_t data_type: input buf type
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint16_t pym_get_src_format(uint8_t data_type)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (data_type == 0x1u)
		return (uint16_t)MEM_PIX_FMT_NV12_10_8_8;
	else if(data_type == 0x2u)
		return (uint16_t)MEM_PIX_FMT_NV12_12_8_8;
	else
		return (uint16_t)MEM_PIX_FMT_NV12;
#else
	return (uint16_t)MEM_PIX_FMT_NV12;
#endif
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym out img format
 *
 * @param[in] uint8_t data_type: out buf type
 * @param[in] uint32_t ds_num: index of pym layer
 * @param[in] uint16_t src_format: src img format
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint16_t pym_get_ds_format(uint8_t data_type, uint32_t ds_num, uint16_t src_format)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint32_t force_8bit = 0;
	force_8bit = (uint32_t)data_type & (uint32_t)(1ul << ds_num);
	if (force_8bit != 0u)
		return (uint16_t)MEM_PIX_FMT_NV12;
	else
		return src_format;
#else
	return (uint16_t)MEM_PIX_FMT_NV12;
#endif
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym image size
 *
 * @param[in] pym_entity_t *handle: pym entity handle
 * @param[out] chn_img_info_t *pym_img_info: pym image information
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
int32_t pym_get_img_size(const pym_entity_t *pym_handle, chn_img_info_t *pym_img_info)
{
	const chn_ctrl_t *p_chn_ctrl;
	uint16_t buf_count;

	if ((pym_handle == NULL) || (pym_img_info == NULL)) {
		/*! <explain> invaild parameter:pym handle is null or data is null*/
		vio_err("NULL param was set.\n");
		hb_utils_send_sfmu_msg(EventIdPymGetImageSizeErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (pym_handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_IMG_INFO_NULL;
	}
	p_chn_ctrl = &(pym_handle->pym_cfg.chn_ctrl);
	buf_count = (uint16_t)pym_handle->pym_cfg.output_buf_num;

	for (uint32_t i = 0; i < HB_VIO_PYM_DS_LAYER; i++) {
		pym_img_info[i].width = (uint16_t)p_chn_ctrl->ds_roi_info[i].out_width;
		pym_img_info[i].height = (uint16_t)p_chn_ctrl->ds_roi_info[i].out_height;
		pym_img_info[i].buf_count = buf_count;
		pym_img_info[i].format = pym_get_ds_format(pym_handle->pym_cfg.outdata_type, i,
									pym_get_src_format(pym_handle->pym_cfg.indata_type));
		vio_dbg("pym_img ds layer %d-width = %u\n", i, pym_img_info[i].width);
		vio_dbg("pym_img ds layer %d-height = %u\n", i, pym_img_info[i].height);
		vio_dbg("pym_img ds layer %d-buf_count =%u\n", i, pym_img_info[i].buf_count);
		vio_dbg("pym_img ds layer %d-format = %u\n", i, pym_img_info[i].format);
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief print hb memory buffer information
 *
 * @param[in] hb_mem_graphic_buf_t *buf: hb memory buffer
 * @param[in] uint32_t line: function line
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
static void print_com_buf(hb_mem_graphic_buf_t *buf, uint32_t line)
{
	vio_log("line:%d fd:%d sfd:%d flag:%ld size:%lu vaddr:%p paddr:%lx\n", line, buf->fd[0], buf->share_id[0],
		buf->flags, buf->size[0], buf->virt_addr[0], buf->phys_addr[0]);
	vio_log("line:%d width:%d height:%d stride:%d vstride:%d plane_cnt:%d \n", line, buf->width, buf->height,
		buf->stride, buf->vstride, buf->plane_cnt);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get pym buffer information
 *
 * @param[in] const pym_entity_t *pym_handle: pym entity handle
 * @param[out] vcs_pym_info_t *pym_buf_info:pym buffer information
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
int32_t pym_buf_info_attach(const pym_entity_t *pym_handle, vcs_pym_info_t *pym_buf_info)
{
	int32_t ret;
	int32_t i;
	uint32_t pipe_id;

	buffer_mgr_t *fb_buf_mgr;
	const pym_cfg_t *pym_cfg;
	buf_node_t *fb_buf_node;

	vnode_entity_t *vnode;
	uint32_t ochn_id = 0;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_group_t *vnode_group_tmp;
	uint32_t buf_index;

	if ((pym_handle == NULL) || (pym_buf_info == NULL)) {
		/*! <explain> invaild parameter:pym handle is null or pym_buf_info is null*/
		vio_err("pym invaild param.\n");
		hb_utils_send_sfmu_msg(EventIdPymBufInfoAttachErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (pym_handle == NULL)
			return -HB_VIO_PYM_NULL_POINTER;
		else
			return -HB_VIO_PYM_BUF_INFO_NULL;
	}

	pipe_id = pym_handle->pipeline_id;
	fb_buf_mgr = pym_handle->fb_src_mgr;
	pym_cfg = &(pym_handle->pym_cfg);
	pym_buf_info->pym_mode = (int32_t)pym_cfg->pym_mode;
	//pym_buf_info->pym_ds_en = (int32_t)pym_cfg->chn_ctrl.ds_roi_en;

	if (fb_buf_mgr != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		fb_buf_node = (buf_node_t *)fb_buf_mgr->buf_nodes;
		pym_buf_info->fb_buf_num = (int32_t)fb_buf_mgr->num_buffers;
		if ((pym_buf_info->fb_buf_num == 0) || (pym_buf_info->fb_buf_num > HB_VIO_PYM_FB_BUFF_MAX_NUM)) {
			/*! <explain> pym feedback buffer number is invaild*/
			vio_err("Pipe:%u  pym feedback buf num invaild, buffer number %d\n", pipe_id,
				pym_buf_info->fb_buf_num);
		} else {
			for (i = 0; i < pym_buf_info->fb_buf_num; i++) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
				ret = hb_mem_get_graph_buf_with_vaddr((uint64_t)fb_buf_node[i].vio_buf.img_addr.addr[0],
								      &pym_buf_info->fb_pym_paddr[i]);
				if (ret < 0) {
					/*! <explain> get graph buffer fail*/
					vio_err("get graph buf fail\n");
				}
				print_com_buf(&pym_buf_info->fb_pym_paddr[i], __LINE__);
			}
		}
	}

	vnode = magic_fd_trans_vnode(pym_handle->pym_vnode_fd);

	if (vnode != NULL && pym_cfg->output_buf_num > 0u) {
		vio_log("vnode != NULL\n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			pym_buf_info->buf_num = (int32_t)buf_mgr->num_buffers;
			for (i = 0; i < pym_buf_info->buf_num; i++) {
				buf_index = (uint32_t)i;
				//whole buffer
				vnode_group_tmp = &(buf_mgr->image_group[buf_index]);
				//each layer of whole buffer
				for (int j = 0; j < (int)HB_VIO_PYM_DS_LAYER; j++) {
					if ((uint32_t)1 << (uint32_t)j & vnode_group_tmp->buf_group.bit_map) {
						ret = hb_mem_get_graph_buf_with_vaddr(
							//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
							(uint64_t)vnode_group_tmp->buf_group.graph_group[j].virt_addr[0],
							&pym_buf_info->pym_ds_out[i][j]);
						if (ret < 0) {
							/*! <explain> get graph buffer fail*/
							vio_err("get graph buf fail\n");
						}
						print_com_buf(&pym_buf_info->pym_ds_out[i][j], __LINE__);
					}
				}
				//TODO
				pym_buf_info->planecount = (uint32_t)vnode_group_tmp->buf_group.graph_group[0].plane_cnt;
				pym_buf_info->pym_ds_en = (int32_t)vnode_group_tmp->buf_group.bit_map;
				vio_log("vnode_group bit map = %d,pym_buf_info planecount = %d\n",
					vnode_group_tmp->buf_group.bit_map, pym_buf_info->planecount);
			}
		} else {
			/*! <explain> get pym vnode buffer manager is null*/
			vio_err("buf_mgr == NULL\n");
			return -HB_VIO_PYM_GET_VNODE_MGR_NULL;
		}

	} else {
		/*! <explain> get pym vnode is null*/
		vio_err("vnode == NULL\n");
		return -HB_VIO_PYM_GET_VNODE_NULL;
	}

	vio_log("Pipe:%u  pym_buf_info_attach done,pym mode %d ds_en %d \n", pipe_id, pym_buf_info->pym_mode,
		pym_buf_info->pym_ds_en);

	return 0;
}
