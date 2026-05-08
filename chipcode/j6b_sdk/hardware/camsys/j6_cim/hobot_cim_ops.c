/**
 * @file: hobot_cim_ops.c
 * @
 * @NO{S10E04C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot_dev_cim.h"
#include "cim_hw_api.h"
#include "hobot_cim_ops.h"
#include "hobot_vin_common.h"
#include "vio_config.h"
#include "vio_node_api.h"
#include "vio_metadata_api.h"
#ifdef CIM_TIME_SYNC
#ifdef __linux__
#include "hobot_global_time.h"
#elif defined(__QNX__)
#include "global_time.h"
#include "ptp_clock.h"
#endif
#endif
#include "hobot_camsys_ops.h"
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "hobot_j6p_rst.h"
#endif

/**
 * Purpose: Reset or not
 * Range: 0~1
 * Attention: NA
 */
extern int g_cim_rst_en;
extern int g_rgbir_order;
extern int g_shift_bit;
extern int g_tpn_fps;

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t hb_reset_notify(uint32_t id, uint32_t event);
#ifdef CIM_TIME_SYNC
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],  ## violation reason SYSSW_V_8.5_00
extern int32_t hobot_get_global_time_type(uint32_t *global_time_type);
extern int32_t hobot_get_phc_index(uint32_t *phc_index);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern s32 hobot_eth_get_phc_time(osal_time_t *ts);
#endif
static void nisp_rgbir_init(const struct vin_node_subdev *subdev);
static void nisp_param_update(const struct vin_node_subdev *subdev);
#define MUTI_PASSTHRU_WT_CTRL 0xE00Fu
#define SPARATE_MASTER 1u
#define SPARATE_SLAVE 2u

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert output channel number to corresponding DMA write channel
 * @retval Corresponding DMA write channel (MAIN_WR_CH/ROI_WR_CH/EMB_WR_CH)
 * @param[in] ochn: ochn Output channel number (VIN_MAIN_FRAME/VIN_ROI/VIN_EMB)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u8 cim_ochn_to_wr_chn(u8 ochn)
{
	if (ochn == (u8)VIN_MAIN_FRAME)
		return MAIN_WR_CH;
	if (ochn == (u8)VIN_ROI)
		return ROI_WR_CH;
	if (ochn == (u8)VIN_EMB)
		return EMB_WR_CH;

	return 0;
}

#if CIM_PREINT_EN
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert DMA write channel back to output channel number
 * @retval Corresponding DMA write channel (MAIN_WR_CH/ROI_WR_CH/EMB_WR_CH)
 * @param[in] wr_chn: DMA write channel (MAIN_WR_CH/ROI_WR_CH/EMB_WR_CH)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u8 cim_wr_chn_to_ochn(u8 wr_chn)
{
	if (wr_chn == MAIN_WR_CH)
		return (u8)VIN_MAIN_FRAME;
	if (wr_chn == ROI_WR_CH)
		return (u8)VIN_ROI;
	if (wr_chn == EMB_WR_CH)
		return (u8)VIN_EMB;

	return 0;
}
#endif

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: CIM notify cmm mask or not
 * @retval None
 * @param[in] cim: CIM device structure pointer
 * @param[in] mask: 1: mask; 0: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_notify_cmm_mask(struct j6_cim_dev *cim, u8 ipi_index, u8 roi_en, u8 dual_en, u32 mask)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	u32 roi_cmd = 0u, dual_cmd = 0u;

	if (ipi_index != CMM_MNR_CHN)
		return;

	switch (vio_get_hw_id(cim->hw_id)) {
		case CIM0_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE0_CIM_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE0_CIM_DUAL_CLK_OUT;
			break;
		case CIM1_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE1_CIM_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE1_CIM_DUAL_CLK_OUT;
			break;
		case CIM2_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE2_CIM_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE2_CIM_DUAL_CLK_OUT;
			break;
		case CIM3_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE3_CIM_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE3_CIM_DUAL_CLK_OUT;
			break;
		case CIM4_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE_LITE_CIM0_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE_LITE_CIM0_DUAL_CLK_OUT;
			break;
		case CIM5_HW_ID:
			roi_cmd = RST_IDX_CMM_CPE_LITE_CIM1_ROI_DUAL_CLK_OUT;
			dual_cmd = RST_IDX_CMM_CPE_LITE_CIM1_DUAL_CLK_OUT;
			break;
		default:
			vio_err("%s: wrong hw id %d\n", __func__, cim->hw_id);
			break;
	}
	if (roi_en == 1u && roi_cmd != 0u)
		hb_reset_notify(roi_cmd, mask);
	if (dual_en == 1u && dual_cmd != 0u)
		hb_reset_notify(dual_cmd, mask);
	vio_info("%s: cim%d roi_en %d dual_en %d mask %d\n", __func__,
				cim->hw_id, roi_en, dual_en, mask);
#endif
}
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle CIM overflow recovery by injecting overflow operation
 * @retval None
 * @param[in] cim: CIM device structure pointer
 * @param[in] ipi_channel: Target IPI channel number
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_recovery_workaround(struct j6_cim_dev *cim, u8 ipi_channel)
{
	cim_overflow_inject(cim->base_reg, ipi_channel);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get private attributes structure for VIN sub-device
 * @retval Pointer to CIM private attributes structure
 * @param[in] subdev: VIN node sub-device structure pointer
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static struct vin_cim_private_s *cim_get_priv_by_subdev(const struct vin_node_subdev *subdev)
{
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_node_subdev *src_subdev;

	vin_node_dev = subdev->vin_node_dev;
	if (subdev->ctx_id == MAX_VIN_CTX_ID) {
		vio_warn("%s: wrong ctx_id 0x%x", __func__, MAX_VIN_CTX_ID);
		src_subdev = &vin_node_dev->src_subdev[0];
	} else {
		src_subdev = &vin_node_dev->src_subdev[subdev->ctx_id];
	}

	return &src_subdev->cim_private_attr;
}



static inline void cim_set_drop_info(u32 flow_id, u32 frame_id)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct vio_node *vnode;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_cim_dev *cim;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL)
		return;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);

	if (cim_priv_attr->sparate_frames_en != 0u && cim != NULL) {
		vio_set_drop_info(cim->master_flow_id, frame_id);
		vio_set_drop_info(cim->slave_flow_id, frame_id);
	} else {
		vio_set_drop_info(flow_id, frame_id);
	}

#else
	vio_set_drop_info(flow_id, frame_id);
#endif
}
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configuration of embeded_data
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_config_embeded_data(struct vin_node_subdev *subdev,
		const vin_ochn_attr_t *vin_ochn_attr)
{
	u8 ipi_channel;
	u32 bytes_per_line;
	struct j6_cim_dev *cim;
	/* vin_ochn_attr_t *vin_ochn_attr; */
	const struct vin_emb_attr_s *emb_attr;
	struct vin_cim_private_s *cim_priv_attr;
	const vin_basic_attr_t *basic_attr = NULL;;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	emb_attr = (const struct vin_emb_attr_s *)&vin_ochn_attr->emb_attr;
	basic_attr = (const vin_basic_attr_t *)&vin_ochn_attr->vin_basic_attr;

	if (vin_ochn_attr->emb_en == 0u)
		return 0;

	subdev->vdev.pingpong_ring = (u8)vin_ochn_attr->pingpong_ring;
	cim_priv_attr->embeded_dependence = (u8)emb_attr->embeded_dependence;
	if (cim_priv_attr->embeded_dependence == 1u) {
		if (vin_ochn_attr->roi_en != 1u &&
			basic_attr->format == HW_FORMAT_YUV422_8BIT) {
			cim_priv_attr->soft_embeded_en = 1u;
			vio_info("%s use soft separate emb\n", __func__);
			return 0;
		}

		if (vin_ochn_attr->roi_en != 1u &&
			basic_attr->format != HW_FORMAT_YUV422_8BIT) {
			vio_err("%s roi_en not enable, raw dependence emb must use roi crop\n", __func__);
			return -EFAULT;
		}
	}

	bytes_per_line = vin_get_perline_size(emb_attr->embeded_width,
			basic_attr->pack_mode,
			basic_attr->format);

	cim_set_emb_size(cim->base_reg, ipi_channel,
			emb_attr->embeded_width,
			emb_attr->embeded_height);

	if (emb_attr->embeded_dependence == 0u) {
		cim_set_emb_src(cim->base_reg, ipi_channel, 0);
		cim_set_emb_roi_en(cim->base_reg, ipi_channel, 0);
	}
	if (emb_attr->embeded_dependence == 1u) {
		cim_set_emb_src(cim->base_reg, ipi_channel, 1);
		cim_set_emb_roi_en(cim->base_reg, ipi_channel, 1);
		cim_set_emb_roi_start(cim->base_reg, ipi_channel,
				vin_ochn_attr->roi_attr.roi_x,
				vin_ochn_attr->roi_attr.roi_y);
	}
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);

	dma_set_res_size(cim->base_reg, ipi_channel, EMB_WR_CH,
			bytes_per_line, emb_attr->embeded_height);
	dma_set_stride_len(cim->base_reg, ipi_channel, EMB_WR_CH,
			basic_attr->wstride);
	dma_set_intr_linenum(cim->base_reg, ipi_channel, EMB_WR_CH, 7u,
			emb_attr->embeded_height - 1u);

	/* cim_priv_attr->.embeded_start_cnt = 2; */
	cim_priv_attr->embeded_en = (u8)vin_ochn_attr->emb_en;
	cim_priv_attr->pack_mode[VIN_EMB] = (u8)basic_attr->pack_mode;
	vio_info("%s embeded_en %d, embeded_dependence %d pingpong_ring %d\n", __func__,
			cim_priv_attr->embeded_en, cim_priv_attr->embeded_dependence, vin_ochn_attr->pingpong_ring);

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure online ISP processing
 * @retval None
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable/disable flag (1-enable, 0-disable)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_config_online_isp(const struct vin_node_subdev *subdev, u8 enable)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct vin_cim_private_s *cim_priv_attr;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);

	cim_set_online_isp(cim->base_reg, ipi_channel, enable);
	cim_enable_online_isp(cim->base_reg, ipi_channel, enable);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure online PYM processing
 * @retval None
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable/disable flag (1-enable, 0-disable)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_config_online_pym(const struct vin_node_subdev *subdev, u8 enable)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct vin_cim_private_s *cim_priv_attr;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);

	cim_set_online_pym(cim->base_reg, ipi_channel, enable);
	cim_enable_online_pym(cim->base_reg, ipi_channel, enable);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Enable/disable online output processing (ISP/PYM)
 * @retval None
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable/disable flag (1-enable, 0-disable)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_enable_online_output(const struct vin_node_subdev *subdev, u8 enable)
{
	if (subdev->vin_attr.vin_node_attr.cim_attr.cim_isp_flyby)
		cim_config_online_isp(subdev, enable);

	if (subdev->vin_attr.vin_node_attr.cim_attr.cim_pym_flyby)
		cim_config_online_pym(subdev, enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Enable/disable online output processing in pre stage
 * @retval None
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable/disable flag (1-enable, 0-disable)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_pre_enable_otf(const struct vin_node_subdev *subdev, u32 enable)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct vin_cim_private_s *cim_priv_attr;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);

	if (subdev->vin_attr.vin_node_attr.cim_attr.cim_isp_flyby)
		cim_enable_online_isp(cim->base_reg, ipi_channel, (u8)enable);

	if (subdev->vin_attr.vin_node_attr.cim_attr.cim_pym_flyby)
		cim_enable_online_pym(cim->base_reg, ipi_channel, (u8)enable);

	cim_set_ipi_enable(cim->base_reg, ipi_channel, enable);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Enable/disable dma output;
 * @retval None
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable/disable flag (1-enable, 0-disable)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_enable_ddr_output(const struct vin_node_subdev *subdev, u8 enable)
{
	struct vin_cim_private_s *cim_priv_attr;
	struct j6_cim_dev *cim;
	u8 ipi_channel;
	struct j6_vin_node_dev *vin_dev;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	vin_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_dev->hw_id);
	ipi_channel = cim_priv_attr->ipi_index;

	if (cim_priv_attr->ddr_en) {
		cim_set_wr_en(cim->base_reg, ipi_channel, MAIN_WR_CH, enable);
		cim_set_dma_en(cim->base_reg, ipi_channel, MAIN_WR_CH, enable);
	}
	if (cim_priv_attr->embeded_en) {
		cim_set_wr_en(cim->base_reg, ipi_channel, EMB_WR_CH, enable);
		cim_set_dma_en(cim->base_reg, ipi_channel, EMB_WR_CH, enable);
	}
	if (cim_priv_attr->roi_en[VIN_ROI]) {
		cim_set_wr_en(cim->base_reg, ipi_channel, ROI_WR_CH, enable);
		cim_set_dma_en(cim->base_reg, ipi_channel, ROI_WR_CH, enable);
	}
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Enable or disable hardware interrupts
 * @retval 0: success
 * @retval <0: fail
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_hw_irq_enable(const struct vin_node_subdev *subdev, u8 enable)
{
	struct j6_cim_dev *cim;
	u8 ipi_index;
	struct j6_vin_node_dev *vin_dev;
	struct vin_cim_private_s *cim_priv_attr;

	vin_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_index = cim_priv_attr->ipi_index;

	cim_clear_int_block(cim->base_reg);
	cim_set_fs_mask(cim->base_reg, ipi_index, enable);
	cim_set_fe_mask(cim->base_reg, ipi_index, enable);
	cim_set_werr_mask(cim->base_reg, ipi_index, enable);
	cim_set_herr_mask(cim->base_reg, ipi_index, enable);
	cim_set_ipi_hw_drop(cim->base_reg, ipi_index, enable);
	cim_set_ipi_drop(cim->base_reg, ipi_index, enable);
	cim_set_ipi_drop_done(cim->base_reg, ipi_index, enable);
	/* cim_set_fifo_dma_data_mnr(cim->base_reg, ipi_index, enable); */

	if (cim_priv_attr->ddr_en) {
		dma_frame_done_en(cim->base_reg, ipi_index, MAIN_WR_CH, enable);
		dma_frame_drop_done_en(cim->base_reg, ipi_index, MAIN_WR_CH, enable);
		/* dma_frame_drop_en(cim->base_reg, ipi_index, MAIN_WR_CH, enable); */
		if (cim_priv_attr->water_level_mark == 1u)
			dma_set_intr_mask(cim->base_reg, ipi_index, MAIN_WR_CH,
					enable != 0u ? FIFO_WATER_INT : 0u);
	}

	if (cim_priv_attr->roi_en[VIN_ROI]) {
		dma_frame_done_en(cim->base_reg, ipi_index, ROI_WR_CH, enable);
		dma_frame_drop_done_en(cim->base_reg, ipi_index, ROI_WR_CH, enable);
		/* dma_frame_drop_en(cim->base_reg, ipi_index, ROI_WR_CH, enable); */
	}

	if (cim_priv_attr->embeded_en) {
		dma_frame_done_en(cim->base_reg, ipi_index, EMB_WR_CH, enable);
		dma_frame_drop_done_en(cim->base_reg, ipi_index, EMB_WR_CH, enable);
		/* dma_frame_drop_en(cim->base_reg, ipi_index, EMB_WR_CH, enable); */
		cim_set_emb_werr_intr(cim->base_reg, ipi_index, enable);
		cim_set_emb_herr_intr(cim->base_reg, ipi_index, enable);
	}

	if (cim_priv_attr->ddr_in_en) {
		rdma_frame_done_en(cim->base_reg, ipi_index, enable);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure fifo dma properties
 * @retval 0: success
 * @retval <0: fail
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] ddr: Write some attribute configurations for DDR
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_config_main_frame(struct vin_node_subdev *subdev,
				const vin_ochn_attr_t *cim_ochn_attr)
{
	u8 ipi_channel;
	u32 bytes_per_line;
	u32 width, height;
	u32 i;
	u32 lines;
	struct j6_cim_dev *cim;
	struct j6_vin_node_dev *vin_node_dev;
	vin_ichn_attr_t  *vin_ichn_attr;
	struct vin_node_subdev *src_subdev;
	struct vin_cim_private_s *cim_priv_attr;

	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	vin_node_dev = subdev->vin_node_dev;
	src_subdev = &vin_node_dev->src_subdev[subdev->ctx_id];
	vin_ichn_attr = &src_subdev->vin_attr.vin_ichn_attr;

	if (cim_ochn_attr->roi_en) {
		cim_set_isp_roi_start(cim->base_reg, ipi_channel,
				cim_ochn_attr->roi_attr.roi_x,
				cim_ochn_attr->roi_attr.roi_y);
		cim_set_isp_roi_size(cim->base_reg, ipi_channel,
				cim_ochn_attr->roi_attr.roi_width,
				cim_ochn_attr->roi_attr.roi_height);
		cim_priv_attr->roi_en[VIN_MAIN_FRAME] = 1;
	}

	if (cim_ochn_attr->rawds_en) {
		cim_set_raws_size(cim->base_reg, ipi_channel,
				vin_ichn_attr->width,
				vin_ichn_attr->height);
		if (cim_ochn_attr->rawds_attr.rawds_mode == 0u) {
			cim_set_raws_weight(cim->base_reg, ipi_channel,
					CIM_RAWDS_WEIGHT_0_G0,
					CIM_RAWDS_WEIGHT_0_G1,
					CIM_RAWDS_WEIGHT_0_G2,
					CIM_RAWDS_WEIGHT_0_G3);
		}
		if (cim_ochn_attr->rawds_attr.rawds_mode == 1u) {
			cim_set_raws_weight(cim->base_reg, ipi_channel,
					CIM_RAWDS_WEIGHT_1,
					CIM_RAWDS_WEIGHT_1,
					CIM_RAWDS_WEIGHT_1,
					CIM_RAWDS_WEIGHT_1);
		}
		cim_priv_attr->rawds_en = 1;
	}

	if ((cim_ochn_attr->vin_basic_attr.format == HW_FORMAT_YUV422_10BIT) ||
			(cim_ochn_attr->vin_basic_attr.format == HW_FORMAT_YUV422_8BIT))
		cim_priv_attr->yuv_format = 1;

	if (cim_ochn_attr->ddr_en == 0u)
		return;

	subdev->vdev.pingpong_ring = (u8)cim_ochn_attr->pingpong_ring;
	vio_info("[S%d]%s format 0x%x pack_mode %d ichn->width %d, roi_en %d rawds_en %d, pingpong_ring %d\n",
		subdev->ctx_id, __func__,
		vin_ichn_attr->format, cim_ochn_attr->vin_basic_attr.pack_mode,
		vin_ichn_attr->width, cim_ochn_attr->roi_en, cim_ochn_attr->rawds_en, cim_ochn_attr->pingpong_ring);

	if (cim_ochn_attr->roi_en == 1u && cim_ochn_attr->rawds_en == 1u) {
		width = cim_ochn_attr->roi_attr.roi_width / 2u;
		height = cim_ochn_attr->roi_attr.roi_height / 2u;
	} else if (cim_ochn_attr->roi_en) {
		width = cim_ochn_attr->roi_attr.roi_width;
		height = cim_ochn_attr->roi_attr.roi_height;
	} else if (cim_ochn_attr->rawds_en) {
		width = vin_ichn_attr->width / 2u;
		height = vin_ichn_attr->height / 2u;
	} else {
		width = vin_ichn_attr->width;
		height = vin_ichn_attr->height;
	}

	bytes_per_line = vin_get_perline_size(width,
			cim_ochn_attr->vin_basic_attr.pack_mode,
			vin_ichn_attr->format);

	dma_set_data_endian_mode(cim->base_reg, ipi_channel, MAIN_WR_CH, cim_priv_attr->endian_mode);
	dma_set_res_size(cim->base_reg, ipi_channel, MAIN_WR_CH, bytes_per_line, height);
	dma_set_stride_len(cim->base_reg, ipi_channel, MAIN_WR_CH, cim_ochn_attr->vin_basic_attr.wstride);
	cim_priv_attr->yuv_format = 0;
	cim_priv_attr->ddr_en = 1;
	cim_priv_attr->pack_mode[VIN_MAIN_FRAME] =
		(u8)cim_ochn_attr->vin_basic_attr.pack_mode;
#if CIM_PREINT_EN
	cim_priv_attr->water_level_mark = src_subdev->vin_attr.vin_attr_ex.cim_static_attr.water_level_mark;
#endif

	for (i = 0; i < CIM_MAX_LINE_NUM; i++) {
		lines = (height * (i + 1u) / CIM_MAX_LINE_NUM) - 1u;
		dma_set_intr_linenum(cim->base_reg, ipi_channel, MAIN_WR_CH, (u8)i, lines);
	}
	if ((cim_ochn_attr->vin_basic_attr.format == HW_FORMAT_YUV422_10BIT) ||
			(cim_ochn_attr->vin_basic_attr.format == HW_FORMAT_YUV422_8BIT)) {
		dma_set_res_size(cim->base_reg, ipi_channel, ROI_WR_CH,  bytes_per_line,
				(vin_ichn_attr->height + 1u) / UV_PLANE_SHIFT);
		dma_set_stride_len(cim->base_reg, ipi_channel, ROI_WR_CH, cim_ochn_attr->vin_basic_attr.wstride);
		for (i = 0; i < CIM_MAX_LINE_NUM; i++) {
			lines = (vin_ichn_attr->height * (i + 1u) /
					(UV_PLANE_SHIFT * CIM_MAX_LINE_NUM)) - 1u;
			dma_set_intr_linenum(cim->base_reg, ipi_channel, ROI_WR_CH, (u8)i, lines);
		}
		cim_priv_attr->yuv_format = 1;
	}

	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cim param check
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] cim_cfg: configurations of cim
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 cim_config_param_check(const cim_attr_t *cim_cfg)
{
	s32 ret = 0;
	u32 err_count = 0;
	const cim_func_desc_t  *func;
	const cim_input_tpg_t  *tpg_input;

	func = &cim_cfg->func;
	tpg_input = &cim_cfg->tpg_input;
	if (cim_cfg->vc_index > VC_INDEX_MAX) {
		vio_err("vc index %d is beyong 0~3\n", cim_cfg->vc_index);
		err_count++;
	}

	if (cim_cfg->ipi_channels >= VC_CHANNELS_MAX) {
		vio_err("ipi_channels %d is beyong 0~3\n", cim_cfg->ipi_channels);
		err_count++;
	}

	if ((func->skip_frame != 0u) && (tpg_input->tpg_en == 1u)) {
		vio_err("can't support skip frame in tpg mode\n");
		err_count++;
	}

	if (((func->skip_frame == (u32)CIM_IN_RATIO_SKIP) ||
			(func->skip_frame == (u32)CIM_SOFT_SYNC_SKIP))
			&& (func->input_fps <= func->output_fps)) {
		vio_err("input_fps can't <= output_fps\n");
		err_count++;
	}

	if (err_count > 0u) {
		vio_err("%s err count = %d\n", __func__, err_count);
		ret = -EINVAL;
	}

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Set cim extend attributes
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[in] vin_attr_ex: configurations of vin_attr
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_subdev_init_ex(struct vio_video_ctx *vctx, vin_attr_ex_t *vin_attr_ex)
{
	s32 ret = 0;
	u8 ipi_channel;
	struct vio_node *vnode;
	struct vin_node_subdev *subdev;
	struct j6_cim_dev *cim;
	struct vio_subdev *vdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	dynamic_fps_t *fps;
	fps_ctrl_t *fps_ctrl;
	uint64_t flags;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	fps = &vin_attr_ex->fps_ctrl;
	fps_ctrl = &cim_priv_attr->fps_ctrl;

	if (vin_attr_ex->ex_attr_type == VIN_DYNAMIC_FPS_CTRL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
		memcpy(&fps_ctrl->dynamic_fps, fps, sizeof(dynamic_fps_t));
		if (fps->skip_mode == CIM_HW_SKIP) {
			cim_set_ipi_frame_ctrl(cim->base_reg, ipi_channel,
					fps->hw_extract_m, fps->hw_extract_n);
			cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
			cim_set_frame_extract_en(cim->base_reg, ipi_channel, 1);
		} else if (fps->skip_mode == CIM_IN_RATIO_SKIP) {
			fps_ctrl->curr_cnt = 0;
		} else if (fps->skip_mode == CIM_DISABLE_SKIP) {
			fps_ctrl->curr_cnt = 0;
			cim_set_frame_extract_en(cim->base_reg, ipi_channel, 0);
		} else {
			ret = -EFAULT;
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);
	}

	vio_info("[S%d][ipi%d]%s type %d done\n", vctx->ctx_id, ipi_channel, __func__,
			vin_attr_ex->ex_attr_type);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure common parameters for an output channel
 * @retval None
 * @param[in] subdev: VIN node sub-device structure pointer
 * @param[in] ochn: Output channel identifier (VIN_MAIN_FRAME/VIN_ROI/VIN_EMB)
 * @param[in] vin_basic_attr: Basic attribute configuration structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_config_common_ochn(struct vin_node_subdev *subdev, u8 ochn, vin_basic_attr_t *vin_basic_attr)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct j6_vin_node_dev *vin_node_dev;
	u8 wr_chn;
	struct vin_cim_private_s *cim_priv_attr;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	wr_chn = cim_ochn_to_wr_chn(ochn);

	// todo remove to each config
	cim_set_wr_pack_mode(cim->base_reg, ipi_channel, wr_chn, vin_basic_attr->pack_mode);
	cim_set_wr_data_type(cim->base_reg, ipi_channel, wr_chn, vin_basic_attr->format);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
	dma_set_stride_len(cim->base_reg, ipi_channel, wr_chn, vin_basic_attr->wstride);

	vio_info("[S%d][ochn%d] %s format%d pack_mode%d wstride%d\n", subdev->ctx_id, ochn, __func__,
			vin_basic_attr->format, vin_basic_attr->pack_mode, vin_basic_attr->wstride);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configuration of roi data
 * @retval 0: success
 * @retval <0: fail
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_config_roi_data(struct vin_node_subdev *subdev,
		const vin_ochn_attr_t *vin_ochn_attr)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	u32 bytes_per_line;
	/* u32 i; */
	/* u32 lines; */
	/* vin_ichn_attr_t  *vin_ichn_attr; */
	struct vin_cim_private_s *cim_priv_attr;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);

	if (vin_ochn_attr->roi_en == 0u)
		return;

	cim_set_roi_en(cim->base_reg, ipi_channel, 1);
	cim_set_roi_start(cim->base_reg, ipi_channel,
			vin_ochn_attr->roi_attr.roi_x,
			vin_ochn_attr->roi_attr.roi_y);
	cim_set_roi_size(cim->base_reg, ipi_channel,
			vin_ochn_attr->roi_attr.roi_width,
			vin_ochn_attr->roi_attr.roi_height);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);

	bytes_per_line = vin_get_perline_size(vin_ochn_attr->roi_attr.roi_width,
			vin_ochn_attr->vin_basic_attr.pack_mode,
			vin_ochn_attr->vin_basic_attr.format);

	dma_set_res_size(cim->base_reg, ipi_channel, ROI_WR_CH,
			bytes_per_line, vin_ochn_attr->roi_attr.roi_height);
	dma_set_stride_len(cim->base_reg, ipi_channel, ROI_WR_CH,
			vin_ochn_attr->vin_basic_attr.wstride);

	subdev->vdev.pingpong_ring = (u8)vin_ochn_attr->pingpong_ring;
	cim_priv_attr->roi_en[VIN_ROI] = (u8)vin_ochn_attr->roi_en;
	cim_priv_attr->pack_mode[VIN_ROI] = (u8)vin_ochn_attr->vin_basic_attr.pack_mode;
	vio_info("%s pingpong_ring %d done\n", __func__, vin_ochn_attr->pingpong_ring);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Set ochn attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[in] cim_ochn_attr: Output channel attribute
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_set_ochn_attr(struct vio_video_ctx *vctx, vin_ochn_attr_t *cim_ochn_attr)
{
	s32 ret = 0;
	u32 ipi_channel;
	u8 ochn_id;
	struct j6_cim_dev *cim;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	ochn_id = (u8)(vctx->id - VNODE_ID_CAP);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (cim->hw_id == 0u && ipi_channel== 0u && cim_ochn_attr->ddr_en != 0u) {
		vio_err(" %s invalid param :ddr_enable = %d, %s", __func__, cim_ochn_attr->ddr_en,
				"The main channel of CIM0/IPI0 on the J6B platform does not support DDR write operations.");
		return -EINVAL;
	}
#endif
	cim_config_common_ochn(subdev, ochn_id, &cim_ochn_attr->vin_basic_attr);

	if (ochn_id == (u8)VIN_MAIN_FRAME) {
		cim_config_main_frame(subdev, cim_ochn_attr);
	} else if (ochn_id == (u8)VIN_EMB) {
		ret = cim_config_embeded_data(subdev, cim_ochn_attr);
	} else if (ochn_id == (u8)VIN_ROI) {
		cim_config_roi_data(subdev, cim_ochn_attr);
	} else {
		vio_err(" %s err invalid ochn_id", __func__);
		return -EINVAL;
	}

	vio_info("[S%d][ipi%d][ochn%d]%s done\n", vctx->ctx_id, ipi_channel, ochn_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Set cim input channel attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[in] cim_ichn_attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
int cim_set_ichn_attr(struct vio_video_ctx *vctx, vin_ichn_attr_t *cim_ichn_attr)
{
	s32 ret = 0;
	u8 ipi_channel;
	struct vin_node_subdev *subdev;
	struct j6_cim_dev *cim;
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	cim_attr_t *cim_attr;
	u32 bytes_per_line;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_capacity *cim_cap;
	cim_input_rdma_t *rdma;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(vin_node_dev->hw_id);
	cim_attr = &subdev->vin_attr.vin_node_attr.cim_attr;
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	cim_cap = &cim->cim_cap;
	rdma = &cim_attr->rdma_input;

	if (cim_ichn_attr->width > cim_cap->max_width[ipi_channel]) {
		vio_err("[S%d][ipi%d]%s ichn width%d > max w%d\n", vctx->ctx_id,
				ipi_channel, __func__, cim_ichn_attr->width,
				cim_cap->max_width[ipi_channel]);
		return -EFAULT;
	}

	if (rdma->rdma_en == 1u && cim_cap->rdma_support[ipi_channel] != 1u) {
		vio_err("[S%d][ipi%d]%s not support rdma\n", vctx->ctx_id, ipi_channel, __func__);
		return -EFAULT;
	}

	cim_set_data_type(cim->base_reg, ipi_channel, cim_ichn_attr->format);
	cim_set_image_size(cim->base_reg, ipi_channel, cim_ichn_attr->width, cim_ichn_attr->height);
	cim_set_yuv_swap(cim->base_reg, ipi_channel, cim_attr->y_uv_swap);

	if (rdma->rdma_en) {
		cim_set_wr_pack_mode(cim->base_reg, ipi_channel, DDRIN_WR_CH, rdma->pack_mode);
		cim_set_wr_data_type(cim->base_reg, ipi_channel, DDRIN_WR_CH, cim_ichn_attr->format);

		bytes_per_line = vin_get_perline_size(cim_ichn_attr->width, rdma->pack_mode,
				cim_ichn_attr->format);
		dma_set_res_size(cim->base_reg, ipi_channel, DDRIN_WR_CH,
				bytes_per_line, cim_ichn_attr->height);
		dma_set_stride_len(cim->base_reg, ipi_channel, DDRIN_WR_CH, rdma->stride);
		cim_priv_attr->ddr_in_en = 1;
		osal_set_bit((u32)VIO_NODE_DMA_INPUT, &vnode->state);
	}
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
	vio_info("[S%d][ipi%d]%s pack_mode %d done\n", vctx->ctx_id, ipi_channel, __func__, rdma->pack_mode);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure next frame buffer address
 * @retval IPI enable status after configuration
 * @param[in] vnode: Video node structure
 * @param[in] chn: Channel identifier (DDRIN/MAIN/EMB/ROI)
 * @param[in] pre_stage: Preparation stage flag
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static u8 cim_config_next_frame_addr(struct vio_node *vnode, u8 chn, u32 pre_stage)
{
	struct j6_cim_dev *cim;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_subdev *vdev;
	struct vio_buffer *vbuf;
	u64 flags = 0;
	u8 ipi_en = 0u;
	u8 ipi_index;
	u32 flow_id = 0;
	u32 q_cnt = 0;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;

	if (chn == (u8)VIN_DDRIN)
		vdev = vnode->ich_subdev[0];
	else
		vdev = vnode->och_subdev[chn];
	if (vdev == NULL) {
		vio_err("%s error subdev null,flow_id %d", __func__, vnode->flow_id);
		return ipi_en;
	}
	flow_id = vnode->flow_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	ipi_index = cim_priv_attr->ipi_index;
	stats = &cim->stat[ipi_index];

	framemgr = vdev->cur_fmgr;
	vio_e_barrier_irqs(framemgr, flags);/*PRQA S 2996*/
	frame = peek_frame(framemgr, FS_REQUEST);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
	if (frame != NULL) {
		vbuf = &frame->vbuf;
		switch (vdev->id) {
			case VNODE_ID_SRC:
				dma_set_base_addr(cim->base_reg, ipi_index, DDRIN_WR_CH, vbuf->iommu_paddr[0][0]);
				cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
				cim_set_rd_en(cim->base_reg, ipi_index, 0);
				cim_set_rd_en(cim->base_reg, ipi_index, 1);
				break;
			case VNODE_ID_CAP:
				vio_dbg("[S%d] dma_set_base_addr cap iommu_paddr 0x%x\n",
						vnode->flow_id, vbuf->iommu_paddr[0][0]);
				dma_set_base_addr(cim->base_reg, ipi_index, MAIN_WR_CH, vbuf->iommu_paddr[0][0]);
				if (cim_priv_attr->yuv_format == 1u) {
					dma_set_base_addr(cim->base_reg, ipi_index, ROI_WR_CH,
							vbuf->iommu_paddr[0][1]);
				}
				cim->dma_en_record[ipi_index] |= 1u << MAIN_WR_CH;
				break;
			case VNODE_ID_CAP + (u32)VIN_EMB:
				dma_set_base_addr(cim->base_reg, ipi_index, EMB_WR_CH, vbuf->iommu_paddr[0][0]);
				cim->dma_en_record[ipi_index] |= 1u << EMB_WR_CH;
				break;
			case VNODE_ID_CAP + (u32)VIN_ROI:
				dma_set_base_addr(cim->base_reg, ipi_index, ROI_WR_CH, vbuf->iommu_paddr[0][0]);
				cim->dma_en_record[ipi_index] |= 1u << ROI_WR_CH;
				break;
			default:
				vio_err("%s invalid chn id %d\n", __func__, vdev->id);
				break;
		}

		vio_e_barrier_irqs(framemgr, flags);
		trans_frame(framemgr, frame, FS_PROCESS);
		q_cnt = framemgr->queued_count[FS_PROCESS];
		if (q_cnt > cim->process_limit[ipi_index]) {
			frame = peek_frame(framemgr, FS_PROCESS);
			trans_frame(framemgr, frame, FS_REQUEST);
			vio_warn("[S%d] chn%d proc qcnt already %d, limit %d\n",
					flow_id, chn, q_cnt, cim->process_limit[ipi_index]);
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		vio_x_barrier_irqr(framemgr, flags);
		ipi_en = 1;
	} else {
		framemgr_print_queues(framemgr);
		vio_warn("[S%d] %s chn%d req has not output frame\n", flow_id, __func__, chn);
	}

	if (chn != (u8)VIN_DDRIN && pre_stage == 0u) {
		cim_set_ipi_enable(cim->base_reg, ipi_index, ipi_en);
		cim_set_shd_rdy(cim->base_reg, ipi_index, 1);
	}
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	vio_dbg("[S%d] chn%d %s: done ipi_en%d q_cnt %d\n", flow_id, chn, __func__, ipi_en, q_cnt);

	return ipi_en;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Configure DMA output addresses for all active channels
 * @retval None
 * @param[in] vnode: Video node structure
 * @param[in] pre_stage: Preparation stage flag
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_config_output_addr(struct vio_node *vnode, u32 pre_stage)
{
	u8 main_dma_en = 1u;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	if (cim_priv_attr->ddr_en)
		main_dma_en = cim_config_next_frame_addr(vnode, (u8)VIN_MAIN_FRAME, pre_stage);

	if (cim_priv_attr->embeded_en & main_dma_en)
		cim_config_next_frame_addr(vnode, (u8)VIN_EMB, pre_stage);

	if (cim_priv_attr->roi_en[VIN_ROI] & main_dma_en)
		cim_config_next_frame_addr(vnode, (u8)VIN_ROI, pre_stage);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Process frame metadata and trigger output address configuration
 * @retval None
 * @param[in] vnode: Video node structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_frame_work(struct vio_node *vnode)
{
	cim_config_next_frame_addr(vnode, (u8)VIN_DDRIN, 0);

	vio_dbg("[S%d][%s][C%d] %s done \n",
		vnode->flow_id, vnode->name, vnode->ctx_id, __func__);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle DMA drop completion events
 * @retval None
 * @param[in] cim: CIM device structure
 * @param[in] ipi_channel: IPI channel number
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_drop_done(struct j6_cim_dev *cim, u8 ipi_channel)
{
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_node *vnode;
	struct vio_subdev *vdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);

	// TODO if dma chn is disabled when no buffers

	if (osal_atomic_dec_return(&cim_priv_attr->wait_drop_done) == 0
			&& osal_test_bit((u8)CIM_DROP, &subdev->state)) {
		osal_sema_up(&cim->sem);
		vio_info("%s wake up exception thread\n", __func__);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Re-enable input path during hardware recovery process
 * @retval None
 * @param[in] vnode: Video node structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_recovery_enable_input(struct vio_node *vnode)
{
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct j6_cim_dev *cim;

	if (vnode == NULL) {
		vio_err("%s NULL vnode\n", __func__);
		return;
	}

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);

	cim_drop_done(cim, cim_priv_attr->ipi_index);
	vio_info("cim%d ipi%d ready recovery input\n", cim->hw_id, cim_priv_attr->ipi_index);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Set cim attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[in] cim_attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
s32 cim_subdev_init(struct vio_video_ctx *vctx, cim_attr_t *cim_attr)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct vin_node_subdev *subdev;
	struct j6_cim_dev *cim;
	struct vio_subdev *vdev;
	struct j6_vin_node_dev *vin_node_dev;
	u8 vc_index;
	struct vin_cim_private_s *cim_priv_attr;
	cim_func_desc_t *func;
	dynamic_fps_t *fps;
	fps_ctrl_t *ctrl;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(vin_node_dev->hw_id);

	ret = cim_config_param_check(cim_attr);
	if (ret < 0)
		return -EFAULT;

	subdev->ctx_id = (u8)vctx->ctx_id;
	if (vdev->id != VNODE_ID_SRC)
		return 0;

	vc_index = (u8)cim_attr->vc_index;
	if (osal_test_bit((u32)CIM_IPI0_USED + (u32)vc_index, &cim->state)) {
		subdev->ctx_id = MAX_VIN_CTX_ID;
		vio_err("cim%d ipi%d already used\n", cim->hw_id, vc_index);
		return -EFAULT;
	}
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim_priv_attr->ipi_index = vc_index;
	func = &cim_attr->func;
	ctrl = &cim_priv_attr->fps_ctrl;
	fps = &ctrl->dynamic_fps;

	osal_waitqueue_init(&cim_priv_attr->cim_done_wq);
	osal_complete_init(&cim->stop_complete[cim_priv_attr->ipi_index]);
	memset(&cim->last_sw_frameid[cim_priv_attr->ipi_index], 0 ,sizeof(struct frame_id_desc));
	memset(&cim->timestamps_checker[cim_priv_attr->ipi_index], 0 ,sizeof(u64));
	cim_spin_init(&cim_priv_attr->ipi_slock);

	cim_set_frame_id(cim->base_reg, cim_priv_attr->ipi_index,
			func->enable_frame_id, func->set_init_frame_id);
	cim_priv_attr->initial_frameid = 1u;
	cim_priv_attr->set_init_frame_id = func->set_init_frame_id;
	cim_priv_attr->cnt_shift = 0;
	cim_priv_attr->last_hw_frameid = 0;

	cim_priv_attr->tpg_en = (u8)func->enable_pattern;
	cim_priv_attr->mipi_en = (u8)cim_attr->mipi_en;
	cim_priv_attr->cim_isp_flyby = (u8)cim_attr->cim_isp_flyby;
	cim_priv_attr->cim_pym_flyby = (u8)cim_attr->cim_pym_flyby;

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS],  ## violation reason SYSSW_V_10.5_01
	fps->skip_mode = (cim_skip_type_e)func->skip_frame;
	if (fps->skip_mode == CIM_IN_RATIO_SKIP ||
			fps->skip_mode == CIM_SOFT_SYNC_SKIP) {
		ctrl->curr_cnt = 0;
		fps->out_fps = func->output_fps;
		fps->in_fps = func->input_fps;
	}
	osal_atomic_set(&ctrl->lost_this_frame, 0);
	osal_atomic_set(&ctrl->lost_next_frame, 0);

	if (fps->skip_mode == CIM_HW_SKIP) {
		fps->hw_extract_m = func->hw_extract_m;
		fps->hw_extract_n = func->hw_extract_n;
	}

	if (fps->skip_mode == CIM_FIRST_FRAMES_SKIP) {
		fps->skip_nums = func->skip_nums;
	}

	if (fps->skip_mode == CIM_SOFT_TIME_SKIP || fps->skip_mode == CIM_SOFT_TIME_GET) {
		fps->skip_period_us = func->skip_period_us;
		fps->frame_duration_us = func->frame_duration_us;
		fps->time_phase_us = func->time_phase_us;
	}
	cim_priv_attr->lpwm_sel = func->lpwm_trig_sel;
	cim_priv_attr->endian_mode = func->endian_mode;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	cim_priv_attr->sparate_frames_en = func->sparate_frames_mode;
	cim_priv_attr->is_odd_frame = 0u;
	if (func->sparate_frames_mode != 0u)
		camsys_set_wt_ctrl(cim->hw_id, MUTI_PASSTHRU_WT_CTRL);
#endif
	if (fps->skip_mode == CIM_SOFT_TIME_SKIP || cim_priv_attr->sparate_frames_en != 0u)
		cim->process_limit[cim_priv_attr->ipi_index] = 1u;
	else
		cim->process_limit[cim_priv_attr->ipi_index] = MAX_BUF_NUM_IN_PROCESS;

	vdev->leader = 1;
	vnode->leader = 1;
	vnode->frame_work = cim_frame_work;
	vnode->enable_input = cim_recovery_enable_input;

	osal_set_bit((u32)CIM_IPI0_USED + (u32)vc_index, &cim->state);
	osal_set_bit((u32)VIO_NODE_INIT, &vnode->state);
	if (cim_priv_attr->ddr_en == 1u)
		osal_set_bit((u32)VIO_NODE_DMA_OUTPUT, &vnode->state);
	cim->vnode[cim_priv_attr->ipi_index] = vnode;
	cim->ipi_reset_done[cim_priv_attr->ipi_index] = 0u;

	vio_info("[S%d][C%d][ipi%d]%s\n", vnode->flow_id, vnode->ctx_id,
			cim_priv_attr->ipi_index, __func__);

	return ret;
}

static void cim_force_drop_frame(struct j6_cim_dev *cim, struct vin_cim_private_s *cim_priv_attr)
{
	if (cim_priv_attr->ddr_en) {
		cim_set_wr_force_drop(cim->base_reg, cim_priv_attr->ipi_index, MAIN_WR_CH, 1);
	}
	if (cim_priv_attr->embeded_en) {
		cim_set_wr_force_drop(cim->base_reg, cim_priv_attr->ipi_index, EMB_WR_CH, 1);
	}
	if (cim_priv_attr->roi_en[VIN_ROI] != 0u || cim_priv_attr->yuv_format == 1u) {
		cim_set_wr_force_drop(cim->base_reg, cim_priv_attr->ipi_index, ROI_WR_CH, 1);
	}
}
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief:
 * @param[in] *subdev
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_check_exit_state(const struct vin_node_subdev *subdev)
{
	u32 cnt = CIM_TIMEOUT_CNT;
	struct vin_cim_private_s *cim_priv_attr;
	struct j6_cim_dev *cim;
	u8 ipi;
	u64 flags = 0;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	ipi = cim_priv_attr->ipi_index;

	while (cnt > 0u) {
		if (cim_priv_attr->irq_status != CIM_FRAME_START ||
			cim_get_ipi_enable(cim->base_reg, ipi) == 0u)
			break;

		osal_usleep(CIM_USLEEP_TIME);/*PRQA S 2880*/
		cnt--;
	}

	if (cnt == 0u || osal_test_bit((u8)CIM_DROP, &subdev->state) || cim->frame_done_checker[ipi] != 0u) {
		cim_force_drop_frame(cim, cim_priv_attr);
		vio_e_barrier_irqs(cim, flags);
		cim_set_ipi_soft_reset(cim->base_reg, ipi);
		vio_x_barrier_irqr(cim, flags);
		vio_info("%s cim%d ipi%d exit recovery and frame_done_checker %d\n",
			__func__, cim->hw_id, ipi, cim->frame_done_checker[ipi]);
	}

#ifdef CIM_ISP_COPS
	if (cim_priv_attr->cim_isp_flyby == 1u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		((struct isp_interface_ops *)(cim->isp_cops->cops))->\
			ipi_lost_fe_state(subdev->vdev.vnode);
	}
#endif
	vio_info("%s cim%d ipi%d cnt %d status %d\n", __func__,
			cim->hw_id, ipi, cnt, cim_priv_attr->irq_status);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: enable ipi
 * @retval 0: success
 * @retval <0: fail
 * @param[in] subdev: VIN_NODE sub-device definition.
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_enable_ipi(const struct vin_node_subdev *subdev, u8 enable, u32 tpn_fps)
{
	u8 pattern_enable, ddr_in_en, rawds_en, roi_en, mipi_en;
	u8 ipi_index;
	struct j6_cim_dev *cim;
	struct vin_cim_private_s *cim_priv_attr;
	s32 lpwm_sel;
	dynamic_fps_t *fps;
	u64 flags = 0;

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	pattern_enable = cim_priv_attr->tpg_en;
	ddr_in_en = cim_priv_attr->ddr_in_en;
	mipi_en = cim_priv_attr->mipi_en;
	ipi_index = cim_priv_attr->ipi_index;
	rawds_en = cim_priv_attr->rawds_en;
	roi_en = cim_priv_attr->roi_en[VIN_MAIN_FRAME];
	if (cim_priv_attr->lpwm_sel != LPWM_CHN_INVALID)
		lpwm_sel = (s32)cim_priv_attr->lpwm_sel;
	else
		lpwm_sel = subdev->vin_attr.vin_node_attr.vcon_attr.lpwm_chn[0];
	fps = &cim_priv_attr->fps_ctrl.dynamic_fps;

	if (rawds_en)
		cim_set_raws_en(cim->base_reg, ipi_index, enable);
	if (roi_en)
		cim_set_isp_roi_en(cim->base_reg, ipi_index, enable);

	cim_set_timestamp_en(cim->base_reg, ipi_index, enable);
	if (lpwm_sel >= 0)
		cim_set_lpwm_timestamp_en(cim->base_reg, ipi_index, (u8)lpwm_sel, enable);
	vio_info("cim%d ipi%d lpwm_sel%d\n", cim->hw_id, ipi_index, lpwm_sel);

	cim_set_isp_crc_ctrl(cim->base_reg, ipi_index, 1);

	if (fps->skip_mode == CIM_HW_SKIP) {
		cim_set_ipi_frame_ctrl(cim->base_reg, ipi_index,
				fps->hw_extract_m, fps->hw_extract_n);
		vio_e_barrier_irqs(cim, flags);/*PRQA S 2996*/
		cim_set_frame_extract_en(cim->base_reg, ipi_index, enable);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		vio_x_barrier_irqr(cim, flags);/*PRQA S 2996*/
	}

	nisp_rgbir_init(subdev);
	if (pattern_enable == 1u) {
		/* enable test pattern */
		cim_set_data_src(cim->base_reg, ipi_index, (u8)CIM_SRC_PATTERN);
		cim_set_test_pattern(cim->base_reg, ipi_index,
				(const vin_ichn_attr_t *)&subdev->vin_attr.vin_ichn_attr, (u32)tpn_fps);
		cim_enable_test_pattern(cim->base_reg, ipi_index, enable);
	}
	if (ddr_in_en == 1u) {
		/* enable ddr_in when q ichn */
		cim_set_data_src(cim->base_reg, ipi_index, (u8)CIM_SRC_RDMA);
	}
	if (mipi_en == 1u) {
		/* enable mipi rx */
		osal_set_bit((s32)CIM_MIPI_INPUT, &cim->state);
		cim_set_data_src(cim->base_reg, ipi_index, (u8)CIM_SRC_MIPI);
		if (fps->skip_mode == CIM_FIRST_FRAMES_SKIP && fps->skip_nums > 0u)
			cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
		else
			cim_set_ipi_enable(cim->base_reg, ipi_index, enable);

		cim_set_ipi_mnr_threshold(cim->base_reg, ipi_index,
			MNR_TIMEOUT_FIRST_FRAME + fps->skip_nums * MNR_TIMEOUT_PER_FRAME);
		cim_set_ipi_data_mnr(cim->base_reg, ipi_index, enable);
	}
	cim_set_shd_rdy(cim->base_reg, ipi_index, 1);

	vio_info("[ipi%d]%s tpg mode = %d\n", ipi_index, __func__, pattern_enable);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Start cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] tpn_fps: testpattern sfps
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 cim_subdev_start(struct vio_video_ctx *vctx, u32 tpn_fps)
{
	s32 ret = 0;
	u64 flags = 0;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	u8 ipi_index;
	struct vin_cim_private_s *cim_priv_attr;
	dynamic_fps_t *fps;
	struct vio_stl_ops *stl_ops;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim_priv_attr->irq_status = 0;
	cim_priv_attr->cim_err = 0;
	cim_priv_attr->start_flag = 1;
	cim_priv_attr->sw_frameid = 0;
	cim_priv_attr->irq_time = 0;
	osal_clear_bit((u8)CIM_PRE_STOP, &subdev->state);
	osal_clear_bit((u8)CIM_STOP, &subdev->state);
#ifdef __QNX__
	cim_priv_attr->drop_cur_frame = 0;
#endif

	ipi_index = cim_priv_attr->ipi_index;
	cim->frame_done_checker[ipi_index] = 0;
	cim->dma_en_checker[ipi_index] = 0;
	cim->dma_en_record[ipi_index] = 0;
	fps = &cim_priv_attr->fps_ctrl.dynamic_fps;
	stl_ops = &cim->stl.stl_ops;
	memset(&cim->stat[ipi_index], 0, sizeof(struct cim_statistics));

	if (fps->skip_mode == CIM_FIRST_FRAMES_SKIP && fps->skip_nums > 0u) {
		vio_info("[S%d]%s skip mode %d. do not prepare buf\n", vnode->flow_id, __func__, fps->skip_mode);
	} else {
		cim_config_output_addr(vnode, 1u);
	}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (cim_priv_attr->sparate_frames_en == SPARATE_MASTER) {
		cim->master_flow_id = vnode->flow_id;
	} else if (cim_priv_attr->sparate_frames_en == SPARATE_SLAVE) {
		cim->slave_flow_id = vnode->flow_id;
	} else {
		vio_dbg("[S%d]%s sparate_frames_en = %d\n", vnode->flow_id, __func__, cim_priv_attr->sparate_frames_en);
	}
#endif
	cim_enable_ddr_output(subdev, 1u);
	vio_e_barrier_irqs(cim, flags);/*PRQA S 2996*/
	cim_enable_online_output(subdev, 1u);
	cim_hw_irq_enable(subdev, 1u);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	vio_x_barrier_irqr(cim, flags);/*PRQA S 2996*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	cim_disable_all_isp_param(cim->base_reg, ipi_index);
#endif
	cim_enable_ipi(subdev, 1u, tpn_fps);
	if (stl_ops->stl_enable_with_index != NULL)
		stl_ops->stl_enable_with_index(cim, ipi_index);

	vio_info("[S%d]%s\n", vnode->flow_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Stop cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_subdev_stop(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u64 flags = 0;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	u8 ipi_index;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;
	struct vio_stl_ops *stl_ops;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim_priv_attr->start_flag = 0;
	ipi_index = cim_priv_attr->ipi_index;
	stats = &cim->stat[ipi_index];
	stl_ops = &cim->stl.stl_ops;

	if (!osal_test_bit((u8)CIM_PRE_STOP, &subdev->state)) {
		if (stl_ops->stl_disable_with_index != NULL)
			stl_ops->stl_disable_with_index(cim, ipi_index);
	}

	cim_notify_cmm_mask(cim, ipi_index, cim_priv_attr->roi_en[VIN_ROI],
						cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 1);
	cim_check_exit_state(subdev);
	cim_enable_ipi(subdev, 0, 0);
	cim_enable_ddr_output(subdev, 0);
	cim_disable_all_isp_param(cim->base_reg, ipi_index);
	cim_priv_attr->is_odd_frame = 2;

	if (!osal_test_bit((s32)CIM_MIPI_INPUT, &cim->state) && g_tpn_fps != 0) {
		osal_msleep(1000u / (u32)g_tpn_fps);
		vio_info("[S%d] %s wait %dms in tp mode", vnode->flow_id, __func__, 1000u / (u32)g_tpn_fps);
	}

	vio_e_barrier_irqs(cim, flags);/*PRQA S 2996*/
	cim_hw_irq_enable(subdev, 0);
	cim_enable_online_output(subdev, 0);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	vio_x_barrier_irqr(cim, flags);/*PRQA S 2996*/

	if (cim_priv_attr->cim_isp_flyby == 1u || cim_priv_attr->cim_pym_flyby == 1u)
		memset(&vnode->och_subdev[VIN_ONLINE]->fdebug, 0, sizeof(struct frame_debug));
	vio_info("[S%d]%s statistics: fs %lld fe %lld of %lld se %lld %lld wd0 %lld, ipi_en_shd %d\n",
			vnode->flow_id, __func__, stats->fs_cnt, stats->fe_cnt,
			stats->ipi_drop_cnt, stats->w_err_cnt, stats->h_err_cnt,
			stats->dma_done_cnt[0], cim_get_ipi_enable(cim->base_reg, ipi_index));

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get active frame rate based on current configuration
 * @retval output fps
 * @param[in] vdev: Video subdevice instance
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 cim_subdev_get_active_fps(struct vio_subdev *vdev)
{
	u32 fps = 0;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
#ifdef CIM_SENSOR_COPS
	struct _setting_param_t sensor_param = {0};
#endif
	dynamic_fps_t *fps_cfg;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	fps_cfg = &cim_priv_attr->fps_ctrl.dynamic_fps;

#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
		sensor_get_para(subdev->vdev.vnode->flow_id, &sensor_param);
		fps = sensor_param.fps;
#endif

	if (fps_cfg->skip_mode == CIM_IN_RATIO_SKIP ||
			fps_cfg->skip_mode == CIM_SOFT_SYNC_SKIP) {
			if (fps == 0u)
				fps = fps_cfg->out_fps;
			else
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
				fps = CAL_DIV(fps * fps_cfg->out_fps, fps_cfg->in_fps);
	}

	if (fps_cfg->skip_mode == CIM_SOFT_TIME_SKIP ||
			fps_cfg->skip_mode == CIM_SOFT_TIME_GET) {
			if (fps == 0u)
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
				fps = CAL_DIV(1000000U, fps_cfg->skip_period_us);
			else
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
				fps = CAL_DIV(fps * fps_cfg->frame_duration_us, fps_cfg->skip_period_us);
	}

	if (fps_cfg->skip_mode == CIM_HW_SKIP) {
		//TODO
	}
	vio_dbg("%s: fps_cfg->skip_mode %d active fps = %d\n", __func__, fps_cfg->skip_mode, fps);

	return fps;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: prepare to stop cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 cim_subdev_pre_stop(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u64 timeout;
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_stl_ops *stl_ops;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	stl_ops = &cim->stl.stl_ops;

	if (osal_test_bit((u8)CIM_PRE_STOP, &subdev->state)) {
		vio_info("%s: second time\n", __func__);
		return ret;
	}

	cim_notify_cmm_mask(cim, ipi_channel, cim_priv_attr->roi_en[VIN_ROI],
						cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 1);
	cim_set_ipi_data_mnr(cim->base_reg, ipi_channel, 0);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
	if (stl_ops->stl_disable_with_index != NULL)
		stl_ops->stl_disable_with_index(cim, cim_priv_attr->ipi_index);

	osal_complete_reinit(&cim->stop_complete[cim_priv_attr->ipi_index]);
	osal_set_bit((u8)CIM_PRE_STOP, &subdev->state);
	timeout = (uint64_t)osal_complete_wait_uninterruptible_timeout(&cim->stop_complete[ipi_channel], TIMEOUT_STOP_WAIT);
	if (timeout == 0u) {
		cim_pre_enable_otf(subdev, 0u);
		vio_warn("[S%d] %s: wait complete timeout\n", vnode->flow_id, __func__);
	}
	vio_info("[S%d]%s timeout %lld\n", vnode->flow_id, __func__, timeout);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Notify sensor subsystem to prepare for stop operation
 * @retval 0: success
 * @retval <0: fail
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_sensor_notify_pre_stop(u32 flow_id)
{
	s32 ret;
	struct vio_node *vnode;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_info("%s vnode null,flow_id %d", __func__, flow_id);
		return -EFAULT;
	}

	ret = cim_subdev_pre_stop(vnode->ich_subdev[0]->vctx[0]);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Prepare CIM subdevice for restart operations
 * @retval 0: success
 * @param[in] vctx: Video context containing pipeline state
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_subdev_pre_start(struct vio_video_ctx *vctx)
{
	u8 ipi_channel;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_stl_ops *stl_ops;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_channel = cim_priv_attr->ipi_index;
	stl_ops = &cim->stl.stl_ops;
	if (osal_test_bit((u8)CIM_PRE_STOP, &subdev->state)) {
		cim_set_ipi_data_mnr(cim->base_reg, ipi_channel, 1);
		cim_pre_enable_otf(subdev, 1u);

		if (stl_ops->stl_enable_with_index != NULL)
			stl_ops->stl_enable_with_index(cim, ipi_channel);

		osal_clear_bit((u8)CIM_PRE_STOP, &subdev->state);
		osal_clear_bit((u8)CIM_STOP, &subdev->state);
		vio_info("%s: done\n", __func__);
	}

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Notify sensor subsystem to prepare for restart
 * @retval 0: success
 * @retval <0: fail
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_sensor_notify_pre_start(u32 flow_id)
{
	s32 ret;
	struct vio_node *vnode;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_err("%s vnode null,flow_id %d", __func__, flow_id);
		return -EFAULT;
	}

	ret = cim_subdev_pre_start(vnode->ich_subdev[0]->vctx[0]);

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Obtain the interrupt status of the fifo dma channel
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *cim: cim hardware abstract architecture
 * @param[in] *intr: Interrupt Status Register
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_get_fifo_dma_status(const struct j6_cim_dev *cim, struct cim_irq_src_s *irq_src)
{
	u8 dma, chn;
	struct fifo_dma_intr_s *intr;
	void __iomem *base_addr;

	for (dma = 0; dma < FIFO_DMA_NUM; dma ++) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		if (cim->hw_id == 0u && dma >= SIGIB_CIM0_FIFO_DMA_NUM)
			continue;
#endif
		intr = &irq_src->dma_intr[dma];
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		base_addr = cim->base_reg + FIFO_DMA0_REG_OFFSET +
			dma * FIFO_DMA_REG_SIZE;
		dma_get_cmn_status(base_addr, intr);
#if CIM_PREINT_EN
		if (intr->dma_cmn_status == 0u)
#else
		if (intr->dma_cmn_status != 0u)
#endif
			continue;
		/* write chn status */
		for (chn = 0; chn < FIFO_W_CHN_MAX; chn++) {
			if ((intr->dma_cmn_status & ((u32)1u << (chn + FIFO_CH_MAX_NUM))) != 0u) {
				intr->img_w_int_status[chn] =
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
					dma_get_ch_status(base_addr + FIFO_DMA_WCHN0_OFFSET, chn);
				vio_dbg("img_w_int_status[%d] = 0x%x\n", chn, intr->img_w_int_status[chn]);
			}
		}
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert raw interrupt sources to IPI channel-specific status
 * @retval 1 if any interrupt pending, 0 otherwise
 * @param[in] irq_src: Source interrupt status structure
 * @param[in] ipi: IPI channel index
 * @param[in] irq_ipi: Output IPI interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static u8 cim_irq_src_to_irq_ipi(struct cim_irq_src_s *irq_src, u8 ipi,
		struct cim_irq_ipi_s *irq_ipi)
{
	u8 wr_ch, i, irq_happen = 0;
	u8 *irq_check;

	irq_ipi->fs = irq_src->ipi_intr[ipi].cim_ipi_fs;
	irq_ipi->fe = irq_src->ipi_intr[ipi].cim_ipi_fe;
	irq_ipi->werr = irq_src->ipi_intr[ipi].cim_ipi_werr;
	irq_ipi->herr = irq_src->ipi_intr[ipi].cim_ipi_herr;
	irq_ipi->emb_werr = irq_src->ipi_intr[ipi].cim_emb_werr;
	irq_ipi->emb_herr = irq_src->ipi_intr[ipi].cim_emb_herr;
	irq_ipi->ipi_drop = (irq_src->ipi_drop_status >> ipi) & 0x1u;
	irq_ipi->ipi_drop_done = (irq_src->ipi_drop_done_status >> ipi) & 0x1u;

	for (wr_ch = 0; wr_ch < W_CHNS_EACH_IPI; wr_ch++)
		irq_ipi->wch_frame_done[wr_ch] =
			(irq_src->dma_status >> (ipi + CIM_IPI_MAX_NUM * wr_ch)) & 0x1u;

	for (wr_ch = 0; wr_ch < W_CHNS_EACH_IPI; wr_ch++)
		irq_ipi->wch_frame_drop_done[wr_ch] =
			(irq_src->dma_status >> (16u + ipi + CIM_IPI_MAX_NUM * wr_ch)) & 0x1u;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (ipi == IPI_SUPPORT_DDRIN)
		irq_ipi->rch_frame_done = (irq_src->dma_status >> 12u) & 0x1u;
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (ipi >= IPI_SUPPORT_DDRIN)
		irq_ipi->rch_frame_done = (irq_src->dma_status >> (12u + COV_RCH(ipi))) & 0x1u;
#endif

	for (wr_ch = 0; wr_ch < W_CHNS_EACH_IPI; wr_ch++)
		irq_ipi->wch_status[wr_ch] =
			(((irq_src->dma_intr[0].dma_cmn_status << 16u) |
			(irq_src->dma_intr[1].dma_cmn_status << 10u)) >>
			(ipi + CIM_IPI_MAX_NUM * wr_ch)) & 0x1u;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	if (ipi == IPI_SUPPORT_DDRIN)
		irq_ipi->rch_status = irq_src->dma_intr[0u].dma_cmn_status & 0x1u;
#endif

	for (wr_ch = 0; wr_ch < W_CHNS_EACH_IPI; wr_ch++)
		irq_ipi->img_w_int_status[wr_ch] =
			irq_src->dma_intr[(ipi + CIM_IPI_MAX_NUM * wr_ch) / FIFO_W_CHN_MAX].\
				img_w_int_status[(ipi + CIM_IPI_MAX_NUM * wr_ch) % FIFO_W_CHN_MAX];

	irq_ipi->img_r_int_status =
		irq_src->dma_intr[ipi / FIFO_R_CHN_MAX].img_r_int_status[ipi % FIFO_R_CHN_MAX];

	irq_check = (u8 *)irq_ipi;
	for (i = 0; i < sizeof(struct cim_irq_ipi_s); i++)
		if (irq_check[i] != 0u)
			irq_happen = 1u;

	return irq_happen;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert hardware timestamp to seconds/microseconds
 * @retval None
 * @param[in] ts: Raw hardware timestamp (48-bit value)
 *            - Bits[47:16]: Seconds counter
 *            - Bits[15:0]:  RTC clock cycles
 * @param[in] sec: Pointer to store seconds
 * @param[in] usec: Pointer to store microseconds
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_hw_timestamp_covert(u64 ts, u64 *sec, u64 *usec)
{
	*sec = (ts >> 16u) & 0xffffffffu;
	*usec = (ts & 0xffffu) * RTC_CLK_CYCLE / 1000u;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert XGMAC hardware timestamp to seconds/microseconds
 * @retval None
 * @param[in] ts: Raw hardware timestamp (48-bit value)
 *            - Bits[47:16]: Seconds counter
 *            - Bits[15:0]:  RTC clock cycles
 * @param[in] sec: Pointer to store seconds
 * @param[in] usec: Pointer to store microseconds
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef CIM_TIME_SYNC
static void cim_xgmac_timestamp_covert(u64 ts, u64 *sec, u64 *usec)
{
	*sec = (ts >> 16u) & 0xffffffffu;
	*usec = (ts & 0xffffu) * XGMAC_CLK_CYCLE / 1000u;
}
#endif
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Convert nanosecond timestamp to seconds/microseconds
 * @retval None
 * @param[in] ns: Nanosecond timestamp
 * @param[in] sec: Pointer to store seconds
 * @param[in] usec: Pointer to store microseconds
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_nsec_covert(u64 ns, u64 *sec, u64 *usec)
{
	*sec = ns / (1000u * 1000u * 1000u);
	*usec = (ns / 1000u) % (1000u * 1000u);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get frameid and timestamp
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *cim: cim hardware abstract architecture
 * @param[in] ipi_channel: ipi_channel
 * @param[in] *frameid: frameid value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sync_trig_time(struct j6_cim_dev *cim, u8 ipi_channel,
									struct frame_id_desc *frameid, u64 cim_ts, u64 lpwm_ts)
{
	u64 diff_sec = 0, total_diff_us = 0;
	u64 tmp_sec, tmp_usec;
	u64 tmp_timestamps;

#ifdef CIM_TIME_SYNC
	if (cim->global_time_type == (u32)GLOBAL_TIME_PHC &&
		(cim->phc_index >= XGMAC_INDEX_BEGIN && cim->phc_index <= XGMAC_INDEX_END))
		cim_xgmac_timestamp_covert(cim_ts, &tmp_sec, &tmp_usec);
	else
		cim_hw_timestamp_covert(cim_ts, &tmp_sec, &tmp_usec);
#else
	cim_hw_timestamp_covert(cim_ts, &tmp_sec, &tmp_usec);
#endif
	tmp_timestamps = tmp_sec * 1000000ULL + tmp_usec;
	cim->hw_timestamps[ipi_channel] = tmp_timestamps;

	diff_sec = tmp_sec - frameid->trig_tv_sec;
	if (cim_ts > lpwm_ts && diff_sec <= 1u)
		total_diff_us = diff_sec == 0u? (tmp_usec - frameid->trig_tv_usec) :
						(1000000u + tmp_usec - frameid->trig_tv_usec);

	if (total_diff_us > 1000000u) {
		frameid->trig_tv_sec = frameid->tv_sec;
		frameid->trig_tv_usec = frameid->tv_usec;
		vio_dbg("[CIM%d][ipi%d] frame_id = %d diff time abnormal, \
				cim_ts = %lld, lpwm_ts = %lld, total_diff_us = %lld\n",
				cim->hw_id, ipi_channel, frameid->frame_id, cim_ts, lpwm_ts, total_diff_us);
	} else {
		if (total_diff_us <= frameid->tv_usec) {
			frameid->trig_tv_sec = frameid->tv_sec;
			frameid->trig_tv_usec = frameid->tv_usec - total_diff_us;
		} else {
			frameid->trig_tv_sec = frameid->tv_sec - 1u;
			frameid->trig_tv_usec =  + frameid->tv_usec + 1000000u - total_diff_us;
		}
	}
	vio_dbg("[CIM%d][ipi%d] frame_id = %d, cim_ts = %lld, lpwm_ts = %lld, total_diff_us = %lld\n",
			cim->hw_id, ipi_channel, frameid->frame_id, cim_ts, lpwm_ts, total_diff_us);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get software timestamp with synchronization support
 * @retval Timestamp in microseconds
 * @param[in] *cim: cim hardware abstract architecture
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u64 cim_get_sw_timetamps(struct j6_cim_dev *cim)
{
	u64 ts;
#ifdef CIM_TIME_SYNC
	osal_time_t tv;

	if (cim->global_time_type == (u32)GLOBAL_TIME_PHC && (hobot_eth_get_phc_time(&tv) >= 0))
		ts = (u64)tv.tv_sec * 1000000ULL + tv.tv_nsec / 1000u;
	else
		ts = osal_time_get_real_ns() / 1000u;
#else
	ts = osal_time_get_real_ns() / 1000u;
#endif
	vio_dbg("%s: global_time_type %d, ts = %lld\n",
			__func__, cim->global_time_type, ts);

	return ts;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Generate complete frame timing metadata
 * @retval Timestamp in microseconds
 * @param[in] *cim: cim hardware abstract architecture
 * @param[in] ipi_channel: ipi channel
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[in] *frameid: frameid value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_get_frameid_timestamp(struct j6_cim_dev *cim,
		u8 ipi_channel, u32 flow_id, struct frame_id_desc *frameid)
{
	/* struct timespec64 ts; */
	u64 ts, lpwm_ts;
	u64 cim_ts = 0;
	int32_t ts_compensate = 0;
	s64 tmp_us;

	frameid->frame_id = cim_get_frame_id(cim->base_reg, ipi_channel);
	frameid->timestamps = osal_time_get_ns();
	lpwm_ts = cim_get_lpwm_timestamp(cim->base_reg, ipi_channel);
	cim_ts = cim_get_timestamp(cim->base_reg, ipi_channel);
	cim_hw_timestamp_covert(lpwm_ts, &frameid->trig_tv_sec, &frameid->trig_tv_usec);

#ifdef CIM_TIME_SYNC
	if (cim->global_time_type == (u32)GLOBAL_TIME_RTC) {
		ts = cim_get_timestamp(cim->base_reg, ipi_channel);
		cim_hw_timestamp_covert(ts, &frameid->tv_sec, &frameid->tv_usec);
	} else if (cim->global_time_type == (u32)GLOBAL_TIME_SYSTIME ) {
		ts = osal_time_get_real_ns();
		cim_nsec_covert(ts, &frameid->tv_sec, &frameid->tv_usec);
	} else if (cim->global_time_type == (u32)GLOBAL_TIME_PHC) {
		osal_time_t tv;
		if (cim->phc_index >= XGMAC_INDEX_BEGIN && cim->phc_index <= XGMAC_INDEX_END) {
			cim_xgmac_timestamp_covert(cim_ts, &frameid->tv_sec, &frameid->tv_usec);
		} else {
			if (hobot_eth_get_phc_time(&tv) < 0) {
				ts = osal_time_get_real_ns();
				cim_nsec_covert(ts, &frameid->tv_sec, &frameid->tv_usec);
				vio_err("%s frame_id[%d]: get PHC time fail\n", __func__, frameid->frame_id);
			} else {
				frameid->tv_sec = (u64)tv.tv_sec;
				frameid->tv_usec = tv.tv_nsec / 1000u;
			}
		}
	} else {
		vio_err("%s frame_id[%d]time type[%d]: global time type error\n",
				__func__, frameid->frame_id, cim->global_time_type);
		ts = osal_time_get_real_ns();
		cim_nsec_covert(ts, &frameid->tv_sec, &frameid->tv_usec);
	}
#else
	ts = osal_time_get_real_ns();
	cim_nsec_covert(ts, &frameid->tv_sec, &frameid->tv_usec);
#endif

#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ts_compensate = ((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
		sensor_get_ts_compensate(flow_id);
#endif
	if (ts_compensate) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
		tmp_us = (s64)(frameid->tv_sec * 1000000u + frameid->tv_usec) - ts_compensate ;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
		frameid->tv_sec = (u64)(tmp_us / 1000000);
		frameid->tv_usec = (u64)(tmp_us % 1000000);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
		frameid->timestamps = (u64)((s64)frameid->timestamps - (s64)((s64)ts_compensate * 1000));
	}
	sync_trig_time(cim, ipi_channel, frameid, cim_ts, lpwm_ts);
	vio_dbg("cim%d ipi%d timetype%d frame_id%d timestamps%lld tv_sec%lld tv_usec%lld lpwm sec%lld usec%lld\n",
			cim->hw_id, ipi_channel, cim->global_time_type, frameid->frame_id,
			frameid->timestamps, frameid->tv_sec,
			frameid->tv_usec, frameid->trig_tv_sec, frameid->trig_tv_usec);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Determine frame skip status based on timing windows
 * @retval 1 if should skip, 0 if should process
 * @param[in] vnode: Video pipeline node
 * @param[in] fps: Dynamic frame rate control parameters
 * @param[in] next_frame: Next frame prediction flag
 * @param[in] *frameid: frameid value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 cim_skip_check_timestamps(struct vio_node *vnode, dynamic_fps_t *fps, u8 next_frame)
{
	u32 match_flag = 0;
	u64 tv_usec = 0;
	u32 min_threshold, max_threshold;
	u32 skip_period_us = 0;
	u32 phase_th_us = 0;

	tv_usec = vnode->frameid.tv_usec;
	if (next_frame == 1u)
		tv_usec += fps->frame_duration_us;

	phase_th_us = cim_get_phase_th();
	if (fps->time_phase_us <= phase_th_us) {
		tv_usec += phase_th_us;
		min_threshold = fps->time_phase_us;
		max_threshold = fps->time_phase_us + 2u * phase_th_us;
	} else {
		min_threshold = fps->time_phase_us - phase_th_us;
		max_threshold = fps->time_phase_us + phase_th_us;
	}

	skip_period_us = fps->skip_period_us;
	if ((tv_usec % skip_period_us) >= min_threshold && (tv_usec % skip_period_us) <= max_threshold)
		match_flag = 1u;

	vio_dbg("[S%d] %s next_frame %d tv_usec %lld match_flag %d\n",
		vnode->flow_id, __func__, next_frame, tv_usec, match_flag);

	return match_flag;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Calculate software-generated frame IDs
 * @retval 1 if should skip, 0 if should process
 * @param[in] vnode: Video pipeline node
 * @param[in] cim_priv_attr: CIM channel configuration
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_sw_frameid_calculate(struct vio_node *vnode, struct vin_cim_private_s *cim_priv_attr)
{
	struct frame_id_desc *last_sw_frameid;
	struct j6_cim_dev *cim;
	dynamic_fps_t *fps;
	u32 time_gap_us = 0;
	u8 ipi_index;

	fps = &cim_priv_attr->fps_ctrl.dynamic_fps;
	cim = cim_get_dev(vnode->hw_id);
	ipi_index = cim_priv_attr->ipi_index;
	last_sw_frameid = &cim->last_sw_frameid[ipi_index];
	if (fps->skip_mode == CIM_SOFT_TIME_SKIP || fps->skip_mode == CIM_SOFT_TIME_GET) {
		if (cim_skip_check_timestamps(vnode, fps, 0u) == 0u) {
			vnode->frameid.frame_id = INVALID_FRAME_ID;
			if (cim->timestamps_checker[ipi_index] == 0u) {
				cim->timestamps_checker[ipi_index] = vnode->frameid.timestamps;
			} else {
				time_gap_us = (u32)(vnode->frameid.timestamps / 1000ULL - cim->timestamps_checker[ipi_index] / 1000ULL);
				if (time_gap_us > (fps->skip_period_us * 2u)) {
					cim->timestamps_checker[ipi_index] = vnode->frameid.timestamps;
					vio_warn("[S%d] frame selection mismatch after exceeding 2 frames\n", vnode->flow_id);
				}
			}
		} else {
			if (last_sw_frameid->frame_id != 0u) {
				time_gap_us = (u32)(vnode->frameid.timestamps / 1000ULL - last_sw_frameid->timestamps / 1000ULL);
				vnode->frameid.frame_id = last_sw_frameid->frame_id +
					(time_gap_us + fps->skip_period_us / 2u) / fps->skip_period_us;
				if (vnode->frameid.frame_id == last_sw_frameid->frame_id) {
					vio_warn("[S%d] %s frame_id %d is repeat\n", vnode->flow_id, __func__, last_sw_frameid->frame_id);
					vnode->frameid.frame_id++;
				}
			} else {
				vnode->frameid.frame_id = 1u;
			}
			cim->timestamps_checker[ipi_index] = vnode->frameid.timestamps;
			memcpy(last_sw_frameid, &vnode->frameid, sizeof(struct frame_id_desc));
		}
	}
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
struct vio_node *cim_get_master_vnode(u32 hw_id)
{
	struct vio_node *vnode;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_subdev *vdev;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;

	cim = cim_get_dev(hw_id);

	if (vio_get_chain(cim->master_flow_id) == NULL) 	//Check if it is active
		return NULL;

	vnode = vio_get_vnode(cim->master_flow_id, VIN_MODULE);
	if (vnode == NULL || hw_id != vnode->hw_id)
		return NULL;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	if (cim_priv_attr->sparate_frames_en != 0u) {
		return vnode;
	}
	return NULL;

}
#endif


/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get frameid and timestamp
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vnode: One vnode per route
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void cim_set_group_frameid(struct vio_node *vnode)
{
	u32 hw_cnt;
	struct frame_id_desc frameid;
	struct vio_subdev *vdev;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	uint64_t flags;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	memset(&frameid, 0, sizeof(frameid));
	cim_get_frameid_timestamp(cim, cim_priv_attr->ipi_index, vnode->flow_id, &frameid);
	hw_cnt = frameid.frame_id;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
	if (hw_cnt != cim_priv_attr->last_hw_frameid) {
		frameid.frame_id += cim_priv_attr->cnt_shift * FRAME_ID_SHIFT;
		if (hw_cnt == FRAME_ID_MAXIMUM) {
			cim_priv_attr->cnt_shift++;
		}
		cim_priv_attr->last_hw_frameid = hw_cnt;
		memcpy(&vnode->frameid, &frameid, sizeof(struct frame_id_desc));
#ifdef __linux__
		vio_dbg("S%d: frame_id update to last_hw_frameid\n", vnode->flow_id);
#endif
		cim->hw_frame_id[cim_priv_attr->ipi_index] = frameid.frame_id;
		cim_sw_frameid_calculate(vnode, cim_priv_attr);
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);

	vio_dbg("S%d: frame_id = %d, cnt_shift = %d\n", vnode->flow_id,/*PRQA S 0685,1294*/
			vnode->frameid.frame_id, cim_priv_attr->cnt_shift);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Wait for video processing events with filtering
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] vctx: Video context
 * @param[in] vevent: Output event structure to populate
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 cim_wait_event(struct vio_video_ctx *vctx, struct vio_event *vevent)
{
	u64 flags;
	unsigned long timeout;
	u8 ipi_index;
	u32 i, index;
	u32 event_fliter;
	struct vio_subdev *vdev;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_event_mgr *vevent_mgr;

	if (vctx->flow_id != vevent->pipe_id)
		vnode = vio_get_vnode(vevent->pipe_id, VIN_MODULE);
	else
		vnode = vctx->vdev->vnode;
	if (vnode == NULL)
		return -EFAULT;

	event_fliter = vctx->event_fliter;
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi_index = cim_priv_attr->ipi_index;
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	vevent_mgr = &vnode->vevent_mgr;

	if (vevent_mgr->cb_ctx_id == INVALID_CTX_ID)
		vevent_mgr->cb_ctx_id = vctx->ctx_id;

	if (vctx->ctx_id != vevent_mgr->cb_ctx_id) {
		vio_warn("%s exchange ctx_id from %d to %d, multi user callback\n", __func__,
				vevent_mgr->cb_ctx_id, vctx->ctx_id);
		vevent_mgr->cb_ctx_id = vctx->ctx_id;
	}

	vevent_mgr->event_en = 1u;
	vevent_mgr->event_type = 0u;
	// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
	// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
	// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	timeout = osal_wait_event_interruptible_timeout(vevent_mgr->event_queue,
		(vevent_mgr->event_type & event_fliter) != 0u, TIMEOUT_STOP_WAIT);
	if (timeout <= 0u) {
		if (timeout == 0u)
			vio_warn("%s wait ipi%d event %dms timeout\n", __func__,
				ipi_index, TIMEOUT_STOP_WAIT);
		else
			vio_warn("%s wait ipi%d event signed by interrupt\n", __func__, ipi_index);
		return -EFAULT;
	}

	for (i = 0u; i < VEVENT_TYPE_NUM; i++) {
		index = VEVENT_TYPE_NUM - i - 1u;
		if (((vevent_mgr->event_type & event_fliter) & (u32) 1u << index) != 0u) {
			osal_spin_lock_irqsave(&cim->ipi_slock[ipi_index], &flags);
			memcpy(vevent, &vevent_mgr->vevent[index], sizeof(struct vio_event));
			osal_spin_unlock_irqrestore(&cim->ipi_slock[ipi_index], &flags);
			break;
		}
	}
	vevent->pipe_id = vnode->flow_id;
	vevent->module_type = HB_VIN_MODULE;
	vevent->event_timestamps = cim_get_sw_timetamps(cim);

	vio_dbg("%s: [S%d] event_fliter %d, vevent_mgr->event_type %d, event_type %d occur\n", __func__,
			vnode->flow_id, event_fliter, vevent_mgr->event_type, vevent->event_type);
	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Separate embedded data from main image buffer
 * @retval None
 * @param[in] main_vdev: Main video subdevice
 * @param[in] emb_vdev: Embedded data subdevice
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void cim_separate_embedded_data(struct vio_subdev *main_vdev, struct vio_subdev *emb_vdev)
{
	struct vio_framemgr *framemgr, *emb_mgr;
	struct vio_frame *frame, *emb_frame;
	u64 flags, ns, ns_last;
	struct vio_node *vnode;
	struct vin_node_subdev *emb_subdev;
	struct vin_emb_attr_s *emb_attr;
	u32 i;

	framemgr = main_vdev->cur_fmgr;
	emb_mgr = emb_vdev->cur_fmgr;
	vnode = main_vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	emb_subdev = container_of(emb_vdev, struct vin_node_subdev, vdev);
	emb_attr = &emb_subdev->vin_attr.vin_ochn_attr[VIN_EMB].emb_attr;

	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_PROCESS);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	vio_x_barrier_irqr(framemgr, flags);

	vio_e_barrier_irqs(emb_mgr, flags);
	emb_frame = peek_frame(emb_mgr, FS_REQUEST);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	vio_x_barrier_irqr(emb_mgr, flags);

	if (frame != NULL && emb_frame != NULL) {
		ns_last = osal_time_get_ns();
		for (i = 0; i < emb_attr->embeded_width; i++) {
			if (i % 2u == 0u) {
				emb_frame->vbuf.vgroup_info.info[0].addr[0][i] =
					frame->vbuf.vgroup_info.info[0].addr[1][i / 2u];
			} else {
				emb_frame->vbuf.vgroup_info.info[0].addr[0][i] =
					frame->vbuf.vgroup_info.info[0].addr[0][i / 2u];
			}
		}
		ns = osal_time_get_ns();
		vio_e_barrier_irqs(emb_mgr, flags);
		trans_frame(emb_mgr, emb_frame, FS_PROCESS);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		vio_x_barrier_irqr(emb_mgr, flags);
		vio_frame_done(emb_vdev);
		vio_dbg("[S%d] %s cost %lld ns\n", vnode->flow_id, __func__, ns - ns_last);
	} else {
		vio_warn("[S%d] emb no output frame\n", vnode->flow_id);
	}

	return;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update runtime parameters for CIM processing
 * @retval None
 * @param[in] subdev: VIN subdevice context
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_update_param(struct vin_node_subdev *subdev)
{
	u8 ipi_index;
	uint64_t flags;
	struct vin_cim_private_s *cim_priv_attr = NULL;
	struct cim_updates_s *updates;
	struct j6_cim_dev *cim;

	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	updates = &cim_priv_attr->cim_updates;
	ipi_index = cim_priv_attr->ipi_index;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
	if (updates->pause_update) {
		if (updates->pause_en) {
			cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
			cim_set_ipi_data_mnr(cim->base_reg, ipi_index, 0);
			osal_set_bit((u8)CIM_PAUSE, &subdev->state);
		} else {
			cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
			cim_set_ipi_data_mnr(cim->base_reg, ipi_index, 1);
			osal_clear_bit((u8)CIM_PAUSE, &subdev->state);
		}
		updates->pause_update = 0;
	}

	nisp_param_update(subdev);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);

	cim_set_ipi_mnr_threshold(cim->base_reg, ipi_index, MNR_TIMEOUT_PER_FRAME);
	cim_set_shd_rdy(cim->base_reg, ipi_index, 1);

	return;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Frame rate control logic
 * @retval Skip next frame indicator (1-skip, 0-process)
 * @param[in] subdev: VIN subdevice context
 * @param[in] need_sync: Synchronization request flag
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_frame_ctrl(struct vin_node_subdev *subdev, u8 need_sync)
{
	struct vin_cim_private_s *cim_priv_attr = NULL;
	dynamic_fps_t *fps;
	fps_ctrl_t *fps_ctrl;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_dev;
	u8 ipi_index;
	s32 skip_next_frame = 0;
	uint64_t flags;
	struct cim_statistics *stats;
	u32 match_flag;


	vin_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	fps_ctrl = &cim_priv_attr->fps_ctrl;
	fps = &fps_ctrl->dynamic_fps;
	ipi_index = cim_priv_attr->ipi_index;
	stats = &cim->stat[cim_priv_attr->ipi_index];
	vnode = cim->vnode[ipi_index];

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (cim_priv_attr->sparate_frames_en != 0u) {
		if (cim_get_ipi_enable(cim->base_reg, ipi_index) == 1u) {	//close
			cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
			cim_set_shd_rdy(cim->base_reg, ipi_index, 1);
			vio_dbg("[S%d]%s ipi %d disable ipi, pre_frame_count = %d\n", vnode->flow_id,
				__func__, ipi_index, cim_priv_attr->sensor_frame_count);
		} else { //open
			cim_config_output_addr(vnode, 0);
			cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
			cim_set_shd_rdy(cim->base_reg, ipi_index, 1);
			vio_info("[S%d]%s ipi %d enable ipi, pre_frame_count = %d\n", vnode->flow_id,
				__func__, ipi_index, cim_priv_attr->sensor_frame_count);
		}
		return 0;
	}
#endif

	if (fps->skip_mode == CIM_FIRST_FRAMES_SKIP) {
		if (fps->skip_nums > 0u)
			fps->skip_nums--;
		if (fps->skip_nums == 0u) {
			cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
			skip_next_frame = 0;
			fps->skip_mode = CIM_DISABLE_SKIP;  /* clear mode to avoid enable ipi repeatedly */
		} else {
			skip_next_frame = 1;
		}
	}

	if (fps->skip_mode == CIM_SOFT_TIME_SKIP) {
		cim_set_ipi_mnr_threshold(cim->base_reg, ipi_index,
			MNR_TIMEOUT_PER_FRAME * fps->skip_period_us / fps->frame_duration_us);
		match_flag = cim_skip_check_timestamps(vnode, fps, 1u);
		if (match_flag == 0u) {
			skip_next_frame = 1;
			cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
		} else {
			skip_next_frame = 0;
			cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
		}
	}

	if (fps->skip_mode == CIM_IN_RATIO_SKIP || fps->skip_mode == CIM_SOFT_SYNC_SKIP) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
		fps_ctrl->curr_cnt += fps->out_fps;
		fps_ctrl->ctrl_time = cim_priv_attr->fs_time;
		fps_ctrl->curr_enable = fps_ctrl->next_enable;
		cim_set_ipi_mnr_threshold(cim->base_reg, ipi_index,
			MNR_TIMEOUT_PER_FRAME * fps->in_fps / fps->out_fps);
		if (fps_ctrl->curr_cnt < fps->in_fps) {
			skip_next_frame = 1;
			cim_set_ipi_enable(cim->base_reg, ipi_index, 0);
			fps_ctrl->next_enable = 0u;
		} else {
			fps_ctrl->curr_cnt -= fps->in_fps;
			skip_next_frame = 0;
			cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
			fps_ctrl->next_enable = 1u;
		}
		if ((fps->skip_mode == CIM_SOFT_SYNC_SKIP && stats->fs_cnt == 1u) ||
				fps_ctrl->need_sync == 1u ||
				need_sync == 1u) {
			osal_set_bit((u8)CIM_SYNC, &subdev->state);
			osal_sema_up(&cim->sem);
			fps_ctrl->need_sync = 0u;
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);

		vio_dbg("[S%d] cim%d ipi%d soft skip lost next%d\n",
				vnode->flow_id, cim->hw_id, ipi_index, skip_next_frame);
	}
	cim_set_shd_rdy(cim->base_reg, ipi_index, 1);

	if (osal_test_bit((u8)CIM_PRE_STOP, &subdev->state) && skip_next_frame == 1) {
		cim_set_ipi_enable(cim->base_reg, ipi_index, 1);
#ifdef __QNX__
		cim_priv_attr->drop_cur_frame = 1;
#endif
		cim_set_drop_info(vnode->flow_id, vnode->frameid.frame_id);
		skip_next_frame = 0;
	}

	return skip_next_frame;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle frame start interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_handle_fs_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	void* metadata = NULL;
	struct cim_statistics *stats;
	struct cim_item_s cim_item_data = {0};
	struct vio_event_mgr *vevent_mgr;
	s32 ret;
	u8 need_sync = 0u;
	u64 flags = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];  // ctx_id
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	if (cim_get_ipi_enable(cim->base_reg, ipi_channel) == 1u)
		cim_priv_attr->irq_status = CIM_FRAME_START;

	if (cim_priv_attr->irq_time == 0u)
		cim_notify_cmm_mask(cim, ipi_channel, cim_priv_attr->roi_en[VIN_ROI],
							cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 0);
	cim_priv_attr->irq_time = osal_time_get_ns();
	cim_priv_attr->fs_interval = cim_priv_attr->irq_time - cim_priv_attr->fs_time;
	cim_priv_attr->fs_time = cim_priv_attr->irq_time;
	stats = &cim->stat[cim_priv_attr->ipi_index];
	stats->fs_cnt++;

	if (cim_priv_attr->initial_frameid == 1u) {
		cim_set_frame_id_set(cim->base_reg, cim_priv_attr->ipi_index, 0);
		cim_priv_attr->initial_frameid = 0;
	}
	cim_set_group_frameid(vnode);

	cim->stl_drop_flag &= ~((u32)1u << ipi_channel);
	vio_set_stat_info(vnode->flow_id, VIN_MODULE, STAT_FS, vnode->frameid.frame_id);
	vio_fps_calculate(&vnode->ich_subdev[0]->fdebug, &vnode->frameid);

	vevent_mgr = &vnode->vevent_mgr;
	if (vevent_mgr->event_en == 1u) {
		vevent_mgr->event_type |= (u32)HB_INFO_FRAME_START;
		osal_spin_lock_irqsave(&cim->ipi_slock[ipi_channel], &flags);
		vevent_mgr->vevent[VEVENT_FS].event_type = HB_INFO_FRAME_START;
		vevent_mgr->vevent[VEVENT_FS].hw_frame_id = cim->hw_frame_id[ipi_channel];
		vevent_mgr->vevent[VEVENT_FS].sw_frame_id = vnode->frameid.frame_id;
		vevent_mgr->vevent[VEVENT_FS].fs_timestamps = vnode->frameid.tv_sec * 1000000UL + vnode->frameid.tv_usec;
		vevent_mgr->vevent[VEVENT_FS].hw_timestamps = cim->hw_timestamps[ipi_channel];
		vevent_mgr->vevent[VEVENT_FS].event_cnt++;
		osal_spin_unlock_irqrestore(&cim->ipi_slock[ipi_channel], &flags);
		osal_wake_up(&vnode->vevent_mgr.event_queue);
	}

	cim_update_param(subdev);
	if (osal_test_bit((u8)CIM_PAUSE, &subdev->state) || osal_test_bit((u32)CIM_STOP, &subdev->state))
		return;

	metadata = vio_get_metadata(vnode->flow_id, vnode->frameid.frame_id);
	if (metadata != NULL) {
		cim_item_data.rgbir_index = cim_priv_attr->cim_updates.rgbir_cfg_index;
		ret = vio_fill_metadata(vnode->flow_id, metadata, (void*)(&cim_item_data), (u32)sizeof(cim_item_data),
				VIN_MODULE, CIM_ITEM_RGBIR_IDX);
		if (ret != 0)
			vio_err("[S%d]%s ipi %d metadata update fail!\n", vnode->flow_id, __func__, ipi_channel);
	}

	if (osal_test_bit((u8)CIM_DROP, &subdev->state)) {
		if (cim_get_ipi_enable(cim->base_reg, ipi_channel) == 1u &&
				cim->ipi_reset_done[ipi_channel] == 1u) {
			osal_clear_bit((u8)CIM_DROP, &subdev->state);
			cim_notify_cmm_mask(cim, ipi_channel, cim_priv_attr->roi_en[VIN_ROI],
								cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 0);
			cim->ipi_reset_done[ipi_channel] = 0u;
			vio_info("[S%d]%s ipi %d enable success after recovery\n",
					vnode->flow_id, __func__, ipi_channel);
			need_sync = 1u;
		} else {
			if (cim_priv_attr->yuv_format == 1u &&
					cim_get_wr0_data_type(cim->base_reg, ipi_channel) == HW_FORMAT_RAW12) {
				cim_notify_cmm_mask(cim, ipi_channel, cim_priv_attr->roi_en[VIN_ROI],
									cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 1);
				vio_e_barrier_irqs(cim, flags);
				cim_set_ipi_soft_reset(cim->base_reg, ipi_channel);
				cim->ipi_reset_done[ipi_channel] = 1u;
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				vio_x_barrier_irqr(cim, flags);
				cim_set_wr_data_type(cim->base_reg, ipi_channel, MAIN_WR_CH, HW_FORMAT_YUV422_8BIT);
				cim_set_ipi_enable(cim->base_reg, ipi_channel, 1);
				cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
				vio_info("[S%d]%s ipi %d yuv do recovery\n",
						vnode->flow_id, __func__, ipi_channel);
			}
		}
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (cim->dma_en_record[ipi_channel] != 0u) {
		cim->dma_en_checker[ipi_channel] = cim->dma_en_record[ipi_channel];
		cim->dma_en_record[ipi_channel] = 0;
		vio_dbg("[S%d] %s dma_en_checker %d\n", vnode->flow_id, __func__, cim->dma_en_checker[ipi_channel]);
	}
#endif
	if (cim_frame_ctrl(subdev, need_sync) == 1) {
		vio_dbg("[S%d]%s ipi %d skip next frame\n", vnode->flow_id, __func__, ipi_channel);
		return;
	}

	if (osal_test_bit((u8)CIM_DROP_BEGIN, &subdev->state) ||
			osal_test_bit((u8)CIM_DROP, &subdev->state)) {
		vio_info("[S%d]%s ipi %d not enable, state 0x%llx\n",
				vnode->flow_id, __func__, ipi_channel, subdev->state);
		return;
	}
	if (cim_priv_attr->sparate_frames_en == 0u)
		cim_config_output_addr(vnode, 0);

#ifdef CIM_ISP_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	if (cim_priv_attr->yuv_format == 0u && cim_priv_attr->cim_isp_flyby == 1u)
		((struct isp_interface_ops *)(cim->isp_cops->cops))->\
			cim_trans_raw_frameid(vnode);
#endif
#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
		sensor_frame_event(vnode->flow_id, SENSOR_FRAME_START);
#endif

	cim_priv_attr->sw_frameid++;

	if (osal_test_bit((u8)CIM_PRE_STOP, &subdev->state) &&
		cim_get_ipi_data_mnr_shd(cim->base_reg, ipi_channel) == 0u &&
		cim_get_ipi_enable(cim->base_reg, ipi_channel) == 1u) {
		cim_pre_enable_otf(subdev, 0u);
		osal_complete(&cim->stop_complete[ipi_channel]);
		osal_set_bit((u32)CIM_STOP, &subdev->state);
		cim->frame_done_checker[ipi_channel] = cim_priv_attr->ddr_en |
								cim_priv_attr->roi_en[VIN_ROI] | cim_priv_attr->embeded_en;
	}

	vio_dbg("[S%d]%s done ipi_channel %d\n", vnode->flow_id, __func__, ipi_channel);
}

static void cim_config_sparate_frame(struct j6_cim_dev *cim, struct vin_cim_private_s *cim_priv_attr)
{
	u8 ipi_channel;
	struct vio_node *vnode;

	if (cim_priv_attr->sparate_frames_en == 0u)
		return;

	ipi_channel = cim_priv_attr->ipi_index;
	vnode = cim->vnode[ipi_channel];
	if (cim->dma_en_checker[ipi_channel] == 0u && cim->ipi_ready_flag[ipi_channel] == 1u) {
		cim_config_output_addr(vnode, 0);
		cim_set_ipi_enable(cim->base_reg, ipi_channel, 1);
		cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
		cim->ipi_ready_flag[ipi_channel] = 0;
	}
}

static void cim_isp_cops_switch_crossbar(struct j6_cim_dev *cim, struct vin_cim_private_s *cim_priv_attr, u8 ipi_channel, struct vio_node *vnode)
{
#ifdef CIM_ISP_COPS
	s32 ret;
	struct vin_node_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/

	if (cim_priv_attr->sparate_frames_en != 0u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		ret = ((struct isp_interface_ops *)(cim->isp_cops->cops))->\
			isp_switch_crossbar(vnode, (cim_priv_attr->sensor_frame_count + 1u) % 2u);
		if (ret == 0 || osal_test_bit((u8)CIM_PRE_STOP, &subdev->state)) {
			cim->ipi_ready_flag[ipi_channel] = 1;
			cim_config_sparate_frame(cim, cim_priv_attr);
			cim_priv_attr->is_odd_frame = (cim_priv_attr->sensor_frame_count + 1u) % 2u;
			vio_dbg("[S%d]%s ipi %d enable ipi, cur_frame_count = %d, frame_id = %d\n", vnode->flow_id,
					__func__, ipi_channel, cim_priv_attr->sensor_frame_count, vnode->frameid.frame_id);
		} else{
			cim_set_ipi_enable(cim->base_reg, ipi_channel, 0);
			cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
			cim_priv_attr->is_odd_frame = cim_priv_attr->sensor_frame_count % 2u;
			vio_info("[S%d]%s ipi %d disable ipi, cur_frame_count = %d, frame_id = %d\n", vnode->flow_id,
					__func__, ipi_channel, cim_priv_attr->sensor_frame_count, vnode->frameid.frame_id);
		}
	}
#endif
}


/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle frame end interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_handle_fe_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	u64 flags = 0;
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;
	struct vio_subdev *vdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;
	struct vio_event_mgr *vevent_mgr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	stats = &cim->stat[cim_priv_attr->ipi_index];

	if (cim_priv_attr->irq_status == CIM_FRAME_END)
		vio_dbg("[S%d] cim%d ipi%d fe duplicate\n", vnode->flow_id, cim->hw_id, ipi_channel);
	cim_priv_attr->irq_status = CIM_FRAME_END;
	cim_priv_attr->irq_time = osal_time_get_ns();
	cim_priv_attr->fe_time = cim_priv_attr->irq_time;
	stats->fe_cnt++;

	cim_isp_cops_switch_crossbar(cim, cim_priv_attr, ipi_channel, vnode);
#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
		sensor_frame_event(vnode->flow_id, SENSOR_FRAME_END);
#endif

	if ((cim->stl_drop_flag & ((u32)1u << ipi_channel)) != 0u) {
		vio_warn("[S%d] cim%d ipi%d drop one frame as fusa req\n",
				vnode->flow_id, cim->hw_id, ipi_channel);
		cim_set_drop_info(vnode->flow_id, vnode->frameid.frame_id);
		cim->stl_drop_flag &= ~((u32)1u << ipi_channel);
	}
	vio_set_stat_info(vnode->flow_id, VIN_MODULE, STAT_FE, vnode->frameid.frame_id);
	if (cim_priv_attr->cim_isp_flyby == 1u || cim_priv_attr->cim_pym_flyby == 1u)
		vio_fps_calculate(&vnode->och_subdev[VIN_ONLINE]->fdebug, &vnode->frameid);

	vevent_mgr = &vnode->vevent_mgr;
	if (vevent_mgr->event_en == 1u && vevent_mgr->vevent[VEVENT_FS].sw_frame_id != 0u) {
		vevent_mgr->event_type |= (u32)HB_INFO_FRAME_DONE;
		osal_spin_lock_irqsave(&cim->ipi_slock[ipi_channel], &flags);
		vevent_mgr->vevent[VEVENT_FE].event_type = HB_INFO_FRAME_DONE;
		vevent_mgr->vevent[VEVENT_FE].sw_frame_id = vevent_mgr->vevent[VEVENT_FS].sw_frame_id;
		vevent_mgr->vevent[VEVENT_FE].fs_timestamps = vevent_mgr->vevent[VEVENT_FS].fs_timestamps;
		vevent_mgr->vevent[VEVENT_FE].fe_timestamps = cim_get_sw_timetamps(cim);
		vevent_mgr->vevent[VEVENT_FE].event_cnt++;
		osal_spin_unlock_irqrestore(&cim->ipi_slock[ipi_channel], &flags);
		osal_wake_up(&vnode->vevent_mgr.event_queue);
	}
	vio_dbg("[S%d]%s done \n", vnode->flow_id, __func__);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle ipi drop interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_handle_ipi_drop_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	/* u32 drop_flag; */
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;
	struct vio_subdev *vdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;
	u64 ns;
	u32 timeout = 0;
	dynamic_fps_t *fps;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];

	vdev = vnode->ich_subdev[0];
	//subdev = &vin_node_dev->cap_subdev[vnode->flow_id];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	stats = &cim->stat[cim_priv_attr->ipi_index];

	if (irq_ipi->ipi_drop) {
		ns = osal_time_get_ns();
		if ((ns - cim_priv_attr->irq_time) > MNR_TIMEOUT_NS(MNR_TIMEOUT_PER_FRAME))
			timeout = 1u;

		if (osal_test_bit((u8)CIM_DROP_BEGIN, &subdev->state) == false &&
				osal_test_bit((u8)CIM_DROP, &subdev->state) == false) {
			osal_atomic_set(&cim_priv_attr->wait_drop_done, 0);
			cim_set_ipi_enable(cim->base_reg, ipi_channel, 0u);
			cim_set_shd_rdy(cim->base_reg, ipi_channel, 1u);
			osal_set_bit((u8)CIM_DROP_BEGIN, &subdev->state);
			if (cim_priv_attr->irq_status == CIM_FRAME_END && timeout == 1u)
				cim_priv_attr->cim_err = CIM_ERR_IPI_TIMEOUT;
			else
				cim_priv_attr->cim_err = CIM_ERR_OVERFLOW;
			fps = &cim_priv_attr->fps_ctrl.dynamic_fps;
			if (fps->skip_mode == CIM_SOFT_SYNC_SKIP)
				osal_set_bit((u8)CIM_SYNC, &subdev->state);
			osal_sema_up(&cim->sem);
		}

		stats->ipi_drop_cnt++;
		if (cim_priv_attr->initial_frameid == 0u) {
			cim_set_drop_info(vnode->flow_id, INVALID_FRAME_ID);
		} else {
			cim_set_drop_info(vnode->flow_id, cim_priv_attr->set_init_frame_id);
		}
		vio_warn("[S%d] cim%d ipi%d ipi_drop. %s\n",vnode->flow_id, cim->hw_id,
				ipi_channel, timeout == 1u ? "timeout": "overflow");
	}
	if (irq_ipi->ipi_drop_done) {
		/* cim_drop_done(cim, ipi_channel); */
		stats->ipi_drop_done_cnt++;

		vio_warn("[S%d] cim%d ipi%d ipi_drop_done\n", vnode->flow_id, cim->hw_id, ipi_channel);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle size error interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_handle_size_err_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	/* u32 drop_flag; */
	u32 flow_id;
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;
	struct vio_subdev *vdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];

	vdev = vnode->ich_subdev[0];
	//subdev = &vin_node_dev->cap_subdev[vnode->flow_id];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	flow_id = vnode->flow_id;
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	stats = &cim->stat[cim_priv_attr->ipi_index];

	if (irq_ipi->werr) {
		vio_err("[S%d] cim%d ipi%d width error hcnt%d\n", flow_id, cim->hw_id, ipi_channel,
			CIM_UPPER_16BITS(cim_get_ipi_size_err(cim->base_reg, ipi_channel)));
		cim_set_drop_info(flow_id, INVALID_FRAME_ID);
		cim_priv_attr->cim_err = CIM_ERR_WIDTH;
		stats->w_err_cnt++;
	}

	if (irq_ipi->herr) {
		vio_err("[S%d] cim%d ipi%d height error vcnt%d\n", flow_id, cim->hw_id, ipi_channel,
			CIM_LOWER_16BITS(cim_get_ipi_size_err(cim->base_reg, ipi_channel)));
		cim_set_drop_info(flow_id, INVALID_FRAME_ID);
		cim_priv_attr->cim_err = CIM_ERR_HEIGHT;
		stats->h_err_cnt++;
	}

	if (irq_ipi->emb_werr != 0u || irq_ipi->emb_herr != 0u) {
		vio_err("[S%d] cim%d ipi%d emb werr%d herr%d size error:hcnt%d vcnt%d debug:hcnt%d vcnt%d\n",
				flow_id, cim->hw_id, ipi_channel,
				irq_ipi->emb_werr,
				irq_ipi->emb_herr,
				CIM_UPPER_16BITS(cim_get_emb_size_err(cim->base_reg, ipi_channel)),
				CIM_LOWER_16BITS(cim_get_emb_size_err(cim->base_reg, ipi_channel)),
				CIM_UPPER_16BITS(cim_get_emb_debug(cim->base_reg, ipi_channel)),
				CIM_LOWER_16BITS(cim_get_emb_debug(cim->base_reg, ipi_channel)));
		cim_emb_debug_clear(cim->base_reg, ipi_channel, 0);
		cim_priv_attr->cim_err = irq_ipi->emb_werr != 0u ? CIM_ERR_EMB_WIDTH : CIM_ERR_EMB_HEIGHT;
		stats->emb_err_cnt++;
	}

	if (irq_ipi->werr != 0u || irq_ipi->herr != 0u) {
		cim_recovery_workaround(cim, ipi_channel);
	}

	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void cim_handle_frame_count(struct vio_node *vnode, struct vin_cim_private_s *cim_priv_attr, struct vio_framemgr *framemgr)
{
	u64 flags = 0;
	u32 frame_count = 0;
	struct vio_frame *frame;
	struct j6_cim_dev *cim = cim_get_dev(vnode->hw_id);

	if (cim_priv_attr->sparate_frames_en != 0u) {
		vio_e_barrier_irqs(framemgr, flags);
		frame = peek_frame(framemgr, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);
		if (frame != NULL) {
#ifdef CIM_SENSOR_COPS
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			frame_count = ((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
				sensor_get_emb_info(vnode->flow_id, frame->vbuf.vgroup_info.info[0].addr[0]);
#endif
			cim_priv_attr->sensor_frame_count = frame_count;
			if (frame_count % 2u != cim_priv_attr->is_odd_frame) {
				cim_set_drop_info(vnode->flow_id, vnode->frameid.frame_id);
			}
		} else {
			vio_warn("[S%d] no emb buff pre_frame_count = %d, frame_id = %d, q_cnt = %d\n",
					vnode->flow_id, frame_count, vnode->frameid.frame_id, framemgr->queued_count[FS_PROCESS]);
		}

		vio_dbg("[S%d] frame_count = %d,  frame_id = %d, q_cnt = %d\n",
			vnode->flow_id, frame_count, vnode->frameid.frame_id, framemgr->queued_count[FS_PROCESS]);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle wch done interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_handle_wch_done_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi, u8 lost_fs)
{
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct cim_statistics *stats;
	struct vio_framemgr *framemgr = NULL;
	u32 q_cnt = 0;

	vnode = cim->vnode[ipi_channel];
	vdev = vnode->och_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	stats = &cim->stat[cim_priv_attr->ipi_index];

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (cim->dma_en_checker[ipi_channel] == 0u) {
		vio_warn("[S%d] %s: ignore frame done\n", vnode->flow_id, __func__);
		return;
	}
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_done[MAIN_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> MAIN_WR_CH);
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_done[ROI_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> ROI_WR_CH);
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_done[EMB_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> EMB_WR_CH);
#endif

	if (lost_fs == 1u)
		return;

	cim->frame_done_checker[ipi_channel] = 0u;
	if (irq_ipi->wch_frame_done[MAIN_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << MAIN_WR_CH);
		vdev = vnode->och_subdev[VIN_MAIN_FRAME];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		if (cim_priv_attr->yuv_format) {
			vdev->crc_value[0] = cim_get_crc_result(cim->base_reg, ipi_channel, MAIN_WR_CH);
			vdev->crc_value[1] = cim_get_crc_result(cim->base_reg, ipi_channel, ROI_WR_CH);
		} else {
			vdev->crc_value[0] = cim_get_isp_crc_result(cim->base_reg, ipi_channel, MAIN_WR_CH);
		}
		if (cim_priv_attr->soft_embeded_en)
			cim_separate_embedded_data(vdev, vnode->och_subdev[VIN_EMB]);
		if (q_cnt > 0u) {
#ifdef __QNX__
			vio_dbg("[S%d] %s: drop_cur_frame = %d\n", vnode->flow_id, __func__, cim_priv_attr->drop_cur_frame);
			if (cim_priv_attr->drop_cur_frame == 0u) {
				vio_frame_done(vdev);
			} else {
				cim_priv_attr->drop_cur_frame = 0;
				vio_frame_ndone(vdev);
			}
#else
			vio_frame_done(vdev);
#endif
		}

		stats->dma_done_cnt[MAIN_WR_CH]++;
	}
	if (irq_ipi->wch_frame_done[ROI_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << ROI_WR_CH);
		vdev = vnode->och_subdev[VIN_ROI];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		vdev->crc_value[0] = cim_get_isp_crc_result(cim->base_reg, ipi_channel, ROI_WR_CH);
		if (q_cnt > 0u)
			vio_frame_done(vdev);
		stats->dma_done_cnt[ROI_WR_CH]++;
	}
	if (irq_ipi->wch_frame_done[EMB_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << EMB_WR_CH);
		vdev = vnode->och_subdev[VIN_EMB];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		cim_handle_frame_count(vnode, cim_priv_attr, framemgr);
		vdev->crc_value[0] = cim_get_crc_result(cim->base_reg, ipi_channel, EMB_WR_CH);
		if (q_cnt > 0u)
			vio_frame_done(vdev);
		stats->dma_done_cnt[EMB_WR_CH]++;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	cim_config_sparate_frame(cim, cim_priv_attr);
#endif
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle wch drop interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void cim_handle_wch_drop_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_statistics *stats;
	struct vio_framemgr *framemgr = NULL;
	u32 q_cnt = 0;

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (cim->dma_en_checker[ipi_channel] == 0u) {
		vio_warn("cim%d ipi%d frame done occur, ignore frame drop\n", cim->hw_id, ipi_channel);
		return;
	}
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_drop_done[MAIN_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> MAIN_WR_CH);
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_drop_done[ROI_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> ROI_WR_CH);
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	irq_ipi->wch_frame_drop_done[EMB_WR_CH] &= (cim->dma_en_checker[ipi_channel] >> EMB_WR_CH);
#endif

	vnode = cim->vnode[ipi_channel];
	vdev = vnode->och_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	stats = &cim->stat[cim_priv_attr->ipi_index];

	if (irq_ipi->wch_frame_drop_done[MAIN_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << MAIN_WR_CH);
		vdev = vnode->och_subdev[VIN_MAIN_FRAME];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		if (q_cnt > 0u)
			vio_frame_ndone(vdev);
		stats->dma_drop_cnt[MAIN_WR_CH]++;
		vio_warn("[S%d] cim%d ipi%d MAIN_WR_CH dma drop done\n",
				vnode->flow_id, cim->hw_id, ipi_channel);
	}
	if (irq_ipi->wch_frame_drop_done[ROI_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << ROI_WR_CH);
		vdev = vnode->och_subdev[VIN_ROI];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		if (q_cnt > 0u)
			vio_frame_ndone(vdev);
		stats->dma_drop_cnt[ROI_WR_CH]++;
		vio_warn("[S%d] cim%d ipi%d ROI_WR_CH dma drop done\n",
				vnode->flow_id, cim->hw_id, ipi_channel);
	}
	if (irq_ipi->wch_frame_drop_done[EMB_WR_CH]) {
		cim->dma_en_checker[ipi_channel] &= ~((u8)1u << EMB_WR_CH);
		vdev = vnode->och_subdev[VIN_EMB];
		framemgr = vdev->cur_fmgr;
		q_cnt = framemgr->queued_count[FS_PROCESS];
		if (q_cnt > 0u)
			vio_frame_ndone(vdev);
		stats->dma_drop_cnt[EMB_WR_CH]++;
		vio_warn("[S%d] cim%d ipi%d EMB_WR_CH dma drop done\n",
				vnode->flow_id, cim->hw_id, ipi_channel);
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	cim_config_sparate_frame(cim, cim_priv_attr);
#endif
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle rch done interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_handle_rch_done_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;

	vnode = cim->vnode[ipi_channel];
	vdev = vnode->ich_subdev[0];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);

	if (cim_priv_attr->ddr_in_en) {
		vio_set_hw_free(vnode);
		vio_frame_done(vnode->ich_subdev[0]);
	}
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle water level interrupt status
 * @retval None
 * @param[in] cim: CIM hardware instance
 * @param[in] ipi_channel: IPI channel number
 * @param[in] irq_ipi: Interrupt status structure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_handle_water_level_status(struct j6_cim_dev *cim, u8 ipi_channel,
		struct cim_irq_ipi_s *irq_ipi)
{
# if CIM_PREINT_EN
	u32 i, j, pre_int;
#endif
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;
	struct vio_subdev *vdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;
	vnode = cim->vnode[ipi_channel];

	vdev = vnode->och_subdev[0];
	//subdev = &vin_node_dev->cap_subdev[vnode->flow_id];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/

# if CIM_PREINT_EN
	for (i = 0u; i < W_CHNS_EACH_IPI; i++) {
		if (irq_ipi->img_w_int_status[i] == 0u)
			continue;
		for (j = 1u; j < FIFO_WATER_INT_NUM; j++) {
			pre_int = FIFO_WATER_INT_NUM - j;
			if ((irq_ipi->img_w_int_status[i] & (u32)1u << pre_int) != 0u) {
				vio_dbg("och%d PRE%d interrupt occur\n", cim_wr_chn_to_ochn(i), pre_int);
				vio_frame_predone(vnode->och_subdev[cim_wr_chn_to_ochn((u8)i)], pre_int);
				break;
			}
		}
	}
#endif
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Interrupt handling function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *cim: cim hardware abstract architecture
 * @param[in] irq_src: interrupt Status
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void cim_handle_interrupt(struct j6_cim_dev *cim, struct cim_irq_src_s *irq_src)/*PRQA S 2755*/
{
	u8 ipi_channel;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_node_subdev *subdev;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_irq_ipi_s irq_ipi = {0};
	u8 fe_fs_overlap, lost_fs;
	u64 ns;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	u32 frame_done;
#endif
#ifdef __QNX__
	u8 irq_missmatch = 1u;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;
	if (irq_src->dma_intr[0].dma_cmn_size_err |
			irq_src->dma_intr[1].dma_cmn_size_err)
		vio_err("dma size error 0x%x 0x%x\n",
				irq_src->dma_intr[0].dma_cmn_size_err,
				irq_src->dma_intr[1].dma_cmn_size_err);

	for (ipi_channel = 0; ipi_channel < CIM_IPI_MAX_NUM; ipi_channel++) {
		fe_fs_overlap = 0u;
		lost_fs = 0u;
		memset(&irq_ipi, 0, sizeof(struct cim_irq_ipi_s));
		if (cim_irq_src_to_irq_ipi(irq_src, ipi_channel, &irq_ipi) == 0u)
			continue;
#ifdef __QNX__
		irq_missmatch = 0u;
#endif
		vnode = cim->vnode[ipi_channel];
		vio_dbg("cim_isr:[S%d] cim%d ipi%d fs%d fe%d ipi(d%d dd%d)"\
				" w[%d%d%d] w_dd[%d%d%d]"\
				" r[%d]\n", vnode->flow_id, cim->hw_id, ipi_channel,
				irq_ipi.fs, irq_ipi.fe,
				irq_ipi.ipi_drop, irq_ipi.ipi_drop_done,
				irq_ipi.wch_frame_done[MAIN_WR_CH],
				irq_ipi.wch_frame_done[ROI_WR_CH],
				irq_ipi.wch_frame_done[EMB_WR_CH],
				irq_ipi.wch_frame_drop_done[MAIN_WR_CH],
				irq_ipi.wch_frame_drop_done[ROI_WR_CH],
				irq_ipi.wch_frame_drop_done[EMB_WR_CH],
				irq_ipi.rch_frame_done);

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		vin_node_dev = cim->vin_node_dev;
		vdev = vnode->ich_subdev[0];
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
		cim_priv_attr = cim_get_priv_by_subdev(subdev);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB) //TODO merge J6E
		frame_done = irq_ipi.wch_frame_done[MAIN_WR_CH] << MAIN_WR_CH |
						irq_ipi.wch_frame_done[ROI_WR_CH] << ROI_WR_CH |
						irq_ipi.wch_frame_done[EMB_WR_CH] << EMB_WR_CH;
		if (irq_ipi.fs != 0u &&  frame_done != 0u && cim->dma_en_checker[ipi_channel] != 0u) {
			vio_warn("[S%d] cim%d ipi%d:N fd and N+1 fs is overlap\n",
					vnode->flow_id, cim->hw_id, ipi_channel);
			fe_fs_overlap = 1u;
		}
#endif

		if (irq_ipi.fs != 0u && irq_ipi.fe != 0u) {
			if (cim_priv_attr->irq_status == CIM_FRAME_START) {
				vio_warn("[S%d] cim%d ipi%d:N fe and N+1 fs is overlap\n",
						vnode->flow_id, cim->hw_id, ipi_channel);
				fe_fs_overlap = 1u;
			}

			if (cim_priv_attr->irq_status == CIM_FRAME_END) {
				vio_warn("[S%d] cim%d ipi%d:N fs and N fe is overlap\n",
						vnode->flow_id, cim->hw_id, ipi_channel);
			}

			ns = osal_time_get_ns();
			if ((ns - cim_priv_attr->fs_time) > (cim_priv_attr->fs_interval * 2u)) {
				vio_warn("[S%d] cim%d ipi%d:maybe lost fs\n",
						vnode->flow_id, cim->hw_id, ipi_channel);
				lost_fs = 1u;
			}
		}

		/* frame start */
		if (irq_ipi.fs != 0u && fe_fs_overlap == 0u) {
			cim_handle_fs_status(cim, ipi_channel, &irq_ipi);
		}
		/* frame end */
		if (irq_ipi.fe) {
			cim_handle_fe_status(cim, ipi_channel, &irq_ipi);
		}
		/* size error */
		if (irq_ipi.werr != 0u || irq_ipi.herr != 0u ||
			irq_ipi.emb_werr != 0u || irq_ipi.emb_herr != 0u) {
			cim_handle_size_err_status(cim, ipi_channel, &irq_ipi);
		}
		/* ipi overflow */
		if (irq_ipi.ipi_drop != 0u || irq_ipi.ipi_drop_done != 0u) {
			cim_handle_ipi_drop_status(cim, ipi_channel, &irq_ipi);
		}
		/* write chn frame done */
		if (irq_ipi.wch_frame_done[MAIN_WR_CH] != 0u ||
				irq_ipi.wch_frame_done[ROI_WR_CH] != 0u ||
				irq_ipi.wch_frame_done[EMB_WR_CH] != 0u) {
			cim_handle_wch_done_status(cim, ipi_channel, &irq_ipi, lost_fs);
		}
		/* write chn frame drop */
		if (irq_ipi.wch_frame_drop_done[MAIN_WR_CH] != 0u ||
				irq_ipi.wch_frame_drop_done[ROI_WR_CH] != 0u ||
				irq_ipi.wch_frame_drop_done[EMB_WR_CH] != 0u) {
			cim_handle_wch_drop_status(cim, ipi_channel, &irq_ipi);
		}
		/* read chn frame done */
		if (irq_ipi.rch_frame_done) {
			cim_handle_rch_done_status(cim, ipi_channel, &irq_ipi);
		}
		/* water level */
		if (irq_ipi.img_w_int_status[MAIN_WR_CH]) {
			cim_handle_water_level_status(cim, ipi_channel, &irq_ipi);
		}
		/* finally handle fs when fe fs overlap */
		if (irq_ipi.fs != 0u && fe_fs_overlap == 1u) {
			cim_handle_fs_status(cim, ipi_channel, &irq_ipi);
		}

	}
#ifdef __QNX__
	if (irq_missmatch == 1u)
		vio_send_irq_missmatch_error(VIN_MODULE, cim->hw_id);
#endif
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: close subdev
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vdev: Abstraction of vio sub-device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_subdev_close(struct vio_subdev *vdev)
{
	u32 flow_id = 0;
	struct vio_framemgr *framemgr;
	struct vio_node *vnode;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;

	framemgr = vdev->cur_fmgr;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);

	if (osal_atomic_read(&vdev->refcount) == 0) {
		if (subdev->ctx_id != MAX_VIN_CTX_ID && vdev->id == VNODE_ID_SRC) {
			if (vnode != NULL) {
				osal_clear_bit((s32)VIO_NODE_INIT, &vnode->state);
				flow_id = vnode->flow_id;
				osal_clear_bit((u32)VIO_NODE_SHOT, &vnode->state);
			}
			osal_clear_bit((u8)CIM_DROP_BEGIN, &subdev->state);
			osal_clear_bit((u8)CIM_DROP, &subdev->state);

			cim_priv_attr = cim_get_priv_by_subdev(subdev);
			osal_clear_bit((u32)CIM_IPI0_USED + (u32)cim_priv_attr->ipi_index, &cim->state);
			memset(cim_priv_attr, 0, sizeof(struct vin_cim_private_s));
		}
		subdev->ctx_id = MAX_VIN_CTX_ID;
	}

	vio_info("[S%d] %s\n", flow_id, __func__);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cim reset
 * @retval: None
 * @param[in] cim: cim hardware abstract architecture
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_sw_rst(struct j6_cim_dev *cim)
{
	vio_reset_module((u32)CIM_RST, SOFT_RST_ALL);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle frame synchronization between multiple pipelines
 * @retval: None
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_frame_sync(void)
{
	u8 hw_id;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	dynamic_fps_t *fps;
	uint32_t ipi;
	uint64_t flags;
	fps_ctrl_t *fps_ctrl;

	for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
		cim = cim_get_dev(hw_id);
		if (cim == NULL)
			continue;
		for (ipi = 0u; ipi < CIM_IPI_MAX_NUM; ipi++) {
			if (!osal_test_bit((u32)CIM_IPI0_USED + ipi, &cim->state))
				continue;
			vnode = cim->vnode[ipi];
			if (vnode == NULL)
				continue;
			vdev = vnode->ich_subdev[0];
			if (vdev == NULL)
				continue;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			subdev = container_of(vdev, struct vin_node_subdev, vdev);
			if (subdev == NULL)
				continue;
			if (osal_test_bit((u8)CIM_START, &subdev->state) == false)
				continue;

			cim_priv_attr = cim_get_priv_by_subdev(subdev);
			fps_ctrl = &cim_priv_attr->fps_ctrl;
			fps = &fps_ctrl->dynamic_fps;
			if (fps->skip_mode == CIM_SOFT_SYNC_SKIP) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
				fps_ctrl->curr_cnt = 0u;
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);
				vio_info("[S%d] %s cim%d ipi%d reinit curr_cnt\n", vnode->flow_id,
						__func__, cim->hw_id, ipi);
			}
			osal_clear_bit((u8)CIM_SYNC, &subdev->state);
		}
	}

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle frame synchronization between multiple pipelines
 * @retval: None
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_frame_sync_periodic_check(void)
{
	u8 hw_id, soft_sync_pipes = 0, need_sync = 0;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct cim_statistics *stats;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	dynamic_fps_t *fps;
	u8 ipi;
	uint64_t flags;
	fps_ctrl_t *fps_ctrl;
	u32 ctrl_curr_cnt[CIM_MAX_HW_ID * CIM_IPI_MAX_NUM] = {0};
	u8 curr_enable[CIM_MAX_HW_ID * CIM_IPI_MAX_NUM] = {0};
	u8 next_enable[CIM_MAX_HW_ID * CIM_IPI_MAX_NUM] = {0};
	u64 ctrl_time[CIM_MAX_HW_ID * CIM_IPI_MAX_NUM] = {0};
	static u64 last_check_time = 0;
	u32 first_index = CIM_MAX_HW_ID * CIM_IPI_MAX_NUM;
	u32 last_index = CIM_MAX_HW_ID * CIM_IPI_MAX_NUM;

	/* for avoid check repeatedly by other cim */
	if (osal_time_get_ns() - last_check_time < CIM_PERIODIC_CHECK_INTERVAL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err_need_sync;
	else
		last_check_time = osal_time_get_ns();

	for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
		cim = cim_get_dev(hw_id);
		if (cim == NULL)
			continue;
		for (ipi = 0u; ipi < CIM_IPI_MAX_NUM; ipi++) {
			if (!osal_test_bit((u32)CIM_IPI0_USED + ipi, &cim->state))
				continue;
			vnode = cim->vnode[ipi];
			if (vnode == NULL)
				continue;
			vdev = vnode->ich_subdev[0];
			if (vdev == NULL)
				continue;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			subdev = container_of(vdev, struct vin_node_subdev, vdev);
			if (subdev == NULL)
				continue;
			if (osal_test_bit((u8)CIM_START, &subdev->state) == false ||
					osal_test_bit((u8)CIM_PRE_STOP, &subdev->state) == true)
				continue;

			cim_priv_attr = cim_get_priv_by_subdev(subdev);
			stats = &cim->stat[ipi];
			fps_ctrl = &cim_priv_attr->fps_ctrl;
			fps = &fps_ctrl->dynamic_fps;
			if (fps->skip_mode == CIM_SOFT_SYNC_SKIP && stats->fs_cnt > 1u) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
				ctrl_curr_cnt[hw_id * CIM_IPI_MAX_NUM + ipi] = fps_ctrl->curr_cnt;
				ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi] = fps_ctrl->ctrl_time;
				curr_enable[hw_id * CIM_IPI_MAX_NUM + ipi] = fps_ctrl->curr_enable;
				next_enable[hw_id * CIM_IPI_MAX_NUM + ipi] = fps_ctrl->next_enable;
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);
				soft_sync_pipes++;
			}
		}
	}

	if (soft_sync_pipes <= 1u)  /* more then 2 pipes need check */
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err_need_sync;

	for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
		for (ipi = 0u; ipi < CIM_IPI_MAX_NUM; ipi++) {
			if (ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi] == 0u)
				continue;
			if (first_index == CIM_MAX_HW_ID * CIM_IPI_MAX_NUM)
				first_index = (u32)((u32)hw_id * (u32)CIM_IPI_MAX_NUM + (u32)ipi);
			if (last_index == CIM_MAX_HW_ID * CIM_IPI_MAX_NUM)
				last_index = (u32)((u32)hw_id * (u32)CIM_IPI_MAX_NUM + (u32)ipi);
			if (ctrl_time[first_index] > ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi])
				first_index = (u32)((u32)hw_id * (u32)CIM_IPI_MAX_NUM + (u32)ipi);
			if (ctrl_time[last_index] < ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi])
				last_index = (u32)((u32)hw_id * (u32)CIM_IPI_MAX_NUM + (u32)ipi);
		}
	}

	for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
		for (ipi = 0u; ipi < CIM_IPI_MAX_NUM; ipi++) {
			if (ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi] == 0u)
				continue;
			if (ctrl_time[last_index] - ctrl_time[hw_id * CIM_IPI_MAX_NUM + ipi] > CIM_SYNC_THRESHOLD) {
				/* check between fs */
				if (curr_enable[last_index] != next_enable[hw_id * CIM_IPI_MAX_NUM + ipi]) {
					need_sync = 1u;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
					goto err_need_sync;
				}
			} else {
				if (ctrl_curr_cnt[last_index] != ctrl_curr_cnt[hw_id * CIM_IPI_MAX_NUM + ipi]) {
					need_sync = 1u;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
					goto err_need_sync;
				}
			}
		}
	}

err_need_sync:

	if (need_sync == 1u) {
		cim = cim_get_dev(hw_id);
		vnode = cim->vnode[ipi];
		vdev = vnode->ich_subdev[0];
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		subdev = container_of(vdev, struct vin_node_subdev, vdev);
		cim_priv_attr = cim_get_priv_by_subdev(subdev);
		fps_ctrl = &cim_priv_attr->fps_ctrl;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
		fps_ctrl->need_sync = 1u;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);
		vio_info("%s cim%d ipi%d not sync, need sync again\n", __func__, hw_id, ipi);
	}

	return;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Main exception handling thread for CIM module
 * @retval: None
 * @param[in] data Thread parameter (CIM device structure)
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static int32_t cim_exception_handle_thread(void *data)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct j6_cim_dev *cim = (struct j6_cim_dev *)data;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	dynamic_fps_t *fps;
	fps_ctrl_t *fps_ctrl;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	u8 ipi_channel;
	uint64_t flags;
	enum vio_err_type event = VIO_OVERFLOW;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = cim->vin_node_dev;

#ifdef HOBOT_MCU_CAMSYS
	while (cim->thread_run) {
#else
	while (!osal_thread_should_stop(&cim->thread)) {
#endif
		vio_dbg("cim%d %s working!\n", cim->hw_id, __func__);
		ret = osal_sema_down_timeout(&cim->sem, CIM_SEM_TIMEOUT);
		if (ret < 0) {
			cim_frame_sync_periodic_check();
			continue;
		}
		vio_info("cim%d %s wake up\n", cim->hw_id, __func__);
		for (ipi_channel = 0; ipi_channel < CIM_IPI_MAX_NUM; ipi_channel++) {
			if (!osal_test_bit((u32)CIM_IPI0_USED + (u32)ipi_channel, &cim->state))
				continue;
			vnode = cim->vnode[ipi_channel];
			if (vnode == NULL)
				continue;
			vdev = vnode->ich_subdev[0];
			if (vdev == NULL)
				continue;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			subdev = container_of(vdev, struct vin_node_subdev, vdev);
			if (subdev == NULL)
				continue;
			cim_priv_attr = cim_get_priv_by_subdev(subdev);
			fps_ctrl = &cim_priv_attr->fps_ctrl;
			fps = &cim_priv_attr->fps_ctrl.dynamic_fps;
			cim_priv_attr->is_odd_frame = 0;

			if (osal_test_bit((u8)CIM_DROP_BEGIN, &subdev->state)) {
				osal_clear_bit((u8)CIM_DROP_BEGIN, &subdev->state);
				osal_set_bit((u8)CIM_DROP, &subdev->state);

				cim_force_drop_frame(cim, cim_priv_attr);
				cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);

				if (cim_priv_attr->yuv_format == 0u) {
					cim_notify_cmm_mask(cim, ipi_channel, cim_priv_attr->roi_en[VIN_ROI],
										cim_priv_attr->ddr_en | (u8)cim_priv_attr->cim_isp_flyby, 1);
					vio_e_barrier_irqs(cim, flags);
					cim_set_ipi_soft_reset(cim->base_reg, ipi_channel);
					//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
					vio_x_barrier_irqr(cim, flags);
				} else {
					cim_set_wr_data_type(cim->base_reg, ipi_channel, MAIN_WR_CH, HW_FORMAT_RAW12);
				}

				if (cim_priv_attr->cim_err == CIM_ERR_OVERFLOW) {
					event = VIO_OVERFLOW;
				}
				if (cim_priv_attr->cim_err == CIM_ERR_WIDTH) {
					event = VIO_WIDTH_ERR;
				}
				if (cim_priv_attr->cim_err == CIM_ERR_HEIGHT) {
					event = VIO_HEIGHT_ERR;
				}

				if (cim_priv_attr->cim_err != CIM_ERR_IPI_TIMEOUT &&
						(cim_priv_attr->cim_isp_flyby != 0u || cim_priv_attr->cim_pym_flyby != 0u) &&
						vio_notify_recovery(vnode, event) == 1) {
					osal_atomic_inc(&cim_priv_attr->wait_drop_done);
				}

				vio_info("cim%d ipi%d recovering. wait%d\n", cim->hw_id, ipi_channel,
						osal_atomic_read(&cim_priv_attr->wait_drop_done));
			}

			if (osal_test_bit((u8)CIM_DROP, &subdev->state) && cim_priv_attr->yuv_format == 0u) {
				cim->ipi_reset_done[ipi_channel] = 1u;
				if (osal_atomic_read(&cim_priv_attr->wait_drop_done) == 0) {
					if (fps->skip_mode != CIM_IN_RATIO_SKIP && fps->skip_mode != CIM_SOFT_SYNC_SKIP) {
						if (cim_priv_attr->sparate_frames_en == 0u) {
							cim_set_ipi_enable(cim->base_reg, ipi_channel, 1);
							cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
						}
					}
					cim_priv_attr->cim_err = 0;
					vio_warn("cim%d ipi%d recovery process complete!\n",
							cim->hw_id, ipi_channel);
				}
			}

			if (osal_test_bit((u8)CIM_SYNC, &subdev->state)) {
				osal_mdelay(CIM_SYNC_MSLEEP_TIME);
				cim_frame_sync();
			}
		}
	}

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cim close
 * @retval: None
 * @param[in] cim: cim hardware abstract architecture
 * @param[in] rst_en: Whether to perform reset
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_device_close(struct j6_cim_dev *cim, u32 rst_en)
{
	struct vio_stl_ops *stl_ops;

	stl_ops = &cim->stl.stl_ops;
	osal_mutex_lock(&cim->mlock);
	if (osal_atomic_dec_return(&cim->open_cnt) == 0) {
		osal_disable_irq((u32)cim->irq);
		if (rst_en == 1u) {
			cim_sw_rst(cim);
			if (cim->hw_id < CIM_LITE_HW_ID ||
					osal_test_bit((s32)CIM_MIPI_INPUT, &cim->state) == false) {
				vio_reset_control(VIN_MODULE, cim->hw_id, "cim_rst");
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
				vio_reset_control(VIN_MODULE, cim->hw_id, "fifo_rst");
#endif
			}
		}
		osal_clear_bit((s32)CIM_OTF_INPUT, &cim->state);
		osal_clear_bit((s32)CIM_DMA_INPUT, &cim->state);
		osal_clear_bit((s32)CIM_MIPI_INPUT, &cim->state);
		cim->state = 0;

		cim->thread_run = 0;
		osal_sema_up(&cim->sem);
		osal_thread_destory(&cim->thread);

		if (stl_ops->stl_disable != NULL)
			stl_ops->stl_disable(cim);
	}
	osal_mutex_unlock(&cim->mlock);
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Open the calling function of the cim device
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */

s32 cim_open(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	u32 i;
	struct j6_cim_dev *cim;
	struct j6_vin_node_dev *vin_node_dev;
	osal_thread_attr_t attr = {0};
	struct vio_stl_ops *stl_ops;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	stl_ops = &cim->stl.stl_ops;

	osal_mutex_lock(&cim->mlock);
	if (osal_atomic_inc_return(&cim->open_cnt) == 1) {
		cim_notify_cmm_mask(cim, CMM_MNR_CHN, 1, 1, 1);
		if (g_cim_rst_en == 1) {
			cim_sw_rst(cim);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
			if (cim->hw_id < CIM_LITE_HW_ID) {
				vio_reset_control(VIN_MODULE, cim->hw_id, "cim_rst");
				vio_reset_control(VIN_MODULE, cim->hw_id, "fifo_rst");
			}
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			vio_reset_control(VIN_MODULE, cim->hw_id, "cim_rst");
			vio_reset_control(VIN_MODULE, cim->hw_id, "fifo_rst");
#endif
		}
		if (cim->hw_id < CIM_LITE_HW_ID) {
			camsys_set_wt_ctrl(cim->hw_id, DEFAULT_WT_CTRL);
			camsys_set_wt_thres(cim->hw_id, DEFAULT_WT_THRES);
		}
		cim->master_flow_id = INVALID_FLOW_ID;
		cim->slave_flow_id = INVALID_FLOW_ID;
		cim_set_ipis_enable(cim->base_reg, 0);

		for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
			memset(&cim->stat[i], 0, sizeof(struct cim_statistics));
		}

		osal_atomic_set(&cim->rsccount, 0);
		osal_enable_irq((u32)cim->irq);
#ifdef CIM_TIME_SYNC
		hobot_get_global_time_type(&cim->global_time_type);
		hobot_get_phc_index(&cim->phc_index);
#endif

#ifdef HOBOT_MCU_CAMSYS
#else
		attr.sched_policy = OSAL_SCHED_FIFO;
		attr.priority = CIM_THREAD_PRIORITY;
#endif
		cim->thread_run = 1;
		(void)sprintf(attr.name, "cim%d_exception", cim->hw_id);
		ret = osal_thread_init(&cim->thread, &attr, cim_exception_handle_thread, (void*)cim);
		if (ret == 0)
			osal_thread_start(&cim->thread);

		if (stl_ops->stl_enable != NULL)
			stl_ops->stl_enable(cim);
	}
	osal_mutex_unlock(&cim->mlock);
	vio_info("%s open_cnt :%d", __func__, osal_atomic_read(&cim->open_cnt));
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Close the calling function of the cim device
 * @retval 0: success
 * @retval <0: fail
 * @param[in] vctx: vio_video_ctx
 * @param[in] rst_en: Whether to perform reset
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_close(struct vio_video_ctx *vctx, u32 rst_en)
{
	struct j6_cim_dev *cim;
	struct vio_subdev *vdev;
	struct vio_node *vnode;
	struct j6_vin_node_dev *vin_node_dev;

	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vin_node_dev = (struct j6_vin_node_dev *)vctx->device;
	cim = cim_get_dev(vin_node_dev->hw_id);
	if (vctx->state & BIT(VIO_VIDEO_OPEN)) {
		cim_device_close(cim, 0);
		return 0;
	}

	//vio_group_close(vnode);
	if (vctx->state & BIT(VIO_VIDEO_START)) {
		//vio_group_stop_sensor(vnode->flow_id);
		cim_subdev_stop(vctx);
	}
	cim_subdev_close(vdev);
	cim_device_close(cim, rst_en);

	vctx->state = BIT(VIO_VIDEO_CLOSE);

	//osal_spin_lock(&vdev->slock);
	//osal_clear_bit(vctx->ctx_index, &vdev->val_ctx_mask);
	//osal_spin_unlock(&vdev->slock);
	vio_info("[S%d] %s open_cnt %d\n", vctx->flow_id, __func__, osal_atomic_read(&cim->open_cnt));

	return 0;
}

 /**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Write NISP register through CIM interface
 * @retval None
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[in] offset: Register offset from DPC base address
 * @param[in] value: Pointer to 32-bit value
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void cim_isp_write_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	u32 ipi_index;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_err("%s error vnode null,flow_id %d", __func__, flow_id);
		return;
	}
	vdev = vnode->ich_subdev[0];
	if (vdev == NULL) {
		vio_err("%s error subdev null,flow_id %d", __func__, vnode->flow_id);
		return;
	}
	if (offset > (CPD_OFFSET + CPD_REG_LEN - DPC_OFFSET)) {
		vio_err("%s unsupport offset flow_id %d", __func__, vnode->flow_id);
		return;
	}
	if (value == NULL) {
		vio_err("%s value is null\n", __func__);
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	ipi_index = subdev->cim_private_attr.ipi_index;
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	if (cim == NULL) {
		vio_err("%s %d cim register base address is null\n", __func__, __LINE__);
		return;
	}

	vio_dbg("%s flow id:%d offset:0x%x value:0x%x", __func__, flow_id, offset, *value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return writel(*value, cim->base_reg + IPI0_REG_OFFSET +
			ipi_index * IPI_REG_SIZE + DPC_OFFSET + offset);
}

 /**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Read NISP register through CIM interface
 * @retval 0: success
 * @retval <0: fail
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[in] offset: Register offset from DPC base address
 * @param[in] value: Pointer to 32-bit value
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 cim_isp_read_reg(uint32_t flow_id, uint32_t offset, uint32_t *value)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	u32 ipi_index;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_err("%s error vnode null,flow_id %d", __func__, flow_id);
		return -EFAULT;
	}
	vdev = vnode->ich_subdev[0];
	if (vdev == NULL) {
		vio_err("%s error subdev null,flow_id %d", __func__, vnode->flow_id);
		return -EFAULT;
	}
	if (offset > (CPD_OFFSET + CPD_REG_LEN - DPC_OFFSET)) {
		vio_err("%s unsupport offset flow_id %d", __func__, vnode->flow_id);
		return -EFAULT;
	}
	if (value == NULL) {
		vio_err("%s value is null\n", __func__);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	ipi_index = subdev->cim_private_attr.ipi_index;
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	if (cim == NULL) {
		vio_err("%s %d cim register base address is null\n", __func__, __LINE__);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	*value = readl(cim->base_reg + IPI0_REG_OFFSET +
			ipi_index * IPI_REG_SIZE + DPC_OFFSET + offset);
	vio_dbg("%s flow id:%d offset:0x%x value:0x%x", __func__, flow_id, offset, *value);
	return ret;
}


 /**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Initialize RGB-IR processing parameterse
 * @retval None
 * @param[in] subdev: VIN sub device context
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void nisp_rgbir_init(const struct vin_node_subdev *subdev)
 {
    u8 ipi_index;
	struct j6_cim_dev *cim;
	struct vin_cim_private_s *cim_priv_attr;
#ifdef CIM_SENSOR_COPS
	struct _setting_param_t sensor_param = {0};
#endif

	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	ipi_index = cim_priv_attr->ipi_index;
#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	((struct sensor_cim_ops_s *)(cim->sensor_cops->cops))->\
		sensor_get_para(subdev->vdev.vnode->flow_id, &sensor_param);
	if (sensor_param.bayer_pattern == BAYER_PATTERN_GRBIR_4X4) {
		cim_set_rgbir_pattern(cim->base_reg, ipi_index, (u8)sensor_param.bayer_start.rgbir_4x4);
	} else {
		cim_priv_attr->shift_bit = (u32)g_shift_bit;
	}

	if (g_rgbir_order > 0)
		cim_set_rgbir_pattern(cim->base_reg, ipi_index, (u8)g_rgbir_order);

#endif
}

 /**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update NISP processing parameters
 * @retval None
 * @param[in] subdev: VIN node sub-device
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void nisp_param_update(const struct vin_node_subdev *subdev)
 {
	struct vin_cim_private_s *cim_priv_attr = NULL;
	struct cim_updates_s *updates;
	u8 ipi_index;
	struct j6_cim_dev *cim;
	cim_isp_cpd_param_t *cpd_param;
	cim_isp_dec_param_t *dec_param;
	cim_isp_rgbir_param_t *rgbir_param;

	cim = cim_get_dev(subdev->vin_node_dev->hw_id);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	updates = &cim_priv_attr->cim_updates;
	ipi_index = cim_priv_attr->ipi_index;

	if (updates->cpd_update) {
		cpd_param = &updates->cpd_param;
		cim_isp_set_cpd_param(cim->base_reg, ipi_index, cpd_param);
		updates->cpd_update = 0;
	}
	if (updates->dec_update) {
		dec_param = &updates->dec_param;
		cim_isp_set_dec_param(cim->base_reg, ipi_index, dec_param);
		updates->dec_update = 0;
	}
	if (updates->blc_update) {
		cim_isp_set_blc_param(cim->base_reg, ipi_index, &updates->blc_param);
		updates->blc_update = 0;
	}
	if (updates->dpc_update) {
		cim_isp_set_dpc_param(cim->base_reg, ipi_index, &updates->dpc_param);
		updates->dpc_update = 0;
	}
	if (updates->rgbir_update) {
		cim_isp_set_rgbir_param(cim->base_reg, ipi_index, &updates->rgbir_param);
		cim_isp_set_dec_shift_bit(cim->base_reg, ipi_index, (u8)updates->rgbir_param.dec_shift_bit);
		cim_isp_set_cpd_shift_bit(cim->base_reg, ipi_index, (u8)updates->rgbir_param.cpd_shift_bit);
		rgbir_param = &updates->rgbir_param;
		updates->rgbir_update = 0;
		updates->rgbir_cfg_index = rgbir_param->cfg_index;
	}
}

 /**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Check hardware support for specific ISP module
 * @retval 0: success
 * @retval <0: fail
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[in] module_type: Module type from CIM_ISP_* definitions
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
s32 cim_check_module_support(uint32_t flow_id, uint32_t module_type)
{
	s32 support = 0;
	u8 ipi;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_capacity *cim_cap;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_err("%s vnode null,flow_id %d", __func__, flow_id);
		return -EFAULT;
	}
	vdev = vnode->ich_subdev[0];
	if (vdev == NULL) {
		vio_err("%s error subdev null,flow_id %d", __func__, vnode->flow_id);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	ipi = cim_priv_attr->ipi_index;
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	cim_cap = &cim->cim_cap;

	if ((module_type == (u32)CIM_ISP_CPD && cim_cap->cpd_support[ipi] == 1u) ||
			(module_type == (u32)CIM_ISP_DEC && cim_cap->dec_support[ipi] == 1u) ||
			(module_type == (u32)CIM_ISP_BLC && cim_cap->rgbir_support[ipi] == 1u) ||
			(module_type == (u32)CIM_ISP_DPC && cim_cap->dpc_support[ipi] == 1u) ||
			(module_type == (u32)CIM_ISP_RGBIR && cim_cap->rgbir_support[ipi] == 1u)) {
		support = 1;
	}

	return support;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Update rgbir parameters
 * @retval 0: success
 * @retval <0: fail
 * @param[in] flow_id: Video pipeline flow identifier
 * @param[in] module_type: cim_isp modules
 * @param[in] *param: parameter information
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 cim_nisp_update_calib_param(uint32_t flow_id,
		uint32_t module_type, void *param)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct j6_vin_node_dev *vin_node_dev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_updates_s *updates;
	uint64_t flags;

	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	if (vnode == NULL) {
		vio_err("%s vnode null,flow_id %d", __func__, flow_id);
		return -EFAULT;
	}
	vdev = vnode->ich_subdev[0];
	if (vdev == NULL) {
		vio_err("%s error subdev null,flow_id %d", __func__, vnode->flow_id);
		return -EFAULT;
	}

	if (cim_check_module_support(flow_id, module_type) == 0)
		return 1;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);/*PRQA S 2810,0497*/
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	updates = &cim_priv_attr->cim_updates;
	vin_node_dev = subdev->vin_node_dev;
	cim = cim_get_dev(vin_node_dev->hw_id);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
	switch (module_type) {
		case (u32)CIM_ISP_CPD:
			memcpy((void *)&updates->cpd_param, param, sizeof(cim_isp_cpd_param_t));
			updates->cpd_update = 1u;
			break;
		case (u32)CIM_ISP_DEC:
			memcpy((void *)&updates->dec_param, param, sizeof(cim_isp_dec_param_t));
			updates->dec_update = 1u;
			break;
		case (u32)CIM_ISP_BLC:
			memcpy((void *)&updates->blc_param, param, sizeof(cim_isp_blc_param_t));
			updates->blc_update = 1u;
			break;
		case (u32)CIM_ISP_DPC:
			memcpy((void *)&updates->dpc_param, param, sizeof(cim_isp_dpc_param_t));
			updates->dpc_update = 1u;
			break;
		case (u32)CIM_ISP_RGBIR:
			memcpy((void *)&updates->rgbir_param, param, sizeof(cim_isp_rgbir_param_t));
			updates->rgbir_update = 1u;
			break;
		default:
#ifdef __linux__
			vio_err("%s invalide cim_isp type %d\n", __func__, module_type);
#endif
			break;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);

	vio_dbg("[S%d] %s type%d\n", flow_id, __func__, module_type);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle MIPI CSI-2 frame drop notifications
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] rx_index: MIPI receiver hardware index
 * @param[in] vc_mask: Virtual channel mask
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_mipi_drop_notify(uint32_t rx_index, uint32_t vc_mask)
{
	struct j6_cim_dev *cim;
	u8 ipi;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;
	struct cim_statistics *stats;
	struct vin_cim_private_s *cim_priv_attr;

	cim = cim_get_dev(rx_index);
	if (cim == NULL)
		return -EFAULT;


	for (ipi = 0; ipi < CIM_IPI_MAX_NUM; ipi++) {
		if (((1u << ipi) & (u8)vc_mask) == 0u)
			continue;

		vnode = cim->vnode[ipi];
		if (vnode == NULL)
			continue;

		vdev = vnode->ich_subdev[0];
		if (vdev == NULL)
			continue;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		subdev = container_of(vdev, struct vin_node_subdev, vdev);
		if (subdev == NULL)
			continue;

		cim_priv_attr = cim_get_priv_by_subdev(subdev);
		stats = &cim->stat[ipi];
		if (osal_test_bit((u32)CIM_START, &subdev->state)) {
			if (cim_priv_attr->initial_frameid == 0u) {
				cim_set_drop_info(vnode->flow_id, INVALID_FRAME_ID);
			} else {
				cim_set_drop_info(vnode->flow_id, cim_priv_attr->set_init_frame_id);
			}
		}
	}

	vio_warn("%s rx_index%d vc_mask0x%x\n", __func__, rx_index, vc_mask);

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Handle MIPI CSI-2 hardware reset notifications
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] rx_index: MIPI receiver hardware index
 * @param[in] ipi_index: IPI channel index
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_mipi_reset_notify(uint32_t rx_index, uint32_t ipi_index)
{
	struct j6_cim_dev *cim;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vin_node_subdev *subdev;

	cim = cim_get_dev(rx_index);
	if (cim == NULL)
		return -EFAULT;


	if (ipi_index >= CIM_IPI_MAX_NUM) {
		vio_err("%s: wrong ipi_index %d\n", __func__, ipi_index);
		return -EFAULT;
	}

	vnode = cim->vnode[ipi_index];
	if (vnode == NULL)
		return -EFAULT;

	vdev = vnode->ich_subdev[0];
	if (vdev == NULL)
		return -EFAULT;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);
	if (subdev == NULL)
		return -EFAULT;

	if (!osal_test_bit((u8)CIM_START, &subdev->state))
		return -EFAULT;

	if (cim_get_ipi_enable(cim->base_reg, (u8)ipi_index) == 1u)
		cim_recovery_workaround(cim, (u8)ipi_index);
	else
		vio_info("%s cim%d ipi%d cmd ignore\n", __func__, rx_index, ipi_index);

	vio_warn("%s rx_index%d ipi_index 0x%x\n", __func__, rx_index, ipi_index);

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Control pipeline pause state
 * @retval 0: success
 * @retval < 0: fail
 * @param[in] vctx: Video context structure
 * @param[in] pause_enable: Pause control flag (1-pause, 0-resume)
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_pause_ctrl(struct vio_video_ctx *vctx, u8 pause_enable)
{
	struct vin_node_subdev *subdev;
	struct vio_subdev *vdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct cim_updates_s *updates;
	uint64_t flags;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);
	cim_priv_attr = cim_get_priv_by_subdev(subdev);
	updates = &cim_priv_attr->cim_updates;

	if (cim_priv_attr->mipi_en) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_lock_irqsave(&cim_priv_attr->ipi_slock, flags);
		updates->pause_en = pause_enable;
		updates->pause_update = 1;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cim_spin_unlock_irqrestore(&cim_priv_attr->ipi_slock, flags);
	} else {
		vio_err("%s ipi %d only mipi en support pause ctrl\n",
				__func__, cim_priv_attr->ipi_index);
		return -EINVAL;
	}

	vio_info("%s ipi %d pause_en = %d\n", __func__, cim_priv_attr->ipi_index, updates->pause_en);

	return 0;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get lpwm trigger timestamps
 * @retval lpwm trigger timestamps
 * @param[in] lpwm_chn: Lpwm channel
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u64 cim_get_lpwm_timestamps(uint32_t lpwm_chn)
{
	struct j6_cim_dev *cim = NULL;
	u32 hw_id = 0, chn, en;
	u64 lpwm_timestemp = 0;
	u8 find = 0, ipi = 0;
	s32 ret;

	for (hw_id = 0; hw_id < VIN_NODE_MAX_DEVICE; hw_id++) {
		cim = cim_get_dev(hw_id);
		if (cim == NULL)
			continue;
		ret = cim_set_clk_enable(cim, 1u);
		if (ret < 0)
			return 0;
		for (ipi = 0; ipi < VC_CHANNELS_MAX; ipi++) {
			en = cim_get_lpwm_timestamp_en(cim->base_reg, ipi);
			if (en == 0u)
				continue;
			chn = cim_get_lpwm_timestamp_sel(cim->base_reg, ipi);
			if (chn == lpwm_chn) {
				lpwm_timestemp = cim_get_lpwm_timestamp(cim->base_reg, ipi);
				find = 1;
				break;
			}
		}
		(void)cim_set_clk_enable(cim, 0u);
		if (find)
			break;
	}

	return lpwm_timestemp;
}
