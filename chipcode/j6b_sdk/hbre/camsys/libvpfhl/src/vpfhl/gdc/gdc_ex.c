//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdio.h>
#include "cJSON.h"
#include <errno.h>
#include "hb_vpfhl_interface.h"
#include "hbn_vpf_interface.h"
#include "gdc_ex.h"
#include "vpfhl_log.h"
#include "vpf_inter_interface.h"
#include "hb_vpfhl_common.h"

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Convert user buffer to source vnode image;
 *
 * @param[in] *src_viry: Y virsual address
 * @param[in] *src_viruv: UV virsual address
 * @param[out] *dst_img: vnode image instance
 *
 * @retval zero: Success
 * @retval Less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t gdc_userbuff_to_src_image(hbn_vnode_image_t *dst_img, void *src_viry, void *src_viruv)
{
	int32_t ret = 0;
	hb_mem_common_buf_t  common_bufferuv = {0};
	hb_mem_buffer_type_t type = {0};

	if ((dst_img == NULL) || (src_viry == NULL) || (src_viruv == NULL)) {
		/*! <explain> vio convert buffer null:src buffer or dst image is null*/
		vpfhl_err("src buffer or dst image is null.\n");
		return -HB_VPFHL_GDC_NULL_POINTER;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_viry, &type, NULL, &dst_img->buffer);  // Y
	if (ret != 0) {
		vpfhl_err("hb mem get buf failed, src_viry=%p, ret = %d type %d", src_viry, ret, type);
		return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
	}
	if (type == HB_MEM_BUFFER_TYPE_COMMON) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_viruv, &type, &common_bufferuv, NULL); //UV
		if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
			vpfhl_err("hb mem get buf failed, src_viruv=%p, ret = %d", src_viruv, ret);
			return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
		}
		if(dst_img->buffer.share_id[0] != common_bufferuv.share_id) {
			dst_img->buffer.share_id[1] = common_bufferuv.share_id;
			dst_img->buffer.size[1] = common_bufferuv.size;
			dst_img->buffer.fd[1] = common_bufferuv.fd;
			dst_img->buffer.virt_addr[1] = common_bufferuv.virt_addr;
			dst_img->buffer.is_contig = 0; // non-continue
		}
	}
	vpfhl_log("share_id0 = %d, share_id1 = %d, vaddr0 = %p, vaddr1 = %p, is_contig = %d\n",
			dst_img->buffer.share_id[0], dst_img->buffer.share_id[1],
			dst_img->buffer.virt_addr[0], dst_img->buffer.virt_addr[1], dst_img->buffer.is_contig);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Convert user buffer to destination vnode image;
 *
 * @param[in] ds_roi_en: Ds layer enable bitmap
 * @param[in] *ds_viry[HB_PYM_MAX_DS_NUM]: Y virsual address array
 * @param[in] *ds_viruv[HB_PYM_MAX_DS_NUM]: UV virsual address array
 * @param[out] *dst_img: vnode image instance
 *
 * @retval zero: Success
 * @retval Less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t gdc_userbuff_to_dst_image(hbn_vnode_image_t *dst_img, void *ds_viry, void *ds_viruv)
{
	int32_t ret = 0;
	hb_mem_common_buf_t  common_bufferuv = {0};
	hb_mem_buffer_type_t type = {0};

	if ((dst_img == NULL) || (ds_viry == NULL) || (ds_viruv == NULL)) {
		/*! <explain> ds_viry/uv null: dst image is null*/
		vpfhl_err("dst buffer or dst image is null.\n");

		return -HB_VPFHL_GDC_NULL_POINTER;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)ds_viry, &type, NULL, &dst_img->buffer);  // Y
		if (ret != 0) {
			vpfhl_err("hb mem get buf failed, ds_viry=%p, ret = %d type %d", ds_viry, ret, type);
            return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
		}
	if (type == HB_MEM_BUFFER_TYPE_COMMON) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)ds_viruv, &type, &common_bufferuv, NULL); //UV
		if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
			vpfhl_err("hb mem get buf failed, src_viruv= %p, ret = %d, type %d", ds_viruv, ret, type);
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
	vpfhl_log("share_id0 = %d, share_id1 = %d, vaddr0 = %p, vaddr1 = %p, is_contig = %d\n",
			dst_img->buffer.share_id[0], dst_img->buffer.share_id[1],
			dst_img->buffer.virt_addr[0], dst_img->buffer.virt_addr[1], dst_img->buffer.is_contig);

	return 0;
}