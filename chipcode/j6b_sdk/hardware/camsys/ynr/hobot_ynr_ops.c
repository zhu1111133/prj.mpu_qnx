/**
 * @file: hobot_ynr_ops.c
 * @
 * @NO{S09E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "hobot_ynr_ops.h"
#include "hobot_ynr_hw_reg.h"
#include "vio_node_api.h"

#ifdef __linux__
#include <linux/delay.h>
#endif

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief framemgr status display
 * @param[in] ctx_id: Context ID
 * @param[in] func: Function name
 * @param[in] ctx_id: Context ID
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void ynr_framemgr_print(u32 ctx_id, const char* func, const struct vio_framemgr *framemgr)
{
	if (framemgr != NULL)
		ynr_dbg("[C%d][%s] %s FRM(Free: %d; Request:%d; Process:%d; Complete:%d; Used:%d)\n",
			ctx_id, framemgr->name, func, framemgr->queued_count[FS_FREE],
			framemgr->queued_count[FS_REQUEST], framemgr->queued_count[FS_PROCESS],
			framemgr->queued_count[FS_COMPLETE], framemgr->queued_count[FS_USED]);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief sub-device close
 * @param[in] vdev: video sub-device
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void ynr_subdev_close(struct vio_subdev *vdev)
{
	struct hobot_ynr_subdev *subdev = NULL;
	struct hobot_ynr_dev *ynr = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;

	if (osal_atomic_read(&vdev->refcount) == 0 &&
		vdev->id == VNODE_ID_SRC && subdev->shd_idx < MAX_YNR_SHD_IDX)
		osal_clear_bit((u32)YNR_SHADOW_GROUP0 + (u32)subdev->shd_idx, &ynr->state);
	subdev->ref_deviation_num = YNR_REF_FRAME_DEVIATION_DEFAULT;
	subdev->lost_ref_cnt = YNR_REF_FRAME_DEVIATION_DEFAULT;
	subdev->shd_idx = YNR_SHADOW_INVALID_VALUE;
	subdev->remote_vdev = NULL;
	memset(subdev->ynr_cfg, 0, sizeof(struct ynr_config));
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief sub-device close
 * @param[in] *vctx: Video Context
 * @param[in] rst_en: Reset switch
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 ynr_open(struct vio_video_ctx *vctx, u32 rst_en)
{
	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)vctx->device;

	osal_mutex_lock(&ynr->mlock);
	if (osal_atomic_inc_return(&ynr->open_cnt) == 1) {
		if (rst_en == 1u) {
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pix");
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pa");
		}
		ynr->base_cfg.work_mode = (u32)INVALD_YNR_MODE;
		ynr->base_cfg.hbnk_min = YNR_HW_DEFAULT_BLANK;
		ynr->base_cfg.vbnk_min = YNR_HW_DEFAULT_BLANK;
		ynr->base_cfg.hw_time_out = YNR_HW_DEFAULT_TIMEOUT;
		ynr->state = 0;
		osal_atomic_set(&ynr->nr3d_en_cnt, 0);
		//开中断
		ynr_hw_clear_irq_status(ynr->base_reg, 0xFFFFFF);
#if defined(YNR_IRQ_OPTIMIZE) && defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		ynr_hw_set_irq_en(ynr->base_reg, (u32)YNR_INT_ENABLE_VAL_IRQ_OPTIMIZE);
#else
		ynr_hw_set_irq_en(ynr->base_reg, (u32)YNR_INT_ENABLE_VAL);
#endif
		//开fusa
		if (ynr->stl != NULL && ynr->stl->hobot_ynr_fusa_enable != NULL)
			ynr->stl->hobot_ynr_fusa_enable(ynr->stl, true);
		ynr_fifo_dma_ch_en(ynr->base_reg, 1);
		memset(ynr->ctx_id_map, 0xff, YNR_MAX_STREAM);
		osal_enable_irq((u32)ynr->irq);
	}
	osal_mutex_unlock(&ynr->mlock);
	ynr_info("[C%d] ynr was opened %d times", vctx->ctx_id, osal_atomic_read(&ynr->open_cnt));
	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr device close
 * @param[in] *vctx: Video Context
 * @param[in] rst_en: Reset switch
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 ynr_close(struct vio_video_ctx *vctx, u32 rst_en)
{
	s32 ret = 0;
	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)vctx->device;

	osal_mutex_lock(&ynr->mlock);
	if ((vctx->state & (u32)BIT(VIO_VIDEO_OPEN)) == 0u) {
		ynr_subdev_close(vctx->vdev);
	}

	if (osal_atomic_dec_return(&ynr->open_cnt) == 0) {
		osal_disable_irq((u32)ynr->irq);
		ynr_fifo_dma_ch_en(ynr->base_reg, 0);
		ynr_hw_set_irq_en(ynr->base_reg, 0);
		ynr_hw_set_base_ctrl(ynr->base_reg, (u32)YNR_MODE_OFFLINE,
							 ynr->base_cfg.vbnk_min, ynr->base_cfg.hbnk_min);
		if (ynr->stl != NULL && ynr->stl->hobot_ynr_fusa_enable != NULL)
			ynr->stl->hobot_ynr_fusa_enable(ynr->stl, false);
		if (rst_en == 1u) {
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pix");
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pa");
		}
		osal_atomic_set(&ynr->nr3d_en_cnt, 0);
	}
	osal_mutex_unlock(&ynr->mlock);

	ynr_info("[C%d] ynr was opened %d times, en_status = %#x, state = %lld\n", vctx->ctx_id,
			osal_atomic_read(&ynr->open_cnt), ynr_hw_get_int_ctrl_status(ynr->base_reg), ynr->state);
	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr shares his buffer
 * @param[in] *ref_subdev: Subdevice of the reference frame
 * @param[in] *dst_subdev: Target sub-device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 ynr_share_buf(struct hobot_ynr_subdev *ref_subdev, struct hobot_ynr_subdev *dst_subdev)
{
	s32 ret = 0;

	if(ref_subdev->remote_vdev == NULL) {
		ret = vio_framemgr_share_buf(dst_subdev->vdev.cur_fmgr, ref_subdev->vdev.cur_fmgr, ref_subdev->vdev.iommu_dev);
		if (ret < 0) {
			ynr_err("[C%d]: vio_framemgr_share_buf failed(%d)\n", ref_subdev->ctx_id, ret);
			return ret;
		}
		ref_subdev->remote_vdev = &dst_subdev->vdev;
		ynr_dbg("[C%d] done", ref_subdev->ctx_id);
	}
	return 0;
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief ynr starts working
 * @param[in] *vctx: vio video context
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
s32 ynr_start(struct vio_video_ctx *vctx)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_subdev *vdev = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	struct ynr_init_attr *attr;

	if (vctx->id != VNODE_ID_SRC)
		return 0;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;
	attr = &subdev->ynr_cfg->attr;

	osal_mutex_lock(&ynr->mlock);
	/* base reg configure */
	osal_set_bit((u32)YNR_HW_PASSTHRU_RUN, &ynr->state);

	if ((osal_test_bit((u32)YNR_REUSE_SHADOW0, &ynr->state) == false || subdev->shd_idx != 0u)) {
		ynr_hw_set_img_size(ynr->base_reg, subdev->shd_idx, attr->width, attr->height);
		ynr_hw_shd_mod_en(ynr->base_reg, subdev->shd_idx, attr->nr2d_en, attr->nr3d_en);
	}

	ynr_hw_set_timeout(ynr->base_reg, ynr->base_cfg.hw_time_out);
	osal_mutex_unlock(&ynr->mlock);
	if (attr->dma_output_en == 1u && attr->debug_en == 0u)
		ynr_share_buf(&ynr->ref_subdev[subdev->ctx_id], &ynr->dst_subdev[subdev->ctx_id]);

	ynr->ref_subdev[vctx->ctx_id].lost_ref_cnt = ynr->ref_subdev[vctx->ctx_id].ref_deviation_num;
	if (ynr->base_cfg.work_mode != (u32)YNR_MODE_OFFLINE &&
		vdev->leader == 1u && vdev->vnode->leader == 1u)
		vdev->vnode->frame_work(vdev->vnode);

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Check the status of ynr exit
 * @param[in] *vctx: vio video context
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void ynr_check_exit_state(struct hobot_ynr_dev *ynr, u32 ctx_id)
{
	s32 cnt = TIMEOUT_CNT;

	while (cnt > 0) {
		if ((u32)osal_atomic_read(&ynr->ctx_id) != ctx_id || ynr->irq_status == 0u)
			break;
		osal_msleep(MSLEEP_TIME);	//5ms
		cnt--;
	}
	ynr_info("[C%d] cnt %d ynr->irq_status = %d\n", ctx_id,
			cnt, ynr->irq_status);
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Stop ynr from working
 * @param[in] *vctx: vio video context
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 ynr_stop(struct vio_video_ctx *vctx)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct vio_subdev *vdev = NULL;
	struct hobot_ynr_subdev *subdev = NULL;

	if (vctx->id != VNODE_ID_SRC)
		return 0;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;

	osal_mutex_lock(&ynr->mlock);
	ynr_check_exit_state(ynr, vctx->ctx_id);

	osal_clear_bit((u32)YNR_HW_PASSTHRU_RUN, &ynr->state);

	ynr_check_exit_state(ynr, vctx->ctx_id);
	osal_mutex_unlock(&ynr->mlock);

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Set up basic configuration of ynr
 * @param[in] *vctx: vio video context
 * @param[in] *attr: ynr configuration attribute parameters
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 ynr_set_base_cfg(struct hobot_ynr_dev *ynr, struct ynr_init_attr *attr)
{
	s32 ret = 0;

	osal_mutex_lock(&ynr->mlock);
	if (ynr->base_cfg.work_mode == (u32)INVALD_YNR_MODE) {
		ynr->base_cfg.work_mode = attr->work_mode;
		ynr_hw_set_base_ctrl(ynr->base_reg, ynr->base_cfg.work_mode,
						ynr->base_cfg.vbnk_min, ynr->base_cfg.hbnk_min);
	} else {
		if (ynr->base_cfg.work_mode != attr->work_mode)
			ret = -EINVAL;
	}
	osal_mutex_unlock(&ynr->mlock);

	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr checks the shadow register group number
 * @param[in] *ynr: ynr device
 * @param[in] *idx: shadow index
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 ynr_check_shd_idx(struct hobot_ynr_dev *ynr, u32 idx)
{
	s32 ret = 0;
	u64 flags;

	vio_e_barrier_irqs(ynr, flags);/*PRQA S 2996*/
	if (!osal_test_bit((u32)YNR_SHADOW_GROUP0 + idx, &ynr->state))
		osal_set_bit((u32)YNR_SHADOW_GROUP0 + idx, &ynr->state);
	else
		ret = -EFAULT;
	vio_x_barrier_irqr(ynr, flags);/*PRQA S 2996*/

	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Allocate a set of shadow registers
 * @param[in] *ynr: ynr device
 * @param[in] *subdev: sub-device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 ynr_alloc_shd_idx(struct hobot_ynr_dev * ynr, struct hobot_ynr_subdev *subdev)
{
	u32 i;
	s32 ret = 0;
	u32 shadow_maximum;
	u32 slot_id;
	struct vio_subdev *vdev;
	struct vio_node *vnode;

	vdev = &subdev->vdev;
	vnode = vdev->vnode;
	ynr = subdev->ynr;
	slot_id = subdev->ynr_cfg->attr.slot_id;

	shadow_maximum = YNR_SHADOW_MAX_NUM;
	if (ynr->base_cfg.work_mode != (u32)YNR_MODE_TDMF) {
		for (i = 0; i < shadow_maximum; i++) {
			ret = ynr_check_shd_idx(ynr, i);
			if (ret == 0) {
				subdev->shd_idx = (u8)i;
				break;
			}
		}
		if (i == shadow_maximum) {
			subdev->shd_idx = 0;
			osal_set_bit((u32)YNR_REUSE_SHADOW0, &ynr->state);
			ret = 0;
		}
	} else {
		if (slot_id >= MAX_YNR_SHD_IDX) {
			ynr_err("slot_id %d should be [0-%d)\n", slot_id, MAX_YNR_SHD_IDX);
			return -EINVAL;
		}
		ret = ynr_check_shd_idx(ynr, slot_id);
		if (ret < 0) {
			ynr_err("slot_id %d repeat\n", slot_id);
			return ret;
		}
		ynr->ctx_id_map[slot_id] = (u8)vnode->ctx_id;
		subdev->shd_idx = slot_id;
	}

	ynr_info("[%s][C%d] shadow index = %d\n",
		vnode->name, vnode->ctx_id, subdev->shd_idx);
	return ret;
}

/**
 * @NO{S09E01C01I}
 * @ASIL{B}
 * @brief Setting video properties
 * @param[in] *vctx: Video Context
 * @param[in] arg: sub-device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
s32 ynr_video_set_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	u64 copy_ret = 0;
	struct vio_node *vnode = NULL;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	struct vio_subdev *vdev = NULL;
	u32 ctx_id = 0;
	//struct vio_framemgr *fmgr;
	//u32 i;
	s32 ret = 0;
	bool disable_frame_crc;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	ctx_id = vctx->ctx_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	if (vctx->id == VNODE_ID_SRC) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
		copy_ret = osal_copy_from_app(&subdev->ynr_cfg->attr, (void __user *)arg, sizeof(struct ynr_init_attr));
		if (copy_ret != 0u) {
			ynr_err("[C%d] failed to copy from user, ret = %lld", ctx_id, copy_ret);
			return -EFAULT;
		}
		ynr_info("in_stride[0] = %d, in_stride[1] = %d", subdev->ynr_cfg->attr.in_stride[0], subdev->ynr_cfg->attr.in_stride[1]);
		ret = ynr_set_base_cfg(ynr, &subdev->ynr_cfg->attr);
		if (ret < 0)
			return ret;
		ret = ynr_alloc_shd_idx(ynr, subdev);

		ynr->ref_subdev[ctx_id].shd_idx = subdev->shd_idx;
		ynr->ref_subdev[ctx_id].next_nr3d_en = subdev->ynr_cfg->attr.nr3d_en;
		if (ynr->base_cfg.work_mode != (u32)YNR_MODE_MANUAL)
			vnode->leader = 1;
		if (subdev->ynr_cfg->attr.nr3d_en == 1u) {
			osal_set_bit((u32)VIO_NODE_DMA_OUTPUT, &vnode->state);
			disable_frame_crc = (osal_atomic_inc_return(&ynr->nr3d_en_cnt) > YNR_FRAME_CRC_ENABLE_CNT || subdev->ynr_cfg->attr.debug_en == 1u);
			if (disable_frame_crc == true && ynr->stl != NULL &&
				ynr->stl->hobot_ynr_framecrc_enable != NULL) {
					ynr->stl->hobot_ynr_framecrc_enable(ynr->stl, false);
			}
		}
#if defined(YNR_IRQ_OPTIMIZE) && defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if ((subdev->ynr_cfg->attr.nr_static_switch  & 0x2) != 0u)
			ynr_hw_set_irq_en(ynr->base_reg, (u32)YNR_INT_ENABLE_VAL);
#endif
		vdev->leader = 1;
		ynr_info("[C%d][%s] nr3d_en = %d, nr_static_switch = %d, work_mode = %d, nr3d_en_cnt = %d\n",
			ctx_id, vctx->name, subdev->ynr_cfg->attr.nr3d_en,
			subdev->ynr_cfg->attr.nr_static_switch, ynr->base_cfg.work_mode,
			osal_atomic_read(&ynr->nr3d_en_cnt));
	}

	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Reference value clear
 * @param[in] *ref_subdev: Reference frame subdevice
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ynr_ref_clear(struct hobot_ynr_subdev *ref_subdev)
{
	u64 flags = 0;
	s32 i;
	s32 ret;
	struct vio_framemgr *ref_framemgr, *dst_framemgr;
	struct vio_frame *frame, *temp;

	ref_framemgr = ref_subdev->vdev.cur_fmgr;

	vio_e_barrier_irqs(ref_framemgr, flags);/*PRQA S 2996*/
	for (i = (s32)FS_USED; i > (s32)FS_FREE; i--) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(frame, temp, &ref_framemgr->queued_list[i], list) {/*PRQA S 2810,2741,0497*/
			frame->dispatch_cnt = 0;
			ret = trans_frame(ref_framemgr, frame, FS_FREE);
			if (ret < 0)
				ynr_err("failed\n");
		}
	}
	vio_x_barrier_irqr(ref_framemgr, flags);/*PRQA S 2996*/
	ynr_framemgr_print(ref_subdev->ctx_id, __func__, ref_framemgr);

	if (ref_subdev->remote_vdev != NULL) {
		dst_framemgr = &ref_subdev->remote_vdev->framemgr;
		vio_e_barrier_irqs(dst_framemgr, flags);/*PRQA S 2996*/
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(frame, temp, &dst_framemgr->queued_list[FS_USED], list) {
			frame->dispatch_cnt = 0;
			ret = trans_frame(dst_framemgr, frame, FS_REQUEST);
			if (ret < 0)
				ynr_err("failed\n");
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(frame, temp, &dst_framemgr->queued_list[FS_PROCESS], list) {
			frame->dispatch_cnt = 0;
		}
		vio_x_barrier_irqr(dst_framemgr, flags);/*PRQA S 2996*/
		ynr_framemgr_print(ref_subdev->ctx_id, __func__, dst_framemgr);
	}

	ynr_info("clear ref framemgr done\n");
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Reference frame exchange
 * @param[in] *ref_subdev: Reference frame subdevice
 * @param[in] *frame: frame
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ynr_ref_frame_swap(struct hobot_ynr_subdev *ref_subdev, struct vio_frame *frame)
{
	u64 flags = 0;
	struct vio_frame *used_frame;
	struct vio_framemgr *ref_framemgr;
	struct hobot_ynr_dev *ynr;
	struct vio_node *vnode = NULL;

	vnode = ref_subdev->vdev.vnode;
	ynr = ref_subdev->ynr;
	ref_framemgr = ref_subdev->vdev.cur_fmgr;

	if (ref_subdev->is_first_frame != 1u) {
		vio_e_barrier_irqs(ref_framemgr, flags);/*PRQA S 2996*/
		used_frame = peek_frame(ref_framemgr, FS_COMPLETE);
		if (used_frame != NULL) {
			trans_frame(ref_framemgr, used_frame, FS_USED);
			vio_x_barrier_irqr(ref_framemgr, flags);/*PRQA S 2996*/
			if (ref_subdev->remote_vdev != NULL)
				vio_subdev_qbuf(ref_subdev->remote_vdev, &used_frame->frameinfo);
			ynr_dbg("[C%d] old_frame, bufferindex = %d\n",
					ref_subdev->ctx_id, used_frame->frameinfo.bufferindex);
		} else{
			vio_x_barrier_irqr(ref_framemgr, flags);/*PRQA S 2996*/
		}
	}

	if (ref_subdev->ynr_cfg->attr.debug_en == 1u)
		vio_set_hw_free(vnode);

	ref_subdev->lost_ref_cnt = 0;
	ynr_dbg("[C%d] is_first_frame = %u\n", ref_subdev->ctx_id, ref_subdev->is_first_frame);
	if (ynr->base_cfg.work_mode != (u32)YNR_MODE_OFFLINE && vnode->leader == 1u)
		vnode->frame_work(vnode);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Check the reference frame ID
 * @param[in] *vnode: vio node
 * @param[in] *frame: frame
 * @param[in] ref_deviation_num: Reference frame data
 * @param[out] None
 * @retval "= 1": success
 * @retval "= 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline bool check_ref_frameid(struct vio_node *vnode, struct vio_frame *frame, u32 ref_deviation_num)
{
	ynr_dbg("cur frameid = %u, ref frameid = %u, ref_deviation_num = %u\n",
			vnode->frameid.frame_id, frame->frameinfo.frameid.frame_id, ref_deviation_num);
	return (vnode->frameid.frame_id - frame->frameinfo.frameid.frame_id) <= ref_deviation_num;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Reference frame configuration
 * @param[in] *vdev: vio device
 * @param[in] shd_idx: Shadow registers index
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ynr_set_ref_subdev_config(struct vio_subdev *vdev, u32 shd_idx)
{
	u64 flags = 0;
	//u32 frameid__diff = 0;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	struct vio_framemgr *framemgr = NULL;
	struct vio_frame *frame = NULL;
	struct vio_node *vnode = NULL;
	struct ynr_init_attr *attr;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;
	framemgr = vdev->cur_fmgr;
	attr = &subdev->ynr_cfg->attr;


	if (subdev->lost_ref_cnt >= subdev->ref_deviation_num) {
		ynr_hw_shd_first_frame(ynr->base_reg, shd_idx);
		subdev->is_first_frame = 1;
	} else {
		vio_e_barrier_irqs(framemgr, flags);
		frame = peek_frame(framemgr, FS_REQUEST);
		if (frame == NULL)
			frame = peek_frame(framemgr, FS_COMPLETE);
		if (frame != NULL && check_ref_frameid(vnode, frame, subdev->ref_deviation_num)) {
			trans_frame(framemgr, frame, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);
			ynr_hw_shd_cfg_refbuf(ynr->base_reg, shd_idx, frame->vbuf.iommu_paddr[0][0],
								frame->vbuf.iommu_paddr[0][1], attr->in_stride[0],
								attr->in_stride[1]);
			ynr_hw_shd_cfg_inblkbuf(ynr->base_reg, shd_idx, frame->vbuf.iommu_paddr[1][0],
								ALIGN(attr->in_stride[0]/8u*3u, 16));
			ynr_dbg("[C%d] ref shd_idx = %u, iommu_paddr[0][0] = %#x, \
					iommu_paddr[0][1] = %#x, attr.in_stride[0] = %u, \
					in_stride[1] = %u", subdev->ctx_id, shd_idx, frame->vbuf.iommu_paddr[0][0],
					frame->vbuf.iommu_paddr[0][1], subdev->ynr_cfg->attr.in_stride[0],
					subdev->ynr_cfg->attr.in_stride[1]);
			ynr_dbg("[C%d] blk shd_idx = %u, iommu_paddr[1][0] = %#x, \
					in_stride[0] = %u", subdev->ctx_id, shd_idx, frame->vbuf.iommu_paddr[1][0],
					ALIGN(attr->in_stride[0]/8u*3u, 16));
			subdev->is_first_frame = 0;
		} else {
			vio_x_barrier_irqr(framemgr, flags);
			ynr_framemgr_print(subdev->ctx_id, __func__, framemgr);
			ynr_ref_clear(subdev);
			ynr_warn("[C%d] no ready ref frame, shd_idx = %d\n", subdev->ctx_id, shd_idx);
			ynr_hw_shd_first_frame(ynr->base_reg, shd_idx);
			subdev->is_first_frame = 1;
		}
	}
	ynr_dbg("[C%d] is_first_frame = %u\n", subdev->ctx_id, subdev->is_first_frame);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Input sub-device configuration
 * @param[in] *vdev: vio device
 * @param[in] shd_idx: Shadow registers index
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 ynr_set_src_subdev_config(struct vio_subdev *vdev, u32 shd_idx)
{
	s32 ret = 0;
	u64 flags = 0;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	struct vio_framemgr *framemgr = NULL;
	struct vio_frame *frame = NULL;
	struct vio_node *vnode = NULL;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;
	framemgr = vdev->cur_fmgr;

	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_OFFLINE) {
		vio_e_barrier_irqs(framemgr, flags);
		frame = peek_frame(framemgr, FS_REQUEST);
		if (frame != NULL) {
			trans_frame(framemgr, frame, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);
			(void)memcpy(&vnode->frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));
			ynr_hw_shd_cfg_inbuf(ynr->base_reg, shd_idx, frame->vbuf.iommu_paddr[0][0],
								frame->vbuf.iommu_paddr[0][1], subdev->ynr_cfg->attr.in_stride[0],
								subdev->ynr_cfg->attr.in_stride[1]);
			ynr_dbg("[C%d] shd_idx = %u, iommu_paddr[0][0] = %#x, iommu_paddr[0][1] = %#x, in_stride[0] = %u, \
					in_stride[1] = %u\n", subdev->ctx_id, shd_idx, frame->vbuf.iommu_paddr[0][0],
					frame->vbuf.iommu_paddr[0][1], subdev->ynr_cfg->attr.in_stride[0],
					subdev->ynr_cfg->attr.in_stride[1]);
		} else {
			vio_x_barrier_irqr(framemgr, flags);
			ynr_framemgr_print(subdev->ctx_id, __func__, framemgr);
			ret = -1;
			ynr_err("[C%d] has no input frame, shd_idx = %d\n", subdev->ctx_id, shd_idx);
		}
	}
	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Output sub-device configuration
 * @param[in] *vdev: vio device
 * @param[in] shd_idx: Shadow registers index
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 ynr_set_dst_subdev_config(struct vio_subdev *vdev, u32 shd_idx)
{
	s32 ret = 0;
	u64 flags = 0;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	struct vio_framemgr *framemgr = NULL;
	struct vio_frame *frame = NULL;
	struct vio_node *vnode = NULL;
	struct ynr_init_attr *attr;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;
	framemgr = vdev->cur_fmgr;
	attr = &subdev->ynr_cfg->attr;


	if (attr->nr3d_en == 1u) {
		vio_e_barrier_irqs(framemgr, flags);
		frame = peek_frame(framemgr, FS_REQUEST);
		if (frame != NULL) {
			trans_frame(framemgr, frame, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);
			memcpy(&frame->frameinfo.frameid, &vnode->frameid, sizeof(struct frame_id_desc));
			//输出blk
			ynr_hw_shd_cfg_outblkbuf(ynr->base_reg, shd_idx, frame->vbuf.iommu_paddr[1][0],
									ALIGN(attr->width / 8u * 3u, 16));
			if (attr->dma_output_en == 1u)
				ynr_hw_shd_cfg_outbuf(ynr->base_reg, shd_idx, frame->vbuf.iommu_paddr[0][0],
							frame->vbuf.iommu_paddr[0][1], attr->width, attr->width);
			ynr_dbg("[C%d] dst shd_idx = %u, iommu_paddr[0][0] = %#x, iommu_paddr[0][1] = %#x,\
					out_stride[0] = %u, out_stride[1] = %u\n", subdev->ctx_id, shd_idx, frame->vbuf.iommu_paddr[0][0],
					frame->vbuf.iommu_paddr[0][1], attr->width, attr->width);
			ynr_dbg("[C%d] blk shd_idx = %u, iommu_paddr[1][0] = %#x, \
					stride = %u", subdev->ctx_id, shd_idx, frame->vbuf.iommu_paddr[1][0],
					ALIGN(attr->width/8u*3u, 16));
		} else {
			vio_x_barrier_irqr(framemgr, flags);
			ret = -1;
			ynr_framemgr_print(subdev->ctx_id, __func__, framemgr);
			ynr_err("[C%d] has no output frame, shd_idx = %u\n", subdev->ctx_id, shd_idx);
		}

	}
	return ret;
}

static void ynr_update_nr_parameter(struct hobot_ynr_subdev *ref_subdev)
{
	u32 m_choose;
	u32 shd_idx;
	u64 flags;
	struct ynr_init_attr *attr;
	struct hobot_ynr_dev *ynr = NULL;

	ynr = ref_subdev->ynr;
	shd_idx = ref_subdev->shd_idx;
	attr = &ref_subdev->ynr_cfg->attr;

	vio_e_barrier_irqs(ref_subdev, flags);
	attr->nr3d_en = ref_subdev->next_nr3d_en;	//update nr3d switch
	if (attr->nr3d_en == 0u)
		ref_subdev->lost_ref_cnt = ref_subdev->ref_deviation_num;

	if ((osal_test_bit((u32)YNR_REUSE_SHADOW0, &ynr->state) != false && shd_idx == 0u))
		m_choose = YNR_3D_CHOOSE | YNR_2D_CHOOSE;
	else {
		m_choose = (u32)osal_atomic_read(&ref_subdev->shd_updated);
		osal_atomic_set(&ref_subdev->shd_updated, 0);
		//osal_atomic_set(&ref_subdev->shd_updated, ((~m_choose) & osal_atomic_read(&ref_subdev->shd_updated)));
	}
	ynr_hw_shd_flush_lut(ynr->base_reg, shd_idx, (u32*)&ref_subdev->ynr_cfg->shd_cfg, m_choose);
	vio_x_barrier_irqr(ref_subdev, flags);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Frame processing function
 * @param[in] vnode: video node
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void ynr_frame_work(struct vio_node *vnode)
{
	s32 ret;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *ref_subdev;
	struct vio_subdev *vdev = NULL;
	struct ynr_init_attr *attr;
	void __iomem *base_reg = NULL;
	u32 shd_idx = 0;

	//dump_stack();
	vdev = vnode->ich_subdev[1];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	ref_subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = ref_subdev->ynr;
	base_reg = ynr->base_reg;
	shd_idx = ref_subdev->shd_idx;
	attr = &ref_subdev->ynr_cfg->attr;
	osal_atomic_set(&ynr->ctx_id, (s32)vnode->ctx_id);

	if (ynr->stl != NULL && ynr->stl->fusa_err == 1u) {
		ynr->stl->fusa_err = 0;
		ynr_dbg("[C%d] clear fusa status\n", vnode->ctx_id);
	}

	ynr_hw_set_shd_ready(base_reg, 0);
	ynr_hw_set_shd_idx(base_reg, shd_idx);

	ynr_update_nr_parameter(ref_subdev);

	ynr_hw_set_img_size(base_reg, shd_idx, attr->width, attr->height);	//for manual mode over 8 piple and size diff
	ynr_hw_shd_mod_en(base_reg, shd_idx, attr->nr2d_en, attr->nr3d_en);

	ynr_dbg("[C%d] nr2d_en = %u, nr3d_en = %u, nr_static_switch = %#x, frameid = %u\n",
			vnode->ctx_id, attr->nr2d_en, attr->nr3d_en, attr->nr_static_switch, vnode->frameid.frame_id);
	if (attr->nr3d_en == 1u)
		ynr_set_ref_subdev_config(vnode->ich_subdev[1], shd_idx);

	ret = ynr_set_src_subdev_config(vnode->ich_subdev[0], shd_idx);
	if (ret < 0 || ynr_set_dst_subdev_config(vnode->och_subdev[0], shd_idx) < 0)
		return;
	ynr_hw_set_shd_ready(base_reg, 1);
	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_OFFLINE)
		ynr_hw_set_triger_start(ynr->base_reg);

}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Get the context id of the job being run
 * @param[in] *ynr: ynr device
 * @param[out] None
 * @retval "ctx_id": Context ID
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 ynr_get_active_ctxid(struct hobot_ynr_dev *ynr)
{
	u32 ctx_id, slot_id;

	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_TDMF) {
		slot_id = ynr_hw_get_src_tag(ynr->base_reg);
		ctx_id = ynr->ctx_id_map[slot_id];
		osal_atomic_set(&ynr->ctx_id, (s32)ctx_id);
		ynr_dbg("slot_id %d\n", slot_id);
	}
	ctx_id = (u32)osal_atomic_read(&ynr->ctx_id);
	ynr_dbg("ctx_id %u\n", ctx_id);

	return ctx_id;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Get the context id of the job being run
 * @param[in] nr3d_en: 3D noise reduction switch
 * @param[in] dma_output_en: DMA output switch
 * @param[out] None
 * @retval "mask": mask status
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline u32 cal_done_mask(u32 nr3d_en, u32 dma_output_en)
{
	u32 mask = (u32)BIT(YNR_FRAME_END_INT_EN);
	if (nr3d_en == 1u) {
		mask |= (u32)BIT(YNR_DMA_WCH_FRAME_DONE_2_INT_EN);
		if (dma_output_en == 1u)
			mask |= (u32)BIT(YNR_DMA_WCH_FRAME_DONE_1_INT_EN) | (u32)BIT(YNR_DMA_WCH_FRAME_DONE_0_INT_EN);
	}
	return mask;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Shared Reference Frame
 * @param[in] *frame: Frame Information
 * @param[in] *ref_vdev: sub-device
 * @param[in] *attr: Property Set
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void ynr_share_cap_frame(struct vio_frame *frame, struct vio_subdev *ref_vdev)
{
	frame->dispatch_cnt++;
	ynr_dbg("bufferindex = %u, dispatch_cnt= %u\n",
				frame->frameinfo.bufferindex, frame->dispatch_cnt);
	vio_subdev_qbuf(ref_vdev, &frame->frameinfo);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Timeout function enable
 * @param[in] *ynr: ynr Object
 * @param[in] *enable: switch
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void ynr_timeout_enable(struct hobot_ynr_dev *ynr, u32 enable)
{
	ynr_hw_set_timeout_irq_en(ynr->base_reg, enable);
	if (ynr->stl != NULL && ynr->stl->hobot_ynr_time_out_enable != NULL)
		ynr->stl->hobot_ynr_time_out_enable(ynr->stl, enable);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Frame start processing function
 * @param[in] *ynr: ynr Object
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ynr_fstart_handle(struct hobot_ynr_dev *ynr)
{
	u32 ctx_id = 0;
	u64 flags = 0;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct ynr_init_attr * attr;
	struct vio_frame *frame;
	struct hobot_ynr_subdev *dst_subdev, *ref_subdev;
	struct vio_framemgr *dst_fmgr;


	ctx_id = ynr_get_active_ctxid(ynr);
	if (ctx_id >= YNR_MAX_STREAM) {
		ynr_err("invalid ctx_id = %d\n", ctx_id);
		return;
	}

	vnode = &ynr->vnode[ctx_id];
	vdev = vnode->och_subdev[0];
	ref_subdev = &ynr->ref_subdev[ctx_id];
	dst_subdev = &ynr->dst_subdev[ctx_id];
	dst_fmgr = dst_subdev->vdev.cur_fmgr;
	attr = &ynr->src_subdev[ctx_id].ynr_cfg->attr;

	vio_e_barrier_irqs(ynr, flags);
	if ((attr->nr_static_switch & YNR_3D_CHOOSE) != 0u &&
		ynr_hw_get_shd_nr3d_status(ynr->base_reg, ref_subdev->shd_idx) != 0u)
		osal_set_bit((u32)YNR_NR3D_EN, &ynr->state);
	else
		osal_clear_bit((u32)YNR_NR3D_EN, &ynr->state);
	vio_x_barrier_irqr(ynr, flags);

	ynr_timeout_enable(ynr, 1);

	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_PASSTHR)
		vio_get_frame_id(vnode);

	ref_subdev->cur_nr3d_en = attr->nr3d_en;
	dst_subdev->done_mask = cal_done_mask(attr->nr3d_en, attr->dma_output_en);

	if (ynr->base_cfg.work_mode != (u32)YNR_MODE_OFFLINE && vdev->vnode->leader == 1u) {
		if ((ref_subdev->cur_nr3d_en & attr->dma_output_en) == 1u) {		//PASSTHRU TDMF share ref frame
			vio_e_barrier_irqs(dst_fmgr, flags);
			frame = peek_frame(dst_fmgr, FS_PROCESS);
			vio_x_barrier_irqr(dst_fmgr, flags);
			if (frame != NULL && attr->debug_en == 0u) {
				ynr_share_cap_frame(frame, &ref_subdev->vdev);
			}
		} else {	//just conf next frame
			vnode->frame_work(vnode);
		}
	}

	ynr->irq_status = (u32)BIT(YNR_FRAME_START_INT_EN);
	ynr_dbg("[C%d] dst_subdev->done_mask = %#x", ctx_id, dst_subdev->done_mask);

	vio_set_stat_info(vnode->flow_id, YNR_MODULE, STAT_FS, vnode->frameid.frame_id);
	vio_fps_calculate(&vnode->ich_subdev[0]->fdebug, &vnode->frameid);
	if (ref_subdev->cur_nr3d_en == 0u || attr->dma_output_en == 0u) {
		vio_fps_calculate(&vnode->och_subdev[0]->fdebug, &vnode->frameid);
	}
}


static void handle_dma_output(struct vio_node *vnode, u32 share_buf, u32 frame_drop)
{
	struct vio_frame *frame;
	struct vio_subdev *out_ch;
	struct vio_subdev *ref_ch;
	struct vio_framemgr *dst_fmgr;
	u64 flags = 0;

	out_ch = vnode->och_subdev[0];
	ref_ch = vnode->ich_subdev[1];
	dst_fmgr = out_ch->cur_fmgr;

	vio_e_barrier_irqs(dst_fmgr, flags);
	frame = peek_frame(dst_fmgr, FS_PROCESS);
	vio_x_barrier_irqr(dst_fmgr, flags);
	if (frame != NULL) {
		if (share_buf != 0u)
			ynr_share_cap_frame(frame, ref_ch);

		if (frame_drop == 1u)
			vio_frame_ndone(out_ch);
		else {
			vio_frame_done(out_ch);
			vio_subdev_dqbuf(out_ch, &frame->frameinfo);
			vio_subdev_qbuf(out_ch, &frame->frameinfo);
		}
	} else {
		ynr_framemgr_print(vnode->ctx_id, __func__, dst_fmgr);
		ynr_warn("[C%d] lost dst frame\n", vnode->ctx_id);
	}
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Frame done processing function
 * @param[in] *ynr: ynr Object
 * @param[in] frame_done: frame done flag
 * @param[in] frame_drop: frame drop flag
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ynr_fdone_handle(struct hobot_ynr_dev *ynr, u32 frame_done, u32 frame_drop)
{
	u32 ctx_id;
	u64 flags = 0;
	u32 work_mode;
	u32 share_buf = 0;
	struct vio_node *vnode;
	struct vio_frame *frame;
	struct vio_framemgr *dst_fmgr, *ref_fmgr;
	struct hobot_ynr_subdev *dst_subdev, *ref_subdev;
	struct ynr_init_attr *attr;

	ctx_id = (u32)osal_atomic_read(&ynr->ctx_id);
	vnode = &ynr->vnode[ctx_id];

	dst_subdev = &ynr->dst_subdev[ctx_id];
	ref_subdev = &ynr->ref_subdev[ctx_id];
	dst_fmgr = dst_subdev->vdev.cur_fmgr;
	ref_fmgr = ref_subdev->vdev.cur_fmgr;
	attr = &dst_subdev->ynr_cfg->attr;
	work_mode = ynr->base_cfg.work_mode;

	ynr_dbg("[C%d]waiting for all done, cur irq = %#x", ctx_id, ynr->irq_status);

	ynr_framemgr_print(ctx_id, __func__, dst_fmgr);
	ynr_timeout_enable(ynr, 0);

	ynr->irq_status = 0;
	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_OFFLINE)
		vio_frame_done(vnode->ich_subdev[0]);

	/* handle ynr dma output */
	if (ref_subdev->cur_nr3d_en == 1u && attr->dma_output_en == 1u) {
		/* feedback or manual mode q ref frame */
		if ((work_mode == (u32)YNR_MODE_OFFLINE || work_mode == (u32)YNR_MODE_MANUAL) && 
			attr->debug_en == 0u)
			share_buf = 1;
		handle_dma_output(vnode, share_buf , frame_drop);
	}

	if (ref_subdev->cur_nr3d_en == 1u) {
		vio_e_barrier_irqs(ref_fmgr, flags);
		frame = peek_frame(ref_fmgr, FS_PROCESS);
		if (frame != NULL) {
			trans_frame(ref_fmgr, frame, FS_COMPLETE);
			vio_x_barrier_irqr(ref_fmgr, flags);
		} else {
			vio_x_barrier_irqr(ref_fmgr, flags);
			ynr_framemgr_print(ctx_id, __func__, ref_fmgr);
			ynr_info("[C%d] is_first_frame = %d\n", ctx_id, ref_subdev->is_first_frame);
		}
	}
	vio_set_stat_info(vnode->flow_id, YNR_MODULE, STAT_FE, vnode->frameid.frame_id);
	if (ynr->stl != NULL && ynr->stl->fusa_err == 1u) {
		ynr->stl->fusa_err = 0;
		vio_set_drop_info(vnode->flow_id, vnode->frameid.frame_id);
		ynr_warn("[C%d] fusa err, drop frame, frameid = %d\n", ctx_id, vnode->frameid.frame_id);
	}
	ynr_framemgr_print(ctx_id, __func__, dst_fmgr);

	if (attr->debug_en == 0u &&     /* debug mode only support MANUAL, and will hw free when usr qbug to ref */
		osal_test_bit((u32)VIO_NODE_DMA_OUTPUT, &vnode->state) &&
		(work_mode == (u32)YNR_MODE_OFFLINE ||
		work_mode == (u32)YNR_MODE_MANUAL))
		vio_set_hw_free(vnode);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Ynr set recovery
 * @param[in] *vnode: video node
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_set_recovery(struct vio_node *vnode)
{
	u64 flags;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev;
	struct vio_subdev *vdev = NULL;


	//dump_stack();
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;

	vio_e_barrier_irqs(ynr, flags);
	if (ynr->base_cfg.work_mode == (u32)YNR_MODE_PASSTHR &&
		osal_test_bit((u32)YNR_HW_PASSTHRU_RUN, &ynr->state)) {
		if (osal_test_bit((u32)YNR_NR3D_EN, &ynr->state)) {
			ynr_hw_force_drop(ynr->base_reg);
			osal_udelay(500);
		} else {
			ynr_hw_reset_mask_irq(ynr->base_reg, 0);
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pix");
			ynr_hw_reset_mask_irq(ynr->base_reg, 1);

			ynr_hw_set_shd_ready(ynr->base_reg, 1);
			vio_recovery_done(vnode);
		}
		ynr_warn("hw_id %d force drop", vnode->hw_id);
	} else {
		ynr_warn("hw_id %d invalid force drop\n", vnode->hw_id);
	}
	vio_x_barrier_irqr(ynr, flags);

}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR error status check
 * @param[in] *vnode: video node
 * @param[in] int_status: Interrupt Status Register Value
 * @param[out] None
 * @retval "= 0": success
 * @retval "= 1": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 ynr_error_status_check(struct hobot_ynr_dev *ynr, u32 int_status)
{
	u32 ctx_id;
	u32 err_status = 0;
	struct hobot_ynr_subdev *ref_subdev;

	ctx_id = (u32)osal_atomic_read(&ynr->ctx_id);
	ref_subdev = &ynr->ref_subdev[ctx_id];
	if (int_status & YNR_SIZE_ERROR_IRQ_MASK) {
		ynr_err("[C%d] size err = %d\n", ctx_id, int_status);
		err_status = 1;
	}
	if (int_status & YNR_ERROR_IRQ_MASK) {
		ynr_ref_clear(ref_subdev);
		ref_subdev->lost_ref_cnt = ref_subdev->ref_deviation_num;
		if (int_status & (u32)BIT(YNR_FRAME_DROP_INT_EN))
		{
			ynr_hw_reset_mask_irq(ynr->base_reg, 0);
			ynr_timeout_enable(ynr, 0);
			vio_reset_control(YNR_MODULE, ynr->hw_id, "ynr_pix");
			ynr_hw_reset_mask_irq(ynr->base_reg, 1);

			ynr_warn("[C%d] force drop done", ctx_id);
			ynr_hw_set_shd_ready(ynr->base_reg, 1);
			vio_recovery_done(&ynr->vnode[ctx_id]);
		}
		ynr_warn("irq = %d\n", int_status);
		return 1;
	}
	//if (ynr->stl != NULL && ynr->stl->fusa_err == 1u) {	//todo，fusa 走first frame
	//ynr_ref_clear(ref_subdev);
	//	ref_subdev->lost_ref_cnt = ref_subdev->ref_deviation_num;
	//	ynr->stl->fusa_err = 0;
	//	vio_set_drop_info(vnode->flow_id, vnode->frameid.frame_id);
	//	ynr_warn("[C%d] fusa err, drop frame, frameid = %d\n", ctx_id, vnode->frameid.frame_id);
	//}
	return err_status;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR frame done status check
 * @param[in] *vnode: video node
 * @param[in] int_status: Interrupt Status Register Value
 * @param[out] None
 * @retval "= 1": success
 * @retval "= 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline u32 ynr_fdone_status_check(struct hobot_ynr_dev *ynr, u32 int_status)
{
	u32 ctx_id;
	struct hobot_ynr_subdev *dst_subdev;

	ctx_id = (u32)osal_atomic_read(&ynr->ctx_id);
	dst_subdev = &ynr->dst_subdev[ctx_id];
	ynr->irq_status |= int_status;
	if (dst_subdev->done_mask != 0u &&
		(ynr->irq_status & YNR_FRAME_DONE_MASK) == dst_subdev->done_mask)
		return 1;
	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr interrupt status register
 * @param[in] *vnode: video node
 * @param[in] int_status: Interrupt Status Register Value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_handle_interrupt(struct hobot_ynr_dev *ynr, u32 int_status)
{
	u32 frame_start = 0;
	u32 frame_done = 0;
	u32 frame_drop = 0;

	if ((int_status & (u32)BIT(YNR_FRAME_START_INT_EN)) != 0u) {
		frame_start = 1;
	}

	if (frame_start == 1u) {
		if (osal_test_bit((u32)YNR_IRQ_STATUS_START, &ynr->state) == false) {
			osal_set_bit((u32)YNR_IRQ_STATUS_START, &ynr->state);
			osal_clear_bit((u32)YNR_IRQ_STATUS_END, &ynr->state);
			ynr_fstart_handle(ynr);
		} else {
			ynr_dbg("miss fdone or fend\n");
		}
	}

	frame_done = ynr_fdone_status_check(ynr, int_status);
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	frame_drop = ynr_error_status_check(ynr, int_status);

	if (frame_done == 1u || frame_drop == 1u) {
		if (osal_test_bit((u32)YNR_IRQ_STATUS_END, &ynr->state) == false) {
			osal_set_bit((u32)YNR_IRQ_STATUS_END, &ynr->state);
			osal_clear_bit((u32)YNR_IRQ_STATUS_START, &ynr->state);
			ynr_fdone_handle(ynr, frame_done, frame_drop);
		} else {
			ynr_dbg("miss fstart, frame_done = %d, frame_drop = %d\n", frame_done, frame_drop != 0u);
		}
	}
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr reference frame processing function
 * @param[in] *vnode: video node
 * @param[in] int_status: Interrupt Status Register Value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void ynr_reference_worker(struct vio_subdev *vdev, struct vio_frame *frame)
{
	struct hobot_ynr_subdev *subdev = NULL;

	if (vdev->id == 1u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
		subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
		//检查是否是关3d了
		ynr_ref_frame_swap(subdev, frame);
	}
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Output channel binding check
 * @param[in] *vnode: video node
 * @param[in] bind_type: Binding Type
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void ynr_set_ochn_bind_param(struct vio_subdev *vdev, enum vio_bind_type bind_type)
{
	struct hobot_ynr_subdev *subdev;
	struct hobot_ynr_dev *ynr;
	struct ynr_init_attr *attr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);/*PRQA S 2810,0497*/
	attr = &subdev->ynr_cfg->attr;
	ynr = subdev->ynr;

	vdev->chn_attr.width = attr->width;
	vdev->chn_attr.height = attr->height;
	vdev->chn_attr.wstride = attr->width;
	vdev->chn_attr.vstride =  attr->height;
	vdev->chn_attr.slot_id = attr->slot_id;
	vdev->chn_attr.work_mode = ynr->base_cfg.work_mode;
	if (bind_type == CHN_BIND_OTF)
		vdev->chn_attr.format = (s32)MEM_PIX_FMT_NV12;
	else
		vdev->chn_attr.format = (s32)MEM_PIX_FMT_NONE;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline s32 ynr_src_bind_check(struct hobot_ynr_subdev *subdev,
					struct vio_subdev *remote_vdev, enum vio_bind_type bind_type, u32 work_mode)
{
	if (bind_type == CHN_BIND_OTF) {
		if (work_mode == (u32)YNR_MODE_OFFLINE) {
			ynr_err("[C%d] CHN_BIND_OTF, cur work_mode = %d\n", subdev->ctx_id, work_mode);
			return -EINVAL;
		}
		if (remote_vdev->vnode->id != ISP_MODULE) {
			ynr_err("[C%d] remote is not isp, remote_vdev is %s\n", subdev->ctx_id, remote_vdev->name);
			return -EINVAL;
		}
		if (work_mode == (uint32_t)YNR_MODE_TDMF) {
			if (subdev->shd_idx != remote_vdev->chn_attr.slot_id) {
				ynr_err("[C%d]: wrong slot_id(%d), expect(%d)\n", subdev->ctx_id,
						subdev->shd_idx, remote_vdev->chn_attr.slot_id);
				return -EINVAL;
			}
		}
		if (remote_vdev->chn_attr.work_mode != work_mode) {
			ynr_err("[C%d] mode match failed", subdev->ctx_id);
			return -EINVAL;
		}
	} else {
		if ((work_mode != (uint32_t)YNR_MODE_OFFLINE) || remote_vdev->vnode->id != VIN_MODULE) {
			ynr_err("[C%d] CHN_BIND_M2M, cur work_mode = %d, remote_vdev is %s\n",
					subdev->ctx_id, work_mode, remote_vdev->name);
			return -EINVAL;
		}
	}
	if (subdev->ynr_cfg->attr.width != remote_vdev->chn_attr.width ||
		subdev->ynr_cfg->attr.height != remote_vdev->chn_attr.height) {
		ynr_err("[C%d] wrong resolution(%d * %d), expect(%d * %d)\n", subdev->ctx_id,
				subdev->ynr_cfg->attr.width, subdev->ynr_cfg->attr.height,
				remote_vdev->chn_attr.width, remote_vdev->chn_attr.height);
		return -EINVAL;
	}
	if (remote_vdev->chn_attr.format != (s32)MEM_PIX_FMT_NV12) {
		ynr_err("[C%d] wrong format(%d), expect(%d)\n", subdev->ctx_id,
			remote_vdev->chn_attr.format, MEM_PIX_FMT_NV12);
		return -EINVAL;
	}
	return 0;
}


/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief OIP Binding Check
 * @param[in] *remote_vdev: remote video node
 * @param[in] *vnode: video node
 * @param[in] bind_type: Binding Type
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 ynr_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	s32 ret = 0;
	struct hobot_ynr_dev *ynr = NULL;
	struct hobot_ynr_subdev *subdev = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	ynr = subdev->ynr;
	if (vdev->id == VNODE_ID_SRC) {
		ret = ynr_src_bind_check(subdev, remote_vdev, bind_type, ynr->base_cfg.work_mode);
	} else if (vdev->id == VNODE_ID_CAP) {
		ynr_set_ochn_bind_param(vdev, bind_type);
	} else {
		//subdev->remote_vdev = vdev;
		ret = -EFAULT;
	}
	ynr_info("[C%d] %s bind %s done\n", subdev->ctx_id, vdev->name, remote_vdev->name);
	return ret;
}



