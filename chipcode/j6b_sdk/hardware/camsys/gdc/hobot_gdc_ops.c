/**
 * @file: hobot_gdc_ops.c
 * @brief       gdc driver internal api
 * @details     provide gdc process and cofigure api
 * @author      kaikai.sun@horizon.ai
 * @date        2023-3-27
 * @version     v0.0.1
 * @copyright   Copyright (C) 2022 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */
#include "hobot_dev_gdc.h"
#include "gdc_hw_api.h"
#include "hobot_gdc_ops.h"

static void gdc_subdev_process(struct vio_subdev *vdev);

/**
 * Purpose: ko version
 * Value: NA
 * Range: hobot_gdc_ops.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct vio_version_info g_gdc_version = {
	.major = 1,
	.minor = 1
};

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Get gdc driver version;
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
s32 gdc_get_version(struct vio_version_info *version)
{
	s32 ret = 0;

	(void)memcpy(version, &g_gdc_version, sizeof(struct vio_version_info));

	return ret;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Get iommu virsual address as subdev;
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
//coverity[HIS_metric_violation:SUPPRESS]
static u8 gdc_set_subdev_config(struct vio_subdev *vdev, struct gdc_iommu_addr *map_addr)
{
	u64 flags = 0;
	u8 dma_enable;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;

	vnode = vdev->vnode;
	framemgr = &vdev->framemgr;
	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_REQUEST);
	vio_x_barrier_irqr(framemgr, flags);
	if (frame != NULL) {
		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, frame, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);

		if (vdev->id == VNODE_ID_SRC) {
			map_addr->in_iommu_addr[0] = frame->vbuf.iommu_paddr[0][0] +
				frame->frameinfo.addr_offset[0][0];
			map_addr->in_iommu_addr[1] = frame->vbuf.iommu_paddr[0][1] +
				frame->frameinfo.addr_offset[0][1];
			vio_fps_calculate(&vdev->fdebug, &vnode->frameid);
			(void)memcpy(&vnode->frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));
		} else {
			map_addr->out_iommu_addr[0] = frame->vbuf.iommu_paddr[0][0] +
				frame->frameinfo.addr_offset[0][0];
			map_addr->out_iommu_addr[1] = frame->vbuf.iommu_paddr[0][1] +
				frame->frameinfo.addr_offset[0][1];
		}
		dma_enable = 1u;
	} else {
		vio_set_hw_free(vnode);
		framemgr_print_queues(framemgr);
		if (vnode->ich_subdev[0]->prev == NULL) {
			vio_e_barrier_irqs(vdev, flags);
			for (uint32_t i = 0u; i < VIO_MAX_SUB_PROCESS; i++) {
				if (osal_test_bit(i, &vdev->val_ctx_mask)) {
					vdev->vctx[i]->event = VIO_FRAME_NDONE;
					osal_wake_up_poll(&vdev->vctx[i]->done_wq);
				}
			}
			vio_x_barrier_irqr(vdev, flags);
		}
		vio_warn("[%s][S%d][C%d] %s: no frame\n", vdev->name, vnode->flow_id, vnode->ctx_id, __func__);
		dma_enable = 0u;
	}

	return dma_enable;
}
/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief The gdc worker thread callback function is called by the worker thread created by vpf
* @param[in] *vnode: struct vio_node instance;
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
void gdc_frame_work(struct vio_node *vnode)
{
	u8 dma_enable;
	struct vio_subdev *ich_vdev;
	struct vio_subdev *och_vdev;
	struct gdc_iommu_addr *map_addr;
	struct gdc_subdev *subdev;

	ich_vdev = vnode->ich_subdev[0];
	och_vdev = vnode->och_subdev[0];

	vio_dbg("[S%d][C%d] %s: start, rcount %d\n", vnode->flow_id, vnode->ctx_id,
		__func__, osal_atomic_read(&vnode->rcount));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(ich_vdev, struct gdc_subdev, vdev);
	map_addr = &subdev->map_addr;
	dma_enable = gdc_set_subdev_config(ich_vdev, map_addr);
	if (dma_enable == 0u)
		return;

	dma_enable = gdc_set_subdev_config(och_vdev, map_addr);
	if (dma_enable == 0u) {
		vio_frame_done(ich_vdev);//src frame invalid run;
		return;
	}

	gdc_subdev_process(ich_vdev);
	vio_dbg("[%s][S%d][C%d] %s: done\n", vnode->name, vnode->flow_id, vnode->ctx_id, __func__);
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief config binary address and size registers;
* @param[in] *subdev: point struct gdc_subdev instance;
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static void gdc_config_binary(struct gdc_subdev *subdev)
{
	struct hobot_gdc_dev *gdc;

	gdc = subdev->gdc;
	gdc_set_config_addr(gdc->base_reg, subdev->map_addr.bin_iommu_addr);
	gdc_set_config_size(gdc->base_reg,
		subdev->gdc_setting.gdc_config.config_size / CONFIG_SIZE_OFFSET);

	vio_dbg("%s: config_addr 0x%x config_size %x\n",/*PRQA S 0685,1294*/
		__func__,
		subdev->map_addr.bin_iommu_addr,
		subdev->gdc_setting.gdc_config.config_size);
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief map binary address as smmu;
* @param[in] *subdev: point struct gdc_subdev instance;
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
s32 gdc_iommu_map(struct gdc_subdev *subdev)
{
	s32 ret = 0;
	gdc_settings_t *gdc_setting;
	struct vio_subdev *vdev;
	struct vio_frame *frame;
	struct vio_node *vnode;

	vdev = &subdev->vdev;
	vnode = vdev->vnode;
	frame = &subdev->bin_frame;
	gdc_setting = &subdev->gdc_setting;

	if ((gdc_setting->binary_ion_id != 0) &&
		(gdc_setting->binary_ion_id != frame->frameinfo.ion_id[0][0])) {
		frame->frameinfo.ion_id[0][0] = gdc_setting->binary_ion_id;
		frame->frameinfo.bit_map = 1;
		frame->vbuf.vgroup_info.bit_map = 1;
		frame->vbuf.vgroup_info.info[0].buf_attr.planecount = 1;
		vio_frame_iommu_unmap(vdev->iommu_dev, frame);
		ret = vio_frame_iommu_map(vdev->iommu_dev, frame);
		if (ret < 0) {
			vio_err("[S%d]%s: bin_frame vio_frame_iommu_map failed\n",
				vnode->flow_id, __func__);
			return ret;
		}
		subdev->map_addr.bin_iommu_addr = frame->vbuf.iommu_paddr[0][0] +
			(u32)gdc_setting->binary_offset;
	}

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief unmap binary address as smmu;
* @param[in] *subdev: point struct gdc_subdev instance;
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static void gdc_iommu_ummap(struct gdc_subdev *subdev)
{
	struct vio_subdev *vdev;
	struct vio_frame *frame;

	vdev = &subdev->vdev;
	frame = &subdev->bin_frame;
	vio_frame_iommu_unmap(vdev->iommu_dev, frame);
	frame->frameinfo.ion_id[0][0] = 0;
	frame->buf_shared = 0;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief config input resolution, stride and address;
* @param[in] *subdev: point struct gdc_subdev instance;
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
static void gdc_config_input(struct gdc_subdev *subdev)
{
	u32 lineoffset;
	u32 total_planes;
	u32 *input_addr;
	u32 y_bit_depth_val = 0u;
	struct hobot_gdc_dev *gdc;
	gdc_config_t *gdc_cfg;

	gdc = subdev->gdc;
	gdc_cfg = &subdev->gdc_setting.gdc_config;
	total_planes = gdc_cfg->total_planes;
	input_addr = subdev->map_addr.in_iommu_addr;
	vio_dbg("%s: plane_num %d stride %d height %d div_w %d div_h %d\n",
			__func__, total_planes,
			gdc_cfg->input_stride, gdc_cfg->input_height,
			gdc_cfg->div_width, gdc_cfg->div_height);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (gdc_cfg->sequential_mode == 1u) {
		y_bit_depth_val = Y_BIT_DEPTH_10_VAL;
	} else if (gdc_cfg->sequential_mode == 2u) {
		y_bit_depth_val = Y_BIT_DEPTH_12_VAL;
	} else {
		y_bit_depth_val = Y_BIT_DEPTH_8_VAL;
	}
#endif

	gdc_set_rdma_img_width(gdc->base_reg, gdc_cfg->input_width | y_bit_depth_val);
	gdc_set_rdma_img_height(gdc->base_reg, gdc_cfg->input_height);
	if (total_planes > YUV_PLANE_0) {
		lineoffset = gdc_cfg->input_stride;
		gdc_set_rdma0_img_addr(gdc->base_reg, input_addr[YUV_PLANE_0]);
		gdc_set_rdma0_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P0 lineoffset %d\n", __func__, lineoffset);
		vio_dbg("%s: P0 addr 0x%x\n", __func__, input_addr[YUV_PLANE_0]);
	}

	if (total_planes > YUV_PLANE_1) {
		lineoffset = gdc_cfg->input_stride >> gdc_cfg->div_width;
		gdc_set_rdma1_img_addr(gdc->base_reg, input_addr[YUV_PLANE_1]);
		gdc_set_rdma1_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P1 lineoffset %d\n", __func__, lineoffset);
		vio_dbg("%s: P1 addr 0x%x\n", __func__, input_addr[YUV_PLANE_1]);
	}

	if (total_planes > YUV_PLANE_2) {
		lineoffset = gdc_cfg->input_stride >> gdc_cfg->div_width;
		gdc_set_rdma2_img_addr(gdc->base_reg, input_addr[YUV_PLANE_2]);
		gdc_set_rdma2_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P2 lineoffset %d\n", __func__, lineoffset);
		vio_dbg("%s: P2 addr 0x%x\n", __func__, input_addr[YUV_PLANE_2]);
	}
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief config output resolution, stride and address;
* @param[in] *subdev: point struct gdc_subdev instance;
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
static void gdc_config_output(struct gdc_subdev *subdev)
{
	u32 lineoffset;
	u32 total_planes;
	u32 *output_addr;
	struct hobot_gdc_dev *gdc;
	gdc_config_t *gdc_cfg;

	gdc = subdev->gdc;
	gdc_cfg = &subdev->gdc_setting.gdc_config;
	total_planes = gdc_cfg->total_planes;
	output_addr = subdev->map_addr.out_iommu_addr;
	vio_dbg("%s: plane_num %d stride %d height %d div_w %d div_h %d\n",/*PRQA S 0685,1294*/
			__func__, total_planes,
			gdc_cfg->output_stride, gdc_cfg->output_height,
			gdc_cfg->div_width, gdc_cfg->div_height);

	gdc_set_wdma_img_width(gdc->base_reg, gdc_cfg->output_width);
	gdc_set_wdma_img_height(gdc->base_reg, gdc_cfg->output_height);
	if (total_planes > YUV_PLANE_0) {
		lineoffset = gdc_cfg->output_stride;
		gdc_set_wdma0_img_addr(gdc->base_reg, output_addr[YUV_PLANE_0]);
		gdc_set_wdma0_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P0 lineoffset %d\n", __func__, lineoffset);/*PRQA S 0685,1294*/
		vio_dbg("%s: P0 addr 0x%x\n", __func__, output_addr[YUV_PLANE_0]);/*PRQA S 0685,1294*/
	}

	if (total_planes > YUV_PLANE_1) {
		lineoffset = gdc_cfg->output_stride >> gdc_cfg->div_width;
		gdc_set_wdma1_img_addr(gdc->base_reg, output_addr[YUV_PLANE_1]);
		gdc_set_wdma1_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P1 lineoffset %d\n", __func__, lineoffset);/*PRQA S 0685,1294*/
		vio_dbg("%s: P1 addr 0x%x\n", __func__, output_addr[YUV_PLANE_1]);/*PRQA S 0685,1294*/
	}

	if (total_planes > YUV_PLANE_2) {
		lineoffset = gdc_cfg->output_width >> gdc_cfg->div_width;
		gdc_set_wdma2_img_addr(gdc->base_reg, output_addr[YUV_PLANE_2]);
		gdc_set_wdma2_line_offset(gdc->base_reg, lineoffset);
		vio_dbg("%s: P2 lineoffset %d\n", __func__, lineoffset);/*PRQA S 0685,1294*/
		vio_dbg("%s: P2 addr 0x%x\n", __func__, output_addr[YUV_PLANE_2]);/*PRQA S 0685,1294*/
	}
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief init gdc hardware global registers;
* @param[in] *subdev: point struct gdc_subdev instance;
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static void gdc_init(struct gdc_subdev *subdev)
{
	struct hobot_gdc_dev *gdc;
	u32 ch1_value = ((u32)gdc_get_default_color() >> SHIFT_16) & MASK_8;
	u32 ch2_value = ((u32)gdc_get_default_color() >> SHIFT_8) & MASK_8;
	u32 ch3_value = (u32)gdc_get_default_color() & MASK_8;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ch1_value <<= SHIFT_4;
	ch2_value <<= SHIFT_4;
	ch3_value <<= SHIFT_4;
#endif

	gdc = subdev->gdc;
	gdc_process_enable(gdc->base_reg, 0);
	gdc_process_reset(gdc->base_reg, 1);
	gdc_process_reset(gdc->base_reg, 0);
	gdc_set_default_ch1(gdc->base_reg, ch1_value);
	gdc_set_default_ch2(gdc->base_reg, ch2_value);
	gdc_set_default_ch3(gdc->base_reg, ch3_value);
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief set gdc_settings parameters
* @param[in] *gdc: gdc ip device
* @param[in] *gdc_settings: gdc settings parameters
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static void gdc_hw_config(struct gdc_subdev *subdev)
{
	//reset gdc hw
	gdc_init(subdev);

	//config gdc binary
	gdc_config_binary(subdev);

	//config input
	gdc_config_input(subdev);

	//config outputs
	gdc_config_output(subdev);
}


/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief This function starts the gdc block and writing 0->1 transition is necessary for trigger;
* @param[in] *gdc: gdc ip device
* @param[in] *gdc_settings: gdc settings parameters
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static void gdc_hw_start(struct hobot_gdc_dev *gdc)
{
	gdc_process_enable(gdc->base_reg, 0);
	gdc_process_enable(gdc->base_reg, 1);
	vio_dbg("[C%d] %s\n", osal_atomic_read(&gdc->ctx_id), __func__);/*PRQA S 0685,1294*/
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief start once gdc process
* @param[in] *vctx: vpf framework context
* @param[in] *gdc_cfg: gdc settings parameters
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
static void gdc_subdev_process(struct vio_subdev *vdev)
{
	struct hobot_gdc_dev *gdc;
	struct vio_node *vnode;
	struct gdc_subdev *subdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	gdc = subdev->gdc;
	vnode = vdev->vnode;
	osal_atomic_set(&gdc->ctx_id, (s32)vnode->ctx_id);
	vio_set_stat_info(vnode->flow_id, GDC_MODULE, STAT_FS, vnode->frameid.frame_id);
	gdc_hw_config(subdev);
	gdc->stl_drop_flag = 0u;
	gdc_hw_start(gdc);
	vio_loading_calculate(&gdc->loading, STAT_FS);
	gdc->state = (u32)GDC_DEV_PROCESS;

	vio_dbg("[S%d][C%d] %s done\n", vnode->flow_id, vnode->ctx_id, __func__);
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Check whether the input channel binding attribute is valid or not;
* @param[in] *vdev: point to struct vio_subdev instance;
* @param[in] *chn_attr: stored input channel attribute;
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
static s32 gdc_check_ichn_bind_param(struct vio_subdev *vdev, struct vio_chn_attr *chn_attr)
{
	s32 ret = 0;
	struct gdc_subdev *subdev;
	gdc_config_t *gdc_cfg;
	s32 expect_format = (s32)MEM_PIX_FMT_NV12;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	gdc_cfg = &subdev->gdc_setting.gdc_config;
	if (gdc_cfg->input_width != chn_attr->width ||
		gdc_cfg->input_height != chn_attr->height) {
		vio_err("%s: wrong resolution(%d * %d), expect(%d * %d)", __func__,
			gdc_cfg->input_width, gdc_cfg->input_height,
			chn_attr->width, chn_attr->height);
		return -EFAULT;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (gdc_cfg->sequential_mode == 1u) {
		expect_format = (s32)MEM_PIX_FMT_NV12_10_8_8;
	} else if (gdc_cfg->sequential_mode == 2u) {
		expect_format = (s32)MEM_PIX_FMT_NV12_12_8_8;
	} else {
		expect_format = (s32)MEM_PIX_FMT_NV12;
	}
#endif

	if (gdc_cfg->input_stride != chn_attr->wstride) {
		vio_err("%s: wrong stride %d, expect %d", __func__,
			gdc_cfg->input_stride, chn_attr->wstride);
		return -EFAULT;
	}

	if (chn_attr->format != expect_format) {
		vio_err("%s: wrong format(%d), expect(%d)\n", __func__,
			chn_attr->format, expect_format);
		return -EFAULT;
	}

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Store output channel binding attribute;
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
static void gdc_set_ochn_bind_param(struct vio_subdev *vdev)
{
	struct gdc_subdev *subdev;
	gdc_config_t *gdc_cfg;
	s32 format = (s32)MEM_PIX_FMT_NV12;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	gdc_cfg = &subdev->gdc_setting.gdc_config;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (gdc_cfg->sequential_mode == 1u) {
		format = (s32)MEM_PIX_FMT_NV12_10_8_8;
	} else if (gdc_cfg->sequential_mode == 2u) {
		format = (s32)MEM_PIX_FMT_NV12_12_8_8;
	} else {
		format = (s32)MEM_PIX_FMT_NV12;
	}
#endif

	vdev->chn_attr.width = gdc_cfg->output_width;
	vdev->chn_attr.height = gdc_cfg->output_height;
	vdev->chn_attr.wstride = gdc_cfg->output_stride;
	vdev->chn_attr.vstride =  gdc_cfg->output_height;
	vdev->chn_attr.format = format;
}

/**
 * @NO{S09E03C01}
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
s32 gdc_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	s32 ret = 0;

	if (vdev->id == VNODE_ID_SRC) {
		if (bind_type == CHN_BIND_M2M)
			ret = gdc_check_ichn_bind_param(vdev, &remote_vdev->chn_attr);
		else {
			ret = -EINVAL;
			vio_err("[%s] gdc only support CHN_BIND_M2M, bind_type = %d\n", vdev->name, bind_type);
		}
	} else {
		gdc_set_ochn_bind_param(vdev);
	}

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief check gdc interrupt status
* @param[in] status: interrupt status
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
static s32 gdc_check_status(u32 status)
{
	s32 ret = 0;

	if ((status & INTR_GDC_BUSY) != 0u) {
		vio_err("%s GDC busy\n", __func__);
	}
	if ((status & INTR_GDC_ERROR) != 0u) {
		if ((status & INTR_GDC_CONF_ERROR) != 0u)
			vio_err("%s GDC configuration error\n", __func__);

		if ((status & INTR_GDC_USER_ABORT) != 0u)
			vio_err("%s GDC user abort(stop/reset command)\n", __func__);

		if ((status & INTR_GDC_AXI_READER_ERROR) != 0u)
			vio_err("%s GDC AXI reader error\n", __func__);

		if ((status & INTR_GDC_AXI_WRITER_ERROR) != 0u)
			vio_err("%s GDC AXI writer error\n", __func__);

		if ((status & INTR_GDC_UNALIGNED_ACCESS) != 0u)
			vio_err("%s GDC address pointer is not aligned\n", __func__);

		if ((status & INTR_GDC_INCOMPATIBLE_CONF) != 0u)
			vio_err("%s GDC incopatible configuration\n", __func__);
		ret = -1;
	}
	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief force gdc hardware stop
* @param[in] *vctx: vpf framework context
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
static s32 gdc_force_stop(struct hobot_gdc_dev *gdc)
{
	u32 status;
	s32 ret = 0;

	if (gdc->state == (u32)GDC_DEV_PROCESS) {
		gdc_process_reset(gdc->base_reg, 1);
		gdc_process_reset(gdc->base_reg, 0);

		osal_msleep(WAIT_TIMEOUT);
		status = gdc_get_status(gdc->base_reg);
		if ((status & INTR_GDC_BUSY) != 0u)
			vio_warn("%s: status = 0x%x, gdc still busy, please check",
				__func__, status);
		else
			vio_info("%s sucessfully\n", __func__);
	} else {
		vio_info("%s: gdc is already free\n", __func__);
	}

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc check stl drop flag
* @param[in] *gdc: gdc ip device
* @param[in] *vnode: point to struct vio_node instance
* @retval drop flag
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static u32 gdc_check_stl_drop(struct hobot_gdc_dev *gdc, struct vio_node *vnode)
{
	u32 drop_flag = 0u;

	if (gdc->stl_drop_flag == 1u) {
		drop_flag = 1u;
		gdc->stl_drop_flag = 0u;
		vio_warn("%s: drop one frame %d as fusa req\n", __func__, vnode->frameid.frame_id);
	}

	return drop_flag;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc interrupt handle
* @param[in] *gdc: gdc ip device
* @param[in] *status: interrupt status
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
void gdc_handle_interrupt(struct hobot_gdc_dev *gdc, u32 status)
{
	u32 ctx_id;
	u32 gdc_status;
	struct vio_node *vnode;

	ctx_id = (u32)osal_atomic_read(&gdc->ctx_id);
	vnode = &gdc->vnode[ctx_id];

	gdc_status = gdc_get_status(gdc->base_reg);
	vio_dbg("[S%d][C%d] %s: status 0x%x gdc_status = 0x%x\n",
		vnode->flow_id, ctx_id, __func__, status, gdc_status);

	if (status == 0u) {
		gdc_check_status(gdc_status);
		vio_frame_ndone(vnode->ich_subdev[0]);
		vio_frame_ndone(vnode->och_subdev[0]);
	} else {
		vio_frame_done(vnode->ich_subdev[0]);

		if (gdc_check_status(gdc_status) == 0 && gdc_check_stl_drop(gdc, vnode) == 0u)
			vio_frame_done(vnode->och_subdev[0]);
		else
			vio_frame_ndone(vnode->och_subdev[0]);
	}

	vio_set_stat_info(vnode->flow_id, GDC_MODULE, STAT_FE, vnode->frameid.frame_id);

	gdc->state = (u32)GDC_DEV_FREE;
	vio_loading_calculate(&gdc->loading, STAT_FE);

	vio_set_hw_free(vnode);
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Check gdc hw status when timeout;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
s32 gdc_check_hw_status(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)vctx->device;
	if (vctx->ctx_id == (u32)osal_atomic_read(&gdc->ctx_id)) {
		if (gdc->state == (u32)GDC_DEV_PROCESS)
			gdc_handle_interrupt(gdc, 0);

		gdc_hw_dump(gdc->base_reg);
	}
	vio_info("[S%d][C%d] %s: done\n", vctx->flow_id, vctx->ctx_id, __func__);

	return ret;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc character device node open interface
* @param[in] *vctx: vpf framework context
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
s32 gdc_subdev_open(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct hobot_gdc_dev *gdc;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)vctx->device;
	osal_mutex_lock(&gdc->mlock);

	if (osal_atomic_inc_return(&gdc->open_cnt) == 1) {
		gdc_fusa_set_pwd(gdc->base_reg, PASSWD_KEY);
		gdc_set_irq_mask(gdc->base_reg, 0);
		osal_enable_irq((u32)gdc->irq);
		if (gdc->vstl != NULL && gdc->vstl->stl_ops.stl_enable != NULL)
			gdc->vstl->stl_ops.stl_enable(gdc);
	}
	osal_mutex_unlock(&gdc->mlock);
	vctx->state = BIT((s32)VIO_VIDEO_OPEN);
	vio_info("[%s][C%d] %s: cnt %d\n", vctx->name, vctx->ctx_id,
		__func__, osal_atomic_read(&gdc->open_cnt));

	return ret;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Deinitialize gdc global parameters;
 * @param[in] *gdc: point to struct j6_pym_dev instance;
 * @param[in] rst_en: Decide whether to rest ip
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void gdc_device_close(struct hobot_gdc_dev *gdc, s32 rst_en)
{
	osal_mutex_lock(&gdc->mlock);
	if (osal_atomic_dec_return(&gdc->open_cnt) == 0) {
		osal_disable_irq((u32)gdc->irq);
		gdc_force_stop(gdc);

		if (gdc->vstl != NULL && gdc->vstl->stl_ops.stl_disable != NULL)
			gdc->vstl->stl_ops.stl_disable(gdc);
		gdc_set_irq_mask(gdc->base_reg, 1);
		gdc_fusa_set_pwd(gdc->base_reg, DEFAULT_PASSWD_KEY);

		if (rst_en == 1)
			vio_reset_control(GDC_MODULE, gdc->hw_id, "gdc_rst");
	}
	osal_mutex_unlock(&gdc->mlock);
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief gdc character device node close interface
* @param[in] *vctx: piont to struct vio_video_ctx instance;;
* @param[in] rst_en: Decide whether to rest ip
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
s32 gdc_subdev_close(struct vio_video_ctx *vctx, s32 rst_en)
{
	struct vio_subdev *vdev;
	struct hobot_gdc_dev *gdc;
	struct gdc_subdev *subdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gdc = (struct hobot_gdc_dev *)vctx->device;

	if ((vctx->state & BIT((s32)VIO_VIDEO_OPEN)) != 0u) {
		gdc_device_close(gdc, rst_en);
		return 0;
	}

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);

	gdc_iommu_ummap(subdev);
	gdc_device_close(gdc, rst_en);

	vio_info("[%s][S%d][C%d] %s: cnt %d\n",
		vctx->name, vctx->flow_id, vctx->ctx_id,
		__func__, osal_atomic_read(&gdc->open_cnt));

	return 0;
}
