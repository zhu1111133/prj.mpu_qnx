/**
 * @file: hobot_stitch_ops.c
 * @brief       frame stitching driver internal api
 * @details     provide stitch process and cofigure api
 * @author      shiyao.zhang@horizon.ai
 * @date        2022-8-29
 * @version     v0.0.1
 * @copyright   Copyright (C) 2022 Horizon Robotics Inc.
 * @NO{S09E04C01}
 * @ASIL{B}
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 -2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_stitch_ops.h"


#define TS_MAX_GAP 15000000		// 临时使用MONOTONIC_RAW时间，后续改为使用cim寄存器缓存的时间
#define CFG_WORD_SIZE 16u	//sizeof(struct stitch_cfg_word)/sizeof(u32)
#define MAX_STH_FRAME_SIZE (3840u * 2160u)
#define MAX_STH_PROCESS_LATENCY_US 9000u //9000us = 4k_proces_latency * 1.5
#define TIME_CONVERSION_UNIT 1000u

#define INT_PROCESS_DONE (1u<<8)

#define DMA_RESET_DONE (1u<<7)
static void sth_process_done(struct stitch_subnode *subnode, u32 drop_flag);
static s32 sth_iommu_map_lut(struct device *dev, struct stitch_subnode *subnode);
static void sth_iommu_ummap_lut(struct device *dev, struct stitch_subnode *subnode);

static u64 g_start_time = 0;
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief hrtimer callback interface
 * @param[in] *data :  point to sticth ip  attribute
 * @retval "= 0": NORESTART
 * @retval "> 0": RESTART
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
osal_timer_fn_ret_t watchdog_timer_callback(void *data)
{
	u32 frame_cnt = 0;
	u32 ctx_id = 0;
	u32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
#ifdef __QNX__
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	struct hobot_stitch_dev *sth = (struct hobot_stitch_dev *)data;

	ctx_id = sth->cur_ctx_id;
	sth->watchdog_timeout_cnt += 1u;
	sth_dbg("[C%d] lost done isr, try to judge is done, watchdog_timeout_us = %lld, cnt = %d\n",
			ctx_id, (osal_time_get_ns() - g_start_time) / TIME_CONVERSION_UNIT, sth->watchdog_timeout_cnt);

	if (sth_judge_done(sth->base_reg, &frame_cnt) == 0) {
#ifdef __linux__
		dsb(sy);
#endif
		if (sth_hw_judge_irq_state(sth->base_reg) != 0) {
			sth_warn("[C%d] have done isr, cancel hrtimer, watchdog_timeout_us = %lld, cnt = %d\n",
				ctx_id, (osal_time_get_ns() - g_start_time) / TIME_CONVERSION_UNIT, sth->watchdog_timeout_cnt);
		} else {
			sth->frame_cnt = frame_cnt;
			sth_dbg("[C%d] got done by debug reg, frame_cnt = %d\n", ctx_id, frame_cnt);
			sth_process_done(&sth->subnode[ctx_id], STH_LOST_DONE);
		}

		return OSAL_TIMER_NORESTART;
	}

	sth->unnormal_cnt += 1u;
	ret = osal_timer_restart(&sth->watchdog_timer, (u64)sth->subnode[ctx_id].watchdog_timeout_us);
	sth_info("[C%d] not done retry, watchdog_timeout_us = %lld, cnt= %d\n",
			ctx_id, (osal_time_get_ns() - g_start_time) / TIME_CONVERSION_UNIT, sth->watchdog_timeout_cnt);

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch character device node open interface
 * @param[in] *vctx : vpf framework context
 * @param[in] rst_en : Decide whether to rest ip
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
s32 sth_open(struct vio_video_ctx *vctx, u32 rst_en)
{
	s32 ret = 0;
	struct hobot_stitch_dev *sth;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)vctx->device;
	osal_mutex_lock(&sth->mlock);
	if (osal_atomic_inc_return(&sth->open_cnt) == 1) {
		// vio_set_clk_rate("cam_sth", MAX_CAM_STH_FREQ);
		// vio_clk_enable("cam_sth");
		if (rst_en == 1u) {
			vio_reset_control(STH_MODULE, 0, "sth_rst");
		}
		sth->watchdog_timeout_cnt = 0;
		sth->unnormal_cnt = 0;
		sth->frame_cnt = 0;
		sth_hw_set_irq_mask(sth->base_reg, 0);
		osal_enable_irq((u32)sth->irq);
		if (sth->stl_ops != NULL) {
			sth->stl_ops->fusa_enable(sth->stl_dev, 1);
		}
	}
	osal_mutex_unlock(&sth->mlock);
	sth_info("[C%d][%s], open_cnt = %d\n", vctx->ctx_id, vctx->name, osal_atomic_read(&sth->open_cnt));
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch character device node close interface
 * @param[in] *vctx : vpf framework context
 * @param[in] rst_en : Decide whether to rest ip
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 sth_close(struct vio_video_ctx *vctx, u32 rst_en)
{
	s32 ret = 0;
	struct hobot_stitch_dev *sth;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)vctx->device;
	osal_mutex_lock(&sth->mlock);
	if (vctx->ctx_id < STH_MAX_DEVICE)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
		sth_iommu_ummap_lut(vctx->vdevice->iommu_dev, &sth->subnode[vctx->ctx_id]);
	if (osal_atomic_dec_return(&sth->open_cnt) == 0) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		osal_timer_stop(&sth->watchdog_timer);
#endif
		sth_hw_set_irq_mask(sth->base_reg, 0);
		osal_disable_irq((u32)sth->irq);
		if (sth->stl_ops != NULL) {
			sth->stl_ops->fusa_enable(sth->stl_dev, 0);
		}
		if (rst_en == 1u) {
			vio_reset_control(STH_MODULE, 0, "sth_rst");
		}
		// vio_clk_disable("cam_sth");
		sth_info("[C%d] wr_cnt = %d, u_cnt = %d\n", vctx->ctx_id, sth->watchdog_timeout_cnt, sth->unnormal_cnt);
	}
	osal_mutex_unlock(&sth->mlock);

	sth_info("[C%d][%s] open_cnt = %d\n", vctx->ctx_id, vctx->name, osal_atomic_read(&sth->open_cnt));
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief Configuration Register and Trigger IP Work by write reg
 * @param[in] *subnode : stitch pipeline node
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void sth_config_regs(struct stitch_subnode* subnode)
{
	u64 flag;
	struct hobot_stitch_dev *sth;
	struct stitch_cfg *sth_cfg = &subnode->sth_cfg;

	sth = subnode->sth;
	sth->cur_ctx_id = subnode->ctx_id;
	sth_hw_set_src_addr(sth->base_reg, 0, 0, 0, 0);
	sth_hw_set_dst_addr(sth->base_reg, 0);

	sth_hw_set_cfg_addr(sth->base_reg, sth->cfg_buff.iommu_addr[subnode->ctx_id]);
	// sth_hw_set_lut_addr(sth->base_reg, sth_cfg->base_attr.alpha_addr);
	sth_hw_set_lut_addr(sth->base_reg, 0);
	sth_hw_set_roi_nums(sth->base_reg, sth_cfg->base_attr.roi_nums);
	sth_hw_set_irq_mask(sth->base_reg, 0);
	sth_hw_set_timeout(sth->base_reg, sth->hw_timeout_ms);
	sth_dbg("[C%d] roi_nums = %d\n", subnode->ctx_id, sth_cfg->base_attr.roi_nums);

	if(sth->stl_ops != NULL)
		sth->stl_ops->fusa_status_clear(sth->stl_dev);

	vio_e_barrier_irqs(sth, flag);
	g_start_time = osal_time_get_ns();
	sth->frame_cnt = sth_get_framedone_cnt(sth->base_reg);
	sth_hw_triger_start(sth->base_reg);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	osal_timer_start(&sth->watchdog_timer, (u64)subnode->watchdog_timeout_us);
#endif
	vio_x_barrier_irqr(sth, flag);
}



/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief Stitch configuration word generation interface, which generates configuration words according to configuration parameters
 * @param[in] *subnode : stitch pipeline node
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#define CFG_MAGIC_NUM0 0xf7
#define CFG_MAGIC_NUM1 0x28
#define CFG_MAGIC_NUM2 0xf8
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
s32 sth_generate_cfg_word(struct stitch_subnode *subnode)
{
	u32 i;
	s32 ret = 0;
	u32 src0_index, src1_index;
	u32 alpha_offset ,beta_offset;
	struct stitch_cfg_word cfg_w;
	struct hobot_stitch_dev *sth = subnode->sth;
	struct stitch_cfg *sth_cfg = &subnode->sth_cfg;
	struct blending_attr *blending = sth_cfg->base_attr.blending;
	struct stitch_ch_attr *inch_attr = sth_cfg->inch_attr;
	struct stitch_ch_attr *och_attr = &sth_cfg->och_attr;

	alpha_offset = sth_cfg->alpha_iommu_paddr;
	beta_offset = sth_cfg->beta_iommu_paddr;
	for (i = 0; i < sth_cfg->base_attr.roi_nums; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word0.bites.mode = blending[i].blending_mode;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word0.bites.direct = blending[i].direct;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word0.bites.uv_en = blending[i].uv_en;

		src0_index = blending[i].src0_index;
		src1_index = blending[i].src1_index;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word0.bites.roi_w = och_attr->rois[i].roi_w;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word0.bites.roi_h = och_attr->rois[i].roi_h;

		//计算输入buf y地址
		cfg_w.word1.bites.y_src0_addr =
			sth_cfg->src_addr[src0_index][0] + inch_attr[src0_index].rois[i].roi_x +
			inch_attr[src0_index].rois[i].roi_y * inch_attr[src0_index].strid[0];
		cfg_w.word2.bites.y_src1_addr =
			sth_cfg->src_addr[src1_index][0] + inch_attr[src1_index].rois[i].roi_x +
			inch_attr[src1_index].rois[i].roi_y * inch_attr[src1_index].strid[0];

		//计算输入buf uv地址
		cfg_w.word3.bites.uv_src0_addr =
			sth_cfg->src_addr[src0_index][1] + inch_attr[src0_index].rois[i].roi_x +
			inch_attr[src0_index].rois[i].roi_y / MAX_STH_FRAME_PLAN * inch_attr[src0_index].strid[1];
		cfg_w.word4.bites.uv_src1_addr =
			sth_cfg->src_addr[src1_index][1] + inch_attr[src1_index].rois[i].roi_x +
			inch_attr[src1_index].rois[i].roi_y / MAX_STH_FRAME_PLAN * inch_attr[src1_index].strid[1];

		//计算输出buf地址
		cfg_w.word5.bites.y_dst_addr = sth_cfg->dst_addr[0] + och_attr->rois[i].roi_x +
										och_attr->rois[i].roi_y * och_attr->strid[0];
		cfg_w.word6.bites.uv_dst_addr = sth_cfg->dst_addr[1] + och_attr->rois[i].roi_x +
										och_attr->rois[i].roi_y / MAX_STH_FRAME_PLAN * och_attr->strid[1];

		cfg_w.word7.bites.alpha_addr = alpha_offset;
		cfg_w.word8.bites.beta_addr = beta_offset;
		if ((cfg_w.word0.bites.mode == (u32)BLENDING_MODE_ALPHA) ||
			(cfg_w.word0.bites.mode == (u32)BLENDING_MODE_ALPHA_BETA) ||
			(cfg_w.word0.bites.mode == (u32)BLENDING_MODE_ALPHA_SRC)) {
			alpha_offset += och_attr->rois[i].roi_w * och_attr->rois[i].roi_h;
			if (cfg_w.word0.bites.mode == (u32)BLENDING_MODE_ALPHA_BETA)
				beta_offset += och_attr->rois[i].roi_w * och_attr->rois[i].roi_h;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word9.bites.y_src1_stride = inch_attr[src1_index].strid[0];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word9.bites.y_src0_stride = inch_attr[src0_index].strid[0];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word10.bites.uv_src1_stride = inch_attr[src1_index].strid[1];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word10.bites.uv_src0_stride = inch_attr[src0_index].strid[1];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word11.bites.uv_dst_stride = och_attr->strid[0];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word11.bites.y_dst_stride = och_attr->strid[1];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word12.bites.margin_inv = blending[i].margin_inv;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word12.bites.margin = blending[i].margin;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word13.bites.config_flag0 = CFG_MAGIC_NUM0;	//标志数据, 规定值
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word13.bites.src0_sel = src0_index;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word13.bites.src1_gain_y = blending[i].gain_src1_yuv[0];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word13.bites.src0_gain_y = blending[i].gain_src0_yuv[0];

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word14.bites.config_flag1 = CFG_MAGIC_NUM1;	//标志数据, 规定值
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word14.bites.src1_sel = src1_index;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word14.bites.src1_gain_u = blending[i].gain_src1_yuv[1];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word14.bites.src0_gain_u = blending[i].gain_src0_yuv[1];

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word15.bites.config_flag2 = CFG_MAGIC_NUM2;	//标志数据, 规定值
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word15.bites.src1_gain_v = blending[i].gain_src1_yuv[2];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_01
		cfg_w.word15.bites.src0_gain_v = blending[i].gain_src0_yuv[2];

		//cfg word 写DDR
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		(void)memcpy((void *)sth->cfg_buff.vaddr[subnode->ctx_id] + (i * sizeof(struct stitch_cfg_word)),
					(const void *)&cfg_w, sizeof(struct stitch_cfg_word));
	}

	// dma_sync_single_for_device(&sth->pdev->dev, sth->cfg_buff.paddr[0], sth->cfg_buff.size, DMA_TO_DEVICE);
	// __flush_dcache_area(phys_to_virt(sth->cfg_buff.paddr[0]), sth->cfg_buff.size);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief dump stitch cfg word for debug
 * @param[in] *vaddr
 * @param[in] roi_num
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void dump_cfg_bin(u32 ctx_id, u32 roi_num, void * vaddr)
{
	u32 i, j;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	u32 *base = (u32 *)vaddr;

	sth_info("------------------------- dump cfg start -------------------------\n");

	for (i = 0; i < roi_num; i++) {
		sth_info("roi_index = %d\n", i);
		for (j = 0; j < CFG_WORD_SIZE; j++)
			sth_info("[C%d][ROI%d]: cfg word[%d] = %x\n", ctx_id, i, j, base[j + i * CFG_WORD_SIZE]);
	}

	sth_info("------------------------- dump cfg end -------------------------\n");
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief When the input and output data is ready, call this interface to trigger a processing
 * @param[in] * : stitch pipeline node
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void triger_process(struct stitch_subnode *subnode)
{
	u32 i;
	u32 frame_id = 0;
	struct hobot_stitch_dev *sth;

	sth = subnode->sth;

	for (i = 0; i < MAX_SRC_FRAME_NUMS; i++) {
		if (subnode->src_frames[i] != NULL) {
			if (frame_id == 0u)
				frame_id = subnode->src_frames[i]->frameinfo.frameid.frame_id;
			subnode->sth_cfg.src_addr[i][0] = subnode->src_frames[i]->vbuf.iommu_paddr[0][0];
			subnode->sth_cfg.src_addr[i][1] = subnode->src_frames[i]->vbuf.iommu_paddr[0][1];
		} else {
			subnode->sth_cfg.src_addr[i][0] = sth->bkframe.iommu_paddr[0][0];
			subnode->sth_cfg.src_addr[i][1] = sth->bkframe.iommu_paddr[0][0];	//bkframe 单通道buf 公用一个buf
		}
		sth_dbg("src[%d] iommu_paddr[0] = 0x%x, iommu_paddr[1] = 0x%x\n", i,
				subnode->sth_cfg.src_addr[i][0], subnode->sth_cfg.src_addr[i][1]);
	}

	subnode->sth_cfg.dst_addr[0] = subnode->dst_frame->vbuf.iommu_paddr[0][0];
	subnode->sth_cfg.dst_addr[1] = subnode->dst_frame->vbuf.iommu_paddr[0][1];
	sth_dbg("dst iommu_paddr[0] = 0x%x, iommu_paddr[1] = 0x%x\n",
			subnode->sth_cfg.dst_addr[0], subnode->sth_cfg.dst_addr[1]);

	sth_generate_cfg_word(subnode);
	if (sth->debug != 0u)
		dump_cfg_bin(subnode->ctx_id, subnode->sth_cfg.base_attr.roi_nums, sth->cfg_buff.vaddr[subnode->ctx_id]);
	vio_set_stat_info(subnode->ctx_id, STH_MODULE, STAT_FS, frame_id);
	sth_dbg("[C%d], frameid = %d\n", subnode->ctx_id, frame_id);
	vio_loading_calculate(&sth->loading, STAT_FS);
	sth_config_regs(subnode);
}

#define MAX_TIMESTAMPS_GAP 10
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief The stitch worker thread callback function is called by the worker thread created by vpf
 * @param[in] *vnode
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
static void sth_frame_work(struct vio_node *vnode)
{
	s32 ret;
	u32 i;
	u64 flags = 0;
	struct vio_subdev *vdev;
	struct vio_subdev *och_vdev;
	struct vio_framemgr *framemgr, *out_framemgr;
	struct vio_frame *frame, *out_frame;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	struct sth_synced_node synced_n;

	och_vdev = vnode->och_subdev[0];
	out_framemgr = &och_vdev->framemgr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(och_vdev, struct stitch_subdev, vdev);	//输出通道的state来标记状态
	subnode = subdev->subnode;
	synced_n.frame_state = 0;

	ret = (s32)osal_fifo_out_peek(&subnode->synced_fifo, &synced_n,
		(u32)sizeof(struct sth_synced_node));
	if (ret == 0) {
		synced_n.frame_state = 0;
		sth_err("[C%d] can not get kfifo node\n", vnode->ctx_id);
	}

	// framemgr_print_queues(out_framemgr);
	sth_dbg("[C%d] frame_state = %lld\n", subnode->ctx_id, synced_n.frame_state);
	//获取输入buf
	for (i = 0; i < subnode->sth_cfg.base_attr.img_nums; i++) {
		if (osal_test_bit(i, &synced_n.frame_state) == true) {
			vdev = vnode->ich_subdev[i];		//需要先获取channal id
			framemgr = &vdev->framemgr;
			// framemgr_print_queues(framemgr);
			vio_e_barrier_irqs(framemgr, flags); /*PRQA S 2996*/
			frame = peek_frame(framemgr, FS_REQUEST);
			if (frame == NULL) {
				vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
				sth_err("[C%d][V%d] lost input frame\n", vnode->ctx_id, i);
				subnode->src_frames[i] = NULL; //出现异常会用黑图替换，避免IP异常
				continue;
			}
			trans_frame(framemgr, frame, FS_PROCESS);
			vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
			vio_fps_calculate(&vdev->fdebug, &vnode->frameid);
			(void)memcpy(&vnode->frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));
			sth_dbg("[%s] src frameid(%d)(%d), fd[0] = %d, fd[1] = %d, fps = %d\n",
				vdev->name, frame->frameinfo.frameid.frame_id,
				synced_n.frames[i]->frameinfo.frameid.frame_id,
				frame->frameinfo.ion_id[0][0],
				frame->frameinfo.ion_id[0][1],
				vdev->fdebug.fps.last_frame_count);
			subnode->src_frames[i] = frame;
		} else {
			subnode->src_frames[i] = NULL; //将会用黑图替换
			sth_warn("[C%d][V%d] will replace with black frame\n", vnode->ctx_id, i);
		}
	}

	vio_e_barrier_irqs(out_framemgr, flags);/*PRQA S 2996*/
	out_frame = peek_frame(out_framemgr, FS_REQUEST);
	if (out_frame != NULL) {
		subnode->dst_frame = out_frame;
		out_frame->frameinfo.frame_done &= (u32)(~((u32)0xff << 8u));
		out_frame->frameinfo.frame_done |= (u32)synced_n.frame_state << 8;	//将同步状态通过frame_done传递上去

		trans_frame(out_framemgr, out_frame, FS_PROCESS);
		vio_x_barrier_irqr(out_framemgr, flags); /*PRQA S 2996*/

		osal_atomic_set(&subnode->work_status, 1);	//标记为正在处理
		triger_process(subnode);
	} else {
		vio_x_barrier_irqr(out_framemgr, flags);/*PRQA S 2996*/
		framemgr_print_queues(out_framemgr);
		sth_warn("[C%d][%s] have no output buffer\n", subnode->ctx_id, vnode->name);
		sth_process_done(subnode, STH_SOFT_DROP); //无输出buf, 丢帧并快速返回
	}
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch interrupt handle interface
 * @param[in] *sth : sticth ip  attribute
 * @param[in] status
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void sth_handle_interrupt(struct hobot_stitch_dev *sth, u32 status)
{
	u32 frame_cnt = 0;

	if (status == INT_PROCESS_DONE) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		if (sth_judge_done(sth->base_reg, &frame_cnt) != 0 ||
			(sth->frame_cnt >= frame_cnt &&
			!(sth->frame_cnt == STH_HW_DEBUG_FRAME_CNT_MASK_LOW && frame_cnt == 0u))) {
			sth_warn("[C%d] this frame have handled, sth->frame_cnt= %d, frame_cnt = %d\n",
					sth->cur_ctx_id, sth->frame_cnt, frame_cnt);
			return;
		}
#endif
		sth_dbg("[C%d] done interrupt cost(%d)us\n", sth->cur_ctx_id,
				sth_hw_get_runtime(sth->base_reg) / (MAX_CAM_STH_FREQ / TIME_CONVERSION_UNIT / TIME_CONVERSION_UNIT));
		sth->frame_cnt = frame_cnt;
		if(sth->stl_ops != NULL && sth->stl_ops->fusa_status_check(sth->stl_dev) != 0u) {
			sth_warn("[C%d] drop frame as fusa req\n", sth->cur_ctx_id);
			sth_process_done(&sth->subnode[sth->cur_ctx_id], STH_HW_DROP);
		} else {
			sth_process_done(&sth->subnode[sth->cur_ctx_id], STH_NORMAL_DONE);
		}
	} else {
		if ((status & DMA_RESET_DONE) != 0u) {
			vio_reset_control(STH_MODULE, 0, "sth_rst_noidle");
			sth->frame_cnt = 0;
			sth_process_done(&sth->subnode[sth->cur_ctx_id], STH_HW_DROP);
			sth_err("[C%d] reset done, reg status = 0x%x\n", sth->cur_ctx_id, status);
		} else {
			sth_hw_dump(sth->base_reg);
			dump_cfg_bin(sth->cur_ctx_id,
						sth->subnode[sth->cur_ctx_id].sth_cfg.base_attr.roi_nums,
						sth->cfg_buff.vaddr[sth->cur_ctx_id]);

			sth_hw_rest_dma(sth->base_reg);
			sth_err("[C%d] hw process faild, reg status = 0x%x\n", sth->cur_ctx_id, status);
		}
	}
}


/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief hw drop frame
 * @param[in] *framemgr : point to out channel frame manager
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void output_frame_hw_drop(struct vio_framemgr *framemgr)
{
	u64 flags = 0;
	struct vio_frame *frame;

	vio_e_barrier_irqs(framemgr, flags);
	frame = peek_frame(framemgr, FS_PROCESS);
	//coverity[cert_exp34_c_violation:SUPPRESS]
	//coverity[NULL_RETURNS:SUPPRESS]
	if (frame->internal_buf != 0u)
		trans_frame(framemgr, frame, FS_REQUEST);
	else
		trans_frame(framemgr, frame, FS_FREE);
	vio_x_barrier_irqr(framemgr, flags);
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch frame process interface
 * @param[in] *subnode : stitch pipeline node
 * @param[in] drop_flag : frame drop flag
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sth_process_done(struct stitch_subnode* subnode, u32 drop_flag)
{
	u32  i, size = 0;
	u32 frame_id = 0;
	u64 flags = 0;
	struct hobot_stitch_dev *sth;
	struct vio_framemgr *framemgr;
	struct vio_frame *frame;
	struct vio_node *vnode;
	struct sth_synced_node synced_n;
	struct vio_subdev *och_subdev;

	sth = subnode->sth;
	vnode = subnode->subdev[subnode->ctx_id].vnode;
	och_subdev = vnode->och_subdev[0];

	if (drop_flag != STH_SOFT_DROP)	// 非无输出buffer丢帧
		vio_loading_calculate(&sth->loading, STAT_FE);

	size = osal_fifo_out(&subnode->synced_fifo, &synced_n,
			(u32)sizeof(struct sth_synced_node));
	if (size != sizeof(struct sth_synced_node)) {
		sth_warn("[C%d] can not get synced_node from kfifo, please check\n", subnode->ctx_id);
		osal_atomic_set(&subnode->work_status, 0);
		vio_set_hw_free(vnode);
		return;
	}
	for (i = 0; i < subnode->sth_cfg.base_attr.img_nums; i++) {
		if (osal_test_bit(i, &synced_n.frame_state) == true) {
			if (frame_id == 0u)
				frame_id = synced_n.frames[i]->frameinfo.frameid.frame_id;
			vio_frame_done(vnode->ich_subdev[i]);
			sth_dbg("[C%d][%s] src frameid(%d)\n", vnode->ctx_id, vnode->ich_subdev[i]->name,
						synced_n.frames[i]->frameinfo.frameid.frame_id);
		}
	}
	if (subnode->mode != (u32)STH_MODE_FLOW) {	//feedback模式需要自己将buf从FS_COMPLETE->FS_FREE
		for (i = 1; i < subnode->sth_cfg.base_attr.img_nums; i++) {
			if (osal_test_bit(i, &synced_n.frame_state) == true) {
				framemgr = &vnode->ich_subdev[i]->framemgr;
				vio_e_barrier_irqs(framemgr, flags); /*PRQA S 2996*/
				frame = peek_frame(framemgr, FS_COMPLETE);
				trans_frame(framemgr, frame, FS_USED);
				vio_x_barrier_irqr(framemgr, flags);/*PRQA S 2996*/
			}
		}
	}
	if (drop_flag == STH_NORMAL_DONE) {
		vio_frame_done(och_subdev);
		vio_set_stat_info(subnode->ctx_id, STH_MODULE, STAT_FE, frame_id);
	} else {
		if (drop_flag == STH_HW_DROP) {
			framemgr = &och_subdev->framemgr;
			output_frame_hw_drop(framemgr);
		}
		if (subnode->mode != (u32)STH_MODE_FLOW) {
			och_subdev->vctx[0]->event = VIO_FRAME_HUP;		//暂时返回poll hup
			osal_wake_up(&och_subdev->vctx[0]->done_wq);
		}
		sth_warn("[C%d] drop frame, drop_flag = %d",vnode->ctx_id, drop_flag);
	}
	osal_atomic_set(&subnode->work_status, 0);
	vio_set_hw_free(vnode);

	sth_dbg("[C%d] process done\n", vnode->ctx_id);
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch map lut buf
 * @param[in] *dev :  ponit to device insatnce
 * @param[in] *lut_buf : ponit to lut buf insatnce
 * @param[in] share_id : share_id of ion buf
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline s32 map_lut_buf(struct device *dev, struct vio_frame *lut_buf, s32 share_id)
{
	s32 ret = 0;
	struct vbuf_group_info *v_group_info;
	struct frame_info *frameinfo;

	v_group_info = &lut_buf->vbuf.vgroup_info;
	frameinfo = &lut_buf->frameinfo;

	if (frameinfo->ion_id[0][0] != share_id) {
		lut_buf->buf_shared = 0;
		lut_buf->frameinfo.ion_id[0][0] = share_id;
		lut_buf->frameinfo.bit_map = 0x1;
	}

	v_group_info->info[0].buf_attr.planecount = 1;
	v_group_info->bit_map = 1;
	if (lut_buf->buf_shared == 0u) {
		vio_frame_iommu_unmap(dev, lut_buf);
		ret = vio_frame_iommu_map(dev, lut_buf);
	}

	return ret;
}



/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch map alpha and beta buf
 * @param[in] *dev :  ponit to device insatnce
 * @param[in] *subnode : ponit to stitch_subnode insatnce
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 sth_iommu_map_lut(struct device *dev, struct stitch_subnode *subnode)
{
	s32 ret = 0;
	size_t size;
	struct stitch_cfg *sth_cfg;
	struct vio_frame *alpha_buf, *beta_buf;
	struct lut_attr *alpha_lut, *beta_lut;

	sth_cfg = &subnode->sth_cfg;
	//map alpha lut buf
	alpha_buf = &subnode->alpha_buf;
	alpha_lut = &sth_cfg->base_attr.alpha_lut;
	size = alpha_lut->size;
	if (size > 0u) {
		ret = map_lut_buf(dev, alpha_buf, alpha_lut->share_id);
		if (ret < 0) {
			sth_err("[C%d] alpha_lut map faild, share_id = %d, size = %ld\n",
					subnode->ctx_id, alpha_lut->share_id, size);
			return -1;
		}
		sth_cfg->alpha_iommu_paddr = (u32)(alpha_buf->vbuf.iommu_paddr[0u][0u] + alpha_lut->offset);
	}
	//map beta lut buf
	beta_buf = &subnode->beta_buf;
	beta_lut = &sth_cfg->base_attr.beta_lut;
	size = beta_lut->size;
	if (size > 0u) {
		ret = map_lut_buf(dev, beta_buf, beta_lut->share_id);
		if (ret < 0) {
			sth_cfg->alpha_iommu_paddr = 0;
			vio_frame_iommu_unmap(dev, &subnode->alpha_buf);
			sth_err("[C%d] beta_lut map faild, share_id = %d, size = %ld\n",
					subnode->ctx_id, beta_lut->share_id, size);
			return -2;
		}
		sth_cfg->beta_iommu_paddr = (u32)(beta_buf->vbuf.iommu_paddr[0][0] + beta_lut->offset);
	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief stitch ummap alpha and beta buf
 * @param[in] *dev :  ponit to device insatnce
 * @param[in] *subnode : ponit to stitch_subnode insatnce
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_iommu_ummap_lut(struct device *dev, struct stitch_subnode *subnode)
{
	struct vio_frame *lut_buf;

	lut_buf = &subnode->alpha_buf;
	vio_frame_iommu_unmap(dev, lut_buf);
	lut_buf->buf_shared = 0;
	subnode->sth_cfg.alpha_iommu_paddr = 0;

	lut_buf = &subnode->beta_buf;
	vio_frame_iommu_unmap(dev, lut_buf);
	lut_buf->buf_shared = 0;
	subnode->sth_cfg.beta_iommu_paddr = 0;
}

/**
 * @NO{S09E04C01I}
 * @ASIL{B}
 * @brief stitch public parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 sth_set_init_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct stitch_cfg *sth_cfg;
	struct stitch_subnode *subnode;
	struct stitch_subdev *subdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev= container_of(vctx->vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;

	if (vctx->id == VNODE_ID_SRC && vctx->vdev->id == VNODE_ID_SRC)
		vctx->vdev->leader = 1;	//必须保留一个leader, gtask才会调用start
	else {
		sth_dbg("[C%d][%s] return directly without configuration", vctx->ctx_id, vctx->name);
		return 0; //非leader通道 设置参数直接返回
	}
	sth_cfg = &subnode->sth_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_iommu_ummap_lut(vctx->vdevice->iommu_dev, subnode);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&sth_cfg->base_attr, (void __user *) arg, sizeof(struct stitch_base_attr));
	if (copy_ret != 0u) {
		sth_err("[C%d] failed to copy from user, ret = %ld\n", subnode->ctx_id, copy_ret);
		return -EFAULT;
	}

	subnode->mode = sth_cfg->base_attr.mode;
	subnode->synced_state = (unsigned long)(((unsigned long)1u << sth_cfg->base_attr.img_nums) - 1u);
	subdev->vdev.vnode->frame_work = sth_frame_work;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ret = sth_iommu_map_lut(vctx->vdevice->iommu_dev, subnode);

	sth_dbg("[C%d]: roi_nums=%d, img_nums=%d, mode=%d\n",
			subnode->ctx_id,
			sth_cfg->base_attr.roi_nums,
			sth_cfg->base_attr.img_nums,
			sth_cfg->base_attr.mode);
	return ret;
}

/**
 * @NO{S09E04C01I}
 * @ASIL{B}
 * @brief get stitch public parameter interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_get_init_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct stitch_cfg *sth_cfg;
	struct stitch_subnode *subnode;
	struct stitch_subdev *subdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev= container_of(vctx->vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	sth_cfg = &subnode->sth_cfg;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, (void *)&sth_cfg->base_attr, sizeof(struct stitch_base_attr));
	if (copy_ret != 0u) {
		sth_err("[C%d] failed to copy from user, ret = %ld\n", subnode->ctx_id, copy_ret);
		return -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E04C01I}
 * @ASIL{B}
 * @brief stitch input channel parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_set_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	u32 ch_id;
	struct stitch_subnode *subnode;
	struct stitch_subdev *subdev;
	struct stitch_cfg *sth_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev= container_of(vctx->vdev, struct stitch_subdev, vdev);
	ch_id = vctx->vdev->id;
	subnode = subdev->subnode;

	sth_cfg = &subnode->sth_cfg;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&sth_cfg->inch_attr[ch_id], (void __user *)arg,
							sizeof(struct stitch_ch_attr));

	if (copy_ret != 0u) {
		sth_err("[C%d] failed to copy from user, ret = %ld\n", subnode->ctx_id, copy_ret);
		return -EFAULT;
	}

	vctx->vdev->dynamic_plane_size[0][0] = (u64)sth_cfg->inch_attr[ch_id].strid[0] *
											sth_cfg->inch_attr[ch_id].height;
	vctx->vdev->dynamic_plane_size[0][1] = (u64)sth_cfg->inch_attr[ch_id].strid[1] *
											sth_cfg->inch_attr[ch_id].height / 2u;
	return ret;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief Calculating hrtimer timeout value
 * @param[in] *cfg : configure parm
 * @param[in] *subnode : point to struct stitch_subnode instance;
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cal_watchdog_timer_timeout(struct stitch_cfg *cfg, struct stitch_subnode *subnode)
{
	u32 i;
	u32 roi_num = cfg->base_attr.roi_nums;
	u32 total_size = 0;
	struct stitch_ch_attr *och_attr;

	och_attr = &cfg->och_attr;
	for (i = 0; i < roi_num; i++) {
		total_size += och_attr->rois[i].roi_w *  och_attr->rois[i].roi_h;
	}
	subnode->watchdog_timeout_us = (u32)(((u64)total_size * MAX_STH_PROCESS_LATENCY_US) / MAX_STH_FRAME_SIZE +
									TIME_CONVERSION_UNIT);	//要测一下最差的性能
	sth_dbg("[C%d] watchdog_timeout_us = %d\n", subnode->ctx_id, subnode->watchdog_timeout_us);

}
#endif
/**
 * @NO{S09E04C01I}
 * @ASIL{B}
 * @brief stitch output channel parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_set_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct stitch_subnode *subnode;
	struct stitch_subdev *subdev;
	struct stitch_cfg *sth_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev= container_of(vctx->vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	sth_cfg = &subnode->sth_cfg;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&sth_cfg->och_attr, (void __user *) arg, sizeof(struct stitch_ch_attr));
	if (copy_ret != 0u) {
		sth_err("[C%d] failed to copy from user, ret = %ld\n", subnode->ctx_id, copy_ret);
		return -EFAULT;
	}

	vctx->vdev->dynamic_plane_size[0][0] = (u64)sth_cfg->och_attr.strid[0] *
											sth_cfg->och_attr.height;
	vctx->vdev->dynamic_plane_size[0][1] = (u64)sth_cfg->och_attr.strid[1] *
											sth_cfg->och_attr.height / 2u;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	cal_watchdog_timer_timeout(sth_cfg, subnode);
#endif
	return ret;
}


static inline void init_vbuf_group_info(struct vbuf_group_info *v_group_info, u64 size, u32 bit_map, u32 planecount)
{
	v_group_info->bit_map = bit_map;
	v_group_info->is_alloc = 1;
	v_group_info->vbuf_type_mask = STH_DATA_BUFFER_MASK;
	v_group_info->info[0].planeSize[0] = size;
	v_group_info->info[0].buf_attr.planecount = planecount;
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief alloc configuration word memory resource
 * @param[in] *sth : sticth ip  attribute
 * @param[in] *cfg_buf : Configuration word memory resource
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 sth_cfg_buffer_alloc(struct hobot_stitch_dev *sth, struct sth_cfg_buf* cfg_buf)
{
	u32 i;
	s32 ret = 0;
	u32 tmp_offset;
	struct vio_buffer *vbuf = &cfg_buf->vbuf;
	struct vbuf_group_info *v_group_info;

	vbuf->ion_cached = 0;	//NO CACHED buf
	vbuf->ion_mmap = 1;
	v_group_info = &vbuf->vgroup_info;
	init_vbuf_group_info(v_group_info, sizeof(struct stitch_cfg_word) * MAX_STH_ROI_NUMS * MAX_STH_PROCESS_FLOW, 1, 1);

	ret = vio_ion_alloc(vbuf);
	if (ret < 0) {
		sth_err( "vio_ion_alloc fail, ret = %d\n", ret);
		return ret;
	}
	ret = vio_iommu_map(&sth->pdev->dev, vbuf);
	if (ret < 0) {
		vio_ion_free(vbuf);
		sth_err( "vio_iommu_map fail, ret = %d\n", ret);
		return ret;
	}

	for (i = 0; i < MAX_STH_PROCESS_FLOW; i++) {
		tmp_offset = (u32)sizeof(struct stitch_cfg_word) * MAX_STH_ROI_NUMS * i;
		cfg_buf->iommu_addr[i] = vbuf->iommu_paddr[0][0] + tmp_offset;
		cfg_buf->paddr[i] = vbuf->vgroup_info.info[0].paddr[0] + tmp_offset;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		cfg_buf->vaddr[i] = vbuf->vgroup_info.info[0].addr[0] + tmp_offset;
	}
	sth_info("iommu_addr = 0x%x\n", cfg_buf->iommu_addr[0]);

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief alloc backup frame memory resource
 * @param[in] *sth : sticth ip  attribute
 * @param[in] *bkframe : backup frame memory resource
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 sth_backup_frame_alloc(struct hobot_stitch_dev *sth, struct vio_buffer *bkframe)
{
	s32 ret = 0;
	struct vbuf_group_info *v_group_info;

	bkframe->ion_cached = 1;
	bkframe->ion_mmap = 1;
	v_group_info = &bkframe->vgroup_info;
	init_vbuf_group_info(v_group_info, MAX_STH_FRAME_SIZE, 1, 1);

	ret = vio_ion_alloc(bkframe);
	if (ret < 0) {
		sth_err( "vio_ion_alloc fail, ret = %d \n", ret);
		return ret;
	}
	ret = vio_iommu_map(&sth->pdev->dev, bkframe);
	if (ret < 0) {
		vio_ion_free(bkframe);
		sth_err( "vio_iommu_map fail, ret = %d \n", ret);
		return ret;
	}
	memset(v_group_info->info[0].addr[0], 0, v_group_info->info[0].planeSize[0]);
	sth_info("iommu_addr = 0x%x\n", bkframe->iommu_paddr[0][0]);

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief free backup frame memory resource
 * @param[in] *sth : sticth ip  attribute
 * @param[in] *bkframe : backup frame memory resource
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_backup_frame_free(struct hobot_stitch_dev *sth, struct vio_buffer *bkframe)
{
	vio_iommu_unmap(&sth->pdev->dev, bkframe);
	vio_ion_free(bkframe);
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief free configuration word memory resource
 * @param[in] *sth : sticth ip  attribute
 * @param[in] *cfg_buf : Configuration word memory resource
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_cfg_buffer_free(struct hobot_stitch_dev *sth, struct sth_cfg_buf* cfg_buf)
{
	u32 i;

	vio_iommu_unmap(&sth->pdev->dev, &cfg_buf->vbuf);
	vio_ion_free(&cfg_buf->vbuf);
	for (i = 0; i < MAX_STH_PROCESS_FLOW; i++) {
		sth->cfg_buff.iommu_addr[0] = 0;
		sth->cfg_buff.paddr[0] = 0;
		sth->cfg_buff.vaddr[0] = NULL;
	}
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief drop frame for input channel
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_vdev_drop_frame(struct vio_subdev *vdev, struct vio_frame *frame)
{
#if 0
	struct vio_framemgr	*framemgr;
	u64 flags = 0;

	framemgr = &vdev->framemgr;
	vio_e_barrier_irqs(framemgr, flags);
	trans_frame(framemgr, frame, FS_COMPLETE);
	vio_x_barrier_irqr(framemgr, flags);
	if (vdev->prev != NULL) {
		vio_return_buf_to_prev(vdev);
	}
#endif
	u64 flags = 0;
	struct vio_framemgr	*framemgr;

	framemgr = &vdev->framemgr;

	vio_e_barrier_irqs(framemgr, flags);
	trans_frame(framemgr, frame, FS_PROCESS);
	vio_x_barrier_irqr(framemgr, flags);
	vio_frame_done(vdev);
	vio_drop_calculate(&vdev->fdebug, SW_DROP, &frame->frameinfo.frameid);
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief push blengding task to fifo
 * @param[in] *subnode: point to struct stitch_subnode instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 sth_push_work(struct stitch_subnode *subnode) {
	u8 i;
	u32 size = 0;
	u32 avail = 0;
	struct sth_synced_node synced_n;

	memset(&synced_n, 0, sizeof(struct sth_synced_node));
	synced_n.frame_state = subnode->frame_state;
	for (i = 0; i < subnode->sth_cfg.base_attr.img_nums; i++)
		synced_n.frames[i] = subnode->synced_src_frames[i];

	avail = osal_fifo_size(&subnode->synced_fifo) - osal_fifo_len(&subnode->synced_fifo);
	if (avail < sizeof(struct sth_synced_node)) {
		sth_err("[C%d] tesk_fifo: avail mem not enough, kfifo_avail = %d\n", subnode->ctx_id, avail);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	size = osal_fifo_in(&subnode->synced_fifo, &synced_n, (u32)sizeof(struct sth_synced_node));
	if (size != sizeof(struct sth_synced_node)) {
		sth_err("[C%d] tesk_fifo: failed to write data to FIFO, kfifo_avail = %d, size = %d\n",
				subnode->ctx_id, avail, size);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	sth_dbg("[C%d] frame_state = %lld, kfifo_size = %d, osal_fifo_len = %d, kfifo_avail = %d\n",
		subnode->ctx_id,
		subnode->frame_state,
		osal_fifo_size(&subnode->synced_fifo),
		osal_fifo_len(&subnode->synced_fifo),
		avail);
	return 0;

err:
	//drop frames
	for (i = 0; i < subnode->sth_cfg.base_attr.img_nums; i++) {
		if (osal_test_bit(i, &synced_n.frame_state) == true) {
			sth_vdev_drop_frame(&subnode->subdev[i].vdev, synced_n.frames[i]);
		}
	}
	return -ENOMEM;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief sync all channel frames for flow mode
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @param[in] *subnode: point to struct stitch_subnode instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static s32 sync_frame_for_flow(struct vio_subdev *vdev, struct vio_frame *frame, struct stitch_subnode *subnode)
{
	s32 ret = 0;
	s64 timestamp_gap = 0;
	struct vio_node * vnode = vdev->vnode;

	if (subnode->frame_state == 0u) {	//初始化同步机制
		subnode->cur_timestamp = frame->frameinfo.frameid.timestamps;
		osal_set_bit(vdev->id, &subnode->frame_state);
		subnode->synced_src_frames[vdev->id] = frame;
	} else {
		timestamp_gap = (s64)subnode->cur_timestamp - (s64)frame->frameinfo.frameid.timestamps;	//存在 u64->s64 溢出异常的理论可能性

		if (timestamp_gap > TS_MAX_GAP) {	//N-x帧到来, 丢帧
			sth_warn("[C%d] timestamp not increase, drop frame(%d), timestamp_gap(%lld)",
					subnode->ctx_id, frame->frameinfo.frameid.frame_id, timestamp_gap);
			sth_vdev_drop_frame(vdev, frame);

		} else if (timestamp_gap < -TS_MAX_GAP) {	//N+x帧到来, 强制process
			sth_warn("[C%d] The next frame(%d) has arrived, force trigger processing, timestamp_gap(%lld)",
					subnode->ctx_id, frame->frameinfo.frameid.frame_id, timestamp_gap);
			ret = sth_push_work(subnode);
			subnode->frame_state = 0;
			if (ret == 0)
				vio_group_start_trigger(vnode, frame);
			osal_set_bit(vdev->id, &subnode->frame_state);
			subnode->cur_timestamp = frame->frameinfo.frameid.timestamps;
			subnode->synced_src_frames[vdev->id] = frame;	//记录下被同步的帧, 在frame work中检查, 是否匹配, 如果不匹配则rest IP?

		} else {
			if (osal_test_bit(vdev->id, &subnode->frame_state) == false) {	//判定该路是否已经存在帧
				osal_set_bit(vdev->id, &subnode->frame_state);
				subnode->synced_src_frames[vdev->id] = frame;

			} else {	//重复帧 or 相近帧 相邻两帧, 时间差 < 门限值, 丢帧
				sth_warn("[C%d] timestamp repeat, drop frame(%d)", subnode->ctx_id, frame->frameinfo.frameid.frame_id);
				sth_vdev_drop_frame(vdev, frame);
			}
		}
	}

	if (subnode->frame_state == subnode->synced_state) {	//正常已经同步
		ret = sth_push_work(subnode);
		subnode->frame_state = 0;
		if (ret == 0)
			vio_group_start_trigger(vnode, frame);
	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief sync all channel frames for feedback mode
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @param[in] *subnode: point to struct stitch_subnode instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 sync_frame_for_feedback(struct vio_subdev *vdev, struct vio_frame *frame, struct stitch_subnode *subnode)
{
	s32 ret = 0;
	struct vio_node * vnode = vdev->vnode;

	osal_set_bit(vdev->id, &subnode->frame_state);
	subnode->synced_src_frames[vdev->id] = frame;
	if (vdev->id == 0u) {
		ret = sth_push_work(subnode);
		subnode->frame_state = 0;
		if (ret == 0)
			vio_group_start_trigger(vnode, frame);
	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief judge whether all channel data are ready
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void sth_judge_triger_worker(struct vio_subdev *vdev, struct vio_frame *frame)
{
	s32 ret = 0;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	sth_dbg("[C%d][%s] frame_state = %lld, base_timestamp = %lld, timestamps = %lld, frame_id = %d\n",
			subnode->ctx_id, vdev->name, subnode->frame_state, subnode->cur_timestamp,
			frame->frameinfo.frameid.timestamps, frame->frameinfo.frameid.frame_id);

	if (subnode->mode == (u32)STH_MODE_FLOW) {
		ret = sync_frame_for_flow(vdev, frame, subnode);
	} else {
		ret = sync_frame_for_feedback(vdev, frame, subnode);
	}

	if (ret < 0)
		sth_err("sync frame faild, frame_id = %d\n", frame->frameinfo.frameid.frame_id);
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief check in channel parm for vnode binding
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *chn_attr: point to struct vio_chn_attr instance;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 sth_check_ichn_bind_param(struct vio_subdev *vdev, struct vio_chn_attr *attr)
{
	s32 ret = 0;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	struct stitch_ch_attr *ichn_attr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	ichn_attr = &subnode->sth_cfg.inch_attr[vdev->id];

	if (attr->format != (s32)MEM_PIX_FMT_NV12) {
		sth_err("[C%d][%s] wrong frame format(%d), expect MEM_PIX_FMT_NV12(%d)",
			subnode->ctx_id, vdev->name, attr->format, (s32)MEM_PIX_FMT_NV12);
		return -EINVAL;
	}

	if (ichn_attr->width != attr->width ||
		ichn_attr->height != attr->height) {
		sth_err("[C%d][%s] wrong resolution(%d * %d), expect(%d * %d)",
			subnode->ctx_id, vdev->name,
			ichn_attr->width, ichn_attr->height, attr->width, attr->height);
		return -EINVAL;
	}

	if (ichn_attr->strid[0] != attr->wstride) {
		sth_err("[C%d][%s] wrong stride %d, expect %d", subnode->ctx_id, vdev->name,
			ichn_attr->strid[0], attr->wstride);
		return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief set out channel parm for binding
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[out] None
 * @retval Nones
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_set_ochn_bind_param(struct vio_subdev *vdev)
{
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	struct stitch_cfg *sth_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	sth_cfg = &subnode->sth_cfg;

	vdev->chn_attr.width = sth_cfg->och_attr.width;
	vdev->chn_attr.height = sth_cfg->och_attr.height;
	vdev->chn_attr.wstride = sth_cfg->och_attr.width;
	vdev->chn_attr.format = (s32)MEM_PIX_FMT_NV12;
	vdev->chn_attr.vstride =  sth_cfg->och_attr.height;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief vnode binding check
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *chn_attr: point to struct vio_chn_attr instance;
 * @param[in] bind_type: bind type;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 sth_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	s32 ret = 0;

	if (vdev->id < MAX_SRC_FRAME_NUMS) {
		if (bind_type == CHN_BIND_M2M)
			ret = sth_check_ichn_bind_param(vdev, &remote_vdev->chn_attr);
		else {
			ret = -EINVAL;
			sth_err("[%s] stitch only support CHN_BIND_M2M, bind_type = %d\n", vdev->name, bind_type);
		}
	} else {
		sth_set_ochn_bind_param(vdev);
	}

	return ret;
}
