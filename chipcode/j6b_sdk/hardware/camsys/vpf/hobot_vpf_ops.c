/**
 * @file: hobot_vpf_ops.c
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
#include "vio_config.h"
#include "hobot_vpf_ops.h"
#include "hobot_vpf_manager.h"
#include "vio_node_api_os.h"

#define PIPELINE_MAGIC_NUM 0x5050u
#define PIPELINE_RESERVED_MAGIC_NUM 0x5a5au
#define PIPELINE_MAGIC_MASK 0xffffu
#define ERR_INFO_SIZE 1024u

extern int g_metadate_en;
/**
 * Purpose: ko version
 * Value: NA
 * Range: hobot_vpf_ops.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct vio_version_info g_vpf_version = {
	.major = 1,
	.minor = 2
};


static s32 vpf_alloc_default_frames(struct vio_video_ctx *vctx);
static s32 vpf_video_stop(struct vio_video_ctx *vctx);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free and ummap buffer which alloced by driver;
 * @param[in] *framemgr: point to struct vio_framemgr instance;
 * @param[in] *iommu_dev: point to struct device instance which used for immou ummap;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_free_buffer(struct vio_framemgr *framemgr, void *iommu_dev)
{
	u32 i;
	struct vio_frame *frame;

	for (i = 0; i < framemgr->num_frames; i++) {
		frame = &framemgr->frames[i];
		if (iommu_dev != NULL && frame->vbuf.ion_iommu_map != 0u)
			vio_frame_iommu_unmap(iommu_dev, frame);

		if (frame->vbuf.ion_alloced != 0u)
			vio_ion_free(&frame->vbuf);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Wait context finish current shot work;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_wait_vnode_shot(const struct vio_node *vnode)
{
	u32 cnt = 20;

	while (cnt > 0u) {
		if (!osal_test_bit((u32)VIO_NODE_SHOT, &vnode->state))
			break;

		osal_msleep(5);
		cnt--;
	}

	vio_info("[%s][S%d] %s: cnt %d\n", vnode->name, vnode->flow_id, __func__, cnt);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Process vdev unexcept exit;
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
static void vdev_sudden_close(struct vio_subdev *vdev)
{
	u32 i;
	u64 flags = 0;
	struct vio_video_ctx *vctx;

	if (osal_test_bit((u32)VIO_SUBDEV_STREAM_ON, &vdev->state)) {
		vio_e_barrier_irqs(vdev, flags);
		for (i = 0; i < VIO_MAX_SUB_PROCESS; i++) {
			if (osal_test_bit(i, &vdev->val_ctx_mask)) {
				vctx = vdev->vctx[i];
				if ((vctx->state & BIT((s32)VIO_VIDEO_CLOSE)) == 0u) {
					vctx->state = BIT((s32)VIO_VIDEO_START);
					break;
				}
			}
		}
		vio_x_barrier_irqr(vdev, flags);

		if (i == VIO_MAX_SUB_PROCESS) {
			vio_err("[%s] %s: invalid vdev state\n", vdev->name, __func__);
			return;
		}

		vpf_video_stop(vctx);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Process vnode unexcept exit;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vnode_sudden_close(struct vio_node *vnode)
{
	u32 i;

	if (osal_atomic_read(&vnode->start_cnt) > 0) {
		for (i = 0; i < MAXIMUM_CHN; i++) {
			if ((vnode->active_ich & ((u32)1u << i)) != 0u)
				vdev_sudden_close(vnode->ich_subdev[i]);
		}

		for (i = 0; i < MAXIMUM_CHN; i++) {
			if ((vnode->active_och & ((u32)1u << i)) != 0u)
				vdev_sudden_close(vnode->och_subdev[i]);
		}
		vio_warn("[S%d][%s] %s: sudden close\n", vnode->flow_id, vnode->name, __func__);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call stop function of previous ip driver in vio chain;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_safety_close(struct vio_node *vnode)
{
	u32 i, j;
	struct vio_chain *vchain;
	struct vio_node_mgr *vnode_mgr;
	struct vio_node *tmp_vnode;

	vchain = vnode->vchain;
	if (vchain != NULL) {
		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				tmp_vnode = vnode_mgr->vnode[j];
				if (tmp_vnode == NULL)
					continue;
				vnode_sudden_close(tmp_vnode);
			}
		}
	} else {
		vnode_sudden_close(vnode);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free frame resource;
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
static void vpf_vdev_free_resource(struct vio_subdev *vdev)
{
	struct vio_framemgr *framemgr;

	if (vdev != NULL && osal_atomic_read(&vdev->refcount) == 0) {
		framemgr = vdev->cur_fmgr;
		vpf_free_buffer(framemgr, vdev->iommu_dev);
		frame_manager_close(framemgr);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Init vdev instance;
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
static void vpf_vdev_init(struct vio_subdev *vdev)
{
	osal_mutex_lock(&vdev->mlock);
	vdev->leader = 0;
	vdev->reqbuf_flag = 0;
	vdev->state = 0;
	vdev->prev = NULL;
	vdev->next = NULL;
	(void)memset(vdev->crc_value, 0 ,sizeof(vdev->crc_value));
	(void)memset(vdev->dynamic_plane_size, 0 ,sizeof(vdev->dynamic_plane_size));
	osal_mutex_unlock(&vdev->mlock);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Deinit vdev instance and release related resources;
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
static void vpf_vdev_close(struct vio_subdev *vdev)
{
	s32 ret;
	struct vio_node *vnode;

	if (vdev == NULL)
		return;

	vnode = vdev->vnode;
	if (osal_atomic_dec_return(&vdev->refcount) == 0) {
		vpf_safety_close(vnode);

		if (vdev->leader == 1u) {
			ret = vio_group_task_stop(vnode->gtask);
			if (ret < 0)
				vio_err("%s: vio_group_task_stop failed, ret(%d)\n", __func__, ret);
		}
		vpf_vdev_init(vdev);
	}
	vio_info("[%s][S%d][C%d] %s: refcount %d\n", vdev->name, vnode->flow_id, vnode->ctx_id,
		__func__, osal_atomic_read(&vdev->refcount));
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Establish binding relationship between source vdev and destination vdev;
 * @param[in] *src_vdev: point to struct vio_subdev instance;
 * @param[in] *dst_vdev: point to struct vio_subdev instance;
 * @param[in] btype: binding type;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_bind_vdev(struct vio_subdev *src_vdev, struct vio_subdev *dst_vdev, enum vio_bind_type btype)
{
	s32 ret = 0;
	struct vio_node *src_vnode;
	struct vio_node *dst_vnode;

	src_vnode = src_vdev->vnode;
	dst_vnode = dst_vdev->vnode;
	if (btype == CHN_BIND_OTF) {
		src_vnode->next = dst_vnode;
		dst_vnode->prev = src_vnode;
		if (dst_vnode->leader == 0u)
			dst_vnode->head = src_vnode->head;

		if (src_vdev->chn_attr.work_mode == OTF_MODE) {
			osal_set_bit((u32)VIO_NODE_OTF_MODE, &src_vnode->state);
			osal_set_bit((u32)VIO_NODE_OTF_MODE, &dst_vnode->state);
		}

		osal_set_bit((u32)VIO_NODE_OTF_OUTPUT, &src_vnode->state);
		osal_set_bit((u32)VIO_NODE_OTF_INPUT, &dst_vnode->state);
	}

	if (btype == CHN_BIND_M2M) {
		src_vdev->next = dst_vdev;
		dst_vdev->prev = src_vdev;
		osal_set_bit((u32)VIO_NODE_M2M_OUTPUT, &src_vnode->state);
		osal_set_bit((u32)VIO_NODE_M2M_INPUT, &dst_vnode->state);
		ret = vio_framemgr_share_buf(src_vdev->cur_fmgr, dst_vdev->cur_fmgr, dst_vdev->iommu_dev);
		if (ret < 0) {
			vio_err("%s: vio_framemgr_share_buf failed(%d)\n", __func__, ret);
			return ret;
		}
	}

	osal_set_bit((u32)VIO_SUBDEV_BIND_DONE, &src_vdev->state);
	osal_set_bit((u32)VIO_SUBDEV_BIND_DONE, &dst_vdev->state);

	return ret;
}


/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Destroy binding relationship between source vdev and destination vdev;
 * @param[in] *src_vdev: point to struct vio_subdev instance;
 * @param[in] *dst_vdev: point to struct vio_subdev instance;
 * @param[in] btype: binding type;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 vpf_unbind_vdev(struct vio_subdev *src_vdev, struct vio_subdev *dst_vdev, enum vio_bind_type btype)
{
	s32 ret = 0;
	u32 i;
	struct vio_node *src_vnode;
	struct vio_node *dst_vnode;
	struct vio_framemgr *dst_framemgr;

	// TODO: add mutex lock;
	if (!osal_test_bit((u32)VIO_SUBDEV_STREAM_OFF, &src_vdev->state)) {
		vio_err("%s: src_vdev %s not in stream off state\n", __func__, src_vdev->name);
		return -EFAULT;
	}

	if (!osal_test_bit((u32)VIO_SUBDEV_BIND_DONE, &src_vdev->state)) {
		vio_err("%s: src_vdev %s not bind\n", __func__, src_vdev->name);
		return -EFAULT;
	}

	if (!osal_test_bit((u32)VIO_SUBDEV_STREAM_OFF, &dst_vdev->state)) {
		vio_err("%s: dst_vdev %s not in stream off state\n", __func__, dst_vdev->name);
		return -EFAULT;
	}

	if (!osal_test_bit((u32)VIO_SUBDEV_BIND_DONE, &dst_vdev->state)) {
		vio_err("%s: dst_vdev %s not bind\n", __func__, dst_vdev->name);
		return -EFAULT;
	}

	src_vnode = src_vdev->vnode;
	dst_vnode = dst_vdev->vnode;
	if (btype == CHN_BIND_OTF) {
		if (src_vnode->next != dst_vnode) {
			vio_err("%s: %s not otf bind %s, can't unbind\n", __func__, src_vdev->name, dst_vdev->name);
			return -EFAULT;
		}
		src_vnode->next = NULL;
		dst_vnode->prev = NULL;
		if (dst_vnode->leader == 0u)
			dst_vnode->head = dst_vnode;

		if (src_vdev->chn_attr.work_mode == OTF_MODE) {
			osal_clear_bit((u32)VIO_NODE_OTF_MODE, &src_vnode->state);
			osal_clear_bit((u32)VIO_NODE_OTF_MODE, &dst_vnode->state);
		}

		osal_clear_bit((u32)VIO_NODE_OTF_OUTPUT, &src_vnode->state);
		osal_clear_bit((u32)VIO_NODE_OTF_INPUT, &dst_vnode->state);
	}

	if (btype == CHN_BIND_M2M) {
		if (src_vdev->next != dst_vdev) {
			vio_err("%s: %s not m2m bind %s, can't unbind\n", __func__, src_vdev->name, dst_vdev->name);
			return -EFAULT;
		}
		src_vdev->next = NULL;
		dst_vdev->prev = NULL;
		osal_clear_bit((u32)VIO_NODE_M2M_OUTPUT, &src_vnode->state);
		osal_clear_bit((u32)VIO_NODE_M2M_INPUT, &dst_vnode->state);
		dst_framemgr = &dst_vdev->framemgr;
		for (i = 0; i < dst_framemgr->num_frames; i++) {
			vio_frame_iommu_unmap(dst_vdev->iommu_dev, &dst_framemgr->frames[i]);
			dst_framemgr->frames[i].buf_shared = 0;
		}
	}

	osal_clear_bit((u32)VIO_SUBDEV_BIND_DONE, &src_vdev->state);
	osal_clear_bit((u32)VIO_SUBDEV_BIND_DONE, &dst_vdev->state);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check binding relationship between source vdev and destination vdev;
 * @param[in] *src_vdev: point to struct vio_subdev instance;
 * @param[in] *dst_vdev: point to struct vio_subdev instance;
 * @param[in] btype: binding type;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_check_allow_bind(struct vio_subdev *src_vdev,
	struct vio_subdev *dst_vdev, enum vio_bind_type btype)
{
	s32 ret = 0;
	struct vio_node *src_vnode;

	src_vnode = src_vdev->vnode;
	if (osal_test_bit((u32)VIO_SUBDEV_BIND_DONE, &src_vdev->state)) {
		vio_err("[%s][S%d] %s: repeat bind", src_vdev->name, src_vnode->flow_id, __func__);
		return -EFAULT;
	}

	if (src_vnode->allow_bind == NULL) {
		vio_err("[S%d][%s] %s: not support bind\n", src_vnode->flow_id, src_vdev->name, __func__);
		return -EFAULT;
	}

	ret = src_vnode->allow_bind(src_vdev, dst_vdev, btype);
	if (ret < 0) {
		vio_err("[S%d][%s] %s: allow_bind btype(%d) failed\n",
			src_vnode->flow_id, src_vdev->name, __func__, btype);
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind previous vio node output channel to current vio node input channel;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] bind_flag: bind vnode flag;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_bind_vnode(struct vio_video_ctx *vctx, u32 bind_flag)
{
	s32 ret = 0;
	u32 ivnode, ovnode, in_ctx, out_ctx, ichn, ochn, ohwid, ihwid;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_chain *vchain;
	struct vio_subdev *src_vdev, *dst_vdev;
	struct vio_node *src_vnode, *dst_vnode;
	enum vio_bind_type btype;

	ovnode = (bind_flag & OUTPUT_MODULE_MASK) >> OUTPUT_MODULE_SHIFT;
	ivnode = (bind_flag & INPUT_MODULE_MASK) >> INPUT_MODULE_SHIFT;
	out_ctx = (bind_flag & OUTPUT_CTXID_MASK) >> OUTPUT_CTXID_SHIFT;
	in_ctx = (bind_flag & INPUT_CTXID_MASK) >> INPUT_CTXID_SHIFT;
	ochn = (bind_flag & OUTPUT_CH_MASK) >> OUTPUT_CH_SHIFT;
	ichn = (bind_flag & INPUT_CH_MASK) >> INPUT_CH_SHIFT;
	ohwid = (bind_flag & OUTPUT_HW_ID_MASK) >> OUTPUT_HW_ID_SHIFT;
	ihwid = (bind_flag & INPUT_HW_ID_MASK) >> INPUT_HW_ID_SHIFT;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vctx->device;
	vchain = &vpf_dev->vcore.vchain[vctx->ctx_id];
	src_vnode = vnode_mgr_find_member(&vchain->vnode_mgr[ovnode], ohwid, out_ctx);
	dst_vnode = vnode_mgr_find_member(&vchain->vnode_mgr[ivnode], ihwid, in_ctx);
	if (src_vnode == NULL || dst_vnode == NULL) {
		vio_err("[S%d] %s: M(%d %d) C%d = %pK M(%d %d) C%d = %pK, bind failed\n",
			vctx->ctx_id, __func__, ovnode, ohwid, out_ctx,
			src_vnode, ivnode, ihwid, in_ctx, dst_vnode);
		return -EFAULT;
	}

	if (ochn == 1u && src_vnode->no_online_support == 0u) {
		ochn = 0;
		btype = CHN_BIND_OTF;
	} else {
		btype = CHN_BIND_M2M;
	}

	src_vdev = src_vnode->och_subdev[ochn];
	dst_vdev = dst_vnode->ich_subdev[ichn];

	ret = vpf_check_allow_bind(src_vdev, dst_vdev, btype);
	if (ret < 0)
		return ret;

	ret = vpf_check_allow_bind(dst_vdev, src_vdev, btype);
	if (ret < 0)
		return ret;

	ret = vpf_bind_vdev(src_vdev, dst_vdev, btype);
	if (ret < 0)
		return ret;

	vio_info("[S%d] %s: %s bind_type(%d) %s\n", vctx->ctx_id, __func__,
		src_vdev->name, btype, dst_vdev->name);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind previous vio node output channel to current vio node input channel;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] bind_flag: bind vnode flag;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_unbind_vnode(struct vio_video_ctx *vctx, u32 bind_flag)
{
	s32 ret = 0;
	u32 ivnode, ovnode, in_ctx, out_ctx, ichn, ochn, ohwid, ihwid;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_chain *vchain;
	struct vio_subdev *src_vdev, *dst_vdev;
	struct vio_node *src_vnode, *dst_vnode;
	enum vio_bind_type btype;

	ovnode = (bind_flag & OUTPUT_MODULE_MASK) >> OUTPUT_MODULE_SHIFT;
	ivnode = (bind_flag & INPUT_MODULE_MASK) >> INPUT_MODULE_SHIFT;
	out_ctx = (bind_flag & OUTPUT_CTXID_MASK) >> OUTPUT_CTXID_SHIFT;
	in_ctx = (bind_flag & INPUT_CTXID_MASK) >> INPUT_CTXID_SHIFT;
	ochn = (bind_flag & OUTPUT_CH_MASK) >> OUTPUT_CH_SHIFT;
	ichn = (bind_flag & INPUT_CH_MASK) >> INPUT_CH_SHIFT;
	ohwid = (bind_flag & OUTPUT_HW_ID_MASK) >> OUTPUT_HW_ID_SHIFT;
	ihwid = (bind_flag & INPUT_HW_ID_MASK) >> INPUT_HW_ID_SHIFT;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vctx->device;
	vchain = &vpf_dev->vcore.vchain[vctx->ctx_id];
	src_vnode = vnode_mgr_find_member(&vchain->vnode_mgr[ovnode], ohwid, out_ctx);
	dst_vnode = vnode_mgr_find_member(&vchain->vnode_mgr[ivnode], ihwid, in_ctx);
	if (src_vnode == NULL || dst_vnode == NULL) {
		vio_err("[S%d] %s: M(%d %d) C%d = %pK M(%d %d) C%d = %pK, bind failed\n",
			vctx->ctx_id, __func__, ovnode, ohwid, out_ctx,
			src_vnode, ivnode, ihwid, in_ctx, dst_vnode);
		return -EFAULT;
	}

	if (ochn == 1u && src_vnode->no_online_support == 0u) {
		ochn = 0;
		btype = CHN_BIND_OTF;
	} else {
		btype = CHN_BIND_M2M;
	}

	src_vdev = src_vnode->och_subdev[ochn];
	dst_vdev = dst_vnode->ich_subdev[ichn];
	ret = vpf_unbind_vdev(src_vdev, dst_vdev, btype);
	if (ret < 0)
		return ret;

	vio_info("[S%d] %s: %s bind_type(%d) %s\n", vctx->ctx_id, __func__,
		src_vdev->name, btype, dst_vdev->name);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind vio chain and get flow id;
 * @param[in] *vcore: point to struct vio_core instance;
 * @param[in] start: The flow_id at which the traversal starts;
 * @param[in] end: The flow_id at which the traversal ends;
 * @param[out] flow_id: pipeline id;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] *flow_id: flow id;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_bind_chain(struct vio_core *vcore, u32 *flow_id, u32 start, u32 end)
{
	u32 i;
	s32 ret = 0;
	struct vio_chain *vchain;

	osal_mutex_lock(&vcore->mlock);
	for (i = start; i < end; i++) {
		vchain = &vcore->vchain[i];
		if (!osal_test_bit((u32)VIO_CHAIN_OPEN, &vchain->state)) {
			osal_set_bit((u32)VIO_CHAIN_OPEN, &vchain->state);
			*flow_id = i;
			break;
		}
	}
	if (i == end) {
		vio_err("%s: alloc chain failed\n", __func__);
		ret = -EFAULT;
	}
	osal_mutex_unlock(&vcore->mlock);
	vio_info("[S%d] %s: bind done", i, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind vio chain by pipe id;
 * @param[in] *vcore: point to struct vio_core instance;
 * @param[in] flow_id: pipeline id;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_bind_chain_with_flowid(struct vio_core *vcore, u32 flow_id)
{
	s32 ret = 0;
	struct vio_chain *vchain;

	if (flow_id >= VIO_MAX_STREAM) {
		vio_err("%s: wrong flow_id %d\n", __func__, flow_id);
		return -EFAULT;
	}

	vchain = &vcore->vchain[flow_id];
	osal_mutex_lock(&vcore->mlock);
	if (!osal_test_bit((u32)VIO_CHAIN_OPEN, &vchain->state)) {
		osal_set_bit((u32)VIO_CHAIN_OPEN, &vchain->state);
	} else {
		ret = -EFAULT;
		vio_err("[S%d] %s: already bind, can't bind again\n", flow_id, __func__);
	}
	osal_mutex_unlock(&vcore->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check binding relationship between vctx instance and vdev instance;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] ctx_index: context index;
 * @retval "= 0": failure
 * @retval "= 1": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vctx_bind_vdev_check(struct vio_video_ctx *vctx, struct vio_subdev *vdev, u32 ctx_index)
{
	s32 ret = 0;

	if (!osal_test_and_set_bit(ctx_index, &vdev->val_ctx_mask)) {
		vdev->vctx[ctx_index] = vctx;
		vctx->ctx_index = ctx_index;
		vctx->vdev = vdev;
		osal_atomic_inc(&vdev->refcount);
		vctx->framemgr = &vdev->framemgr;
		vdev->cur_fmgr = &vdev->framemgr;
		ret = 1;
		vio_info("[%s][C%d] %s: done, ctx_index(%d) refcount(%d)\n",
			vctx->name, vctx->ctx_id, __func__,
			ctx_index, osal_atomic_read(&vdev->refcount));
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind vctx to vdev;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_vctx_bind_vdev(struct vio_video_ctx *vctx, struct vio_subdev *vdev)
{
	u32 i = 0, ctx_mask = 1;
	s32 ret = 0;
	u64 flags = 0;

	if (vdev->multi_process == 1u)
		ctx_mask = VIO_MAX_SUB_PROCESS;

	vio_e_barrier_irqs(vdev, flags);
	for (i = 0; i < ctx_mask; i++) {
		if (vctx_bind_vdev_check(vctx, vdev, i) != 0)
			break;
	}
	vio_x_barrier_irqr(vdev, flags);

	if (i == ctx_mask) {
		vio_err("[%s] %s: failed, ctx_mask = %d\n", vctx->name, __func__, ctx_mask);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Unbind vctx to vdev;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_vctx_unbind_vdev(struct vio_video_ctx *vctx)
{
	u64 flags = 0;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	if (vdev != NULL) {
		vio_e_barrier_irqs(vdev, flags);
		osal_clear_bit(vctx->ctx_index, &vdev->val_ctx_mask);
		vctx->vdev = NULL;
		vdev->vctx[vctx->ctx_index] = NULL;
		vio_x_barrier_irqr(vdev, flags);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free context id;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_free_ctx_id(struct vio_video_ctx *vctx)
{
	u32 i;
	u32 ctx_id;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;
	struct vio_node *vnode;

	vdevice = vctx->vdevice;
	ctx_id = vctx->ctx_id;
	if (ctx_id < vdevice->max_ctx) {
		vnode = &vdevice->vnode[ctx_id];
		for (i = 0; i < MAXIMUM_CHN; i++) {
			if ((vnode->active_ich & (u32)1u << i) != 0u) {
				vdev = vnode->ich_subdev[i];
				if (osal_atomic_read(&vdev->refcount) != 0)
					break;
			}

			if ((vnode->active_och & (u32)1u << i) != 0u) {
				vdev = vnode->och_subdev[i];
				if (osal_atomic_read(&vdev->refcount) != 0)
					break;
			}
		}

		if (i == MAXIMUM_CHN)
			vnode->state = 0;
	}
	vio_dbg("[%s] %s: ctx_id = %d\n", vctx->name, __func__, ctx_id);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc context id;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_alloc_ctx_id(struct vio_video_ctx *vctx, s32 ctx_id)
{
	u32 i = 0;
	u32 active_ctx_id = 0;
	struct vio_node *vnode = NULL;
	struct vpf_device *vdevice;


	if (vctx->id == VNODE_ID_SRC) {
		vdevice = vctx->vdevice;
		if (ctx_id == AUTO_CTX_ID) {
			for (i = 0; i < vdevice->max_ctx; i++) {
				vnode = &vdevice->vnode[i];
				if (!osal_test_and_set_bit((u32)VIO_NODE_BIND_CTX, &vnode->state)) {
					active_ctx_id = i;
					break;
				}
			}

			if (i == vdevice->max_ctx) {
				vio_err("[%s] %s: all ctx id is used, max_ctx %d\n",
					vctx->name, __func__, vdevice->max_ctx);
				return -EFAULT;
			}
		} else {
			active_ctx_id = (u32)ctx_id;
			vnode = &vdevice->vnode[ctx_id];
			osal_set_bit((u32)VIO_NODE_BIND_CTX, &vnode->state);
		}
	} else {
		active_ctx_id = (u32)ctx_id;
	}
	vctx->ctx_id = active_ctx_id;

	vio_dbg("[%s] %s: ctx_id = %d\n", vctx->name, __func__, vctx->ctx_id);

	return 0;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Bind the dependencies of the three(vctx, vnode and vdev);
 * @param[in] *vctx: point to struct vio_video_ctx instance
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_bind_context(struct vio_video_ctx *vctx, s32 ctx_id)
{
	s32 ret = 0;
	u32 i = 0;
	struct vio_node *vnode;
	struct vpf_device *vdevice;

	ret = vpf_alloc_ctx_id(vctx, ctx_id);
	if (ret < 0)
		return ret;

	vdevice = vctx->vdevice;
	vnode = &vdevice->vnode[vctx->ctx_id];
	for (i = 0; i < MAXIMUM_CHN; i++) {
		if (vctx->id == i) {
			ret = vpf_vctx_bind_vdev(vctx, vnode->ich_subdev[i]);
			if (ret < 0) {
				vio_err("[%s] %s: failed\n", vctx->name, __func__);
				return ret;
			}
		}

		if (vctx->id == VNODE_ID_CAP + i) {
			ret = vpf_vctx_bind_vdev(vctx, vnode->och_subdev[i]);
			if (ret < 0) {
				vio_err("[%s] %s: failed\n", vctx->name, __func__);
				return ret;
			}
		}
	}
	vio_vnode_init(vnode);
	vctx->flow_id = vnode->flow_id;// for multi-process to get same context data

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Transfer frame from free queue to request queue;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_prepare_buffers(struct vio_subdev *vdev)
{
	u32 i;
	s32 ret = 0;
	struct frame_info frameinfo;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;

	if (vdev->reqbuf_flag == 0u)
		return ret;

	framemgr = vdev->cur_fmgr;
	for (i = 0; i < framemgr->num_frames; i++) {
		frame = &framemgr->frames[i];
		if (frame->state != FS_FREE || frame->internal_buf == 0u)
			continue;
		(void)memcpy(&frameinfo, &frame->frameinfo, sizeof(frameinfo));
		frameinfo.bufferindex = (s32)i;
		ret = vio_subdev_qbuf(vdev, &frameinfo);
	}
	vio_info("[%s][S%d] %s: done\n", vdev->name, vdev->vnode->flow_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_attr of ip driver which set global configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_set_init_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;
	struct vio_node *vnode;

	if ((vctx->state & (BIT((s32)VIO_VIDEO_S_INPUT))) == 0u) {
		vio_err("[%s][C%d] %s: invalid INIT_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}

	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((s32)VIO_SUBDEV_INIT_ATTR, &vdev->state)) {
		vio_err("[%s][C%d] %s: invalid INIT_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_attr != NULL) {
		ret = vdevice->vps_ops->video_set_attr(vctx, arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	vnode = vdev->vnode;
	if (vdev->leader == 1u)
		ret = vio_group_task_start(vnode->gtask);

	osal_set_bit((u32)VIO_SUBDEV_INIT_ATTR, &vdev->state);
	vctx->state = BIT((s32)VIO_VIDEO_INIT_ATTR);

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);
err:
	osal_mutex_unlock(&vdev->mlock);
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_get_attr of ip driver which get global configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_get_init_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_attr != NULL) {
		ret = vdevice->vps_ops->video_get_attr(vctx, arg);
		if (ret < 0)
			return ret;
	}

	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_attr_ex of ip driver which set global dynamic configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_set_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;

	if ((vctx->state & (BIT((s32)VIO_VIDEO_CHN_ATTR) |
		BIT((s32)VIO_VIDEO_REBUFS)|
		BIT((s32)VIO_VIDEO_START))) == 0u) {
		vio_err("[%s][C%d] %s: invalid ATTR_EX is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdevice = vctx->vdevice;
	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_attr_ex != NULL) {
		ret = vdevice->vps_ops->video_set_attr_ex(vctx, arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);
err:
	osal_mutex_unlock(&vdev->mlock);
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_get_attr_ex of ip driver which get global dynamic configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_get_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_attr_ex != NULL) {
		ret = vdevice->vps_ops->video_get_attr_ex(vctx, arg);
		if (ret < 0)
			return ret;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which set input channel related configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_set_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;

	if ((vctx->state & BIT((s32)VIO_VIDEO_INIT_ATTR)) == 0u) {
		vio_err("[%s][C%d] %s: invalid ICHN_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((s32)VIO_SUBDEV_CHN_ATTR, &vdev->state)) {
		vio_err("[%s][C%d] %s: invalid ICHN_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_ichn_attr != NULL) {
		ret = vdevice->vps_ops->video_set_ichn_attr(vctx, arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	ret = vpf_alloc_default_frames(vctx);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	osal_set_bit((u32)VIO_SUBDEV_CHN_ATTR, &vdev->state);
	vctx->state = BIT((s32)VIO_VIDEO_CHN_ATTR);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

err:
	osal_mutex_unlock(&vdev->mlock);
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which set input channel related dynamic configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_set_ichn_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_err("[%s][C%d] %s: invalid ICHN_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_ichn_attr_ex != NULL) {
		ret = vdevice->vps_ops->video_set_ichn_attr_ex(vctx, arg);
		if (ret < 0)
			return ret;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which get input channel related configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_get_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_ichn_attr != NULL) {
		ret = vdevice->vps_ops->video_get_ichn_attr(vctx, arg);
		if (ret < 0)
			return ret;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which set output channel related configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_set_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;

	if ((vctx->state & BIT((s32)VIO_VIDEO_INIT_ATTR)) == 0u) {
		vio_err("[%s][C%d] %s: invalid OCHN_ATTR is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((u32)VIO_SUBDEV_CHN_ATTR, &vdev->state)) {
		vio_err("[%s][C%d] %s: subdev already init, current refcount(%d)\n", vctx->name,
			vctx->ctx_id, __func__, osal_atomic_read(&vdev->refcount));
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_ochn_attr != NULL) {
		ret = vdevice->vps_ops->video_set_ochn_attr(vctx, arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	ret = vpf_alloc_default_frames(vctx);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	osal_set_bit((u32)VIO_SUBDEV_CHN_ATTR, &vdev->state);
	vctx->state = BIT((s32)VIO_VIDEO_CHN_ATTR);

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);
err:
	osal_mutex_unlock(&vdev->mlock);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_inter_attr of ip driver which set internal related configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_set_inter_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_subdev *vdev;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_inter_attr != NULL) {
		ret = vdevice->vps_ops->video_set_inter_attr(vctx, arg);
		if (ret < 0)
			return ret;
	}

	vdev = vctx->vdev;
	if (!osal_test_and_set_bit((s32)VIO_SUBDEV_REQBUF, &vdev->state)) {
		ret = vpf_alloc_default_frames(vctx);
		if (ret < 0)
			return ret;
	}
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_get_version of ip driver to get verison;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_get_version(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct vpf_device *vdevice;
	struct vio_version_info version;

	(void)memset(&version, 0, sizeof(version));
	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_version != NULL) {
		ret = vdevice->vps_ops->video_get_version(&version);
		if (ret < 0)
			return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, (void *)&version, sizeof(version));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: copy_to_user failed, ret(%ld)", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which set output channel related dynamic configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_set_ochn_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_err("[%s][C%d] %s: invalid OCHN_ATTR_EX is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_set_ochn_attr_ex != NULL) {
		ret = vdevice->vps_ops->video_set_ochn_attr_ex(vctx, arg);
		if (ret < 0)
			return ret;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_set_ichn_attr of ip driver which get output channel related configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_get_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_ochn_attr != NULL) {
		ret = vdevice->vps_ops->video_get_ochn_attr(vctx, arg);
		if (ret < 0)
			return ret;
	}

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Update plane size;
 * @param[in] *vinfo: point to struct vbuf_info instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_05
static void vpf_update_plane_size(struct vbuf_info *vinfo)
{
	struct vbuf_attr *buf_attr;

	buf_attr = &vinfo->buf_attr;
	switch (buf_attr->format) {
		case (s32)MEM_PIX_FMT_RAW8:
		case (s32)MEM_PIX_FMT_RAW10:
		case (s32)MEM_PIX_FMT_RAW12:
		case (s32)MEM_PIX_FMT_RAW14:
		case (s32)MEM_PIX_FMT_RAW16:
		case (s32)MEM_PIX_FMT_RAW20:
		case (s32)MEM_PIX_FMT_RAW24:
		case (s32)MEM_PIX_FMT_RGB24:
		case (s32)MEM_PIX_FMT_RGB565:
		case (s32)MEM_PIX_FMT_ARGB:
		case (s32)MEM_PIX_FMT_YUYV422:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			break;
		case (s32)MEM_PIX_FMT_NV12:
		case (s32)MEM_PIX_FMT_NV21:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 2u;
			break;
		case (s32)MEM_PIX_FMT_NV16:
		case (s32)MEM_PIX_FMT_NV61:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0];
			break;
		case (s32)MEM_PIX_FMT_NV24:
		case (s32)MEM_PIX_FMT_NV42:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] * 2u;
			break;
		case (s32)MEM_PIX_FMT_YUV420P:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 4u;
			vinfo->planeSize[2] = vinfo->planeSize[1];
			break;
		case (s32)MEM_PIX_FMT_YUV422P:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 2u;
			vinfo->planeSize[2] = vinfo->planeSize[1];
			break;
		case (s32)MEM_PIX_FMT_NV12_10_8_8:
		case (s32)MEM_PIX_FMT_NV12_12_8_8:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 4u;
			break;
		case (s32)MEM_PIX_FMT_NV16_10_8_8:
		case (s32)MEM_PIX_FMT_NV16_12_8_8:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 2u;
			break;
		case (s32)MEM_PIX_FMT_YUV420P_10_8_8:
		case (s32)MEM_PIX_FMT_YUV420P_12_8_8:
			vinfo->planeSize[0] = (u64)buf_attr->wstride * buf_attr->vstride;
			vinfo->planeSize[1] = vinfo->planeSize[0] / 8u;
			vinfo->planeSize[2] = vinfo->planeSize[1];
			break;
		default:
			vio_dbg("%s: wrong format(%d)\n", __func__, buf_attr->format);
			break;
	}
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Set buffer infomation in vio_buffer and alloc buffer;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @param[in] *group_attr: point to struct vbuf_group_info instance;
 * @param[in] alloc: 1 means alloc buffer, 0 means not alloc;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void vpf_update_group_info(struct vio_subdev *vdev, struct vbuf_group_info *vgroup_info)
{
	u32 i;
	struct vbuf_info *meta_info = NULL;
	struct vbuf_info *vinfo;
	struct vbuf_attr *buf_attr;

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		vinfo = &vgroup_info->info[i];
		buf_attr = &vinfo->buf_attr;
		if ((((u32)1u << i) & vgroup_info->bit_map) != 0u) {
			if (meta_info == NULL)
				meta_info = &vgroup_info->info[i];

			if (buf_attr->wstride == 0u) {
				buf_attr->wstride = buf_attr->width;
				vio_warn("[%s] %s: L%d use width instead of wstride\n", vdev->name, __func__, i);
			}
			if (buf_attr->vstride == 0u) {
				buf_attr->vstride = buf_attr->height;
				vio_warn("[%s] %s: L%d use height instead of vstride\n", vdev->name, __func__, i);
			}
		}

		vpf_update_plane_size(vinfo);
		(void)memcpy(vdev->dynamic_plane_size[i], vinfo->planeSize,
				sizeof(u64) * VIO_BUFFER_MAX_PLANES);
		vio_dbg("[%s] %s: L%d plane0 0x%llx plane1 0x%llx\n", vdev->name, __func__, i,
			vinfo->planeSize[0], vinfo->planeSize[1]);
	}

	if (vgroup_info->metadata_en == 1u && meta_info != NULL)
		meta_info->planeSize[VIO_META_PLANE] = METADATA_SIZE;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initialize framemgr and alloc frames;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *group_attr: point to struct vbuf_group_info instance;
 * @param[in] buffers: buffer number;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_request_frames(struct vio_subdev *vdev, u32 buffer_num)
{
	s32 ret = 0;
	u32 i;
	struct vio_framemgr *framemgr;
	struct vio_node *vnode;
	struct vio_frame *frame;

	vnode = vdev->vnode;
	if (buffer_num == 0u) {
		vio_err("[%s][C%d] %s: wrong buffers 0, please check it\n",
			vdev->name, vnode->ctx_id, __func__);
		return -EFAULT;
	}

	framemgr = &vdev->framemgr;
	if (framemgr->num_frames == buffer_num) {
		vio_dbg("[%s] %s: same num_frames and ignore reqbufs\n", vdev->name, __func__);
		return ret;
	}
	ret = frame_manager_open(framemgr, buffer_num);
	if (ret < 0) {
		vio_err("[%s] %s: frame manage open failed, ret(%d)",
			vdev->name, __func__, ret);
		return ret;
	}
	framemgr->name = vdev->name;
	for (i = 0; i < buffer_num; i++) {
		frame = &framemgr->frames[i];
		frame->vnode = vnode;
	}
	vio_info("[%s][C%d] %s: reqbuf number %d\n",
		vdev->name, vnode->ctx_id, __func__, buffer_num);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc buffer in frame;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *group_attr: point to struct vbuf_group_info instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_init_frame(struct vio_subdev *vdev,
	struct vbuf_group_info *group_attr)
{
	u32 i;
	s32 ret = 0;
	struct vio_frame *frame;
	struct vio_framemgr *framemgr;

	vpf_update_group_info(vdev, group_attr);

	framemgr = vdev->cur_fmgr;
	for (i = 0; i < framemgr->num_frames; i++) {
		frame = &framemgr->frames[i];
		if (frame->buf_shared == 1u) {
			vio_dbg("%s: frame already shared, so ignore\n", __func__);
			break;
		}

		(void)memcpy(&frame->vbuf.vgroup_info, group_attr, sizeof(struct vbuf_group_info));
		frame->vbuf.vgroup_info.index = i;
		frame->vbuf.ion_mmap = (u8)group_attr->mmap;

		if (group_attr->is_alloc != 0u) {
			ret = vio_ion_alloc(&frame->vbuf);
			if (ret < 0)
				return ret;

			frame->internal_buf = 1;
			ret = vio_frame_iommu_map(vdev->iommu_dev, frame);
			if (ret < 0) {
				vio_err("[Fmgr%d][F%d] %s: iommu map failed\n", framemgr->id, i, __func__);
				return ret;
			}
		}

		vio_frame_info_from_vbuf(frame);
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Request buffers function;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *group_attr: point to struct vbuf_group_info instance;
 * @param[in] user_set: 0 means called by driver, 1 means called by HAL;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_request_buffers(struct vio_video_ctx *vctx,
	struct hbn_buf_alloc_attr *alloc_attr, u8 user_set)
{
	s32 ret = 0;
	struct vbuf_group_info group_attr;
	struct vio_subdev *vdev;
	struct vpf_device *vdevice;

	vdev = vctx->vdev;
	(void)memset(&group_attr, 0, sizeof(group_attr));
	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_get_buf_attr != NULL) {
		ret = vdevice->vps_ops->video_get_buf_attr(vctx, &group_attr);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	if (user_set == 1u && group_attr.is_alloc != 0u) {
		vio_err("[%s] %s: already alloc default buffers and isn't allowed to alloc by user\n",
			vctx->name, __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (user_set == 1u) {
		group_attr.flags = alloc_attr->flags;
		group_attr.is_contig = alloc_attr->is_contig;
		group_attr.buffers_num = alloc_attr->buffers_num;
		group_attr.is_alloc = 1;
		group_attr.metadata_en = (u32) g_metadate_en;
	}

	if (group_attr.buffers_num == 0u)
		group_attr.buffers_num = alloc_attr->buffers_num;

	ret = vpf_request_frames(vdev, group_attr.buffers_num);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	ret = vpf_init_frame(vdev, &group_attr);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	vdev->reqbuf_flag = 1;

err:
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_get_buf_attr of ip driver to get buffer information an alloc buffer stored in framemgr;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_reqbufs(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct hbn_buf_alloc_attr alloc_attr;
	struct vio_subdev *vdev;

	if ((vctx->state & (BIT(VIO_VIDEO_CHN_ATTR))) == 0u) {
		vio_err("[%s][C%d] %s: invalid REQBUFS is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}

	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((u32)VIO_SUBDEV_REQBUF, &vdev->state)) {
		vio_err("[%s][C%d] %s: subdev already reqbufs, current refcount(%d)\n", vctx->name,
			vctx->ctx_id, __func__, osal_atomic_read(&vdev->refcount));
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&alloc_attr, (void __user *) arg, sizeof(alloc_attr));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: copy_from_user failed, ret(%ld)",
			vctx->name, __func__, copy_ret);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = vpf_request_buffers(vctx, &alloc_attr, 1);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	osal_set_bit((u32)VIO_SUBDEV_REQBUF, &vdev->state);
	vctx->state = BIT((s32)VIO_VIDEO_REBUFS);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

err:
	osal_mutex_unlock(&vdev->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc default frames;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_alloc_default_frames(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct hbn_buf_alloc_attr alloc_attr;

	(void)memset(&alloc_attr, 0, sizeof(alloc_attr));
	alloc_attr.buffers_num = VIO_MAX_FRAMES;
	ret = vpf_request_buffers(vctx, &alloc_attr, 0);
	if (ret < 0) {
		vio_err("[%s][C%d] %s: alloc frame failed\n",
			vctx->name, vctx->ctx_id, __func__);
		return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Save debug information;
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
static void vpf_fdebug_save(struct vio_node *vnode)
{
	s32 len;
	size_t offset = 0;
	u64 flowid_mask;
	struct vio_chain *vchain;

	vchain = vnode->vchain;
	if (vchain != NULL && vchain->debug_info_size == 0u) {
		vchain->save_debug_info = 0u;
		flowid_mask = (u64)1u << vchain->id;
		len = vio_fps_stats(&vchain->debug_buf[offset], DEBUG_SIZE, flowid_mask);
		offset += (size_t)len;
		if (DEBUG_SIZE > offset) {
			len = vio_delay_stats(&vchain->debug_buf[offset], DEBUG_SIZE - offset, flowid_mask);
			offset += (size_t)len;
		}
		if (DEBUG_SIZE > offset) {
			len = vio_drop_stats(&vchain->debug_buf[offset], DEBUG_SIZE - offset, flowid_mask);
			offset += (size_t)len;
		}
		vchain->debug_info_size = offset;
	}
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_stop of ip driver to make ip standy state;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_stop(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u32 i = 0;
	struct vpf_device *vdevice;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_framemgr *framemgr;

	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_err("[%s][C%d] %s: invalid STREAMOFF is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}

	vdev = vctx->vdev;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((u32)VIO_SUBDEV_STREAM_OFF, &vdev->state)) {
		vio_err("[%s][C%d] %s: subdev already Stream off, current refcount(%d)\n", vctx->name,
			vctx->ctx_id, __func__, osal_atomic_read(&vdev->refcount));
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	vnode = vdev->vnode;
	vpf_fdebug_save(vnode);
	osal_clear_bit((u32)VIO_NODE_START, &vnode->state);
	if (vdev->leader == 1u) {
		framemgr = vdev->cur_fmgr;
		for (i = 0; i < framemgr->num_frames; i++)
			vio_group_cancel_work(vnode, &framemgr->frames[i]);
		vpf_wait_vnode_shot(vnode);
	}

	osal_atomic_dec(&vnode->start_cnt);
	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_stop != NULL) {
		ret = vdevice->vps_ops->video_stop(vctx);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	if (vdev->reqbuf_flag == 1u) {
		frame_manager_flush(vdev->cur_fmgr);
		osal_atomic_set(&vnode->rcount, 0);
	}

	vctx->state = BIT((s32)VIO_VIDEO_STOP);
	osal_set_bit((u32)VIO_SUBDEV_STREAM_OFF, &vdev->state);
	osal_clear_bit((s32)VIO_SUBDEV_STREAM_ON, &vdev->state);

	vio_info("[%s][S%d][C%d] %s: done start_cnt %d\n", vctx->name, vnode->flow_id,
		vctx->ctx_id, __func__,
		osal_atomic_read(&vnode->start_cnt));
err:
	osal_mutex_unlock(&vdev->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief init debug information;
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
static void vpf_fdebug_init(struct vio_subdev *vdev)
{
	struct id_set *idset;
	struct vio_node *vnode;
	struct vio_chain *vchain;

	(void)memset(&vdev->fdebug, 0, sizeof(struct frame_debug));
	vnode = vdev->vnode;
	idset = &vdev->fdebug.idset;
	idset->flow_id = vnode->flow_id;
	idset->module_id = vnode->id;
	idset->hw_id = vnode->hw_id;
	idset->ctx_id = vnode->ctx_id;
	idset->chn_id = vdev->id;

	vchain = vnode->vchain;
	if (vchain != NULL)
		vchain->debug_info_size = 0u;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call video_stop of ip driver to make ip ready state;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_start(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct vpf_device *vdevice;
	struct vio_node *vnode;
	struct vio_subdev *vdev;

	if ((vctx->state & (BIT((s32)VIO_VIDEO_STOP)
			| BIT((s32)VIO_VIDEO_REBUFS)
			| BIT((s32)VIO_VIDEO_CHN_ATTR))) == 0u) {
		vio_err("[%s][C%d] %s: invalid STREAMON is requested(0x%llX)",
			vctx->name, vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}
	vdev = vctx->vdev;
	vctx->event = VIO_FRAME_NONE;
	osal_mutex_lock(&vdev->mlock);
	if (osal_test_bit((u32)VIO_SUBDEV_STREAM_ON, &vdev->state)) {
		vio_err("subdev already Stream on, current refcount(%d)\n", osal_atomic_read(&vdev->refcount));
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	vnode = vdev->vnode;
	vctx->flow_id = vnode->flow_id;
	/* debug used*/
	vpf_fdebug_init(vdev);
	vio_chain_path_show(vnode->vchain);
	if (osal_atomic_inc_return(&vnode->start_cnt) == 1)
		osal_set_bit((u32)VIO_NODE_START, &vnode->state);

	if (vdev->id >= VNODE_ID_CAP) {
		ret = vpf_prepare_buffers(vctx->vdev);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_start != NULL) {
		ret = vdevice->vps_ops->video_start(vctx);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err;
	}

	vctx->state = BIT((s32)VIO_VIDEO_START);
	osal_set_bit((u32)VIO_SUBDEV_STREAM_ON, &vdev->state);
	osal_clear_bit((u32)VIO_SUBDEV_STREAM_OFF, &vdev->state);

	vio_info("[%s][S%d][C%d] %s: done start_cnt %d\n", vctx->name, vnode->flow_id,
		vctx->ctx_id, __func__,
		osal_atomic_read(&vnode->start_cnt));
err:
	osal_mutex_unlock(&vdev->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Add vio node into vio chain;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] flow_id: flow id;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_chain_add_vnode(struct vio_video_ctx *vctx, u32 flow_id)
{
	s32 ret = 0;
	struct vio_chain *vchain;
	struct vio_node *vnode;

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_err("%s: wrong flow id %d\n", __func__, flow_id);
		return -EFAULT;
	}

	vnode = vctx->vdev->vnode;
	ret = vnode_mgr_add_member(&vchain->vnode_mgr[vnode->id], vnode);
	if (ret < 0)
		return ret;

	vnode->vchain = vchain;
	vnode->flow_id = flow_id;
	vctx->flow_id = flow_id;

	vio_info("[%s][S%d] %s: done\n", vctx->name, vctx->flow_id, __func__);
	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Delete vio node from vio chain;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] flow_id: flow id;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_chain_del_vnode(struct vio_video_ctx *vctx, u32 flow_id)
{
	s32 ret = 0;
	struct vio_chain *vchain;
	struct vio_node *vnode;

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_err("%s: wrong flow id %d\n", __func__, flow_id);
		return -EFAULT;
	}

	vnode = vctx->vdev->vnode;
	if (osal_test_bit((u32)VIO_NODE_START, &vnode->state)) {
		vio_err("[%s] %s: vnode already start, can't del\n", vctx->name, __func__);
		return -EFAULT;
	}

	ret = vnode_mgr_del_member(&vchain->vnode_mgr[vnode->id], vnode);
	if (ret < 0)
		return ret;

	vnode->vchain = NULL;
	vnode->flow_id = INVALID_FLOW_ID;
	vctx->flow_id = INVALID_FLOW_ID;

	vio_info("[%s][S%d] %s: done\n", vctx->name, vctx->flow_id, __func__);
	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initialize struct vio_subdev instance;
 * @param[in] *vnode: point to struct vio_node instance;
 * @param[in] id: device node id;
 * @param[in] *iommu_dev: point to struct device instance which used for immou ummap;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vpf_device_probe(struct vpf_device *vdevice)
{
	u32 i;
	u32 vid;
	struct vio_subdev *vdev;
	struct vio_node *vnode;

	vid = vdevice->vid;
	if (vid >= VNODE_ID_MAX) {
		vio_err("[%s] %s: wrong vid %d\n", vdevice->name, __func__, vid);
		return -EFAULT;
	}

	for (i = 0; i < vdevice->max_ctx; i++) {
		vdev = NULL;
		vnode = &vdevice->vnode[i];
		if (vid < VNODE_ID_CAP) {
			if ((vnode->active_ich & ((u32)1u << vid)) != 0u)
				vdev = vnode->ich_subdev[vid];
		} else {
			if ((vnode->active_och & ((u32)1u << (vid - VNODE_ID_CAP))) != 0u)
				vdev = vnode->och_subdev[vid - VNODE_ID_CAP];
		}

		if (vdev == NULL) {
			vio_err("[%s] %s: vid %d not match vdev\n",
				vdevice->name, __func__, vid);
			return -EFAULT;
		}

		osal_spin_init(&vdev->slock);/*PRQA S 3334*/
		osal_mutex_init(&vdev->mlock);/*PRQA S 3334*/
		osal_atomic_set(&vdev->refcount, 0);
		vdev->name = vdevice->name;
		vdev->id = vid;
		vdev->iommu_dev = vdevice->iommu_dev;
	}
	if (vdevice->max_ctx > 0u && vdevice->gtask == NULL)
		vdevice->gtask = vdevice->vnode[vdevice->max_ctx - 1u].gtask;

	return 0;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Add vio node into vio chain;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_add_vnode(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	u32 flow_id = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&flow_id, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s][C%d] %s: failed to get user, ret = %ld\n", vctx->name,
			vctx->ctx_id, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vpf_chain_add_vnode(vctx, flow_id);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Delete vio node from vio chain;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_del_vnode(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	u32 flow_id = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&flow_id, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s][C%d] %s: failed to get user, ret = %ld\n", vctx->name,
			vctx->ctx_id, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vpf_chain_del_vnode(vctx, flow_id);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Bind the dependencies of the three(vctx, vnode and vdev);
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_bind_context(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	s32 ctx_id;
	struct vpf_device *vdevice;

	if ((vctx->state & BIT((s32)VIO_VIDEO_OPEN)) == 0u) {
		vio_err("[%s][C%d] %s: invalid BIND is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&ctx_id, (void __user *) arg, sizeof(s32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vdevice = vctx->vdevice;
	if (ctx_id < AUTO_CTX_ID || ctx_id >= (s32)vdevice->max_ctx) {
		vio_err("[%s] %s: wrong ctx_id %d, max_ctx %d\n",
			vctx->name, __func__, ctx_id, vdevice->max_ctx);
		return -EFAULT;
	}

	ret = vpf_bind_context(vctx, ctx_id);
	if (ret < 0)
		return ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, &vctx->ctx_id, sizeof(s32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to app, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vctx->state = BIT((s32)VIO_VIDEO_S_INPUT);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id,  __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Queue frame buffer into request queue;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_qbuf(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret;
	size_t copy_ret;
	struct frame_info frameinfo;
	struct vio_subdev *vdev;

	if ((vctx->state & (BIT(VIO_VIDEO_START) | BIT(VIO_VIDEO_CHN_ATTR) |
		BIT(VIO_VIDEO_REBUFS) | BIT(VIO_VIDEO_STOP))) == 0u) {
		vio_err("[%s][C%d] %s: invalid qbuf is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdev = vctx->vdev;
	if (vdev->id == VNODE_ID_SRC && osal_test_bit((u32)VIO_SUBDEV_BIND_DONE, &vdev->state)) {
		vio_err("[%s][C%d] %s: src node already bind, can't send again",
			vctx->name, vctx->ctx_id, __func__);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&frameinfo, (void __user *)arg, sizeof(struct frame_info));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vio_subdev_qbuf(vctx->vdev, &frameinfo);
	vio_dbg("[%s][S%d] %s: done\n", vctx->name, vctx->flow_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Dequeue frame buffer from complete queue;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_dqbuf(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct frame_info frameinfo;
	struct vio_subdev *vdev;

	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_err("[%s][C%d] %s: invalid qbuf is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EFAULT;
	}

	vdev = vctx->vdev;
	if (vctx->event == VIO_FRAME_PREINT) {
		vctx->event = VIO_FRAME_NONE;
		(void)memcpy(&frameinfo, &vdev->curinfo, sizeof(struct frame_info));
		vio_dbg("[%s][S%d] %s: preint %d\n", vctx->name, vctx->flow_id, __func__, frameinfo.frame_done);
	} else {
		frameinfo.bit_map = vctx->ctx_index;
		ret = vio_subdev_dqbuf(vdev, &frameinfo);
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)&frameinfo, sizeof(struct frame_info));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}
	vio_dbg("[%s][S%d] %s: done\n", vctx->name, vctx->flow_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Query frame buffer information;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] *vgroup_info: point to struct vbuf_group_info instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_subdev_querybuf(struct vio_subdev *vdev, struct vbuf_group_info *vgroup_info)
{
	u32 index;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;

	framemgr = vdev->cur_fmgr;
	index = (u32)vgroup_info->index;
	if (index >= framemgr->num_frames) {
		vio_err("[%s] %s: wrong index %d, num_frames %d\n", vdev->name,
			__func__, index, framemgr->num_frames);
		return -EFAULT;
	}

	frame = &framemgr->frames[index];
	(void)memcpy(vgroup_info, &frame->vbuf.vgroup_info, sizeof(struct vbuf_group_info));

	return 0;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Query frame buffers information which alloced by driver
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] *info: point to struct vbuf_group_info instance;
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
static s32 vpf_querybuf(const struct vio_video_ctx *vctx, struct vbuf_group_info *info)
{
	s32 ret = 0;

	if ((vctx->state & (BIT((s32)VIO_VIDEO_STOP) | BIT((s32)VIO_VIDEO_REBUFS))) == 0u) {
		vio_err("[%s][C%d] %s: invalid QUERYBUF is requested(0x%llX)", vctx->name,
			vctx->ctx_id, __func__, vctx->state);
		return -EINVAL;
	}

	ret = vpf_subdev_querybuf(vctx->vdev, info);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Query frame buffers which alloced by driver;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_querybuf(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret;
	size_t copy_ret;
	struct vbuf_group_info vgroup_info;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&vgroup_info, (void __user *)arg, sizeof(struct vbuf_group_info));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vpf_querybuf(vctx, &vgroup_info);
	if (ret < 0) {
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)&vgroup_info, sizeof(struct vbuf_group_info));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_s_ctrl of ip driver to set extra configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_s_ctrl(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct vpf_ext_ctrl ext_ctrl;
	struct vpf_device *vdevice;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&ext_ctrl, (void __user *)arg, sizeof(struct vpf_ext_ctrl));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ext_ctrl.arg = mmap_handle(NULL, (size_t)ext_ctrl.shm_buf.size, PROT_READ | PROT_WRITE, MAP_SHARED, ext_ctrl.shm_buf.handle, 0);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (ext_ctrl.arg == MAP_FAILED) {
			vio_err("[%s] %s: failed to mmap handle %ld\n", vctx->name, __func__, ext_ctrl.shm_buf.handle);
			return -EFAULT;
		}
	}
#endif

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_s_ctrl != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret = vdevice->vps_ops->video_s_ctrl(vctx, ext_ctrl.id, (unsigned long)ext_ctrl.arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

err:
#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[cert_exp34_c_violation:SUPPRESS]
		munmap(ext_ctrl.arg, (size_t)ext_ctrl.shm_buf.size);
	}
#endif
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_g_ctrl of ip driver to get extra configuration;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_g_ctrl(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct vpf_ext_ctrl ext_ctrl;
	struct vpf_device *vdevice;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&ext_ctrl, (void __user *)arg, sizeof(struct vpf_ext_ctrl));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ext_ctrl.arg = mmap_handle(NULL, (size_t)ext_ctrl.shm_buf.size, PROT_READ | PROT_WRITE, MAP_SHARED, ext_ctrl.shm_buf.handle, 0);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (ext_ctrl.arg == MAP_FAILED) {
			vio_err("[%s] %s: failed to mmap handle %ld\n", vctx->name, __func__, ext_ctrl.shm_buf.handle);
			return -EFAULT;
		}
	}
#endif

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_g_ctrl != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		ret = vdevice->vps_ops->video_g_ctrl(vctx, ext_ctrl.id, (unsigned long)ext_ctrl.arg);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);
err:
#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[cert_exp34_c_violation:SUPPRESS]
		munmap(ext_ctrl.arg, (size_t)ext_ctrl.shm_buf.size);
	}
#endif
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Get debug information when timeout;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_dbg_ctrl(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct vpf_ext_ctrl ext_ctrl;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&ext_ctrl, (void __user *)arg, sizeof(struct vpf_ext_ctrl));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n", vctx->name, __func__, copy_ret);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ext_ctrl.arg = mmap_handle(NULL, (size_t)ext_ctrl.shm_buf.size, PROT_READ | PROT_WRITE, MAP_SHARED, ext_ctrl.shm_buf.handle, 0);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (ext_ctrl.arg == MAP_FAILED) {
			vio_err("[%s] %s: failed to mmap handle %ld\n", vctx->name, __func__, ext_ctrl.shm_buf.handle);
			return -EFAULT;
		}
	}
#endif
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	//coverity[cert_exp34_c_violation:SUPPRESS]
	ret = vio_debug_ctrl(vctx, ext_ctrl.id, (unsigned long)ext_ctrl.arg);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

err:
#if defined __QNX__
	if (ext_ctrl.shm_buf.size > 0) {
		//coverity[cert_exp34_c_violation:SUPPRESS]
		munmap(ext_ctrl.arg, (size_t)ext_ctrl.shm_buf.size);
	}
#endif
	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Bind vio chain automatically or by pipeline id;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_bind_pipeline(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret;
	size_t copy_ret;
	u32 flow_id = 0;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&flow_id, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from user, ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vctx->device;
	if ((flow_id >> 8u & PIPELINE_MAGIC_MASK) == PIPELINE_MAGIC_NUM) {
		flow_id = flow_id & 0xffu;
		ret = vpf_bind_chain_with_flowid(&vpf_dev->vcore, flow_id);
	} else if ((flow_id >> 8u & PIPELINE_MAGIC_MASK) == PIPELINE_RESERVED_MAGIC_NUM) {
		//Allocate from the reserved flow id
		ret = vpf_bind_chain(&vpf_dev->vcore, &flow_id, VIO_MAX_STREAM - VIO_FLOW_ID_RESERVED, VIO_MAX_STREAM);
	} else {
		ret = vpf_bind_chain(&vpf_dev->vcore, &flow_id, 0, VIO_MAX_STREAM - VIO_FLOW_ID_RESERVED);
	}
	if (ret < 0)
		return ret;

	vctx->ctx_id = flow_id;
	vctx->flow_id = flow_id;
	//coverity[misra_c_2012_directive_4_14_violation], ## violation reason SYSSW_V_4.14_01
	ret = vio_chain_init(&vpf_dev->vcore.vchain[flow_id], flow_id);
	if (ret < 0)
		return ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, &flow_id, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to app, ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Bind previous vio node output channel to current vio node input channel;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_bind_vnode(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	u32 bind_flag = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&bind_flag, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from app ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vpf_bind_vnode(vctx, bind_flag);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Unbind previous vio node output channel to current vio node input channel;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_unbind_vnode(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	u32 bind_flag = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&bind_flag, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy from app ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vpf_unbind_vnode(vctx, bind_flag);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Unbind previous vio node output channel to current vio node input channel;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 static s32 vpf_video_get_camsys_info(struct vio_video_ctx *vctx, unsigned long arg)
 {
	size_t copy_ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, vio_get_camsys_info(), sizeof(struct camsys_ip_info));

	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to app, ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EINVAL;
	}
	return 0;
 }

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief debug information when timeout;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_check_hw_status(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->video_check_hw_status != NULL)
		ret = vdevice->vps_ops->video_check_hw_status(vctx);

	vio_info("[%s][C%d] %s: ret = %d\n", vctx->name, vctx->ctx_id, __func__, ret);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_error_callback of ip driver to get error event information;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_video_event_cb(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct vio_event vevent;
	struct vpf_device *vdevice;

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops == NULL || vdevice->vps_ops->video_error_callback == NULL) {
		vio_err("[%s] %s: not support error callback", vctx->name, __func__);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&vevent, (void __user *) arg, sizeof(vevent));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: copy_from_user failed, ret(%ld)",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	ret = vdevice->vps_ops->video_error_callback(vctx, &vevent);
	if (ret < 0) {
		vio_err("[%s][C%d] %s: ret = %d\n", vctx->name, vctx->ctx_id, __func__, ret);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, &vevent, sizeof(vevent));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: failed to copy to app, ret = %ld\n",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vio_dbg("[%s][C%d] %s\n", vctx->name, vctx->ctx_id, __func__);

	return 0;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Call video_error_callback of ip driver to get error event information;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_video_set_event_filter(struct vio_video_ctx *vctx, unsigned long arg)
{
	size_t copy_ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&vctx->event_fliter, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("[%s] %s: copy_from_user failed, ret(%ld)",
			vctx->name, __func__, copy_ret);
		return -EFAULT;
	}

	vio_info("[%s][C%d] %s\n", vctx->name, vctx->ctx_id, __func__);

	return 0;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Flush all frame from complete queue;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vpf_flush_com_frame(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u64 flags = 0;
	osal_list_head_t *done_list;
	struct vio_framemgr *framemgr;
	struct vio_node *vnode;
	struct vio_frame *frame;

	if (vctx->id == VNODE_ID_SRC) {
		vio_info("%s: src node don't need flush", __func__);
		return ret;
	}

	framemgr = vctx->vdev->cur_fmgr;
	vnode = vctx->vdev->vnode;
	done_list = &framemgr->queued_list[FS_COMPLETE];
	vio_dbg("[%s][S%d] %s event = %d\n",
		vctx->name, vnode->flow_id, __func__, vctx->event);

	vio_e_barrier_irqs(framemgr, flags);
	while (osal_list_empty(done_list) == 0) {
		frame = peek_frame(framemgr, FS_COMPLETE);
		if (frame == NULL)
			break;

		vio_dbg("[%s][S%d][F%d] %s: frameid %d\n", vctx->name, vnode->flow_id,
			frame->index, __func__, frame->frameinfo.frameid.frame_id);
		vio_drop_calculate(&vctx->vdev->fdebug, USER_DROP, &frame->frameinfo.frameid);
		trans_frame(framemgr, frame, FS_REQUEST);
		if ((vnode->leader == 1u) && (vctx->vdev->leader == 1u))
			vio_group_start_trigger(vnode, frame);
	}
	vctx->event = VIO_FRAME_NONE;
	vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/

	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief vpf ioctl function;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] cmd: ioctl command;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_05
s32 vpf_manager_ioctl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
    s32 ret = 0;

	switch (cmd) {
		case VIO_IOC_BIND_CTX:
			ret = vpf_video_bind_context(vctx, arg);
			break;
		case VIO_IOC_SET_ATTR:
			ret = vpf_video_set_init_attr(vctx, arg);
			break;
		case VIO_IOC_GET_ATTR:
			ret = vpf_video_get_init_attr(vctx, arg);
			break;
		case VIO_IOC_SET_ATTR_EX:
			ret = vpf_video_set_attr_ex(vctx, arg);
			break;
		case VIO_IOC_GET_ATTR_EX:
			ret = vpf_video_get_attr_ex(vctx, arg);
			break;
		case VIO_IOC_SET_ICH_ATTR:
			ret = vpf_video_set_ichn_attr(vctx, arg);
			break;
		case VIO_IOC_GET_ICH_ATTR:
			ret = vpf_video_get_ichn_attr(vctx, arg);
			break;
		case VIO_IOC_SET_OCH_ATTR:
			ret = vpf_video_set_ochn_attr(vctx, arg);
			break;
		case VIO_IOC_GET_OCH_ATTR:
			ret = vpf_video_get_ochn_attr(vctx, arg);
			break;
		case VIO_IOC_QUERYBUF:
			ret = vpf_video_querybuf(vctx, arg);
			break;
		case VIO_IOC_REQBUFS:
			ret = vpf_video_reqbufs(vctx, arg);
			break;
		case VIO_IOC_START:
			ret = vpf_video_start(vctx);
			break;
		case VIO_IOC_STOP:
			ret = vpf_video_stop(vctx);
			break;
		case VIO_IOC_DQBUF:
			ret = vpf_video_dqbuf(vctx, arg);
			break;
		case VIO_IOC_QBUF:
			ret = vpf_video_qbuf(vctx, arg);
			break;
		case VIO_IOC_SET_CTRL:
			ret = vpf_video_s_ctrl(vctx, arg);
			break;
		case VIO_IOC_GET_CTRL:
			ret = vpf_video_g_ctrl(vctx, arg);
			break;
		case VIO_IOC_FLUSH_FRAME:
			ret = vpf_flush_com_frame(vctx);
			break;
		case VIO_IOC_SET_OCH_ATTR_EX:
			ret = vpf_video_set_ochn_attr_ex(vctx, arg);
			break;
		case VIO_IOC_SET_ICH_ATTR_EX:
			ret = vpf_video_set_ichn_attr_ex(vctx, arg);
			break;
		case VIO_IOC_SET_INTER_ATTR:
			ret = vpf_video_set_inter_attr(vctx, arg);
			break;
		case VIO_IOC_GET_VERSION:
			ret = vpf_video_get_version(vctx, arg);
			break;
		case VIO_IOC_CHK_HW_STATUS:
			ret = vpf_video_check_hw_status(vctx);
			break;
		case VIO_IOC_EVENT_CB:
			ret = vpf_video_event_cb(vctx, arg);
			break;
		case VIO_IOC_EVENT_FILTER:
			ret = vpf_video_set_event_filter(vctx, arg);
			break;
		case VIO_IOC_DBG_CTRL:
			ret = vpf_video_dbg_ctrl(vctx, arg);
			break;
		/* operation only for flow node */
		case VIO_IOC_BIND_FLOW:
			ret = vpf_video_bind_pipeline(vctx, arg);
			break;
		case VIO_IOC_ADD_NODE:
			ret = vpf_video_add_vnode(vctx, arg);
			break;
		case VIO_IOC_DEL_NODE:
			ret = vpf_video_del_vnode(vctx, arg);
			break;
		case VIO_IOC_BIND_NODE:
			ret = vpf_video_bind_vnode(vctx, arg);
			break;
		case VIO_IOC_UNBIND_NODE:
			ret = vpf_video_unbind_vnode(vctx, arg);
			break;
		case VIO_IOC_SYS_INFO:
			ret = vpf_video_get_camsys_info(vctx, arg);
			break;
		default:
			vio_err("%s wrong command 0x%x\n", __func__, cmd);
			ret = -EFAULT;
			break;
	}

    return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Close function of /device/flow;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vpf_subdev_close(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u32 flow_id = 0;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_core *vcore;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vctx->device;
	vcore = &vpf_dev->vcore;
	flow_id = vctx->flow_id;

	osal_atomic_dec(&vpf_dev->open_cnt);
	osal_mutex_lock(&vcore->mlock);
	if (flow_id < VIO_MAX_STREAM)
		osal_clear_bit((u32)VIO_CHAIN_OPEN, &vcore->vchain[flow_id].state);
	osal_mutex_unlock(&vcore->mlock);
	vio_info("[%s][S%d] %s: done\n", vctx->name, vctx->flow_id, __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Open function of /device/flow;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vpf_subdev_open(struct vio_video_ctx *vctx)
{
	u32 i;
	s32 ret = 0;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vctx->device;
	osal_mutex_lock(&vpf_dev->mlock);
	if (osal_atomic_inc_return(&vpf_dev->open_cnt) == 1) {
		for (i = 0; i < VIO_MAX_STREAM; i++) {
			vpf_dev->vcore.vchain[i].debug_info_size = 0u;
			vpf_dev->vcore.vchain[i].path_info_size = 0u;
		}
	}

	osal_mutex_unlock(&vpf_dev->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get vpf verison;
 * @param[in] *version: point to struct vio_version_info instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vpf_subdev_get_version(struct vio_version_info *version)
{
	s32 ret = 0;

	(void)memcpy(version, &g_vpf_version, sizeof(struct vio_version_info));
	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call close of ip driver to do close operation;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vpf_device_close(struct vio_video_ctx *vctx)
{
    s32 ret = 0;
	struct vpf_device *vdevice;

	vpf_vdev_close(vctx->vdev);

	vdevice = vctx->vdevice;
	if (vdevice->vps_ops != NULL && vdevice->vps_ops->close != NULL) {
		ret = vdevice->vps_ops->close(vctx);
		if (ret < 0)
			vio_err("[%s] %s: vpf_dev close error(%d)\n", vctx->name, __func__, ret);
	}

	vctx->state = BIT((s32)VIO_VIDEO_CLOSE);

	vpf_vdev_free_resource(vctx->vdev);
	vpf_vctx_unbind_vdev(vctx);
	vpf_free_ctx_id(vctx);

	(void)vio_hw_resource_put(vdevice->vresource);

	vio_info("[%s] %s: done\n", vctx->name, __func__);

    return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Call open of ip driver to do open operation;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vpf_device_open(struct vio_video_ctx *vctx, struct vpf_device *vdevice)
{
    s32 ret = 0;
	struct hobot_vpf_dev *vpf_dev;

	vctx->id = vdevice->vid;
	vctx->device = vdevice->ip_dev;
	vctx->vdevice = vdevice;
	vctx->name = vdevice->name;
	vctx->flow_id = INVALID_FLOW_ID;
	vctx->ctx_id = INVALID_CTX_ID;
	vctx->ctx_index = INVALID_CTX_INDEX;

	vpf_dev = vpf_get_drvdata();
	ret = vio_hw_resource_get(vdevice->vresource);
	if (ret < 0) {
		vio_err("[%s] %s: vpf_hw_resource_get failed(%d)\n", vctx->name, __func__, ret);
		return ret;
	}

	if (vdevice->vps_ops != NULL && vdevice->vps_ops->open != NULL) {
		ret = vdevice->vps_ops->open(vctx);
		if (ret < 0)
			vio_err("[%s] %s: vdevice open error(%d)\n", vctx->name, __func__, ret);
	}

	osal_waitqueue_init(&vctx->done_wq);
	vctx->state = BIT(VIO_VIDEO_OPEN);
	vio_info("[%s] %s: done\n", vctx->name, __func__);

    return ret;
}
