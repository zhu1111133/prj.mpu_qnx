/**
 * @file: vio_video_api.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_node_api.h"
#include "hobot_vpf_manager.h"

static void update_frame(struct vio_subdev *vdev, struct vio_frame *frame);
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Remap checking function;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval "= 0": No
 * @retval "= 1": Yes
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vio_frame_remap_check(struct vio_frame *frame)
{
	u32 i, j;
	u32 remap = 0;
	struct vio_buffer *vbuf;
	struct frame_info *frameinfo;

	vbuf = &frame->vbuf;
	frameinfo = &frame->frameinfo;
	for (i = 0u; i < HBN_LAYER_MAXIMUM; i++) {
		if ((((u32)1u << i) & frameinfo->bit_map) == 0u)
			continue;

		for (j = 0u; j < VIO_BUFFER_MAX_PLANES; j++) {
			if (vbuf->vgroup_info.info[i].share_id[j] != frameinfo->ion_id[i][j]) {
				remap = 1u;
				break;
			}
		}

		if (remap == 1u)
			break;
	}

	return remap;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Update vbuf information;
 * @param[in] *frame: point to struct vio_frame instance;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vio_frame_update_vbuf(struct vio_frame *frame, struct vio_subdev *vdev)
{
	u32 i;
	u32 remap = 0u;
	s32 ret = 0;
	struct vio_buffer *vbuf;

	remap = vio_frame_remap_check(frame);
	if (remap == 1u) {
		vio_frame_iommu_unmap(vdev->iommu_dev, frame);

		vbuf = &frame->vbuf;
		for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
			if ((frame->frameinfo.bit_map & ((u32)1u << i)) == 0u)
				continue;
			(void)memcpy(vbuf->vgroup_info.info[i].planeSize, vdev->dynamic_plane_size[i],
				sizeof(u32) * VIO_BUFFER_MAX_PLANES);
		}

		ret = vio_frame_iommu_map(vdev->iommu_dev, frame);
		if (ret < 0) {
			vio_err("[%s][S%d][F%d] %s: vio_frame_iommu_map failed\n", vdev->name,
					vdev->vnode->flow_id,
					frame->index, __func__);
		}

		vio_dbg("[%s][F%d] frame remap done, ret = %d\n", vdev->name, frame->index, ret);
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Post process after queuing frame buffer into request queue;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frameinfo: point to struct frame_info instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vio_subdev_qbuf_cont(struct vio_subdev *vdev, const struct frame_info *frameinfo, struct vio_frame *frame)
{
	s32 ret = 0;
	struct vio_framemgr *framemgr;
	struct vio_node *vnode;

	framemgr = vdev->cur_fmgr;
	vnode = vdev->vnode;
	(void)memcpy(&frame->frameinfo, frameinfo, sizeof(struct frame_info));

	if (frame->internal_buf == 0u && frame->buf_shared == 0u) {
		ret = vio_frame_update_vbuf(frame, vdev);
		if (ret < 0) {
			return ret;
		}
	}
	vio_frame_sync_for_device(frame);

	if (vdev->vdev_work != NULL)
		vdev->vdev_work(vdev, frame);

	if ((vnode->leader == 1u) && (vdev->leader == 1u))
		vio_group_start_trigger(vnode, frame);

	vio_dbg("[%s][S%d][F%d] %s: frame_id %d internal_buf %d\n",
		vdev->name, vnode->flow_id, frameinfo->bufferindex, __func__,
		frameinfo->frameid.frame_id, frame->internal_buf);


	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Queue frame buffer into request queue;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frameinfo: point to struct frame_info instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_subdev_qbuf(struct vio_subdev *vdev, const struct frame_info *frameinfo)
{
	s32 ret = 0;
	u8 condition = 0;
	u32 index;
	u64 flags = 0;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev == NULL || frameinfo == NULL) {
		vio_err("%s: vdev is 0x%pK and frameinfo is 0x%pK\n", __func__, vdev, frameinfo);
		return -EINVAL;
	}

	index = (u32)frameinfo->bufferindex;
	framemgr = vdev->cur_fmgr;
	vnode = vdev->vnode;

	if (index >= framemgr->num_frames) {
		vio_err("[%s][S%d] %s: wrong frame index(%d)\n",
			vdev->name, vnode->flow_id, __func__, index);
		return -EINVAL;
	}

	frame = &framemgr->frames[index];
	vio_e_barrier_irqs(framemgr, flags);/*PRQA S 2996*/
	if (frame->dispatch_cnt > 0u)
		frame->dispatch_cnt--;

	if (frame->dispatch_cnt == 0u) {
		if ((frame->state == FS_FREE) || (frame->state == FS_USED)) {
			condition = 1;
			trans_frame(framemgr, frame, FS_REQUEST);
		} else {
			vio_warn("[%s][S%d][F%d] %s: frame state mismatch(%d)\n", vdev->name, vnode->flow_id,
				index, __func__, frame->state);
			framemgr_print_queues(framemgr);
			ret = -EINVAL;
		}
	}
	vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/

	if (condition == 1u)
		ret = vio_subdev_qbuf_cont(vdev, frameinfo, frame);

	return ret;
}
EXPORT_SYMBOL(vio_subdev_qbuf);

static void vio_clear_vctx_event(struct vio_subdev *vdev, u32 ctx_index)
{
	struct vio_video_ctx *vctx = NULL;

	if (ctx_index < VIO_MAX_SUB_PROCESS) {
		vctx = vdev->vctx[ctx_index];
		if (vctx != NULL) {
			vctx->event = VIO_FRAME_NONE;
			vio_dbg("[%s][C%d] %s: clear event done", vdev->name, ctx_index, __func__);
		}
	}
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Dequeue frame buffer from complete queue;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *frameinfo: store frame information;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_subdev_dqbuf(struct vio_subdev *vdev, struct frame_info *frameinfo)
{
	s32 ret = 0;
	s32 index;
	u64 flags = 0;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev == NULL || frameinfo == NULL) {
		vio_err("%s: vdev is 0x%pK and frameinfo is 0x%pK\n", __func__, vdev, frameinfo);
		return -EINVAL;
	}

	framemgr = vdev->cur_fmgr;
	vnode = vdev->vnode;
	vio_e_barrier_irqs(framemgr, flags);/*PRQA S 2996*/
	vio_clear_vctx_event(vdev, frameinfo->bit_map);
	frame = peek_frame(framemgr, FS_COMPLETE);
	if (frame != NULL) {  /*first process to fetch buffer*/
		trans_frame(framemgr, frame, FS_USED);
		frame->dispatch_cnt++;
		(void)memcpy(&vdev->curinfo, &frame->frameinfo, sizeof(struct frame_info));
		vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
		(void)memcpy(frameinfo, &frame->frameinfo, sizeof(struct frame_info));
		vio_frame_sync_for_cpu(frame);
	} else {  /*second or more process to fetch buffer*/
		index = vdev->curinfo.bufferindex;
		frame = &framemgr->frames[index];
		if (frame->state == FS_USED || frame->state == FS_REQUEST) {
			(void)memcpy(frameinfo, &frame->frameinfo, sizeof(struct frame_info));
			frame->dispatch_cnt++;
			if (frame->state == FS_REQUEST)
				trans_frame(framemgr, frame, FS_USED);
		} else {
			framemgr_print_queues(framemgr);
			vio_err("[%s][S%d] %s: Complete queue has no member\n", vdev->name,
				vnode->flow_id, __func__);
			ret = -EINVAL;
		}
		vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
	}

	vio_dbg("[%s][S%d][F%d] %s: frame_id %d internal_buf %d\n",
		vdev->name, vnode->flow_id,/*PRQA S 0685,1294*/
		frameinfo->bufferindex, __func__,
		frameinfo->frameid.frame_id, frame->internal_buf);

	return ret;
}
EXPORT_SYMBOL(vio_subdev_dqbuf);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Push frame buffer from current ip driver to next ip driver;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_push_buf_to_next(struct vio_subdev *vdev)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct vio_subdev *next_vdev;
	struct frame_info frameinfo;

	if (vdev == NULL) {
		vio_err("%s: vdev is NULL\n", __func__);
		return -EINVAL;
	}

	next_vdev = vdev->next;
	if (next_vdev != NULL) {
		vnode = next_vdev->vnode;
		if (osal_test_bit((u32)VIO_NODE_START, &vnode->state)) {
			frameinfo.bit_map = INVALID_CTX_INDEX;
			ret = vio_subdev_dqbuf(vdev, &frameinfo);
			ret = vio_subdev_qbuf(next_vdev, &frameinfo);
		}
	}

	return ret;
}
EXPORT_SYMBOL(vio_push_buf_to_next);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Return frame buffer from current ip driver to previous ip driver;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_return_buf_to_prev(struct vio_subdev *vdev)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct vio_subdev *pre_vdev;
	struct frame_info frameinfo;

	if (vdev == NULL) {
		vio_err("%s: vdev is NULL\n", __func__);
		return -EINVAL;
	}

	pre_vdev = vdev->prev;
	if (pre_vdev != NULL) {
		vnode = pre_vdev->vnode;
		if (osal_test_bit((u32)VIO_NODE_START, &vnode->state)) {
			frameinfo.bit_map = INVALID_CTX_INDEX;
			ret = vio_subdev_dqbuf(vdev, &frameinfo);
			ret = vio_subdev_qbuf(pre_vdev, &frameinfo);
		}
	}

	return ret;
}
EXPORT_SYMBOL(vio_return_buf_to_prev);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whethe frame delay beyond the target or not;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frameid: point to struct frame_id_desc instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vio_check_delay_time(struct vio_subdev *vdev, struct frame_id_desc *frameid)
{
	u64 cur_timestamps;
	u64 diff_mtime;
	struct vio_node *vnode;

	if (vdev->threshold_time != 0u) {
		vnode = vdev->vnode;
		cur_timestamps = osal_time_get_ns();
		diff_mtime = (cur_timestamps - frameid->timestamps) / 1000000ULL;
		if (diff_mtime > (u64)vdev->threshold_time)
			vio_err("[%s][S%d]: %s delay time %lldms beyond threshold time %dms\n", vdev->name,
				vnode->flow_id, __func__, diff_mtime, vdev->threshold_time);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whether do pingpong ring logic or not;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": No
 * @retval "= 1": Yes
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vio_check_pingpong_ring(struct vio_subdev *vdev)
{
	u32 pingpong_ring = 0;
	u64 flags = 0;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame, *done_frame;
	struct vio_node *vnode;

	if (vdev->pingpong_ring == 1u) {
		vnode = vdev->vnode;
		framemgr = vdev->cur_fmgr;
		vio_e_barrier_irqs(framemgr, flags);
		if ((framemgr->queued_count[FS_REQUEST] + framemgr->queued_count[FS_PROCESS]) <= PINGPONG_RES_NUM) {
			done_frame = peek_frame(framemgr, FS_PROCESS);
			trans_frame(framemgr, done_frame, FS_COMPLETE);
			frame = peek_frame(framemgr, FS_COMPLETE);
			trans_frame(framemgr, frame, FS_REQUEST);// trasnfer the oldest frame to request queue;
			pingpong_ring = 1u;
		}
		vio_x_barrier_irqr(framemgr, flags);

		if (pingpong_ring == 1u) {
			//coverity[NULL_RETURNS:SUPPRESS]
			//coverity[cert_exp34_c_violation:SUPPRESS]
			update_frame(vdev, done_frame);
			vio_drop_calculate(&vdev->fdebug, SW_DROP, &vnode->frameid);
			osal_clear_bit((u32)VIO_NODE_SHOT, &vnode->state);
			if ((vnode->leader == 1u) && (vdev->leader == 1u))
				vio_group_start_trigger(vnode, frame);

			vio_dbg("[%s][S%d] %s: frame_id %d done", vdev->name, vnode->flow_id,
				__func__, vnode->frameid.frame_id);
		}
	}

	return pingpong_ring;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Wake up all process to get event;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] event: work event;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void wake_up_all_process(struct vio_subdev *vdev)
{
	u64 flags = 0;
	u32 i;
	struct vio_video_ctx *vctx = NULL;

	vio_e_barrier_irqs(vdev, flags);
	for (i = 0u; i < VIO_MAX_SUB_PROCESS; i++) {
		if (osal_test_bit(i, &vdev->val_ctx_mask)) {
			vctx = vdev->vctx[i];
			osal_wake_up_poll(&vctx->done_wq);
		}
	}
	vio_x_barrier_irqr(vdev, flags);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Wake up event of all context;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] event: work event;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void update_all_event(struct vio_subdev *vdev, enum FrameEventType event)
{
	u64 flags = 0;
	u32 i;
	struct vio_video_ctx *vctx = NULL;

	vio_e_barrier_irqs(vdev, flags);
	for (i = 0u; i < VIO_MAX_SUB_PROCESS; i++) {
		if (osal_test_bit(i, &vdev->val_ctx_mask)) {
			vctx = vdev->vctx[i];
			vctx->event = event;
		}
	}
	vio_x_barrier_irqr(vdev, flags);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Update frame information and do several information statistics;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
  * @param[in] pingpong: pingpong buffers update frame info;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void update_frame(struct vio_subdev *vdev, struct vio_frame *frame)
{
	u32 frame_id;
	void *metadata;
	struct vio_node *vnode;

	vnode = vdev->vnode;
	frame_id = vnode->frameid.frame_id;
	if (vdev->id == VNODE_ID_CAP && frame_id != 0u) {
		if (vnode->last_frame_id >= frame_id)
			vio_warn("[%s][S%d] %s: cur frame_id = %d, last frame_id = %d",
				vdev->name, vnode->flow_id, __func__,
				frame_id, vnode->last_frame_id);
		vnode->last_frame_id = frame_id;
	}

	(void)memcpy(&frame->frameinfo.frameid, &vnode->frameid, sizeof(struct frame_id_desc));
	(void)memcpy(&frame->frameinfo.crc_value[0], &vdev->crc_value[0],
			sizeof(u32) * VIO_BUFFER_MAX_PLANES);

	vio_set_stat_info(vnode->flow_id, vnode->id, STAT_FE, frame_id);
	vio_check_delay_time(vdev, &vnode->frameid);

	metadata = vio_get_metadata(vnode->flow_id, frame_id);
	if (metadata != NULL && frame->vbuf.metadata != NULL)
		(void)memcpy(frame->vbuf.metadata, metadata, METADATA_SIZE);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whether drop frame or not;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": No
 * @retval "= 1": Yes
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vio_check_frame_drop(struct vio_subdev *vdev)
{
	u32 drop_flag = 0;
	struct vio_node *vnode;

	vnode = vdev->vnode;
	drop_flag = vio_check_drop_info(vnode->flow_id, vnode->frameid.frame_id);
	if (drop_flag == 1u)
		vio_frame_ndone(vdev);

	return drop_flag;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Common frame done function for fe interrupt;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_frame_done(struct vio_subdev *vdev)
{
	u64 flags = 0;
	u32 drop_flag = 0;
	u32 pingpong_ring;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev == NULL) {
		vio_err("%s: vdev is NULL\n", __func__);
		return;
	}

	vnode = vdev->vnode;
	framemgr = vdev->cur_fmgr;
	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_PROCESS);
	vio_x_barrier_irqr(framemgr, flags);
	if (frame != NULL) {
		if (vdev->id >= VNODE_ID_CAP) { /*it is output node*/
			drop_flag = vio_check_frame_drop(vdev);
			if (drop_flag == 1u)
				return;

			pingpong_ring = vio_check_pingpong_ring(vdev);
			if (pingpong_ring == 1u)
				return;
			update_frame(vdev, frame);
			vio_fps_calculate(&vdev->fdebug, &vnode->frameid);
		}

		vio_e_barrier_irqs(framemgr, flags);
		frame->frameinfo.frame_done = (frame->frameinfo.frame_done & ~FRAME_DONE_MASK) | FRAME_DONE;
		trans_frame(framemgr, frame, FS_COMPLETE);
		update_all_event(vdev, VIO_FRAME_DONE);
		vio_x_barrier_irqr(framemgr, flags);

		wake_up_all_process(vdev);
		if (vdev->next != NULL)
			vio_push_buf_to_next(vdev);

		if (vdev->prev != NULL)
			vio_return_buf_to_prev(vdev);

	} else {
		vio_err("[%s][S%d] %s: PROCESS queue has no member;\n",
			vdev->name, vnode->flow_id, __func__);
		framemgr_print_queues(framemgr);
	}

	osal_clear_bit((u32)VIO_NODE_SHOT, &vnode->state);

	vio_dbg("[%s][S%d] %s: frame_id %d", vdev->name, vnode->flow_id,
		__func__, vnode->frameid.frame_id);
}
EXPORT_SYMBOL(vio_frame_done);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Common frame drop function;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_frame_ndone(struct vio_subdev *vdev)
{
	u64 flags = 0;
	u32 flow_id;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev == NULL) {
		vio_err("%s: vdev is NULL\n", __func__);
		return;
	}

	vnode = vdev->vnode;
	flow_id = vnode->flow_id;
	framemgr = vdev->cur_fmgr;
	vio_e_barrier_irqs(framemgr, flags);/*PRQA S 2996*/
	frame = peek_frame(framemgr, FS_PROCESS);
	if (frame != NULL) {
		if (frame->internal_buf == 1u)
			trans_frame(framemgr, frame, FS_REQUEST);
		else
			trans_frame(framemgr, frame, FS_FREE);
		vio_x_barrier_irqr(framemgr, flags);

		osal_clear_bit((u32)VIO_NODE_SHOT, &vnode->state);
		vio_drop_calculate(&vdev->fdebug, HW_DROP, &vnode->frameid);

		if ((vnode->leader == 1u) && (vdev->leader == 1u) && (frame->internal_buf == 1u))
			vio_group_start_trigger(vnode, frame);
	} else {
		vio_x_barrier_irqr(framemgr, flags);

		vio_err("[%s][S%d] %s: PROCESS queue has no member;\n",
			vdev->name, flow_id, __func__);
		framemgr_print_queues(framemgr);
	}

	vio_warn("[%s][S%d] %s: frame_id %d done", vdev->name, flow_id,
		__func__, vnode->frameid.frame_id);
}
EXPORT_SYMBOL(vio_frame_ndone);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Common frame predone function of water level interrupt;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] pre: water level interrupt number;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_frame_predone(struct vio_subdev *vdev, u32 pre)
{
	u64 flags = 0;
	u32 count;
	enum FrameEventType event = 0;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev == NULL) {
		vio_err("%s: vdev is NULL\n", __func__);
		return;
	}

	vnode = vdev->vnode;
	framemgr = vdev->cur_fmgr;
	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_PROCESS);
	if (frame != NULL) {
		(void)memcpy(&frame->frameinfo.frameid, &vnode->frameid, sizeof(struct frame_id_desc));
		frame->frameinfo.frame_done = pre;
		(void)memcpy(&vdev->curinfo, &frame->frameinfo, sizeof(frame->frameinfo));
		event = VIO_FRAME_PREINT;
		count = framemgr->queued_count[FS_REQUEST] + framemgr->queued_count[FS_PROCESS];
		if (vdev->pingpong_ring == 1u && count <= PINGPONG_RES_NUM)
			event = VIO_FRAME_NONE;

		update_all_event(vdev, event);
		vio_x_barrier_irqr(framemgr, flags);

		wake_up_all_process(vdev);
	} else {
		vio_x_barrier_irqr(framemgr, flags);
		vio_warn("[%s][S%d] %s PROCESS queue has no member;\n", vdev->name, vnode->flow_id, __func__);
		framemgr_print_queues(framemgr);
	}

	vio_dbg("[%s][S%d] %s: frame_id %d done, event = %d", vdev->name, vnode->flow_id,
		__func__, vnode->frameid.frame_id, event);
}
EXPORT_SYMBOL(vio_frame_predone);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Convert vio hardware format to hbmem foramt;
 * @param[in] hw_format: hardware format;
 * @retval hbmem foramt value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_hw_format_cov_hbmem_format(u32 hw_format)
{
	s32 hbmem_format;

	switch (hw_format) {
		case HW_FORMAT_YUV422_8BIT:
		case HW_FORMAT_YUV422_10BIT:
			hbmem_format = (s32)MEM_PIX_FMT_NV12;
			break;
		case HW_FORMAT_RAW8:
			hbmem_format = (s32)MEM_PIX_FMT_RAW8;
			break;
		case HW_FORMAT_RAW10:
			hbmem_format = (s32)MEM_PIX_FMT_RAW10;
			break;
		case HW_FORMAT_RAW12:
			hbmem_format = (s32)MEM_PIX_FMT_RAW12;
			break;
		case HW_FORMAT_RAW14:
			hbmem_format = (s32)MEM_PIX_FMT_RAW14;
			break;
		case HW_FORMAT_RAW16:
			hbmem_format = (s32)MEM_PIX_FMT_RAW16;
			break;
		case HW_FORMAT_RAW20:
			hbmem_format = (s32)MEM_PIX_FMT_RAW20;
			break;
		case HW_FORMAT_RAW24:
			hbmem_format = (s32)MEM_PIX_FMT_RAW24;
			break;
		default:
			hbmem_format = (s32)MEM_PIX_FMT_TOTAL;
		break;
	}

	return hbmem_format;
}
EXPORT_SYMBOL(vio_hw_format_cov_hbmem_format);
