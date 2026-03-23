//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <errno.h>
#include "hbn_vpf_interface.h"
#include "sth_ex.h"
#include "vpfhl_log.h"
#include "vpf_inter_interface.h"
#include "hb_vpfhl_common.h"
#include "hb_vpfhl_interface.h"
#include "hbn_sth_cfg.h"
#include "sth_cfg.h"
#include <stdio.h>

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_sth_update_cfg(hbn_vnode_handle_t handle, sthAttr *sth_Attr)
{
	uint32_t i;
	int32_t ret = 0;
	uint32_t img_nums;

	img_nums = sth_Attr->base_attr.img_nums;
	ret = sth_cfg_check(&sth_Attr->base_attr, sth_Attr->inch_attr, &sth_Attr->och_attr);
	if (ret != 0) {
		vpfhl_err("sth_cfg_check faild, ret = %d\n", ret);
		return -HB_VPFHL_STH_INVALID_PARAMETER;
	}

	ret = hbn_vnode_set_attr_ex(handle, &sth_Attr->base_attr);
	if (ret != 0) {
		vpfhl_err("set base attr ex faild, ret = %d\n", ret);
		return -HB_VPFHL_STH_SET_ATTR_FAIL;
	}
	for (i = 0; i < img_nums; i++) {
		ret = hbn_vnode_set_ichn_attr_ex(handle, i, &sth_Attr->inch_attr[i]);
		if (ret != 0) {
			vpfhl_err("set ichn attr ex faild, img_nums = %d, index = %d\n", img_nums, i);
			return -HB_VPFHL_STH_SET_ICHN_FAIL;
		}
	}
	ret = hbn_vnode_set_ochn_attr_ex(handle, 0, &sth_Attr->och_attr);
	if (ret != 0) {
		vpfhl_err("hbn_vnode_set_ochn_attr failed, ret= %d", ret);
		return -HB_VPFHL_STH_SET_OCHN_FAIL;
	}
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_sth_init_cfg(hbn_vnode_handle_t handle, sthAttr *sth_Attr)
{
	uint32_t i;
	int32_t ret = 0;
	uint32_t img_nums;

	img_nums = sth_Attr->base_attr.img_nums;
	ret = sth_cfg_check(&sth_Attr->base_attr, sth_Attr->inch_attr, &sth_Attr->och_attr);
	if (ret != 0) {
		vpfhl_err("sth_cfg_check faild, ret = %d\n", ret);
		return -HB_VPFHL_STH_INVALID_PARAMETER;
	}
	ret = hbn_vnode_set_attr(handle, &sth_Attr->base_attr);
	if (ret != 0) {
		vpfhl_err("hbn_vnode_set_attr failed [ret=%d]", ret);
		return -HB_VPFHL_STH_SET_ATTR_FAIL;
	}
	for (i = 0; i < img_nums; i++) {
		ret = hbn_vnode_set_ichn_attr(handle, i, &sth_Attr->inch_attr[i]);
		if (ret != 0) {
			vpfhl_err("hbn_vnode_set_ichn_attr failed [ret=%d]", ret);
			return -HB_VPFHL_STH_SET_ICHN_FAIL;
		}
	}
	for (i = img_nums; i < MAX_STH_ICH; i++) {
		ret = hbn_vnode_set_ichn_attr(handle, i, &sth_Attr->inch_attr[0]);
		if (ret != 0) {
			vpfhl_err("set in channel attr faild, ret = %d\n", ret);
			return -HB_VPFHL_STH_SET_ICHN_FAIL;
		}
	}
	ret = hbn_vnode_set_ochn_attr(handle, 0, &sth_Attr->och_attr);
	if (ret != 0) {
		vpfhl_err("hbn_vnode_set_ochn_attr failed [ret=%d]", ret);
		return -HB_VPFHL_STH_SET_OCHN_FAIL;
	}
	ret = hbn_vnode_start(handle);
	if (ret != 0) {
		vpfhl_err("hbn_vnode_start failed, ret= %d", ret);
		return -HB_VPFHL_STH_START_FAIL;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t sth_init_process(hbn_vnode_handle_t handle, sthAttr *sth_Attr)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(handle);
	if (vnode == NULL) {
		vpfhl_err("vnode is null ret %d\n", ret);
		return -HB_VPFHL_STH_INVALID_NODE;
	}
	sth_Attr->base_attr.mode = (uint32_t)STH_MODE_FB_EXTERNAL_BUF;

	if (vnode->ichn_init_state == 0u) {
		ret = hb_sth_init_cfg(handle, sth_Attr);
	} else {
		ret = hb_sth_update_cfg(handle, sth_Attr);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t sth_userbuff_to_vnode_image(hbn_vnode_image_t *dst_img, void *vir_y, void *vir_uv, int32_t uv_en)
{
	int32_t ret = 0;
	hb_mem_common_buf_t  common_bufferuv = {0};
	hb_mem_buffer_type_t type = {0};

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)vir_y, &type, NULL, &dst_img->buffer);  // Y
	if (ret != 0) {
		vpfhl_err("hb mem get buf failed, vir_y=%p, ret = %d type %d", vir_y, ret, type);
		return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
	}
	if(type == HB_MEM_BUFFER_TYPE_COMMON && uv_en != 0) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)vir_uv, &type, &common_bufferuv, NULL); //UV
		if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
			vpfhl_err("hb mem get buf failed, vir_uv=%p, ret = %d", vir_uv, ret);
			return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
		}
		if (dst_img->buffer.share_id[0] != common_bufferuv.share_id) {
			dst_img->buffer.share_id[1] = common_bufferuv.share_id;
			dst_img->buffer.size[1] = common_bufferuv.size;
			dst_img->buffer.fd[1] = common_bufferuv.fd;
			dst_img->buffer.virt_addr[1] = common_bufferuv.virt_addr;
			dst_img->buffer.is_contig = 0; // non-continue
		}
	}

	vpfhl_dbg("share_id0 = %d, share_id1 = %d, vaddr0 = %p, vaddr1 = %p, is_contig = %d\n",
			dst_img->buffer.share_id[0], dst_img->buffer.share_id[1],
			dst_img->buffer.virt_addr[0], dst_img->buffer.virt_addr[1], dst_img->buffer.is_contig);

	return 0;
}

static void sth_get_lut_info(struct lut_attr* lut)
{
	int32_t ret = 0;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf;

	if (lut->vaddr != 0u && lut->share_id == 0) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4.01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)lut->vaddr, &type, &com_buf, NULL);
		if (ret != 0) {
			vpfhl_err("covert frame to common buf faild, virt_y_add = %lld", lut->vaddr);
			return;
		}
		lut->share_id = com_buf.share_id;
		lut->offset = com_buf.offset;
		vpfhl_dbg("size = %lu, offset = %lu\n share_id = %d\n", lut->size, lut->offset, lut->share_id);
	}
}


static void hb_sth_auto_recovery(hbn_vnode_handle_t handle)
{
	int32_t ret = 0;
	ret = hbn_vnode_stop(handle);
	if (ret == 0) {
		ret = hbn_vnode_start(handle);
	}
	if (ret != 0) {
		vpfhl_err("faild, ret = %d\n", ret);
		return;
	}
	vpfhl_dbg("success recovery, ret = %d\n", ret);

}

/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief stitch processing with external buf;
 * @param[in] handle: processing handle
 * @param[in] *src_img: point to src hbn_vnode_image_t instance
 * @param[in] *out_img: point to out hbn_vnode_image_t instance
 * @param[in] src_frame_num: src input frame num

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
static int32_t hb_sth_run_with_external_buf(hbn_vnode_handle_t handle, hbn_vnode_image_t *src_img,
							hbn_vnode_image_t *out_img, uint32_t src_frame_num)
{
	int32_t ret = 0;
	uint32_t i;
	hbn_vnode_image_t t_img;

	ret = hbn_vnode_set_output_frame(handle, 0, out_img);
	if (ret != 0) {
		vpfhl_err("hbn vnode send output frame failed, ret = %d\n", ret);
		return -HB_VPFHL_STH_SET_BUF_FAIL;
	}

	for (i = 1; i < src_frame_num; i++) {
		ret = hbn_vnode_sendframe_async(handle, i, &src_img[i]);
		if (ret != 0) {
			vpfhl_err("send src %d frame async faild, ret = %d\n", i, ret);
			return -HB_VPFHL_STH_SEND_SRC_FRAME_FAILD;
		}
	}
	ret = hbn_vnode_sendframe(handle, 0, &src_img[0]);
	if (ret != 0) {
		vpfhl_err("hbn vnode sendframe failed, ret = %d\n", ret);
		return -HB_VPFHL_STH_SEND_FRAME_FAIL;
	}
	ret = hbn_vnode_get_output_frame(handle, 0, &t_img);
	if (ret != 0) {
		vpfhl_err("hbn vnode get outframe failed, ret=%d\n", ret);
		return -HB_VPFHL_STH_GET_BUF_FAIL;
	}

	return ret;
}
/**
 * @NO{S09E04C02}
 * @ASIL{B}
 * @brief stitch processing interface;
 * @param[in] handle: processing handle
 * @param[in] *inputBufferY:  input Buffer Y channel
 * @param[in] *inputBufferUv: input Buffer Uv channel
 * @param[in] *sth_Attr: point to cfg Attr instance;
 * @param[in] *outputBufferY: output Buffer Y channel
 * @param[in] *outputBufferUv: output Buffer Uv channel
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t sth_buffer_process(hbn_vnode_handle_t handle, void *inputBufferY[HB_STH_MAX_SRC_CH],
					void *inputBufferUv[HB_STH_MAX_SRC_CH], sthAttr *sth_Attr,
					void *outputBufferY, void *outputBufferUv)
{
	int32_t ret = 0;
	uint32_t i, uv_enable = 0, src_frame_num, roi_nums;
	hbn_vnode_image_t src_imgs[HB_STH_MAX_SRC_CH] = {0};
	hbn_vnode_image_t out_img = {0};
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(handle);
	if (vnode == NULL) {
		vpfhl_err("vnode is null ret %d\n", ret);
		return -HB_VPFHL_STH_INVALID_NODE;
	}

	roi_nums = sth_Attr->base_attr.roi_nums;
	for (i = 0; i < roi_nums; i++) {
		if (sth_Attr->base_attr.blending[i].uv_en == 1u) {
			uv_enable |= (uint32_t)1 << sth_Attr->base_attr.blending[i].src0_index;
			uv_enable |= (uint32_t)1 << sth_Attr->base_attr.blending[i].src1_index;
			uv_enable |= 1u << 4u;
		}
	}
	src_frame_num = sth_Attr->base_attr.img_nums;
	for (i = 0; i < src_frame_num; i++) {
		memset(&src_imgs[i], 0, sizeof(hbn_vnode_image_t));
		uint32_t uv_enable_calc = uv_enable & (uint32_t)1 << i;
		ret = sth_userbuff_to_vnode_image(&src_imgs[i], inputBufferY[i], inputBufferUv[i], (int32_t)uv_enable_calc); // src
		if (ret != 0) {
			return -HB_VPFHL_STH_INVALID_PARAMETER;
		}
	}
	memset(&out_img, 0, sizeof(hbn_vnode_image_t));
	uint32_t uv_enable_calc = uv_enable & 1u << 4u;
	ret = sth_userbuff_to_vnode_image(&out_img, outputBufferY, outputBufferUv, (int32_t)uv_enable_calc);
	if (ret != 0) {
		return -HB_VPFHL_STH_INVALID_PARAMETER;
	}
	sth_get_lut_info(&sth_Attr->base_attr.alpha_lut);
	sth_get_lut_info(&sth_Attr->base_attr.beta_lut);

	(void)pthread_mutex_lock(&vnode->lock);

	ret = sth_init_process(handle, sth_Attr);
	if (ret != 0) {
		vpfhl_err("sth_init_process failed [ret=%d]", ret);
		(void)pthread_mutex_unlock(&vnode->lock);
		return ret;
	}
	ret = hb_sth_run_with_external_buf(handle, src_imgs, &out_img, src_frame_num);
	if (ret != 0) {
		hb_sth_auto_recovery(handle);
		ret = -HB_VPFHL_STH_GET_BUF_FAIL;
	}
	(void)pthread_mutex_unlock(&vnode->lock);

	return ret;
}

// coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
double sthGetProcessTime(hbn_vnode_handle_t handle, sthAttr *sth_Attr)
{
	int32_t i, roi_nums, sum = 0 , tmp = 0;
	uint32_t uv_enable = 0;
	double process_time;

	if (sth_Attr == NULL) {
		vpfhl_err("%s sth attr input param is NULL\n", __func__);
		return -(double)HB_VPFHL_STH_NULL_POINTER;
	}
	roi_nums = (int32_t)sth_Attr->base_attr.roi_nums;
	for (i = 0; i < roi_nums; i++) {
		if (sth_Attr->base_attr.blending[i].uv_en == 1u) {
			uv_enable |= (uint32_t)1 << sth_Attr->base_attr.blending[0].src0_index;
			uv_enable |= (uint32_t)1 << sth_Attr->base_attr.blending[0].src1_index;
			uv_enable |= 1u << 4u;
		}
	}
	for (i = 0; i < roi_nums; i++) {
		tmp = (int32_t)sth_Attr->och_attr.rois[i].roi_w * (int32_t)sth_Attr->och_attr.rois[i].roi_h;
		if (uv_enable & (uint32_t)1 << (uint32_t)i) {
			sum += tmp * 3 / 2;
		} else {
			sum += tmp;
		}
	}
	process_time = ((double)sum / (double)STH_PIXEL_CLK / 5.0) * 1000.0;
	vpfhl_log("sth process time %.3lf ms", process_time);
	return process_time;
}
