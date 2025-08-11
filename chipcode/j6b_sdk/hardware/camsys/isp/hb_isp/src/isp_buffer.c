/**
 * @file: isp_buffer.c
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "isp_buffer.h"
#include "acamera.h"
#include "acamera_logger.h"
#include "hb_comm_isp.h"
#include "isp_drv.h"
#include "acamera_isp_ctx.h"
#include "isp_supply_driver.h"
#include "interlock.h"
#include "isp_frameid.h"
#include "vio_framemgr.h"

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief The callback function registered to vpf， called when src node qbuf
 *
 * @param[in] *vnode：vio_node struct pointer
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_frame_work(struct vio_node *vnode)
{
	struct vio_framemgr *framemgr;
	struct vio_subdev *vdev;
	struct vio_frame *vframe;
	struct vio_video_ctx *vctx;

	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	acamera_fsmgr_t *p_fsmgr;
	acamera_isp_ctx_ptr_t p_acamera_ctx;
	isp_ctx_t *p_isp_ctx;
	aframe_t *aframe;
	uint32_t i;
	int32_t ret;
	uint32_t slot_id;
	uint32_t hw_id;
	uint64_t flags = 0;
	module_mcfe_usecase_config_t *config;

	vdev = vnode->ich_subdev[0];
	vctx = vdev->vctx[0];

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	p_hw_ctx = vctx->device;
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[flow%d]ctx_id = %d, p_hw_ctx is null", vnode->flow_id, vctx->ctx_id);
		return;
	}
	hw_id = p_hw_ctx->hw_id;
	isp_get_slot_by_ctx(vctx, &slot_id);

	p_isp_ctx = &p_hw_ctx->isp_ctx[slot_id];
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return;
	}

	if (p_isp_ctx->slot_init == HB_FALSE || p_isp_ctx->slot_start == HB_FALSE) {
		LOG(LOG_WARNING, "[hw%d][slot%d] slot exit", hw_id, slot_id);
		return;
	}

	p_hw_ctx->frame_monitor.frame_work_counter[slot_id]++;
	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]Entry isp frame work, index=%lld, frameid = %d", hw_id, slot_id, p_isp_ctx->flow_id,
		p_hw_ctx->frame_monitor.frame_work_counter[slot_id], p_isp_ctx->frameid_sets.fe_end_frameid.frame_id);

	p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(p_hw_ctx->hw_id, slot_id);
	p_fsmgr = &p_acamera_ctx->fsmgr;
	config = &p_fsmgr->mcfe_fsm.usecase_cfg;

	if (config->started == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Mcfe is not inited", hw_id, slot_id, p_isp_ctx->flow_id);
		return;
	}

	framemgr = &vdev->framemgr;
	vio_e_barrier_irqs(framemgr, flags);
	vframe = peek_frame(framemgr, FS_REQUEST);
	vio_x_barrier_irqr(framemgr, flags);
	if (vframe == NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]peek ich frame failed, vctx_id = %d, flow_id = %d, ctx_id = %d", hw_id,
		    slot_id, p_isp_ctx->flow_id, vctx->id, vctx->flow_id, vctx->ctx_id);
		framemgr_print_queues(framemgr);
		return;
	}

	if (p_isp_ctx->is_remote) {
		LOG(LOG_DEBUG, "[hw%d][slot%d][S%d][raw]Peek success, p_addr = %#x, frame_id= %d, crc = %#x", hw_id, slot_id, p_isp_ctx->flow_id,
			vframe->vbuf.iommu_paddr[0][0], vframe->frameinfo.frameid.frame_id, vframe->frameinfo.crc_value[0]);

		ret = frame_stream_get_frame(p_hw_ctx->hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_FULL, &aframe);
		if (HB_SUCCESS != ret) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]Failed to get raw full frame,full count = %d, empty count = %d",
			    hw_id, slot_id, p_isp_ctx->flow_id,
			    default_streamer_get_count(p_hw_ctx->hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_FULL),
			    default_streamer_get_count(p_hw_ctx->hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_EMPTY));
			return;
		}

		for (i = 0; i < aframe->num_planes; i++) {
			aframe->planes[i].address = vframe->vbuf.iommu_paddr[0][i];
		}

		aframe->vframe = vframe;
		aframe->state = AFRAME_STATE_EMPTY;
		frame_stream_put_frame(aframe);

		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);

		p_isp_ctx->cimdma_crc_value = vframe->frameinfo.crc_value[0];
		isp_update_frameid_via_cimdma_buffer_done(vnode->flow_id, p_isp_ctx, vframe,
							  &p_acamera_ctx->frameid[0]);
		acamera_fsmgr_raise_event(p_fsmgr, event_id_isphw_frame_end_fe);
	} else {
		if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
			// (void)interlock_manual_trigger(p_hw_ctx, slot_id);
			acamera_fsmgr_raise_event(p_fsmgr, event_id_interlock_trigger);
		}
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_USED);
		vio_x_barrier_irqr(framemgr, flags);
	}
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief get filled output vframe
 *
 * @param[in] hw_id：the isp hardware id
 * @param[in] slot_id：the slot of the isp hardware
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static struct vio_frame* get_filled_output_vframe(uint32_t hw_id, uint32_t slot_id)
{
	int frame_index = -1;// index of butset array not bufset
	module_mcfe_bufset_t *bufset;
	aframe_t *aframe;
	struct vio_frame *vframe = HB_NULL;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr( hw_id, slot_id);
	module_mcfe_usecase_config_t *config = &acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg;
	bufset = config->bufset_out;
	frame_index = bufset_get_frame_index_with_status(hw_id, bufset, -1, MCFE_BUFSET_STATUS_FILLED);
	if(frame_index < 0) {
		return HB_NULL;
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]output filled frame index=%d", hw_id, slot_id, frame_index);
	}
	aframe = bufset->frames.frame[frame_index];
	vframe = aframe->vframe;
	return vframe;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief frame output sync vframe
 *
 * @param[in] hw_id：the isp hardware id
 * @param[in] p_isp_ctx：the pointer of isp ctx
 * @param[in] framemgr：the pointer of vio_framemgr
 * @param[in] vnode：vio_node struct pointer
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t isp_frame_done_output_sync_vframe(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx,
						 struct vio_framemgr *framemgr, struct vio_node *vnode) {
	struct vio_frame *vframe;
	aframe_t *aframe;
	uint64_t flags = 0;
	uint32_t i;

	//Transfer requset frame
	if (HB_SUCCESS != frame_stream_get_frame(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_FULL, &aframe)) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Failed to get out frame from the full frame stream.",
		    hw_id, slot_id, p_isp_ctx->flow_id);
		return HB_FAILURE;
	}

	vio_e_barrier_irqs(framemgr, flags);
	vframe = peek_frame(framemgr, FS_REQUEST);

	if (vframe == NULL) {
		framemgr_print_queues(framemgr);
		vframe = peek_frame(framemgr, FS_COMPLETE);
		if (vframe == NULL) {
			vio_x_barrier_irqr(framemgr, flags);
			frame_stream_put_frame(aframe);
			vio_drop_calculate(&vnode->och_subdev[0]->fdebug, SW_DROP, &p_isp_ctx->frameid_sets.be_start_frameid);
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d]Reuse ochn buffer in bufset, no buffer", hw_id, slot_id,
			    p_isp_ctx->flow_id);
			return HB_FAILURE;
		} else {
			trans_frame(framemgr, vframe, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);
			vio_drop_calculate(&vnode->och_subdev[0]->fdebug, SW_DROP, &p_isp_ctx->frameid_sets.be_start_frameid);
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d]Peek complete ochn frame, no request buffer", hw_id, slot_id,
			    p_isp_ctx->flow_id);
		}
	} else {
		trans_frame(framemgr, vframe, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);
		LOG(LOG_NOTICE, "[hw%d][slot%d][out][S%d]Addr = %#x, attch vframe with aframe", hw_id, slot_id,
			p_isp_ctx->flow_id, vframe->vbuf.iommu_paddr[0][0]);
	}

	for (i = 0; i < vframe->vbuf.vgroup_info.info[0].buf_attr.planecount; i++) {
		aframe->planes[i].address = vframe->vbuf.iommu_paddr[0][i];
	}

	if ((vframe->vbuf.vgroup_info.bit_map >> 1u) != 0u) {
		aframe->planes[i].address = vframe->vbuf.iommu_paddr[1][0];
	}

	aframe->state = AFRAME_STATE_EMPTY;
	aframe->vframe = vframe;
	frame_stream_put_frame(aframe);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Output buffer rotation after frame done
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] block
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void isp_frame_done_output(uint32_t hw_id, uint32_t slot_id, uint32_t block)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_video_ctx *vctx;
	struct vio_framemgr *framemgr;
	struct vio_frame *vframe;
	int32_t ret;
	uint32_t ctx_id = 0;
	uint32_t isp_pipe;
	isp_ctx_t *p_isp_ctx;
	uint64_t flags = 0;
	uint32_t isp_fw_freeze;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	void *metadata;

	acamera_isp_ctx_ptr = get_ctx_ptr(hw_id, slot_id);
	if ((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is = %pK null", hw_id, slot_id, acamera_isp_ctx_ptr);
		return;
	}
	isp_fw_freeze= get_context_param(acamera_isp_ctx_ptr, SYSTEM_FREEZE_FIRMWARE_PARAM);
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	p_isp_ctx = &p_hw_ctx->isp_ctx[slot_id];
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return;
	}

	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->och_subdev[0];
	vctx = vdev->vctx[0];
	framemgr = &vdev->framemgr;

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]ctx_id = %d", hw_id, slot_id, vnode->flow_id, ctx_id);
	if (p_isp_ctx->ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_DISABLE) {
		if(p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
			acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
		}
		if(block == 0u) {
			osal_clear_bit((uint32_t)VIO_NODE_SHOT, &vnode->state);
			vio_set_hw_free(vnode);
		}
		return;
	}

	vframe = get_filled_output_vframe(hw_id, slot_id);
	if (vframe == HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]Don't find filled frame in bufset", hw_id, slot_id);
		vctx->event = VIO_FRAME_NDONE;
		if(p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
			acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
		}
		if(block == 0u)
			vio_set_hw_free(vnode);
		return;
	}

	if (vframe->state != FS_PROCESS) {
		LOG(LOG_WARNING, "[hw%d][slot%d]vframe state is %d, not process", hw_id, slot_id, vframe->state);
		vctx->event = VIO_FRAME_NDONE;
		framemgr_print_queues(framemgr);
	}

	//Transfer requset frame
	ret = isp_frame_done_output_sync_vframe(hw_id, slot_id, p_isp_ctx, framemgr, vnode);
	if (ret != HB_SUCCESS) {
		if(p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
			acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
		}
		if(block == 0u) {
			osal_clear_bit((uint32_t)VIO_NODE_SHOT, &vnode->state);
			vio_set_hw_free(vnode);
		}
		return;
	}
	if(p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
		acamera_isp_ctx_fsm_isphw_frame_end(acamera_isp_ctx_ptr);
	}

	if ((HB_FALSE == acamera_isp_ctx_ptr->mcbe_fusa_occured) && (1u != vio_check_drop_info(p_isp_ctx->flow_id , p_isp_ctx->frameid_sets.be_start_frameid.frame_id))) {
		isp_set_frameid_to_output_frame(hw_id, slot_id, p_isp_ctx, vframe);
		metadata = vio_get_metadata(vnode->flow_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
		if (metadata != NULL && vframe->vbuf.metadata != NULL) {
			(void)memcpy(vframe->vbuf.metadata, metadata, METADATA_SIZE);
		} else {
			LOG(LOG_WARNING, "[hw%d][slot%d]metadata=%pK, vbuf.metadata=%pK", hw_id, slot_id, metadata, vframe->vbuf.metadata);
		}
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_COMPLETE);
		vctx->event = VIO_FRAME_DONE;
		vio_x_barrier_irqr(framemgr, flags);
		osal_wake_up_poll(&vctx->done_wq);

		if (vdev->next != NULL) {
			vio_push_buf_to_next(vdev);
		}
		LOG(LOG_NOTICE, "[hw%d][slot%d]isp output frame(%d) done", hw_id, slot_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
	} else {
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_REQUEST);
		vio_x_barrier_irqr(framemgr, flags);

		vio_drop_calculate(&vdev->fdebug, HW_DROP, &p_isp_ctx->frameid_sets.be_start_frameid);
		LOG_PR_INFO("[hw%d][slot%d][S%d]drop frame(%d) for isp fusa or get drop infos",
			hw_id, slot_id, p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id);
		if ((vnode->leader == 1u) && (vdev->leader == 1u))
			vio_group_start_trigger(vnode, vframe);
	}

	if(block == 0u) {
		osal_clear_bit((uint32_t)VIO_NODE_SHOT, &vnode->state);
		vio_set_hw_free(vnode);
	}
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Input buffer rotation after frame done
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void isp_frame_done_input(uint32_t hw_id, uint32_t slot_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_video_ctx *vctx;
	struct vio_framemgr *framemgr;
	struct vio_frame *vframe;
	int32_t ret;
	uint32_t ctx_id = 0;
	uint32_t isp_pipe;
	uint64_t flags = 0;

	isp_ctx_t *p_isp_ctx;
	acamera_fsmgr_t *p_fsmgr;
	acamera_isp_ctx_ptr_t p_acamera_ctx;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is null", hw_id, slot_id);
		return;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return;
	}
	LOG(LOG_DEBUG, "[hw%d][slot%d]ctx_id = %d", hw_id, slot_id, ctx_id);

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return;
	}
	p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	p_fsmgr = &p_acamera_ctx->fsmgr;

	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->ich_subdev[0];
	vctx = vdev->vctx[0];
	framemgr = &vdev->framemgr;
	//Transfer complete frame
	vio_e_barrier_irqs(framemgr, flags);
	vframe = peek_frame(framemgr, FS_PROCESS);
	vio_x_barrier_irqr(framemgr, flags);
	if (vframe != NULL) {
		p_hw_ctx->frame_monitor.input_counter[slot_id]++;
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_COMPLETE);
		vctx->event = VIO_FRAME_DONE;
		vio_x_barrier_irqr(framemgr, flags);

		osal_wake_up_poll(&vctx->done_wq);

		if (vdev->prev != NULL) {
			vio_return_buf_to_prev(vdev);
		}
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]Peek process ich frame success ", hw_id, slot_id, p_isp_ctx->flow_id);
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]Peek process ich frame failed ", hw_id, slot_id, p_isp_ctx->flow_id);
		framemgr_print_queues(framemgr);
	}
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief frame done
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] block
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void isp_frame_done(uint32_t hw_id, uint32_t slot_id, uint32_t block)
{
	isp_ctx_t *p_isp_ctx = HB_NULL;
	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return;
	}

	if (HB_TRUE == p_isp_ctx->is_remote) {
		isp_frame_done_input(hw_id, slot_id);
	}
	isp_frame_done_output(hw_id, slot_id, block);
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief isp set hw free
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] block
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
void isp_set_hw_free(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t ctx_id;
	uint32_t isp_pipe;
	int32_t ret;
	struct vio_node *vnode;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_WARNING, "[hw%d][slot%d]get ctx after slot close", hw_id, slot_id);
		return;
	}
	vnode = &p_hw_ctx->vnode[ctx_id];
	osal_clear_bit((uint32_t)VIO_NODE_SHOT, &vnode->state);
	vio_set_hw_free(vnode);
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Initializes the output buffer, takes vio_frame from vpf and puts it on the ARM queue
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] peek_count
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_output_sync_vframe(uint32_t hw_id, uint32_t slot_id, uint32_t peek_count)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	struct vio_framemgr *framemgr;
	struct vio_subdev *vdev;
	struct vio_frame *vframe;
	struct vio_video_ctx *vctx;
	struct vio_node *vnode;
	aframe_t *aframe;
	uint32_t i, j;
	int32_t ret = 0;
	uint32_t ctx_id = 0;
	uint32_t isp_pipe;
	uint64_t flags = 0;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return HB_FAILURE;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return HB_FAILURE;
	}
	LOG_PR_INFO("[hw%d][slot%d]ctx_id = %d", hw_id, slot_id, ctx_id);

	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->och_subdev[0];
	vctx = vdev->vctx[0];
	framemgr = &vdev->framemgr;
	for (i = 0; i < peek_count; i++) {
		vio_e_barrier_irqs(framemgr, flags);
		vframe = peek_frame(framemgr, FS_REQUEST);
		vio_x_barrier_irqr(framemgr, flags);
		if (vframe == NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]i = %d, peek request ochn frame failed", hw_id, slot_id, vnode->flow_id, i);
			framemgr_print_queues(framemgr);
			ret = HB_FAILURE;
			break;
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d][out]p_addr = %#x, peek index = %d", hw_id, slot_id,
		    vnode->flow_id, vframe->vbuf.iommu_paddr[0][0], i);
		if (HB_SUCCESS != frame_stream_get_frame(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_FULL, &aframe)) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d][S%d]Error, failed to get out full frame.Out full frame count = %d, Out empty frame count = %d",
			    hw_id, slot_id, vnode->flow_id,
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_FULL),
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_EMPTY));
			ret = HB_FAILURE;
			break;
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]vframe planes=%d, aframe planes=%d, aframe index=%d", hw_id, slot_id,
		    vnode->flow_id, vframe->vbuf.vgroup_info.info[0].buf_attr.planecount, aframe->num_planes, aframe->index);
		for (j = 0; j < vframe->vbuf.vgroup_info.info[0].buf_attr.planecount; j++) {
			aframe->planes[j].address = vframe->vbuf.iommu_paddr[0][j];
		}
		if ((vframe->vbuf.vgroup_info.bit_map >> 1u) != 0u) {
			aframe->planes[j].address = vframe->vbuf.iommu_paddr[1][0];
		}
		aframe->state = AFRAME_STATE_EMPTY;
		aframe->vframe = vframe;
		frame_stream_put_frame(aframe);
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);
	}
	return ret;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Initializes the input buffer, takes vio_frame from vpf and puts it on the ARM queue
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] peek_count
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_input_sync_vframe(uint32_t hw_id, uint32_t slot_id, uint32_t peek_count)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	struct vio_framemgr *framemgr;
	struct vio_subdev *vdev;
	struct vio_frame *vframe;
	struct vio_video_ctx *vctx;
	struct vio_node *vnode;
	aframe_t *aframe;
	uint32_t i, j;
	int32_t ret = 0;
	uint32_t ctx_id = 0;
	uint32_t isp_pipe;
	uint64_t flags = 0;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return HB_FAILURE;
	}
	LOG_PR_INFO("[hw%d][slot%d]ctx_id = %d", hw_id, slot_id, ctx_id);

	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->ich_subdev[0];
	vctx = vdev->vctx[0];
	framemgr = &vdev->framemgr;
	framemgr_print_queues(framemgr);
	for (i = 0; i < peek_count; i++) {
		vio_e_barrier_irqs(framemgr, flags);
		vframe = peek_frame(framemgr, FS_FREE);
		vio_x_barrier_irqr(framemgr, flags);
		if (vframe == NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d][S%d]i = %d, peek request ichn frame failed", hw_id, slot_id, vnode->flow_id, i);
			framemgr_print_queues(framemgr);
			ret = HB_FAILURE;
			break;
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d][in]p_addr = %#x, peek index = %d", hw_id, slot_id,
		    vnode->flow_id, vframe->vbuf.iommu_paddr[0][0], i);
		if (HB_SUCCESS != frame_stream_get_frame(hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_FULL, &aframe)) {
			LOG(LOG_ERR,
			    "[hw%d][slot%d][S%d]Error, failed to get out full frame.In full frame count = %d, In empty frame count = %d",
			    hw_id, slot_id, vnode->flow_id,
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_FULL),
			    default_streamer_get_count(hw_id, slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_EMPTY));
			ret = HB_FAILURE;
			break;
		}

		for (j = 0; j < aframe->num_planes; j++) {
			aframe->planes[j].address = vframe->vbuf.iommu_paddr[0][j];
		}
		aframe->state = AFRAME_STATE_EMPTY;
		aframe->vframe = vframe;
		frame_stream_put_frame(aframe);
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_USED);
		vio_x_barrier_irqr(framemgr, flags);
	}
	return ret;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief isp local sensor qbuf
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_local_sensor_qbuf(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t isp_pipe;
	uint32_t ctx_id = 0;
	int32_t ret;
	uint64_t flags = 0;
	struct frame_info frameinfo = { 0 };
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_frame *vframe;
	struct vio_framemgr *framemgr;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_ctx_t *p_isp_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	p_isp_ctx = &p_hw_ctx->isp_ctx[slot_id];
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return;
	}
	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->ich_subdev[0];

	framemgr = &vdev->framemgr;
	vio_e_barrier_irqs(framemgr, flags);
	vframe = peek_frame(framemgr, FS_USED);
	vio_x_barrier_irqr(framemgr, flags);

	if (vframe == HB_NULL) {
		framemgr_print_queues(framemgr);
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]local sensor no used frame to peek, receive fe_end after streamoff",
				hw_id, slot_id, p_isp_ctx->flow_id);
		return;
	}

	if (p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id == p_isp_ctx->frameid_sets.fe_end_frameid.frame_id) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d] last Q_frame_id=%d, this time frameid = %d is same, donot Q", hw_id, slot_id,
			p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.last_qbuf_frameid.frame_id, p_isp_ctx->frameid_sets.fe_end_frameid.frame_id);
		return;
	}

	memcpy(&frameinfo.frameid, &p_isp_ctx->frameid_sets.fe_end_frameid, sizeof(struct frame_id_desc));
	memcpy(&p_isp_ctx->frameid_sets.last_qbuf_frameid, &p_isp_ctx->frameid_sets.fe_end_frameid, sizeof(struct frame_id_desc));
	frameinfo.bufferindex = (int32_t)vframe->index;
	p_hw_ctx->frame_monitor.slot_mcfe_counter[slot_id]++;
	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]qbuf internel conuter=%lld, bufferindex=%d, frame_id=%d ", hw_id, slot_id,
	    p_isp_ctx->flow_id,p_hw_ctx->frame_monitor.slot_mcfe_counter[slot_id],  frameinfo.bufferindex, p_isp_ctx->frameid_sets.fe_end_frameid.frame_id);

	LOG_ISP_TRACE("[hw%d][slot%d][S%d]FEQ, bfidx = %d, fid= %d ", hw_id, slot_id,
	    p_isp_ctx->flow_id, frameinfo.bufferindex, p_isp_ctx->frameid_sets.fe_end_frameid.frame_id);
	ret = vio_subdev_qbuf(vdev, &frameinfo);
	if (ret < 0) {
		framemgr_print_queues(framemgr);
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]qbuf internel failed, ret=%d", hw_id, slot_id, p_isp_ctx->flow_id, ret);
	}
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief refresh bufset
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t refresh_bufset(uint32_t hw_id, uint32_t slot_id)
{
	uint8_t buffer_status;
	uint32_t i,j;
	uint32_t bufset_num;
	int32_t ret;
	uint32_t isp_pipe;
	uint32_t ctx_id;
	uint64_t flags = 0;
	struct vio_frame *vframe = HB_NULL;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_video_ctx *vctx;
	struct vio_framemgr *framemgr;
	aframe_t *aframe;
	module_mcfe_bufset_t *bufset_out;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr( hw_id, slot_id);
	module_mcfe_usecase_config_t *config = &acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg;
	module_mcfe_bufset_frames_t frames = { 0 };
	bufset_out = config->bufset_out;

	if (bufset_out == HB_NULL) {
		return HB_SUCCESS;
	}

	isp_pipe = hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return HB_FAILURE;
	}

	if (ctx_id >= p_hw_ctx->vps_device[0].max_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]ctx_id = %d is invaild, must be less than max_ctx(%d)",
		    hw_id, slot_id, ctx_id, p_hw_ctx->vps_device[0].max_ctx);
		return HB_FAILURE;
	}

	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->och_subdev[0];
	vctx = vdev->vctx[0];
	framemgr = &vdev->framemgr;

	if (module_mcfe_bufset_get_frames(config->bufset_out, &frames) != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to get frame description structure from out buffer set.",
				config->hw_id, config->slot_id);
		return HB_FAILURE;
	}

	bufset_num = frames.num_frames;
	if (bufset_num != 1u && bufset_num != 2u) {
		LOG(LOG_ERR, "[hw%d][slot%d]bufset num %d illegal", hw_id, slot_id, bufset_num);
		return HB_FAILURE;
	}

	for (i = 0; i < bufset_num; i++) {
		aframe = bufset_out->frames.frame[i];
		vframe = aframe->vframe;
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, vframe, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);
		for (j = 0; j < bufset_out->buffs.num_planes; j++) {
			buffer_status = mcfe_hwif_buff_status_get(hw_id,
					bufset_out->buffs.buff[i][j]->type, bufset_out->buffs.buff[i][j]->index);
			if (buffer_status == 1u) {
				mcfe_hwif_buff_status_set(hw_id,
						bufset_out->buffs.buff[i][j]->type, bufset_out->buffs.buff[i][j]->index, 0);
			}
		}
	}
	return HB_SUCCESS;
}
