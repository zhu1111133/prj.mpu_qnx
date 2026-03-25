//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
/**
 * @file: sth.c
 * @
 * @NO{S09E04C02}
 * @ASIL{B}
 */
#include <stdint.h>
#include "hb_videostitch_interface.h"
#include "vpm_pipeline.h"
#include "sth_vnode.h"
#include "hbn_sth_cfg.h"
#include "hbn_vpf_interface.h"
#include "vpf_osal.h"

#define __max(a,b) (((a) > (b)) ? (a) : (b))
#define __min(a,b) (((a) < (b)) ? (a) : (b))



#define MAX_STH_OUTPUT_BUF 32u
#define VIO_PIPE_LINE_ID_RESERVED 0x5a5a00
struct sth_contex {
	uint32_t status;
	uint32_t pid;
	uint32_t uv_en;
	pthread_mutex_t mutex;
	struct stitch_base_attr base_attr; //init_attr
	struct stitch_ch_attr inch_attr[MAX_STH_ICH]; //in channel attr
	struct stitch_ch_attr och_attr; //out channel attr
	hbn_vflow_handle_t vflow_fd;
	hbn_vnode_handle_t vnode_fd;
};

osal_static struct sth_contex g_sth_ctx = { 0 };

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief convert stitch frame_t to hbn_vnode_image_t
 * @param[in] *frame: point to frame_t instance
 * @param[in] *img: point to hbn_vnode_image_t instance
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t frame_to_vnode_image(const frame_t *frame, hbn_vnode_image_t *img)
{
	int32_t ret = 0;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0};
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
	vio_dbg("frame->virt_y_addr %ld\n", (uint64_t)frame->virt_y_addr);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)frame->virt_y_addr, &type, NULL, &img->buffer);
	if (ret != 0) {
		vio_err("covert frame to graph buf faild, virt_y_add = %p", frame->virt_y_addr);
		return -1;
	}
	if (type == HB_MEM_BUFFER_TYPE_COMMON && g_sth_ctx.uv_en == 1u) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)frame->virt_uv_addr, &type, &com_buf, NULL);
		if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
			vio_err("covert frame to com buf faild, virt_y_add = %p", frame->virt_uv_addr);
			return -1;
		}
		if (img->buffer.share_id[0] != com_buf.share_id) {
			img->buffer.share_id[1] = com_buf.share_id;
			img->buffer.size[1] = com_buf.size;
			img->buffer.fd[1] = com_buf.fd;
			img->buffer.virt_addr[1] = com_buf.virt_addr;
			img->buffer.is_contig = 0;
			vio_dbg("using combuf, but is not contig\n");
		}
	}
	img->info.bufferindex = (int32_t)frame->buf_index;
	img->info.frame_id = frame->pic_id;
	img->buffer.height = (int32_t)frame->height;
	img->buffer.width = (int32_t)frame->width;
	vio_dbg("share_id0 = %d, share_id1 = %d, vaddr0 = %p, vaddr1 = %p, is_contig = %d\n",
			img->buffer.share_id[0], img->buffer.share_id[1],
			img->buffer.virt_addr[0], img->buffer.virt_addr[1], img->buffer.is_contig);
	return 0;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief convert stitch hbn_vnode_image_t to frame_t
 * @param[in] *img: point to hbn_vnode_image_t instance
 * @param[in] *frame: point to frame_t instance
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void vnode_image_to_frame(hbn_vnode_image_t *img, frame_t *frame)
{
	/*@note covert vonde info to frame*/
	frame->pic_id = img->info.frame_id;
	frame->buf_index = (uint32_t)img->info.bufferindex;
	frame->height = (uint32_t)img->buffer.height;
	frame->width = (uint32_t)img->buffer.width;
	frame->y_stride = (uint32_t)img->buffer.stride;
	frame->uv_stride = (uint32_t)img->buffer.stride;
	frame->phy_y_addr = img->buffer.phys_addr[0];
	frame->phy_uv_addr = img->buffer.phys_addr[1];
	frame->virt_y_addr = (char *)img->buffer.virt_addr[0];
	frame->virt_uv_addr = (char *)img->buffer.virt_addr[1];
	frame->y_size = (uint32_t)img->buffer.size[0];
	frame->uv_size = (uint32_t)img->buffer.size[1];

	vio_dbg("fd0 = %d, fd1 = %d, vaddr0 = %p, vaddr1 = %p\n", img->buffer.share_id[0], img->buffer.share_id[1],
		img->buffer.virt_addr[0], img->buffer.virt_addr[1]);
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief get lut buf info
 * @param[in] *lut: point to lut_attr instance
 * @param[in] *lut_table: point to lut_table_addr_t instance
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t get_lut_info(struct lut_attr* lut, const lut_table_addr_t *lut_table)
{
	/*@note Initialize the local parameter*/
	int32_t ret = 0;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf;

	lut->size = 0;
	lut->share_id = 0;
	if (lut_table->lut_parameter != NULL) { /*@note check lut buf vaddr */
		/*@beginnote Get graphic_buf info */
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)lut_table->lut_parameter, &type, &com_buf, NULL);
		if (ret != 0) {
			vio_err("covert frame to graph buf faild, virt_y_add = %p", lut_table->lut_parameter);
			return -1;
		}
		lut->size = lut_table->size;
		lut->share_id = com_buf.share_id;
		lut->offset = com_buf.offset;
		vio_dbg("size = %lu, offset = %lu\n share_id = %d\n", lut->size, lut->offset, lut->share_id);
		/*@endnote */
	}
	return ret;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief tans roi configure to stitch setting attribute
 * @param[in] roi_num: number of rois
 * @param[in] *roi_cfg: point to roi_cfg_t instance
 * @param[in] *sth_setting: point to sth_settings_t instance
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t roi_cfg2sth_attr(uint32_t roi_num, const roi_cfg_t *roi_cfg)
{
	/*@note Initialize the local parameter*/
	uint32_t i;
	uint32_t img_nums = 0;
	//gen base_attr
	const ctrl_t *ctrl;
	const src_gain_t *src_gain;
	const src_rect_t *src_rect;
	const dst_rect_t *dst_rect;
	struct roi_info *roi;
	struct blending_attr *blending = g_sth_ctx.base_attr.blending;
	uint8_t channel_status = 0;

	/*@note set base attr*/
	g_sth_ctx.base_attr.roi_nums = roi_num;
	g_sth_ctx.uv_en =0;

	if (roi_num > ROI_MAX)
		return -1;
	for (i = 0; i < roi_num; i++) { /*@note traverse all roi*/
		/*@beginnote set blending attr*/
		ctrl = &roi_cfg[i].ctrl;
		src_gain = &roi_cfg[i].src_gain;
		src_rect = &roi_cfg[i].src_rect;
		blending[i].roi_index = i;

		blending[i].src0_index = src_rect->src0_idx;
		blending[i].src1_index = src_rect->src1_idx;
		img_nums = __max(img_nums, __max(src_rect->src0_idx, src_rect->src1_idx));
		if (src_rect->src0_idx >= FRAME_MAX || src_rect->src1_idx >= FRAME_MAX) {
			vio_err("index out of FRAME_MAX, FRAME_MAX = %d, src0_idx = %d, src1_idx = %d", FRAME_MAX,
				src_rect->src0_idx, src_rect->src1_idx);
			return -1;
		}
		blending[i].blending_mode = ctrl->mode;
		blending[i].direct = ctrl->direct;
		blending[i].uv_en = ctrl->uven;
		if (ctrl->uven != 0u)
			g_sth_ctx.uv_en = 1;

		blending[i].margin = ctrl->margin;
		blending[i].margin_inv = ctrl->margin_inv;
		blending[i].gain_src0_yuv[0] = src_gain->src0_gain_y;
		blending[i].gain_src1_yuv[0] = src_gain->src1_gain_y;

		blending[i].gain_src0_yuv[1] = src_gain->src0_gain_u;
		blending[i].gain_src1_yuv[1] = src_gain->src1_gain_u;

		blending[i].gain_src0_yuv[2] = src_gain->src0_gain_v;
		blending[i].gain_src1_yuv[2] = src_gain->src1_gain_v;
		/*@endnote */
	}
	/*@beginnote set inch attr*/
	for (i = 0; i < roi_num; i++) {
		src_rect = &roi_cfg[i].src_rect;
		roi = &g_sth_ctx.inch_attr[src_rect->src0_idx].rois[i];
		roi->roi_index = i;
		roi->roi_x = src_rect->src0_x;
		roi->roi_y = src_rect->src0_y;

		if ((channel_status & (1u << src_rect->src0_idx)) != 0u) {
			if (g_sth_ctx.inch_attr[src_rect->src0_idx].width != src_rect->src0_w ||
			    g_sth_ctx.inch_attr[src_rect->src0_idx].height != src_rect->src0_h) {
				vio_err("roi[%d] input img[%d] size mismatch\n", i, src_rect->src0_idx);
				return -1;
			}
		} else {
			g_sth_ctx.inch_attr[src_rect->src0_idx].width = src_rect->src0_w;
			g_sth_ctx.inch_attr[src_rect->src0_idx].height = src_rect->src0_h;
			g_sth_ctx.inch_attr[src_rect->src0_idx].strid[0] = src_rect->src0_w;
			g_sth_ctx.inch_attr[src_rect->src0_idx].strid[1] = src_rect->src0_w;
			channel_status |= (1u << src_rect->src0_idx);
			vio_dbg("channel index = %d, channel_status = %d\n", src_rect->src0_idx, channel_status);
		}
		roi = &g_sth_ctx.inch_attr[src_rect->src1_idx].rois[i];
		roi->roi_index = i;
		roi->roi_x = src_rect->src1_x;
		roi->roi_y = src_rect->src1_y;
		if ((channel_status & (1u << src_rect->src1_idx)) != 0u) {
			if (g_sth_ctx.inch_attr[src_rect->src1_idx].width != src_rect->src1_w ||
			    g_sth_ctx.inch_attr[src_rect->src1_idx].height != src_rect->src1_h) {
				vio_err("roi[%d] input img[%d] size mismatch\n", i, src_rect->src1_idx);
				return -1;
			}
		} else {
			g_sth_ctx.inch_attr[src_rect->src1_idx].width = src_rect->src1_w;
			g_sth_ctx.inch_attr[src_rect->src1_idx].height = src_rect->src1_h;
			g_sth_ctx.inch_attr[src_rect->src1_idx].strid[0] = src_rect->src1_w;
			g_sth_ctx.inch_attr[src_rect->src1_idx].strid[1] = src_rect->src1_w;
			channel_status |= (1u << src_rect->src1_idx);
			vio_dbg("channel index = %d, channel_status = %d\n", src_rect->src1_idx, channel_status);
		}
	}
	/*@endnote */
	/*@beginnote set och attr*/
	for (i = 0; i < roi_num; i++) {
		dst_rect = &roi_cfg[i].dst_rect;
		roi = &g_sth_ctx.och_attr.rois[i];
		roi->roi_index = i;
		roi->roi_x = dst_rect->dst_xpos;
		roi->roi_y = dst_rect->dst_ypos;
		roi->roi_w = dst_rect->roi_w;
		roi->roi_h = dst_rect->roi_h;

		if ((channel_status & (1u << 4u)) != 0u) {
			if (g_sth_ctx.och_attr.width != dst_rect->dst_w ||
			    g_sth_ctx.och_attr.height != dst_rect->dst_h) {
				vio_err("roi[%d] dst img size mismatch\n", i);
				return -1;
			}
		} else {
			g_sth_ctx.och_attr.width = dst_rect->dst_w;
			g_sth_ctx.och_attr.height = dst_rect->dst_h;
			g_sth_ctx.och_attr.strid[0] = dst_rect->dst_w;
			g_sth_ctx.och_attr.strid[1] = dst_rect->dst_w;
			channel_status |= (1u << 4u);
			vio_dbg("channel index = 4, channel_status = %d\n", channel_status);
		}
	}
	g_sth_ctx.base_attr.img_nums = img_nums + 1u;
	vio_dbg("output uv_en = %d, img_nums = %d\n", g_sth_ctx.uv_en, g_sth_ctx.base_attr.img_nums);
	/*@endnote */
	return 0;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief Init videostitch module; 初始化stitch模块
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_init(void)
{
	int32_t ret;
	vflow_entity_t *vflow = NULL;
	if (g_sth_ctx.status != (uint32_t)STH_FREE && g_sth_ctx.status != (uint32_t)STH_DEINITED) {
		if (g_sth_ctx.pid == (uint32_t)getpid()) {
			vio_dbg("already init, status = %d\n", g_sth_ctx.status);
			return 0;
		}
	}
	memset(&g_sth_ctx, 0x0, sizeof(struct sth_contex));
	/*@beginnote init stitch device node*/
	g_sth_ctx.vflow_fd = VIO_PIPE_LINE_ID_RESERVED;
	ret = hbn_vflow_create(&g_sth_ctx.vflow_fd); //Allocate from the reserved flow id
	vflow = magic_fd_trans_vflow((uint32_t)g_sth_ctx.vflow_fd);
	if (ret != 0 || vflow == NULL) {
		vio_err("create vflow faild, ret = %d", ret);
		return -HB_VPS_VIDEOSTITCH_OVERFLOW_MAX_CTX;
	}

	ret = hbn_vnode_open(HB_STITCH, 0, -1, &g_sth_ctx.vnode_fd);
	if (ret != 0) {
		hbn_vflow_destroy(g_sth_ctx.vflow_fd);
		vio_err("open stitch vnode faild, ret = %d", ret);
		if (ret == -HBN_STATUS_STH_INVALID_VERSION)
			return -HB_VPS_VIDEOSTITCH_VERSION_MISMATCH;
		return -HB_VPS_VIDEOSTITCH_NODE_OPEN_FAILD;
	}
	ret = hbn_vflow_add_vnode(vflow->magic_id, g_sth_ctx.vnode_fd);
	if (ret != 0) {
		hbn_vnode_close(g_sth_ctx.vnode_fd);
		hbn_vflow_destroy(g_sth_ctx.vflow_fd);
		vio_err("vflow add stitch vnode faild, ret = %d", ret);
		return -HB_VPS_VIDEOSTITCH_NODE_OPEN_FAILD;
	}
	/*@endnote*/
	/*@note init globle resource*/
	(void)pthread_mutex_init(&g_sth_ctx.mutex, NULL);

	g_sth_ctx.status = (uint32_t)STH_INITED;
	g_sth_ctx.pid = (uint32_t)getpid();
	vio_log("success flow_id = %d, pid = %d\n", vflow->flow_id, g_sth_ctx.pid);

	return ret;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief Deinit videostitch module; 去初始化stitch模块
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_deinit(void)
{
	int32_t ret = 0;

	if (g_sth_ctx.status != (uint32_t)STH_INITED && g_sth_ctx.status != (uint32_t)STH_PROCESSING
		&& g_sth_ctx.status != (uint32_t)STH_CONFED) {	/*@note check status*/
		vio_err("please init frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}
	(void)pthread_mutex_lock(&g_sth_ctx.mutex);

	if (g_sth_ctx.status == (uint32_t)STH_INITED || g_sth_ctx.status == (uint32_t)STH_PROCESSING ||
	    g_sth_ctx.status == (uint32_t)STH_CONFED) { /*@note double check status*/
		/*@note deinit stitch device node*/
		if (g_sth_ctx.status !=(uint32_t) STH_INITED) {
			ret = hbn_vflow_stop(g_sth_ctx.vflow_fd);
			if (ret < 0) {
				vio_err("stop faild, pid = %d\n", g_sth_ctx.pid);
				(void)pthread_mutex_unlock(&g_sth_ctx.mutex);
				return -HB_VPS_VIDEOSTITCH_STOP_FAILD;
			}
		}
		hbn_vflow_destroy(g_sth_ctx.vflow_fd);
	}
	/*@note deinit globle resource*/
	g_sth_ctx.status = (uint32_t)STH_DEINITED;
	(void)pthread_mutex_unlock(&g_sth_ctx.mutex);
	(void)pthread_mutex_destroy(&g_sth_ctx.mutex);
	vio_log("deinit done, pid = %d\n", g_sth_ctx.pid);
	return ret;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief Calculate outbuf size; 计算输出图像的size大小
 * @param[in] width: width of dst; 输出图像的宽
 * @param[in] height: height of dst; 输出图像的高
 * @param[out] *buf_offset: pointer of buffer_offset_t struct; 存储输出frame size大小的结构体
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_calc_outbuf_size(uint32_t width, uint32_t height, buffer_offset_t *buf_offset)
{
	uint32_t size;
	uint32_t base_addr;

	base_addr = 0;

	if (g_sth_ctx.status == (uint32_t)STH_FREE ||
		g_sth_ctx.status == (uint32_t)STH_DEINITED ||
		g_sth_ctx.status == (uint32_t)STH_STATUS_INVAIL) {	/*@note check status */
		vio_err("please init frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}
	/*@beginnote check input parameter */
	if ((width == 0u) || (height == 0u) || (width > DST_W_MAX) || (height > DST_H_MAX)) {
		vio_err("width or height invalid, width = %d, height = %d\n", width, height);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}

	if (buf_offset == NULL) {
		vio_err("buf_offset is null\n");
		return -HB_VPS_VIDEOSTITCH_NULL_POINTER;
	}
	/*@endnote*/
	/*@note cal buf size*/
	buf_offset->width = width;
	buf_offset->height = height;

	size = width * height;

	buf_offset->stride_size = width;
	buf_offset->planeCount = 2;

	buf_offset->offset[0] = base_addr;
	base_addr = buf_offset->offset[0] + size;
	buf_offset->offset[1] = base_addr;
	base_addr += size >> 1;

	buf_offset->size[0] = size;
	buf_offset->size[1] = size >> 1;

	vio_log("sth output  w x h = (%d x %d), y size (%u) total size (%u)\n", width, height, buf_offset->offset[1],
		base_addr);
	return 0;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief Calculate configure package size; 计算配置字所需内存大小
 * @param[in] roi_num: number of roi; roi的数量
 * @param[out] *size: size of configure package
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_cgp_size(uint32_t roi_num, uint32_t *size)
{
	if (g_sth_ctx.status == (uint32_t)STH_FREE ||
		g_sth_ctx.status == (uint32_t)STH_DEINITED ||
		g_sth_ctx.status == (uint32_t)STH_STATUS_INVAIL) {	/*@note check status */
		vio_err("please init frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}
	/*@beginnote check input parameter */
	if (roi_num == 0u || roi_num > ROI_MAX) {
		vio_err("roi num invalid, roi_num=%d\n", roi_num);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}

	if (size == NULL) {
		vio_err("size is null\n");
		return -HB_VPS_VIDEOSTITCH_NULL_POINTER;
	}
	/*@endnote*/
	/*@note cal cgp size*/
	*size = (uint32_t)(16u * 4u * roi_num);

	return 0;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief setting vnode attribute of stitch
 * @param[in] roi_num: number of rois
 * @param[in] *roi_cfg: point to roi_cfg_t instance
 * @param[in] *lut_table: point to lut_table_t instance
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_sth_set_cfg(uint32_t roi_num, const roi_cfg_t *roi_cfg)
{
	int32_t ret = 0;
	uint32_t i;

	uint32_t img_nums = FRAME_MAX;
	/*@beginnote covet roi_cfg to sth attr */
	ret = roi_cfg2sth_attr(roi_num, roi_cfg);
	if (ret != 0) {
		vio_err("roi_cfg2sth_attr faild, ret = %d\n", ret);
		return ret;
	}
	/*@endnote*/
	/*@beginnote ckeck sth attr*/
	img_nums = g_sth_ctx.base_attr.img_nums;
	ret = sth_cfg_check(&g_sth_ctx.base_attr, g_sth_ctx.inch_attr, &g_sth_ctx.och_attr);
	if (ret != 0) {
		vio_err("sth_cfg_check faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}
	/*@endnote*/
	/*@beginnote setting sth vnode attr*/
	ret = hbn_vnode_set_attr(g_sth_ctx.vnode_fd, &g_sth_ctx.base_attr);
	if (ret != 0) {
		vio_err("set base attr faild, ret = %d\n", ret);
		return ret;
	}
	for (i = 0; i < img_nums; i++) {
		ret = hbn_vnode_set_ichn_attr(g_sth_ctx.vnode_fd, i, &g_sth_ctx.inch_attr[i]);
		if (ret != 0) {
			vio_err("set in channel attr faild, ret = %d\n", ret);
			return ret;
		}
	}
	for (i = img_nums; i < MAX_STH_ICH; i++) { //主动触发修改channel 状态机，支持动态channel数量变化
		ret = hbn_vnode_set_ichn_attr(g_sth_ctx.vnode_fd, i, &g_sth_ctx.inch_attr[0]);
		if (ret != 0) {
			vio_err("set in channel attr faild, ret = %d\n", ret);
			return ret;
		}
	}
	ret = hbn_vnode_set_ochn_attr(g_sth_ctx.vnode_fd, 0, &g_sth_ctx.och_attr);
	if (ret != 0) {
		vio_err("set out channel attr faild, ret = %d\n", ret);
		return ret;
	}
	/*@endnote*/
	return ret;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief update configure parm
 * @param[in] roi_num: number of rois
 * @param[in] *roi_cfg: point to roi_cfg_t instance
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_sth_update_cfg(uint32_t roi_num, const roi_cfg_t *roi_cfg)
{
	uint32_t i;
	int32_t ret = 0;
	uint32_t img_nums = FRAME_MAX;
	/*@beginnote covet roi_cfg to sth attr */
	ret = roi_cfg2sth_attr(roi_num, roi_cfg);
	if (ret != 0) {
		vio_err("roi_cfg2sth_attr faild, ret = %d\n", ret);
		return ret;
	}
	/*@endnote*/
	/*@beginnote ckeck sth attr*/
	ret = sth_cfg_check(&g_sth_ctx.base_attr, g_sth_ctx.inch_attr, &g_sth_ctx.och_attr);
	if (ret != 0) {
		vio_err("sth_cfg_check faild, ret = %d\n", ret);
		return ret;
	}
	/*@endnote*/
	/*@beginnote setting sth vnode attr by ex interface*/
	img_nums = g_sth_ctx.base_attr.img_nums;
	ret = hbn_vnode_set_attr_ex(g_sth_ctx.vnode_fd, &g_sth_ctx.base_attr);
	if (ret != 0) {
		vio_err("set base attr ex faild, ret = %d\n", ret);
		return ret;
	}

	for (i = 0; i < img_nums; i++) {
		ret = hbn_vnode_set_ichn_attr_ex(g_sth_ctx.vnode_fd, i, &g_sth_ctx.inch_attr[i]);
		if (ret != 0) {
			vio_err("set ichn attr ex faild, img_nums = %d, index = %d\n", img_nums, i);
			return ret;
		}
	}
	ret = hbn_vnode_set_ochn_attr_ex(g_sth_ctx.vnode_fd, 0, &g_sth_ctx.och_attr);
	/*@endnote*/
	return ret;
}
/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief using external buf to trigger stitch processing
 * @param[in] *src_img: point to input frameinfo_t instance
 * @param[out] *out_img: point to out frameinfo_t instance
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_sth_run_with_external_buf(uint32_t frame_num, hbn_vnode_image_t *src_img, hbn_vnode_image_t *out_img)
{
	int32_t ret = 0;
	uint32_t i;
	hbn_vnode_image_t t_img;

	ret = hbn_vnode_set_output_frame(g_sth_ctx.vnode_fd, 0, out_img);
	if (ret != 0) {
		vio_err("send dst frame faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_SEND_OUT_FRAME_FAILD;
	}

	if (g_sth_ctx.base_attr.img_nums != frame_num) {
		vio_warn("input frame_num(%d) mismatch needed frame_num(%d)\n",
				frame_num, g_sth_ctx.base_attr.img_nums);
		frame_num = __min(frame_num, g_sth_ctx.base_attr.img_nums);
	}

	for (i = 1; i < frame_num; i++) {
		ret = hbn_vnode_sendframe_async(g_sth_ctx.vnode_fd, i, &src_img[i]);
		if (ret != 0) {
			vio_err("send src frame async faild, ret = %d\n", ret);
			return -HB_VPS_VIDEOSTITCH_SEND_SRC_FRAME_FAILD;
		}
		vio_dbg("frame[%d]: %llx\n", i, src_img[i].buffer.phys_addr[0]);
	}
	ret = hbn_vnode_sendframe(g_sth_ctx.vnode_fd, 0, &src_img[0]);
	if (ret != 0) {
		vio_err("send src frame faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_SEND_SRC_FRAME_FAILD;
	}
	ret = hbn_vnode_get_output_frame(g_sth_ctx.vnode_fd, 0, &t_img);
	if (ret != 0) {
		vio_err("get result frame faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_GET_RESULT_FAILD;
	}

	return ret;
}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief using internal buf to trigger stitch processing
 * @param[in] *src_img: point to input frameinfo_t instance
 * @param[in] *out_img: point to out frameinfo_t instance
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t hb_sth_run_with_interal_buf(uint32_t frame_num, hbn_vnode_image_t *src_img, hbn_vnode_image_t *out_img)
{
	int32_t ret = 0;
	uint32_t i;

	if (g_sth_ctx.base_attr.img_nums != frame_num) {
		vio_warn("input frame_num(%d) mismatch needed frame_num(%d)\n",
				frame_num, g_sth_ctx.base_attr.img_nums);
		frame_num = __min(frame_num, g_sth_ctx.base_attr.img_nums);
	}

	for (i = 1; i < frame_num; i++) {
		ret = hbn_vnode_sendframe_async(g_sth_ctx.vnode_fd, i, &src_img[i]);
		if (ret != 0) {
			vio_err("send src frame async faild, ret = %d\n", ret);
			return -HB_VPS_VIDEOSTITCH_SEND_SRC_FRAME_FAILD;
		}
		vio_log("frame[%d]: %llx\n", i, src_img[i].buffer.phys_addr[0]);
	}
	ret = hbn_vnode_sendframe(g_sth_ctx.vnode_fd, 0, &src_img[0]);
	if (ret != 0) {
		vio_err("send src frame faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_SEND_SRC_FRAME_FAILD;
	}
	ret = hbn_vnode_getframe(g_sth_ctx.vnode_fd, 0, HBN_GETFRAME_TIMEOUT, out_img);
	if (ret != 0) {
		vio_err("get result frame faild, ret = %d\n", ret);
		return -HB_VPS_VIDEOSTITCH_GET_RESULT_FAILD;
	}

	return ret;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief set stitch process configure; 设置stitch的配置参数
 *
 * @param[in] mode_ctrl: working mode attribute; 工作模式属性参数
 * @param[in] roi_num: number of roi; roi数量
 * @param[in] *roi_cfg: pointer of roi_cfg_t struct; 指向roi配置相关结构体的指针
 * @param[in] *blending_lut: pointer of lut_table_t struct; 指向lut表结构体的指针
 * @param[in] *cgp_addr: pointer of cgp_addr_t struct; 指向配置字地址结构体的指针
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 * @param[out] None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_set_cfg(sth_mode_ctrl_t mode_ctrl, uint32_t roi_num, const roi_cfg_t *roi_cfg,
			       const lut_table_t *blending_lut, const cgp_addr_t *cgp_addr)
{
	int32_t ret = 0;
	uint32_t is_configed = 0;

	hbn_buf_alloc_attr_t alloc_attr;

	if (mode_ctrl.working_mode != STITCH_MODE_EXTERNAL_BUF &&
		mode_ctrl.working_mode != STITCH_MODE_INTERNAL_BUF) {
		vio_err("invaild working_mode, working_mode = %d\n", mode_ctrl.working_mode);
		return -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE;
	}
	if (mode_ctrl.working_mode == STITCH_MODE_INTERNAL_BUF &&
		(mode_ctrl.obuf_num == 0u || mode_ctrl.obuf_num > MAX_STH_OUTPUT_BUF)) {
		vio_err("using internal buf but obuf_num is invaild, obuf_num = %d\n", mode_ctrl.obuf_num);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}
	if (roi_num > ROI_MAX || roi_num == 0u) {
		vio_err("invaild roi_num, roi_num = %d\n", roi_num);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}

	if (roi_cfg == NULL || blending_lut == NULL) {
		vio_err("invaild null pointer, roi_cfg = %p, blending_lut = %p\n", roi_cfg, blending_lut);
		return -HB_VPS_VIDEOSTITCH_NULL_POINTER;
	}

	if (g_sth_ctx.status != (uint32_t)STH_INITED &&
		g_sth_ctx.status != (uint32_t)STH_CONFED &&
		g_sth_ctx.status != (uint32_t)STH_PROCESSING) {
		vio_err("please init frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}

	(void)pthread_mutex_lock(&g_sth_ctx.mutex);

	if (g_sth_ctx.status != (uint32_t)STH_INITED &&
		g_sth_ctx.status != (uint32_t)STH_CONFED &&
		g_sth_ctx.status != (uint32_t)STH_PROCESSING) { //double check
		vio_err("status invalid, status = %d\n", g_sth_ctx.status);
		ret = -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	} else if (g_sth_ctx.status == (uint32_t)STH_INITED) { //第一次配置
		is_configed = 0;
	} else {
		is_configed = 1;
	}
	vio_log("status = %d\n", g_sth_ctx.status);
	ret = get_lut_info(&g_sth_ctx.base_attr.alpha_lut, &blending_lut->alpha_lut_table);
	if (ret < 0) {
		ret = -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
		vio_err("get_lut_info faild, ret = %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	ret = get_lut_info(&g_sth_ctx.base_attr.beta_lut, &blending_lut->beta_lut_table);
	if (ret < 0) {
		ret = -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
		vio_err("get_lut_info faild, ret = %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if (is_configed == 0u) {
		ret = hb_sth_set_cfg(roi_num, roi_cfg);
		if (ret < 0) {
			ret = -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
			vio_err("set cfg faild, ret = %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		if (mode_ctrl.working_mode == STITCH_MODE_INTERNAL_BUF) {
			memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
			alloc_attr.buffers_num = mode_ctrl.obuf_num;
			alloc_attr.is_contig = 1;
			alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN |
					   (uint64_t)HB_MEM_USAGE_CACHED | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED);
			ret = hbn_vnode_set_ochn_buf_attr(g_sth_ctx.vnode_fd, 0, &alloc_attr);
			if (ret < 0) {
				ret = -HB_VPS_VIDEOSTITCH_SET_CFG_FAILD;
				vio_err("set output buf attr faild, ret = %d\n", ret);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
		}
		ret = hbn_vflow_start(g_sth_ctx.vflow_fd);
		if (ret < 0) {
			ret = -HB_VPS_VIDEOSTITCH_SET_CFG_FAILD;
			vio_err("start flow faild, ret = %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		g_sth_ctx.base_attr.mode = mode_ctrl.working_mode; //只有第一次设置mode才能成功
	} else {
		if (g_sth_ctx.base_attr.mode != mode_ctrl.working_mode) {
			ret = -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE;
			vio_err("update cfg faild, can not change mode, cur mode = %d\n", g_sth_ctx.base_attr.mode);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		if (g_sth_ctx.base_attr.mode == STITCH_MODE_INTERNAL_BUF &&
			(g_sth_ctx.och_attr.width != roi_cfg[0].dst_rect.dst_w ||
			g_sth_ctx.och_attr.height != roi_cfg[0].dst_rect.dst_h)) {
			ret = -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
			vio_err("update cfg faild, using internal buffer can not change the output size, \
					cur output size = %d * %d\n",
					g_sth_ctx.och_attr.width, g_sth_ctx.och_attr.height);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		ret = hb_sth_update_cfg(roi_num, roi_cfg);
		if (ret < 0) {
			ret = -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
			vio_err("update cfg faild, ret = %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}
	g_sth_ctx.status = (uint32_t)STH_CONFED;
err:
	(void)pthread_mutex_unlock(&g_sth_ctx.mutex);
	return ret;
}

static void hb_sth_auto_recovery(void)
{
	int32_t ret = 0;
	ret = hbn_vflow_stop(g_sth_ctx.vflow_fd);
	if (ret == 0) {
		ret = hbn_vflow_start(g_sth_ctx.vflow_fd);
	}
	if (ret != 0) {
		vio_err("faild, ret = %d\n", ret);
		return;
	}
	vio_log("success, ret = %d\n", ret);
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief tiger videostitch to process frame; 触发一次拼接处理
 *
 * @param[in] src_frame_num: the num of input frame;输入图像数量
 * @param[in] *src_frames: pointer of input frame_t struct;指向输入frame相关的结构体的指针
 * @param[in] *dst_frame: pointer of output frame_t struct;指向输出frame相关的结构体的指针
 * @retval "= 0": success; 成功
 * @retval "< 0": failure; 失败
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_blending_process(uint32_t src_frame_num, const frame_t *src_frames, frame_t *dst_frame)
{
	int32_t ret;
	uint32_t i;
	hbn_vnode_image_t out_img;
	hbn_vnode_image_t src_imgs[FRAME_MAX];

	if (g_sth_ctx.status != (uint32_t)STH_CONFED &&
		g_sth_ctx.status != (uint32_t)STH_PROCESSING) {
		vio_err("please configure frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}
	if (src_frame_num > FRAME_MAX) {
		vio_err("src_frame_num exceeds the maximum value, src_frame_num = %d\n", src_frame_num);
		return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}
	if (src_frames == NULL || dst_frame == NULL) {
		vio_err("frame is null, src_frames = %p, dst_frame = %p\n", src_frames, dst_frame);
		return -HB_VPS_VIDEOSTITCH_NULL_POINTER;
	}
	for (i = 0; i < src_frame_num; i++) {
		memset(&src_imgs[i], 0, sizeof(hbn_vnode_image_t));
		ret = frame_to_vnode_image(&src_frames[i], &src_imgs[i]);
		if (ret != 0)
			return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
	}
	memset(&out_img, 0, sizeof(hbn_vnode_image_t));

	(void)pthread_mutex_lock(&g_sth_ctx.mutex);
	if (g_sth_ctx.status != (uint32_t)STH_CONFED &&
		g_sth_ctx.status != (uint32_t)STH_PROCESSING) { //double check
		vio_err("status invalid, status = %d\n", g_sth_ctx.status);
		ret = -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	} else {
		if (g_sth_ctx.base_attr.mode == STITCH_MODE_EXTERNAL_BUF) {
			ret = frame_to_vnode_image(dst_frame, &out_img);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&g_sth_ctx.mutex);
				return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
			}
			ret = hb_sth_run_with_external_buf(src_frame_num, src_imgs,
							   &out_img); //增加异常时调用stop->start的清buf 队列操作？
		} else if (g_sth_ctx.base_attr.mode == STITCH_MODE_INTERNAL_BUF) {
			ret = hb_sth_run_with_interal_buf(src_frame_num, src_imgs,
							  &out_img); //增加异常时调用stop->start的清buf 队列操作？
			vnode_image_to_frame(&out_img, dst_frame);
		} else {
			ret = -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE;
			vio_err("working mode invalid, mode = %d\n", g_sth_ctx.base_attr.mode);
		}
		if (ret != 0)
			hb_sth_auto_recovery();
		g_sth_ctx.status = (uint32_t)STH_PROCESSING;
	}
	(void)pthread_mutex_unlock(&g_sth_ctx.mutex);

	return ret;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief release frame buff when using vpf internal buf; 当使用内部buf时，释放输出buf
 * @param[in] *out_img: point to out frameinfo_t instance; 指向输出buf的指针
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_videostitch_releaseframe(frame_t *dst_frame)
{
	int32_t ret = 0;
	hbn_vnode_image_t out_img;

	if (g_sth_ctx.status != (uint32_t)STH_CONFED &&
		g_sth_ctx.status != (uint32_t)STH_PROCESSING) {	/*@note check status*/
		vio_err("please process frist, status = %d\n", g_sth_ctx.status);
		return -HB_VPS_VIDEOSTITCH_INVALID_STATUS;
	}
	if (dst_frame == NULL) {
		vio_err("dst_frame is null\n");
		return -HB_VPS_VIDEOSTITCH_NULL_POINTER;
	}

	if (g_sth_ctx.base_attr.mode == STITCH_MODE_INTERNAL_BUF) {
		memset(&out_img, 0, sizeof(hbn_vnode_image_t));
		ret = frame_to_vnode_image(dst_frame, &out_img);
		if (ret != 0) {
			return -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER;
		}
		vio_dbg("buf index = %d\n", out_img.info.bufferindex);
		ret = hbn_vnode_releaseframe(g_sth_ctx.vnode_fd, 0, &out_img);
		if (ret != 0) {
			return -HB_VPS_VIDEOSTITCH_FREE_OUT_FRAME_FAILD;
		}
	} else {
		vio_err("working mode invalid, mode = %d\n", g_sth_ctx.base_attr.mode);
		return -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE;
	}

	return 0;
}
