/**
 * @file: hobot_pym_ops.c
 * @
 * @NO{S09E02C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"

/**
 * Purpose: ko version
 * Value: NA
 * Range: hobot_pym_ops.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct vio_version_info g_pym_version = {
	.major = 1,
	.minor = 2
};

static void pym_set_shadow_cfg(struct pym_subdev *subdev);

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get pym driver version;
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
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
s32 pym_get_version(struct vio_version_info *version)
{
	s32 ret = 0;

	(void)memcpy(version, &g_pym_version, sizeof(struct vio_version_info));

	return ret;
}


/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Update src buffer address registers;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_set_src_buffer_addr(struct pym_subdev *subdev,
	struct vio_frame *frame)
{
	u32 y_addr, uv_addr;
	u8 shadow_index;
	u32 invalid_y_offset, invalid_uv_offset;
	chn_ctrl_t *chn_ctrl;
	struct j6_pym_dev *pym;

	pym = subdev->pym;
	shadow_index = subdev->shadow_index;
	chn_ctrl = &subdev->pym_cfg.chn_ctrl;
	invalid_y_offset = chn_ctrl->invalid_head_lines * chn_ctrl->src_in_stride_y;
	invalid_uv_offset = (chn_ctrl->invalid_head_lines / 2u + chn_ctrl->invalid_head_lines % 2u) *
							chn_ctrl->src_in_stride_uv;
	y_addr = frame->vbuf.iommu_paddr[0][0] + frame->frameinfo.addr_offset[0][0] + invalid_y_offset;
	uv_addr = frame->vbuf.iommu_paddr[0][1] + frame->frameinfo.addr_offset[0][1] + invalid_uv_offset;
	pym_shd_set_rdma_addr(pym->base_reg, shadow_index, y_addr, uv_addr);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Update ds buffer address registers;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_set_ds_buffer_addr(const struct j6_pym_dev *pym,
	u8 shadow_index, struct vio_frame *frame)
{
	u32 i;
	u32 y_addr, uv_addr;

	for (i = 0; i < MAX_DS_NUM; i++) {
		y_addr = frame->vbuf.iommu_paddr[DS0_INDEX + i][0] +
			frame->frameinfo.addr_offset[DS0_INDEX + i][0];
		uv_addr = frame->vbuf.iommu_paddr[DS0_INDEX + i][1] +
			frame->frameinfo.addr_offset[DS0_INDEX + i][1];
		pym_shd_set_ds_wdma_addr(pym->base_reg, shadow_index, i, y_addr, uv_addr);
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable/disable pym dma output;
 * @param[in] *subdev: point to struct pym_subdev instance;
 * @param[in] enable: 1 means enable, 0 means disable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_shd_enable_output(const struct pym_subdev *subdev, u32 enable)
{
	u8 shadow_index;
	const chn_ctrl_t *chn_ctrl;
	struct j6_pym_dev *pym;

	pym = subdev->pym;
	chn_ctrl = &subdev->pym_cfg.chn_ctrl;
	shadow_index = subdev->shadow_index;

	pym_set_shd_rdy(pym->base_reg, shadow_index, 0);
	if (enable == 1u) {
		pym_shd_ds_enable_layer(pym->base_reg, shadow_index, chn_ctrl->ds_roi_en);
	} else {
		pym_shd_ds_enable_layer(pym->base_reg, shadow_index, 0);
	}
	pym_set_shd_rdy(pym->base_reg, shadow_index, 1);
	vio_dbg("%s shadow%d enable %d\n", __func__, shadow_index, enable);/*PRQA S 0685,1294*/
}

static s32 pym_get_src_format(u8 data_type)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (data_type == 0x1u)
		return (s32)MEM_PIX_FMT_NV12_10_8_8;
	else if(data_type == 0x2u)
		return (s32)MEM_PIX_FMT_NV12_12_8_8;
	else
		return (s32)MEM_PIX_FMT_NV12;
#else
	return (s32)MEM_PIX_FMT_NV12;
#endif
}


static s32 pym_get_ds_format(u8 data_type, u32 ds_num, s32 src_format)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	u32 force_8bit = 0;
	force_8bit = (u32)data_type & (u32)(1ul << ds_num);
	if (force_8bit != 0u)
		return (s32)MEM_PIX_FMT_NV12;
	else
		return src_format;
#else
	return (s32)MEM_PIX_FMT_NV12;
#endif
}


/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Select one layer output to gdc driver;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void pym_set_ochn_bind_param(struct pym_subdev *subdev)
{
	u32 i;
	u32 layer_index;
	pym_cfg_t *pym_cfg;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_subdev *vdev;

	vdev = &subdev->vdev;
	pym_cfg = &subdev->pym_cfg;
	layer_index = (u32)pym_cfg->layer_num_trans_next;
	if (layer_index <= DS5_INDEX) {
		framemgr = subdev->vdev.cur_fmgr;
		for (i = 0; i < framemgr->num_frames; i++) {
			frame = &framemgr->frames[i];
			frame->frameinfo.ion_id[0][0] = frame->vbuf.vgroup_info.info[layer_index].share_id[0];
			frame->frameinfo.ion_id[0][1] = frame->vbuf.vgroup_info.info[layer_index].share_id[1];
		}
		vdev->chn_attr.format = pym_get_ds_format(
									subdev->pym_cfg.outdata_type, layer_index,
									pym_get_src_format(subdev->pym_cfg.indata_type));
		vdev->chn_attr.width = pym_cfg->chn_ctrl.ds_roi_info[layer_index].out_width;
		vdev->chn_attr.height = pym_cfg->chn_ctrl.ds_roi_info[layer_index].out_height;
		vdev->chn_attr.wstride = pym_cfg->chn_ctrl.ds_roi_info[layer_index].wstride_y;
		vdev->chn_attr.vstride =  pym_cfg->chn_ctrl.ds_roi_info[layer_index].vstride;
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Online bind ynr checking;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *remote_vdev: point to struct vio_subdev instance;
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
static s32 pym_bind_online_ynr(struct vio_subdev *vdev, struct vio_subdev *remote_vdev)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_chn_attr *remote_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	remote_attr = &remote_vdev->chn_attr;
	if (!osal_test_bit((u32)PYM_ONLINE_CIM, &pym->state)) {
		osal_set_bit((u32)PYM_ONLINE_ISP, &pym->state);
		if ((pym->work_mode == remote_attr->work_mode) ||
			//cim-ddr-ynr-otf-pym
			(remote_attr->work_mode == PYM_M2M_MODE && pym->work_mode == PYM_MANUAL_MODE)) {
			vio_dbg("%s: match work mode\n", __func__);
		} else {
			vio_err("%s: mismatch work mode, local_mode(%d), remote_mode(%d)\n",
				__func__, pym->work_mode, remote_attr->work_mode);
			ret = -EFAULT;
		}
	} else {
		vio_err("%s: current pym state 0x%llx can't online bind ynr\n",
			__func__, pym->state);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Online bind isp checking;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *remote_vdev: point to struct vio_subdev instance;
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
static s32 pym_bind_online_isp(struct vio_subdev *vdev, struct vio_subdev *remote_vdev)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_chn_attr *remote_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	remote_attr = &remote_vdev->chn_attr;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pym->work_mode == PYM_AUTO_MODE && remote_attr->work_mode == PYM_OTF_MODE &&
		(!osal_test_bit((u32)PYM_ONLINE_CIM, &pym->state))) {
		osal_set_bit((u32)PYM_ONLINE_ISP, &pym->state);
		if (subdev->pym_cfg.slot_id != remote_attr->slot_id) {
			return -EFAULT;
		}

		return 0;
	}
#endif

	if ((pym->work_mode == remote_attr->work_mode) &&
		(!osal_test_bit((u32)PYM_ONLINE_CIM, &pym->state))) {
		osal_set_bit((u32)PYM_ONLINE_ISP, &pym->state);
		if (pym->work_mode == PYM_AUTO_MODE) {
			if (subdev->pym_cfg.slot_id != remote_attr->slot_id) {
				vio_err("%s: wrong slot_id(%d), expect(%d)\n", __func__,
					subdev->pym_cfg.slot_id,
					remote_attr->slot_id);
				ret = -EFAULT;
			}
		}
	} else {
		vio_err("%s: current PYM work %d, pym state 0x%llx can't online bind isp\n",
			__func__, pym->work_mode, pym->state);
		ret = -EFAULT;
	}

	return ret;
}
/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Online bind checking;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *remote_vdev: point to struct vio_subdev instance;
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
static s32 pym_bind_online_src(struct vio_subdev *vdev, struct vio_subdev *remote_vdev)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_node *remote_vnode;
	struct vio_chn_attr *remote_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	remote_vnode = remote_vdev->vnode;

	if (osal_test_bit((s32)PYM_DMA_INPUT, &pym->state)) {
		vio_err("%s: current PYM work offline mode, can't online bind\n", __func__);
		return -EFAULT;
	}

	if (remote_vnode->hw_id != pym->hw_id) {
		vio_err("%s: not in same CPE, can't online bind\n", __func__);
		return -EFAULT;
	}

	remote_attr = &remote_vdev->chn_attr;
	osal_mutex_lock(&pym->mlock);
	switch (remote_vnode->id) {
		case VIN_MODULE:
			if (pym->work_mode == PYM_OTF_MODE &&
				!osal_test_bit((u32)PYM_ONLINE_ISP, &pym->state)) {
				osal_set_bit((u32)PYM_ONLINE_CIM, &pym->state);
			} else {
				vio_err("%s: current PYM work %d, pym state 0x%llx can't online bind cim\n",
					__func__, pym->work_mode, pym->state);
				ret = -EFAULT;
			}
			break;
		case ISP_MODULE:
			ret = pym_bind_online_isp(vdev, remote_vdev);
			break;
		case YNR_MODULE:
			ret = pym_bind_online_ynr(vdev, remote_vdev);
			break;
		default:
				vio_err("%s: wrong remote module id(%d)\n", __func__, remote_vnode->id);
				ret = -EFAULT;
			break;
	}
	osal_mutex_unlock(&pym->mlock);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check input channel parameters;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *chn_attr: point to struct vio_chn_attr instance;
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
static s32 pym_check_ichn_bind_resol(struct vio_subdev *vdev, struct vio_chn_attr *chn_attr, enum vio_bind_type bind_type)
{
	s32 ret = 0;
	struct pym_subdev *subdev;
	chn_ctrl_t *chn_ctrl;
	//J6B ISP-otf-PYM format YUV422_y12bit
	//J6E ISP-otf-YNR-otf-PYM format YUV420 or ISP-otf-PYM YUV422
	//J6P ISP-otf-YNR-otf-PYM format YUV420
	s32 format = (s32)MEM_PIX_FMT_NV12;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	chn_ctrl = &subdev->pym_cfg.chn_ctrl;
	if (chn_ctrl->src_in_width != chn_attr->width ||
		(chn_ctrl->src_in_height + chn_ctrl->invalid_head_lines) != chn_attr->height) {
		vio_err("%s: wrong resolution(%d * %d), expect(%d * %d)", __func__,
			chn_ctrl->src_in_width, chn_ctrl->src_in_height,
			chn_attr->width, chn_attr->height);
		return -EFAULT;
	}
	if (bind_type != CHN_BIND_OTF) {
		format = pym_get_src_format(subdev->pym_cfg.indata_type);
	}
	if (chn_attr->format != format) {
		vio_err("%s: wrong format(%d), expect(%d)\n", __func__,
			chn_attr->format, format);
		return -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief This function check inding relationship;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *chn_attr: point to struct vio_chn_attr instance;
 * @param[in] bind_type: bind type;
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
s32 pym_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_node *remote_vnode;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	if (vdev->id == VNODE_ID_SRC) {
		ret = pym_check_ichn_bind_resol(vdev, &remote_vdev->chn_attr, bind_type);
		if (ret < 0)
			return ret;

		if (bind_type == CHN_BIND_OTF) {
			ret = pym_bind_online_src(vdev, remote_vdev);
		} else {
			if (!osal_test_bit((u32)PYM_DMA_INPUT, &pym->state)) {
				ret = -EFAULT;
			} else {
				remote_vnode = remote_vdev->vnode;
				if (remote_vnode->id == VIN_MODULE)
					osal_set_bit((u32)PYM_CRC_CHECK, &pym->state);
				else
					osal_set_bit((u32)PYM_NO_CRC_CHECK, &pym->state);
			}
		}
	} else {
		pym_set_ochn_bind_param(subdev);
	}

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set registers configuration of one shadow group;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] shadow_index: 0~7 means shadow group number of pym hardware;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static u8 pym_set_src_subdev_config(struct vio_subdev *vdev)
{
	u64 flags = 0;
	u8 dma_input = 1u;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	if (vdev->leader != 0u) {
		vnode = vdev->vnode;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		subdev = container_of(vdev, struct pym_subdev, vdev);
		pym = subdev->pym;

		framemgr = vdev->cur_fmgr;
		vio_e_barrier_irqs(framemgr, flags);
		frame = peek_frame(framemgr, FS_REQUEST);
		if (frame != NULL) {
			trans_frame(framemgr, frame, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);
			pym_set_src_buffer_addr(subdev, frame);
			(void)memcpy(&vnode->frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));
			if (frame->frameinfo.crc_value[0] != 0u &&
				frame->frameinfo.crc_value[1] != 0u) {
				pym_set_crc_y_value(pym->base_reg, frame->frameinfo.crc_value[0]);
				if (pym->crc_value != 0u) {
					pym_set_crc_y_value(pym->base_reg, pym->crc_value);
					vio_info("%s: crc injection\n", __func__);
				}
				pym_set_crc_uv_value(pym->base_reg, frame->frameinfo.crc_value[1]);
			}
		} else {
			vio_x_barrier_irqr(framemgr, flags);
			vio_err("[%s][S%d][C%d] %s: has no source frame\n", vdev->name,
				vnode->flow_id, vnode->ctx_id, __func__);
			framemgr_print_queues(framemgr);
			dma_input = 0u;
		}
		vio_dbg("%s: shadow_index %d done\n", __func__, subdev->shadow_index);
	}

	return dma_input;
}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void pym_free_prev_frame(struct pym_subdev *subdev, struct vio_frame *prev_frame)
{
	struct vio_framemgr *framemgr;
	u64 flags = 0;
	s32 ret;

	framemgr = &subdev->vdev.framemgr;

	vio_e_barrier_irqs(framemgr, flags);
	trans_frame(framemgr, prev_frame, FS_USED);
	vio_x_barrier_irqr(framemgr, flags);
	ret = vio_subdev_qbuf(subdev->vdev.prev, &prev_frame->frameinfo);	//free remote frame
	if (ret < 0)
		vio_err("[%d]%s: fail, index = %d frameid = %d\n",
				prev_frame->flow_id, __func__, prev_frame->index, prev_frame->frameinfo.frameid.frame_id);
	vio_dbg("[%d]%s, index = %d frameid = %d\n",
			prev_frame->flow_id, __func__, prev_frame->index, prev_frame->frameinfo.frameid.frame_id);
}
#endif

static void pym_src_frame_ndone(struct vio_subdev *vdev) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct pym_subdev *subdev;
	u64 flags = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	framemgr = &subdev->vdev.framemgr;
	if (subdev->pym_cfg.expand_layer_en == 0u || vdev->prev == NULL)
		return;

	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_PROCESS);
	vio_x_barrier_irqr(framemgr, flags);
	if (frame != NULL) {
		pym_free_prev_frame(subdev, frame);
	}
#endif
}


static void pym_record_prev_frame(struct vio_node *vnode, struct vio_frame *dst_frame) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	u64 flags = 0;
	struct vio_framemgr *framemgr;
	struct vio_frame *src_frame;
	struct vio_subdev *vdev;
	struct pym_subdev *subdev;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	if (subdev->pym_cfg.expand_layer_en == 0u || vdev->prev == NULL)
		return;

	if (subdev->prev_frames[dst_frame->index] != NULL) {
		pym_free_prev_frame(subdev, subdev->prev_frames[dst_frame->index]);
		subdev->prev_frames[dst_frame->index] = NULL;
	}
	framemgr = &vnode->ich_subdev[0]->framemgr;
	vio_e_barrier_irqs(framemgr, flags);
	src_frame = peek_frame(framemgr, FS_PROCESS);
	if (src_frame != NULL) {
		subdev->prev_frames[dst_frame->index] = src_frame;
		trans_frame(framemgr, src_frame, FS_COMPLETE);
		memcpy(dst_frame->frameinfo.ion_id[HBN_LAYER_MAXIMUM - 1u],
		src_frame->frameinfo.ion_id[0], sizeof(s32)*VIO_BUFFER_MAX_PLANES);
		vio_dbg("[S%d]%s record src index = %d frameid = %d\n",
			src_frame->flow_id, __func__, src_frame->index, src_frame->frameinfo.frameid.frame_id);
	}
	vio_x_barrier_irqr(framemgr, flags);
#endif
}


static void pym_check_and_free_prev_frame(struct vio_node *vnode)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct pym_subdev *subdev;
	struct vio_frame *prev_frame, *temp;
	struct vio_frame *dst_frame;
	struct vio_subdev *src_vdev;
	struct vio_framemgr *dst_framemgr;
	u64 flags = 0;
	u32 req_queued_count;
	u32 index;
	u32 prev_free_flag = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	src_vdev = vnode->ich_subdev[0];
	subdev = container_of(src_vdev, struct pym_subdev, vdev);
	if (subdev->pym_cfg.expand_layer_en == 0u || src_vdev->prev == NULL)
		return;

	dst_framemgr = &vnode->och_subdev[0]->framemgr;

	vio_e_barrier_irqs(dst_framemgr, flags);
	req_queued_count = dst_framemgr->queued_count[FS_REQUEST];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry_safe(dst_frame, temp, &dst_framemgr->queued_list[FS_REQUEST], list) {
		req_queued_count -= 1u;
		if (req_queued_count == 0u)
			break;
		prev_free_flag |= ((u32)1u << dst_frame->index);
	}
	vio_x_barrier_irqr(dst_framemgr, flags);

	for (index = 0; index < VIO_MAX_FRAMES; index++) {
		if ((prev_free_flag & ((u32)1u << index)) == 0u)
			continue;
		prev_frame = subdev->prev_frames[index];
		if (prev_frame != NULL && prev_frame->state == FS_COMPLETE) {
			subdev->prev_frames[index] = NULL;
			pym_free_prev_frame(subdev, prev_frame);
		}
	}

#endif
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set registers configuration of one shadow group;
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] shadow_index: 0~7 means shadow group number of pym hardware;
 * @retval "= 0": means dma output disabled;
 * @retval "= 1": means dma output enable;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static u8 pym_set_cap_subdev_config(struct vio_subdev *vdev)
{
	u64 flags = 0;
	u8 shadow_index;
	u8 dma_output = 1u;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	shadow_index = subdev->shadow_index;

	if ((subdev->dynamic_update == 1u) ||
		(osal_test_bit((s32)PYM_REUSE_SHADOW0, &pym->state) && shadow_index == 0u))
		pym_set_shadow_cfg(subdev);

	framemgr = vdev->cur_fmgr;
	pym_check_and_free_prev_frame(vnode);
	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_REQUEST);
	if (frame != NULL) {
		pym_record_prev_frame(vnode, frame);
		trans_frame(framemgr, frame, FS_PROCESS);
		if (framemgr->queued_count[FS_PROCESS] > PROCESS_LIMIT_COUNT)
			vio_warn("[S%d][C%d] %s process queue count beyond %d, please check it\n",
				vnode->flow_id, vnode->ctx_id, __func__, PROCESS_LIMIT_COUNT);
		vio_x_barrier_irqr(framemgr, flags);
		pym_set_ds_buffer_addr(pym, shadow_index, frame);
		if (!osal_test_bit(vnode->ctx_id, &pym->ctx_en_state)) {
			pym_shd_enable_output(subdev, 1);
			osal_set_bit(vnode->ctx_id, &pym->ctx_en_state);
		} else {
			vio_warn("[S%d][C%d] %s already dma enable, please check it\n",
				vnode->flow_id, vnode->ctx_id, __func__);
		}
	} else {
		vio_x_barrier_irqr(framemgr, flags);
		vio_warn("[%s][S%d][C%d] %s: has no output frame\n", vdev->name,
			vnode->flow_id, vnode->ctx_id, __func__);
		pym_src_frame_ndone(vnode->ich_subdev[0]);
		framemgr_print_queues(framemgr);
		dma_output = 0u;
	}
	subdev->dynamic_update = 0u;
	vio_dbg("%s: shadow_index %d done\n", __func__, shadow_index);

	return dma_output;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Update next frame configuration;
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void pym_frame_work(struct vio_node *vnode)
{
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_subdev *vdev;
	u32 ctx_id;
	u8 src_dma_input, cap_dma_output;
	u8 shadow_index;

	ctx_id = vnode->ctx_id;
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	shadow_index = subdev->shadow_index;

	if (pym->work_mode != PYM_AUTO_MODE) //auto mode use tag id
		osal_atomic_set(&pym->ctx_id, (s32)ctx_id);
	vio_dbg("[%s][S%d][C%d] %s:start\n", vnode->name, vnode->flow_id, vnode->ctx_id, __func__);/*PRQA S 0685,1294*/

	pym_set_common_rdy(pym->base_reg, 0);
	pym_set_shd_select(pym->base_reg, shadow_index);
	src_dma_input = pym_set_src_subdev_config(vnode->ich_subdev[0]);
	cap_dma_output = pym_set_cap_subdev_config(vnode->och_subdev[0]);
	pym_set_common_rdy(pym->base_reg, 1);

	if (osal_test_bit((u32)PYM_DMA_INPUT, &pym->state)) {
		if (src_dma_input == 1u && cap_dma_output == 1u) {
			pym_set_rdma_start(pym->base_reg);
		} else {
			if (src_dma_input == 1u  && subdev->pym_cfg.expand_layer_en == 0u) {
				vio_frame_done(vnode->ich_subdev[0]); //src frame invalid run
			}
			vio_set_hw_free(vnode);
		}
	}

	subdev->dynamic_update = 0u;
	vio_dbg("[%s][S%d][C%d] %s: shadow index %d cfg done\n",/*PRQA S 0685,1294*/
		vnode->name, vnode->flow_id, vnode->ctx_id, __func__, shadow_index);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable/disable clock gate and interrupt;
 * @param[in] *subdev: point to struct pym_subdev instance;
 * @param[in] enable: 0 means disable, 1 means enable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_hw_enable(const struct pym_subdev *subdev, u32 enable)
{
	struct j6_pym_dev *pym;
	u32 status;

	pym = subdev->pym;
	if (enable == 1u) {
		pym_set_clk_gate(pym->base_reg, enable);
		pym_get_intr_status(pym->base_reg, &status);
		vio_dbg("%s: last time irq status = %d\n", __func__, status);
		pym_set_intr_mask(pym->base_reg, 0u);
	} else {
		pym_select_input_path(pym->base_reg, 0);
		pym_set_intr_mask(pym->base_reg, PYM_IRQ_MASK);
		pym_set_pre_intr_mask(pym->base_reg, PYM_PRE_INT_MASK);
		pym_set_clk_gate(pym->base_reg, 0);
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set downscaler layer configuration;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] shadow_index:  0~7 means shadow group number of pym hardware;
 * @param[in] *chn_ctrl: point to chn_ctrl_t instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_shd_config_ds(const struct j6_pym_dev *pym, u8 shadow_index, const chn_ctrl_t *chn_ctrl)
{
	u32 i;
	struct roi_rect rect;
	const roi_box_t *ds_roi_info;

	// config ds roi layer
	pym_shd_set_bl_max_en(pym->base_reg, shadow_index, chn_ctrl->bl_max_layer_en);
	for (i = 0; i < MAX_DS_NUM; i++) {
		if ((chn_ctrl->ds_roi_en & (1u << i)) == 0u)
			continue;
		ds_roi_info = &chn_ctrl->ds_roi_info[i];
		rect.roi_x = ds_roi_info->start_left;
		rect.roi_y = ds_roi_info->start_top;
		rect.roi_width = ds_roi_info->out_width;
		rect.roi_height = ds_roi_info->out_height;
		pym_shd_ds_config_roi(pym->base_reg, shadow_index, i, &rect);
		pym_shd_ds_config_stride(pym->base_reg, shadow_index, i,
					ds_roi_info->wstride_y, ds_roi_info->wstride_uv);
		pym_shd_ds_set_step(pym->base_reg, shadow_index, i,
					ds_roi_info->step_h, ds_roi_info->step_v);
		pym_shd_ds_set_phase(pym->base_reg, shadow_index, i,
					ds_roi_info->phase_y_h, ds_roi_info->phase_y_v);
		pym_shd_ds_basic_select(pym->base_reg, shadow_index, i,
					chn_ctrl->ds_roi_layer[i],
					chn_ctrl->ds_roi_sel[i]);
	}
	pym_shd_ds_enable_uv_bypass(pym->base_reg, shadow_index,
				chn_ctrl->ds_roi_uv_bypass);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set one set of shadow group configurations;
 * @param[in] *subdev: point to struct pym_subdev instance;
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
static void pym_set_shadow_cfg(struct pym_subdev *subdev) /* config by src node*/
{
	u32 i;
	u8 shadow_index;
	pym_cfg_t *pym_cfg;
	chn_ctrl_t *chn_ctrl;
	struct j6_pym_dev *pym;

	pym = subdev->pym;
	pym_cfg = &subdev->pym_cfg;
	chn_ctrl = &pym_cfg->chn_ctrl;
	shadow_index = subdev->shadow_index;

	pym_set_shd_rdy(pym->base_reg, shadow_index, 0);
	pym_shd_set_disp_param(pym->base_reg, shadow_index, chn_ctrl->pixel_num_before_sol);
	pym_shd_set_src_resolution(pym->base_reg, shadow_index, chn_ctrl->src_in_width, chn_ctrl->src_in_height);
	pym_shd_set_hblank(pym->base_reg, shadow_index, chn_ctrl->suffix_hb_val, chn_ctrl->prefix_hb_val);
	pym_shd_set_vblank(pym->base_reg, shadow_index, chn_ctrl->suffix_vb_val, chn_ctrl->prefix_vb_val);
	pym_shd_src_input_stride(pym->base_reg, shadow_index, chn_ctrl->src_in_stride_y, chn_ctrl->src_in_stride_uv);
	pym_shd_config_ds(pym, shadow_index, chn_ctrl);
	//config watermark
	for (i = 0; i < MAX_PRE_INT; i++) {
		if (chn_ctrl->pre_int_set_y[i] > 0u) {
			pym_shd_set_watermark(pym->base_reg, shadow_index, i, chn_ctrl->pre_int_set_y[i]);
			pym->preint_mask &= ~((u32)1u << i);
			subdev->preint_mask &= ~((u32)1u << i);
		}
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pym->hw_id == 0u) {
		pym_shd_set_indata_type(pym->base_reg, shadow_index, (u32)pym_cfg->indata_type);
		pym_shd_set_outdata_type(pym->base_reg, shadow_index, ((u32)pym_cfg->outdata_type << PYM_SIGIB_OUT_TYPE_SHIFT));
	}
#endif
	pym_set_shd_rdy(pym->base_reg, shadow_index, 1);
	vio_dbg("[%s] %s: preint_mask 0x%x\n", subdev->vdev.name, __func__, subdev->preint_mask);/*PRQA S 0685,1294*/
	vio_dbg("[%s] %s: src_in_width = %d, src_in_height = %d\n",/*PRQA S 0685,1294*/
		subdev->vdev.name, __func__, chn_ctrl->src_in_width, chn_ctrl->src_in_height);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set common registers configuration;
 * @param[in] *subdev: point to struct pym_subdev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void pym_set_common_cfg(struct pym_subdev *subdev)
{
	pym_cfg_t *pym_cfg;
	struct j6_pym_dev *pym;

	pym = subdev->pym;
	pym_cfg = &subdev->pym_cfg;
	//config common register
	pym_set_common_rdy(pym->base_reg, 0);
	if (osal_test_bit((u32)PYM_OTF_INPUT, &pym->state)) {
		pym_select_input_path(pym->base_reg, ONLINE_MODE);
		pym_set_data_fmt(pym->base_reg, YUV422_MODE);

		if (osal_test_bit((u32)PYM_ONLINE_CIM, &pym->state)) {
			pym_set_online_src(pym->base_reg, ONLINE_FROM_CIM);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			pym_set_online_en(pym->base_reg, ONLINE_MODE);
#endif
		} else {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			if (pym->hw_id == PYM1_HW_ID)
				pym_set_data_fmt(pym->base_reg, YUV420_MODE);
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
			pym_set_data_fmt(pym->base_reg, YUV420_MODE);
#endif
			pym_set_online_en(pym->base_reg, ONLINE_MODE);
			pym_set_online_src(pym->base_reg, ONLINE_FROM_ISP);
		}
	} else {
		pym_set_online_en(pym->base_reg, OFFLINE_MODE);
		pym_set_online_src(pym->base_reg, ONLINE_FROM_CIM);
		pym_select_input_path(pym->base_reg, OFFLINE_MODE);
		pym_set_data_fmt(pym->base_reg, YUV420_MODE);
	}

	if (pym_cfg->pym_mode == PYM_AUTO_MODE)
		pym_set_shd_mode(pym->base_reg, AUTO_TRIG_MODE);
	else
		pym_set_shd_mode(pym->base_reg, MANUAL_TRIG_MODE);

	pym_set_burst_len(pym->base_reg, MAXIMUM_BLEN);
	pym_set_timeout_grp(pym->base_reg, PYM_HW_TIMEOUT);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pym->hw_id == PYM0_HW_ID)
		pym_set_linebuf_watermark(pym->base_reg, IN_LINEBUF_WATERMARK);
	else
		pym_set_linebuf_watermark(pym->base_reg, IN_LINEBUF_WATERMARK_SIGIB_LITE);
#else
	pym_set_linebuf_watermark(pym->base_reg, IN_LINEBUF_WATERMARK);
#endif
	pym_set_common_rdy(pym->base_reg, 1);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check whether input mode can work or not;
 * @param[in] *subdev: point to struct pym_subdev instance;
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
//coverity[HIS_metric_violation:SUPPRESS]
static s32 pym_set_work_mode(const struct pym_subdev *subdev, u32 pym_mode)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;

	pym = subdev->pym;
	osal_mutex_lock(&pym->mlock);
	switch (pym_mode) {
		case PYM_MANUAL_MODE:
		case PYM_AUTO_MODE:
			if (pym->work_mode == PYM_INVAL_MODE || pym->work_mode == pym_mode) {
				pym->work_mode = pym_mode;
				osal_set_bit((u32)PYM_OTF_INPUT, &pym->state);
			} else {
				vio_err("%s: set work mode(%d) failed, current mode(%d)\n",
					__func__, pym_mode, pym->work_mode);
				ret = -EINVAL;
			}
			break;
		case PYM_OTF_MODE:
			if (pym->work_mode == PYM_INVAL_MODE) {
				pym->work_mode = pym_mode;
				osal_set_bit((u32)PYM_OTF_INPUT, &pym->state);
			} else {
				vio_err("%s: set work mode(%d) failed, current mode(%d)\n",
					__func__, pym_mode, pym->work_mode);
				ret = -EINVAL;
			}
			break;
		case PYM_M2M_MODE:
			if (pym->work_mode == PYM_INVAL_MODE || pym->work_mode == pym_mode) {
				pym->work_mode = pym_mode;
				osal_set_bit((u32)PYM_DMA_INPUT, &pym->state);
			} else {
				vio_err("[%s: set work mode(%d) failed, current mode(%d)\n",
					__func__, pym_mode, pym->work_mode);
				ret = -EINVAL;
			}
			break;
		default:
			ret = -EINVAL;
			vio_err("%s: wrong pym mode %d\n", __func__, pym_mode);
			break;
	}
	osal_mutex_unlock(&pym->mlock);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check shadow index valid or not;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] id: shadow index;
 * @retval "= 0": valid
 * @retval "< 0": invalid
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_check_cfg_id(struct j6_pym_dev *pym, u32 id)
{
	s32 ret = 0;

	osal_mutex_lock(&pym->mlock);
	if (!osal_test_bit((u32)PYM_SHADOW_GROUP0 + id, &pym->state))
		osal_set_bit((u32)PYM_SHADOW_GROUP0 + id, &pym->state);
	else
		ret = -EFAULT;
	osal_mutex_unlock(&pym->mlock);

	return ret;
}

static u32 pym_max_shadow_num(u32 hw_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(hw_id == 0u)
		return SHADOW_MAX_NUM_HW1;
	else
	 	return SHADOW_MAX_NUM_HW4;
#else
	return SHADOW_MAX_NUM;
#endif
}




/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get available shadow index;
 * @param[in] *subdev: point to struct pym_subdev instance;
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
static s32 pym_alloc_cfg_id(struct pym_subdev *subdev)
{
	s32 ret = 0;
	u32 i;
	u32 shadow_maximum;
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	struct j6_pym_dev *pym;

	vdev = &subdev->vdev;
	vnode = vdev->vnode;
	pym = subdev->pym;

	shadow_maximum = pym_max_shadow_num(pym->hw_id);
	if (pym->work_mode != PYM_AUTO_MODE) {
		for (i = 0; i < shadow_maximum; i++) {
			ret = pym_check_cfg_id(pym, i);
			if (ret < 0)
				continue;
			subdev->shadow_index = (u8)i;
			break;
		}

		if (i == shadow_maximum) {
			subdev->shadow_index = 0;
			osal_set_bit((u32)PYM_REUSE_SHADOW0, &pym->state);
			ret = 0;
		}
	} else {
		i = subdev->pym_cfg.slot_id;
		ret = pym_check_cfg_id(pym, i);
		if (ret < 0) {
			vio_err("%s: slot_id %d repeat, please check\n", __func__, i);
			return ret;
		}
		pym->ctx_id_map[i] = vnode->ctx_id;
		subdev->shadow_index = (u8)i;
	}

	vio_info("[%s][C%d] %s: shadow index = %d\n",
		vnode->name, vnode->ctx_id, __func__, subdev->shadow_index);
	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Share src subdev parameters to cap subdev;
 * @param[in] *vnode: point to struct vio_node;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_subdev_share_param(struct vio_node *vnode)
{
	struct pym_subdev *src_subdev;
	struct pym_subdev *cap_subdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	src_subdev = container_of(vnode->ich_subdev[0], struct pym_subdev, vdev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cap_subdev = container_of(vnode->och_subdev[0], struct pym_subdev, vdev);
	cap_subdev->preint_mask = src_subdev->preint_mask;
	cap_subdev->shadow_index = src_subdev->shadow_index;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Initialize pym hardware;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] *pym_cfg: point to pym_cfg_t instance;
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
static s32 pym_check_params(struct j6_pym_dev *pym, chn_ctrl_t *chn_ctrl)
{
	s32 ret = 0;
	u32 err_count = 0;

	if (chn_ctrl->src_in_width > pym->max_witdh) {
		err_count++;
		vio_err("%s: src width %d > %d", __func__,  chn_ctrl->src_in_width, pym->max_witdh);
	}

	if (chn_ctrl->src_in_height > pym->max_height) {
		err_count++;
		vio_err("%s: src width %d > %d", __func__,  chn_ctrl->src_in_height, pym->max_height);
	}

	if (err_count > 0u)
		ret = -EINVAL;

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Initialize pym hardware;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] *pym_cfg: point to pym_cfg_t instance;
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
s32 pym_subdev_init(struct vio_video_ctx *vctx, pym_cfg_t *pym_cfg)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct j6_pym_dev *pym;
	struct pym_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	subdev->pym = vctx->device;
	pym = subdev->pym;

	if (pym_cfg->magicNumber != MAGIC_NUMBER) {
		vio_err("[%s][C%d] %s: magic number error, pym_cfg size = %ld\n",
			vctx->name, vctx->ctx_id, __func__, sizeof(pym_cfg_t));
		return -EFAULT;
	}

	(void)memcpy(&subdev->pym_cfg, pym_cfg, sizeof(pym_cfg_t));
	if (vdev->id == VNODE_ID_SRC) {
		ret = pym_check_params(pym, &pym_cfg->chn_ctrl);
		if (ret < 0)
			return ret;

		ret = pym_set_work_mode(subdev, pym_cfg->pym_mode);
		if (ret < 0)
			return ret;

		ret = pym_alloc_cfg_id(subdev);
		if (ret < 0)
			return ret;

		if (!osal_test_bit((u32)PYM_REUSE_SHADOW0, &pym->state) ||
			(subdev->shadow_index != 0u))
			pym_set_shadow_cfg(subdev);

		if (osal_test_bit((u32)PYM_DMA_INPUT, &pym->state)) {
			vdev->leader = 1;
			vnode->leader = 1;
			osal_set_bit((u32)VIO_NODE_DMA_INPUT, &vnode->state);
		}

		if (pym->work_mode == PYM_OTF_MODE || pym->work_mode == PYM_AUTO_MODE)
			vnode->leader = 1;

		if (pym_cfg->chn_ctrl.invalid_head_lines != 0u)
			osal_set_bit((u32)PYM_NO_CRC_CHECK, &pym->state);

		pym_subdev_share_param(vnode);
	} else {
		subdev->vdev.threshold_time = subdev->pym_cfg.threshold_time;
		subdev->vdev.pingpong_ring = subdev->pym_cfg.pingpong_ring;
	}

	subdev->dynamic_update = 0u;
	osal_set_bit((u32)VIO_NODE_DMA_OUTPUT, &vnode->state);
	osal_set_bit((u32)VIO_SUBDEV_DMA_OUTPUT, &vdev->state);
	vio_info("[%s][C%d] %s: pym_mode %d\n", vctx->name, vctx->ctx_id, __func__, pym_cfg->pym_mode);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check whether pym is ready to exit or not;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_check_exit_state(const struct j6_pym_dev *pym)
{
	u32 cnt = TIMEOUT_CNT;

	while (cnt > 0u) {
		cnt--;
		osal_msleep(MSLEEP_TIME);// sleep 10 ms for noc haunting
		if (pym->irq_status != INTR_PYM_FRAME_START)
			break;
	}
	vio_info("[P%d] %s: cnt %d pym->irq_status = %d\n", pym->hw_id,
		__func__, cnt, pym->irq_status);
}



/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Store buffer information in vbuf_group_info instance to VPF driver;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] *group_attr: point to struct vbuf_group_info instance and store buffer information;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
s32 pym_subdev_reqbufs(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr)
{
	s32 ret = 0;
	u32 i;
	struct vio_subdev *vdev;
	struct pym_subdev *subdev;
	chn_ctrl_t *chn_ctrl;
	struct j6_pym_dev *pym;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	chn_ctrl = &subdev->pym_cfg.chn_ctrl;
	pym = subdev->pym;

	if (vctx->id == VNODE_ID_SRC) {
		group_attr->bit_map = 1;
		group_attr->info[0].buf_attr.format = pym_get_src_format(subdev->pym_cfg.indata_type);
		group_attr->info[0].buf_attr.width = chn_ctrl->src_in_width;
		group_attr->info[0].buf_attr.height = chn_ctrl->src_in_height
			+ chn_ctrl->invalid_head_lines;
		group_attr->info[0].buf_attr.wstride = chn_ctrl->src_in_stride_y;
		group_attr->info[0].buf_attr.vstride = chn_ctrl->src_in_height
			+ chn_ctrl->invalid_head_lines;
		group_attr->info[0].buf_attr.planecount = NV12_PLANE_CNT;
		group_attr->vbuf_type_mask = PYM_FB_BUFFER_MASK;
		vio_dbg("[S%d] src_format = %d \n", vctx->flow_id, group_attr->info[0].buf_attr.format);
	} else {
		for (i = 0; i < MAX_DS_NUM; i++) {
			if ((chn_ctrl->ds_roi_en & (u32)1u << i) != 0u) {
				group_attr->bit_map |= (u32)1u << i;
				group_attr->info[i].buf_attr.width = chn_ctrl->ds_roi_info[i].out_width;
				group_attr->info[i].buf_attr.height = chn_ctrl->ds_roi_info[i].out_height;
				group_attr->info[i].buf_attr.wstride = chn_ctrl->ds_roi_info[i].wstride_y;
				group_attr->info[i].buf_attr.vstride = chn_ctrl->ds_roi_info[i].vstride;
			}
			group_attr->info[i].buf_attr.format = pym_get_ds_format(
															subdev->pym_cfg.outdata_type, i,
															pym_get_src_format(subdev->pym_cfg.indata_type));
			group_attr->info[i].buf_attr.planecount = NV12_PLANE_CNT;
			vio_dbg("[S%d] ds[%d]_format = %d \n", vctx->flow_id, i, group_attr->info[i].buf_attr.format);
		}
		group_attr->vbuf_type_mask = PYM_DATA_BUFFER_MASK;
	}
	group_attr->dev_num = pym->dev_num;

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Call this function to make pym in ready state;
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
//coverity[HIS_metric_violation:SUPPRESS]
s32 pym_subdev_start(struct vio_subdev *vdev)
{
	s32 ret = 0;
	u64 flags;
	struct j6_pym_dev *pym;
	struct vio_node *vnode;
	struct pym_subdev *subdev;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;

	if ((osal_test_bit((u32)PYM_OTF_INPUT, &pym->state))
			&& (vnode->leader == 1u) && (vdev->id == VNODE_ID_CAP))
		vnode->frame_work(vnode);

	osal_mutex_lock(&pym->mlock);

	if (pym->preint_mask != pym->last_preint_mask) {
		pym->last_preint_mask = pym->preint_mask;
		pym_set_pre_intr_mask(pym->base_reg, pym->preint_mask);
		vio_info("[%s][S%d][C%d] %s preint_mask 0x%x\n",
			vdev->name, vnode->flow_id, vnode->ctx_id, __func__, pym->preint_mask);
	}

	pym->stat_info_flag |= (u32)1u << vnode->ctx_id;
	if (osal_atomic_inc_return(&pym->rsccount) == 1) {
		pym_set_common_cfg(subdev);
		vio_e_barrier_irqs(pym, flags);/*PRQA S 2996*/
		pym_hw_enable(subdev, 1);
		pym->irq_status = 0;
		osal_set_bit((u32)PYM_HW_RUN, &pym->state);
		vio_x_barrier_irqr(pym, flags);/*PRQA S 2996*/
		if (pym->vstl != NULL && pym->vstl->stl_ops.stl_enable != NULL)
			pym->vstl->stl_ops.stl_enable(pym);
		vio_info("[%s][S%d][C%d] %s hw enable\n", vdev->name,
			vnode->flow_id, vnode->ctx_id, __func__);
	}

	if (vdev->id == VNODE_ID_SRC && !osal_test_bit((u32)VIO_SUBDEV_BIND_DONE, &vdev->state))
		osal_set_bit((u32)PYM_NO_CRC_CHECK, &pym->state);

	if (osal_test_bit((u32)PYM_NO_CRC_CHECK, &pym->state)) {
		if (pym->vstl != NULL && pym->vstl->stl_ops.stl_disable_with_index != NULL)
			pym->vstl->stl_ops.stl_disable_with_index(pym, 0);
	}
	osal_mutex_unlock(&pym->mlock);
	vio_info("[%s][S%d][C%d] %s leader %d %d cnt %d\n",
		vdev->name, vnode->flow_id, vnode->ctx_id,
		 __func__, vnode->leader, vdev->leader, osal_atomic_read(&pym->rsccount));

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Call this function to make pym in standby state;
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
s32 pym_subdev_stop(struct vio_subdev *vdev)
{
	s32 ret = 0;
	u64 flags;
	struct j6_pym_dev *pym;
	struct vio_node *vnode;
	struct pym_subdev *subdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	vnode = vdev->vnode;

	osal_mutex_lock(&pym->mlock);
	if (osal_atomic_dec_return(&pym->rsccount) == 0) {
		pym_check_exit_state(pym);
		vio_e_barrier_irqs(pym, flags);
		pym_hw_enable(subdev, 0);
		osal_clear_bit((u32)PYM_HW_RUN, &pym->state);
		vio_x_barrier_irqr(pym, flags);
		pym_check_exit_state(pym);
		if (pym->vstl != NULL && pym->vstl->stl_ops.stl_disable != NULL)
			pym->vstl->stl_ops.stl_disable(pym);
		vio_info("[%s][S%d][C%d] %s hw disable\n", vdev->name, vnode->flow_id, vnode->ctx_id, __func__);
	}
	memset(subdev->prev_frames, 0, sizeof(subdev->prev_frames));
	osal_mutex_unlock(&pym->mlock);

	vio_info("[%s][S%d][C%d] %s cnt %d\n", vdev->name, vnode->flow_id, vnode->ctx_id,
		__func__, osal_atomic_read(&pym->rsccount));

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set force drop by hw id;
 * @param[in] hw_id: PYM hw id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_force_drop(u32 hw_id)
{
	u64 flags = 0;
	struct j6_pym_dev *pym;

	pym = pym_get_drvdata(hw_id);
	if (pym != NULL) {
		vio_e_barrier_irqs(pym, flags);
		if ((pym->work_mode == PYM_OTF_MODE || pym->work_mode == PYM_AUTO_MODE)	//Add PYM_AUTO_MODE for sigib isp double passthru
			&& osal_test_bit((u32)PYM_HW_RUN, &pym->state)) {
			pym_set_force_drop(pym->base_reg);
			vio_warn("[P%d] %s: done", hw_id, __func__);
		} else {
			vio_info("[P%d] %s: invalid force drop\n", hw_id, __func__);
		}
		vio_x_barrier_irqr(pym, flags);
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Set force drop by vnode instance;
 * @param[in] vnode: Point to truct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_recovery(struct vio_node *vnode)
{
	pym_force_drop(vnode->hw_id);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check whether pym dma output current frame or not;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] ctx_id: context id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_check_output_enable(struct j6_pym_dev *pym, u32 ctx_id)
{
	struct pym_subdev *subdev;

	subdev = &pym->subdev[ctx_id][PYM_CAP_DEV];
	pym->cur_output_flag = 0u;
	if (osal_test_bit(ctx_id, &pym->ctx_en_state)) {
		pym->cur_output_flag = 1u;
		osal_clear_bit(ctx_id, &pym->ctx_en_state);
		pym_shd_enable_output(subdev, 0u);
	}
	vio_dbg("%s: cur_output_flag %d\n", __func__, pym->cur_output_flag);/*PRQA S 0685,1294*/
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief process the water level interrupt status;
 * @param[in] *vnode: point to struct vio_node instance;
 * @param[in] status: water level interrupt status;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_predone_status_check(const struct vio_node *vnode, u32 status)
{
	u32 i;
	u32 pre_int;
	struct pym_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	for (i = 1u; i < MAX_PRE_INT; i++) {
		pre_int = MAX_PRE_INT - i;
		if ((subdev->preint_mask & ((u32)1u << pre_int)) == 0u
			&& ((status & ((u32)1u << pre_int)) != 0u)) {
			vio_dbg("PRE%d interrupt occur\n", pre_int);
			vio_frame_predone(vnode->och_subdev[0], pre_int);
			break;
		}
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Water level interrupt function;
 * @param[in] *vnode: point to struct j6_pym_dev instance;
 * @param[in] status: water level interrupt status;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_handle_pre_interrupt(struct j6_pym_dev *pym, u32 status)
{
	u32 ctx_id;
	struct vio_node *vnode;

	ctx_id = (u32)osal_atomic_read(&pym->ctx_id);
	vnode = &pym->vnode[ctx_id];
	pym_predone_status_check(vnode, status);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Process pym error interrupt status;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] ctx_id: context id;
 * @param[in] status: error interrupt status;
 * @retval "= 0": not drop;
 * @retval "= 1": drop current frame;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static u32 pym_fault_status_check(struct j6_pym_dev *pym, u32 status)
{
	u32 frame_drop = 0;
	u32 ctx_id;

	if ((status & INTR_PYM_FRAME_DROP) != 0u) {
		vio_err("[P%d] %s: hw drop frame, status 0x%x\n", pym->hw_id, __func__, status);
		pym_set_dma_reset(pym->base_reg);
		frame_drop = 1;
	}

	if ((status & INTR_PYM_DMA_RESET_DONE) != 0u) {
		vio_reset_control(PYM_MODULE, pym->hw_id, "pym_pa");
		ctx_id = (u32)osal_atomic_read(&pym->ctx_id);
		vio_recovery_done(&pym->vnode[ctx_id]);
		vio_err("[P%d] %s: dma reset done, status 0x%x\n", pym->hw_id, __func__, status);
	}

	if ((status & INTR_PYM_TIMEOUT) != 0u && pym->work_mode != PYM_OTF_MODE) {
		if (pym->cur_output_flag == 1u) {
			vio_err("[P%d] %s: hw frame timeout, status 0x%x\n",
				pym->hw_id, __func__, status);
			pym_set_force_drop(pym->base_reg);
			pym_hw_dump(pym->base_reg);
		} else {
			vio_warn("[P%d] %s: sw frame timeout, status 0x%x\n",
				pym->hw_id, __func__, status);
		}
	}

	if ((status & INTR_PYM_SIZE_ERROR) != 0u) {
		vio_err("[P%d] %s: size error 0x%x, work mode(%d), status 0x%x\n",
			pym->hw_id, __func__, pym_get_status(pym->base_reg, SIZE_ERR_INDEX),
			pym->work_mode, status);
	}

	return frame_drop;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Get current context id;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval context id value;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 pym_get_active_ctxid(struct j6_pym_dev *pym)
{
	u32 ctx_id, tag_id;

	if (pym->work_mode == PYM_AUTO_MODE) {
		tag_id = pym_get_shd_tag(pym->base_reg);
		ctx_id = pym->ctx_id_map[tag_id];
		osal_atomic_set(&pym->ctx_id, (s32)ctx_id);
		vio_dbg("%s: tag_id %d\n", __func__, tag_id);
	}
	ctx_id = (u32)osal_atomic_read(&pym->ctx_id);
	vio_dbg("%s: ctx_id %d\n", __func__, ctx_id);

	return ctx_id;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check the ROI size error in frame done stage;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval "= 0": not drop;
 * @retval "= 1": drop current frame;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 pym_check_roi_size(struct j6_pym_dev *pym, struct vio_node *vnode)
{
	u32 frame_drop = 0;
	u32 roi_status;

	roi_status = pym_get_status(pym->base_reg, ROI_STATUS_INDEX);
	if ((roi_status & DS_Y_STATUS) != 0u) {
		vio_warn("[P%d][S%d] %s: DS_Y_ROI_STATUS 0x%x, drop one frame %d as fusa req\n",
			pym->hw_id, vnode->flow_id, __func__, roi_status, vnode->frameid.frame_id);
		frame_drop = 1u;
		pym_set_roi_err_clr(pym->base_reg);
	}

	if (pym->stl_drop_flag == 1u) {
		vio_warn("[P%d][S%d] %s: drop one frame %d as fusa req\n",
			pym->hw_id, vnode->flow_id, __func__, vnode->frameid.frame_id);
		pym->stl_drop_flag = 0u;
		frame_drop = 1u;
	}

	return frame_drop;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Process pym frame done or drop interrupt status;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] ctx_id: context id;
 * @param[in] frame_drop: 1 means drop current frame, 0 means not drop;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_fe_status_check(struct j6_pym_dev *pym, u32 frame_drop)
{
	u32 ctx_id;
	struct vio_node *vnode;
	struct pym_subdev *subdev;

	ctx_id = (u32)osal_atomic_read(&pym->ctx_id);
	vnode = &pym->vnode[ctx_id];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vnode->ich_subdev[0], struct pym_subdev, vdev);
	if (pym->work_mode == PYM_AUTO_MODE) {
//		vio_get_head_frame_id(vnode);
#ifdef CONFIG_HOBOT_PYM_QEMU
		vnode->frameid.frame_id = pym_get_qemu_frame_id(pym->base_reg);
		vnode->frameid.tv_sec = pym_get_qemu_timestamp_h(pym->base_reg);
		vnode->frameid.tv_usec = pym_get_qemu_timestamp_l(pym->base_reg);
#endif
	}

	if (osal_test_bit((s32)PYM_DMA_INPUT, &pym->state) && subdev->pym_cfg.expand_layer_en == 0u)
		vio_frame_done(vnode->ich_subdev[0]);

	if (pym->cur_output_flag == 1u) {
		frame_drop |= pym_check_roi_size(pym, vnode);
		if (frame_drop == 1u)
			vio_frame_ndone(vnode->och_subdev[0]);
		else
			vio_frame_done(vnode->och_subdev[0]);
	} else {
		vio_warn("[P%d][S%d][C%d] sw drop one frame %d without buffer\n",
			pym->hw_id, vnode->flow_id, ctx_id, vnode->frameid.frame_id);
		framemgr_print_queues(vnode->och_subdev[0]->cur_fmgr);
		vio_drop_calculate(&vnode->och_subdev[0]->fdebug, SW_DROP, &vnode->frameid);
	}

	vio_loading_calculate(&pym->loading, STAT_FE);
	if ((vnode->leader == 0u) || !(osal_test_bit((s32)PYM_OTF_INPUT, &pym->state)))
		vio_set_hw_free(vnode);

	pym->cur_output_flag = 0;
	pym->irq_status = INTR_PYM_FRAME_DONE;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Process pym frame start interrupt status;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] ctx_id: context id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_fs_status_check(struct j6_pym_dev *pym)
{
	u32 ctx_id = 0;
	struct vio_node *vnode;
	struct vio_subdev *vdev;

	ctx_id = pym_get_active_ctxid(pym);
	vnode = &pym->vnode[ctx_id];
	vdev = vnode->och_subdev[0];

	pym_check_output_enable(pym, ctx_id);
	pym->irq_status = INTR_PYM_FRAME_START;
	if ((osal_test_bit((s32)PYM_OTF_INPUT, &pym->state))
			&& (vnode->leader == 1u))
		vnode->frame_work(vnode);

	if (pym->work_mode == PYM_OTF_MODE || pym->work_mode == PYM_AUTO_MODE)
		vio_get_frame_id(vnode);

	vio_set_stat_info(vnode->flow_id, PYM_MODULE, STAT_FS, vnode->frameid.frame_id);
	vio_fps_calculate(&vnode->ich_subdev[0]->fdebug, &vnode->frameid);

	pym->stl_drop_flag = 0u;
	vio_loading_calculate(&pym->loading, STAT_FS);
	vio_dbg("[S%d][%s][C%d] %s: frameid = %d, timestamps = 0x%llx, tv(%llu.%llu)\n",/*PRQA S 0685,1294*/
			vnode->flow_id, vnode->name, vnode->ctx_id, __func__,
			vnode->frameid.frame_id, vnode->frameid.timestamps,
			vnode->frameid.tv_sec, vnode->frameid.tv_usec);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM handle interrupt for manual mode;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] status: pym interrupt status;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_handle_interrupt_for_manual(struct j6_pym_dev *pym, u32 status)
{
	u32 frame_start = 0;
	u32 frame_end = 0;
	u32 frame_drop = 0;

	if ((status & INTR_PYM_FRAME_START) != 0u)
		frame_start = 1;

	if ((status & INTR_PYM_FRAME_DONE) != 0u)
		frame_end = 1;

	frame_drop = pym_fault_status_check(pym, status);

	if (frame_start == 1u)
		pym_fs_status_check(pym);

	if (frame_end == 1u || frame_drop == 1u)
		pym_fe_status_check(pym, frame_drop);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM handle interrupt for auto mode;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] status: pym interrupt status;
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
static void pym_handle_interrupt_for_auto(struct j6_pym_dev *pym, u32 status)
{
	u32 frame_start = 0;
	u32 frame_end = 0;
	u32 frame_drop = 0;

	if ((status & INTR_PYM_FRAME_START) != 0u)
		frame_start = 1;

	if ((status & INTR_PYM_FRAME_DONE) != 0u)
		frame_end = 1;

	frame_drop = pym_fault_status_check(pym, status);

	if (frame_start == 1u && (frame_end == 1u || frame_drop == 1u)) {
		vio_info("[P%d] %s: fs and fe/fd(%d %d) overlap, irq status = 0x%x\n",
			pym->hw_id, __func__, frame_end, frame_drop, pym->irq_status);
		if (pym->irq_status == INTR_PYM_FRAME_START) {
			pym_fe_status_check(pym, frame_drop);
			pym_fs_status_check(pym);
		} else {
			pym_fs_status_check(pym);
		}
	} else {
		if (frame_end == 1u || frame_drop == 1u) {
			if (pym->irq_status == INTR_PYM_FRAME_START)
				pym_fe_status_check(pym, frame_drop);
			else
				vio_err("[P%d] %s: lost frame start", pym->hw_id, __func__); //previous: N FS/FE + N+1 FS overlap;
		}

		if (frame_start == 1u) {
			if (pym->irq_status == INTR_PYM_FRAME_START) {
				vio_err("[P%d] %s: lost frame end", pym->hw_id, __func__); //previous: N FE + N+1 FS/FE overlap;
				pym_fe_status_check(pym, pym->last_frame_drop);
			}
			pym_fs_status_check(pym);
		}
	}

	pym->last_frame_drop = frame_drop;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief PYM interrupt status handle function;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] status: pym interrupt status;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_handle_interrupt(struct j6_pym_dev *pym, u32 status)
{
	if (pym->work_mode == PYM_AUTO_MODE || pym->work_mode == PYM_OTF_MODE)
		pym_handle_interrupt_for_auto(pym, status);
	else
		pym_handle_interrupt_for_manual(pym, status);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Check the stop state of each channel;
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
static void pym_subdev_close(struct vio_subdev *vdev)
{
	struct vio_node *vnode;
	struct pym_subdev *subdev;
	struct j6_pym_dev *pym;

	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);
	pym = subdev->pym;
	if (osal_atomic_read(&vdev->refcount) == 0) {
		if (vdev->id == VNODE_ID_SRC && subdev->shadow_index < SHADOW_MAX_NUM)
			osal_clear_bit((u32)PYM_SHADOW_GROUP0 + (u32)subdev->shadow_index, &pym->state);
		subdev->preint_mask = PYM_PRE_INT_MASK;
		subdev->shadow_index = INVALID_SHADOW_ID;
		subdev->dynamic_update = 0u;
		subdev->remote_vdev = NULL;
	}

	vio_info("[%s][S%d][C%d] %s\n", vdev->name, vnode->flow_id, vnode->ctx_id, __func__);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Deinitialize pym global parameters;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_device_close(struct j6_pym_dev *pym, s32 rst_en)
{
	osal_mutex_lock(&pym->mlock);
	if (osal_atomic_dec_return(&pym->open_cnt) == 0) {
		pym->state = 0;
		pym->ctx_en_state = 0;
		osal_disable_irq((u32)pym->irq);
		osal_disable_irq((u32)pym->pre_irq);

		if (rst_en == 1) {
			vio_reset_control(PYM_MODULE, pym->hw_id, "pym_apb");
			vio_reset_control(PYM_MODULE, pym->hw_id, "pym_pa");
		}
	}
	osal_mutex_unlock(&pym->mlock);
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Open function of pym driver to initialize parameters of device node;
 * @param[in] *vctx: point to struct vio_subdev instance;
 * @param[in] rst_en: 1 means execute reset operation, 0 means not execute;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 pym_open(struct vio_video_ctx *vctx, s32 rst_en)
{
	s32 ret = 0;
	struct j6_pym_dev *pym;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)vctx->device;
	osal_mutex_lock(&pym->mlock);
	if (osal_atomic_inc_return(&pym->open_cnt) == 1) {
		osal_atomic_set(&pym->rsccount, 0);
		if (rst_en == 1) {
			vio_reset_control(PYM_MODULE, pym->hw_id, "pym_apb");
			vio_reset_control(PYM_MODULE, pym->hw_id, "pym_pa");
		}

		osal_enable_irq((u32)pym->irq);
		osal_enable_irq((u32)pym->pre_irq);

		pym->work_mode = PYM_INVAL_MODE;
		pym->stat_info_flag = 0;
		pym->preint_mask = PYM_PRE_INT_MASK;
		pym->last_preint_mask = PYM_PRE_INT_MASK;
	}
	osal_mutex_unlock(&pym->mlock);
	vio_info("[%s][P%d] %s: cnt %d\n", vctx->name,
		pym->hw_id, __func__, osal_atomic_read(&pym->open_cnt));

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Close function of pym driver to deinitialize parameters of device node;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "=0";
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 pym_close(struct vio_video_ctx *vctx, s32 rst_en)
{
	struct j6_pym_dev *pym;
	struct vio_subdev *vdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	pym = (struct j6_pym_dev *)vctx->device;
	vdev = vctx->vdev;
	if ((vctx->state & BIT((s32)VIO_VIDEO_OPEN)) != 0u) {
		pym_device_close(pym, rst_en);
		return 0;
	}

	pym_subdev_close(vdev);
	pym_device_close(pym, rst_en);

	vio_info("[%s][S%d][C%d] %s: cnt %d\n", vctx->name,
		vctx->flow_id, vctx->ctx_id,
		__func__, osal_atomic_read(&pym->open_cnt));

	return 0;
}
