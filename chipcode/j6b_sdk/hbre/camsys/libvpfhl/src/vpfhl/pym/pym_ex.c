//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <errno.h>
#include "hb_vpfhl_interface.h"
#include "hbn_vpf_interface.h"
#include "pym_ex.h"
#include "vpfhl_log.h"
#include "vpf_inter_interface.h"
#include "hb_vpfhl_common.h"

#define PYM_INDATA_TYPE_MASK 0xFu
#define PYM_INDATA_TYPE_SHIFT 4u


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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pym_userbuff_to_src_image(hbn_vnode_image_t *dst_img, void *src_viry, void *src_viruv)
{
	int32_t ret = 0;
	hb_mem_buffer_type_t type = HB_MEM_BUFFER_TYPE_COMMON;
	hb_mem_common_buf_t  common_bufferuv = {0};

	if ((dst_img == NULL) || (src_viry == NULL) || (src_viruv == NULL)) {
		/*! <explain> vio convert buffer null:src buffer or dst image is null*/
		vpfhl_err("src buffer or dst image is null.\n");
		return -HB_VPFHL_PYM_NULL_POINTER;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_viry, &type, NULL, &dst_img->buffer);  // Y
	if (ret != 0) {
		vpfhl_err("hb mem get buf failed, src_viry=%p, ret = %d type %d", src_viry, ret, type);
		return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
	}
	if (type == HB_MEM_BUFFER_TYPE_COMMON) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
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
		dst_img->buffer.virt_addr[0], dst_img->buffer.virt_addr[1],
		dst_img->buffer.is_contig);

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pym_userbuff_to_dst_image(hbn_vnode_image_group_t *dst_img, uint8_t ds_roi_en,
			void *ds_viry[HB_PYM_MAX_DS_NUM], void *ds_viruv[HB_PYM_MAX_DS_NUM])
{
	int32_t ret = 0, i;
	hb_mem_common_buf_t  common_bufferuv = {0};
	hb_mem_buffer_type_t type = HB_MEM_BUFFER_TYPE_COMMON;

	if ((dst_img == NULL) || (ds_viry == NULL) || (ds_viruv == NULL)) {
		/*! <explain> ds_viry/uv null: dst image is null*/
		vpfhl_err("dst buffer or dst image is null.\n");
		return -HB_VPFHL_PYM_NULL_POINTER;
	}
	dst_img->buf_group.bit_map = ds_roi_en;
	for (i = 0; i < HB_PYM_MAX_DS_NUM; i++) {
		if ((ds_roi_en & 1u << (uint8_t)i) == 0u)
			continue;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)ds_viry[i], &type, NULL, &dst_img->buf_group.graph_group[i]);  // Y
		if (ret != 0) {
			vpfhl_err("hb mem get buf failed, ds %d ds_viry=%p, ret = %d type %d", i, ds_viry[i], ret, type);
			return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
		}
		if (type == HB_MEM_BUFFER_TYPE_COMMON) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)ds_viruv[i], &type, &common_bufferuv, NULL); //UV
			if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
				vpfhl_err("hb mem get buf failed, ds %d src_viruv= %p, ret = %d, type %d", i, ds_viruv[i], ret, type);
				return -HB_VPFHL_GET_HBMEM_BUFFER_FAIL;
			}
			if(dst_img->buf_group.graph_group[i].share_id[0] != common_bufferuv.share_id) {
				dst_img->buf_group.graph_group[i].share_id[1] = common_bufferuv.share_id;
				dst_img->buf_group.graph_group[i].size[1] = common_bufferuv.size;
				dst_img->buf_group.graph_group[i].fd[1] = common_bufferuv.fd;
				dst_img->buf_group.graph_group[i].virt_addr[1] = common_bufferuv.virt_addr;
				dst_img->buf_group.graph_group[i].is_contig = 0; // non-continue
			}
		}
		vpfhl_log("share_id0 = %d, share_id1 = %d, vaddr0 = %p, vaddr1 = %p, is_contig = %d\n",
			dst_img->buf_group.graph_group[i].share_id[0], dst_img->buf_group.graph_group[i].share_id[1],
			dst_img->buf_group.graph_group[i].virt_addr[0], dst_img->buf_group.graph_group[i].virt_addr[1],
			dst_img->buf_group.graph_group[i].is_contig);
	}

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Check whethe the input buffer pointer, cfg pointer and output buffer pointer are valid;
 *
 * @param[in] *inputBuffery: input buffer Y array;
 * @param[in] *inputBufferuv: output buffer UV array;
 * @param[in] *pym_cfg: pym_cfg_t instance;
 * @param[in] *outputBuffery[HB_PYM_MAX_DS_NUM]: output Y buffer virtual address array;
 * @param[in] *outputBufferuv[HB_PYM_MAX_DS_NUM]: output UV buffer virtual address array;
 * @param[out] None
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
int32_t pym_buffer_addr_check(void *inputBuffery, void *inputBufferuv, pym_cfg_t *pym_cfg,
			void *outputBuffery[HB_PYM_MAX_DS_NUM], void *outputBufferuv[HB_PYM_MAX_DS_NUM])
{
	int32_t i;
	uint8_t ds_roi_en;

	ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en;
	if (inputBuffery == NULL || inputBufferuv == NULL) {
		/*! <explain> (inputBuffery/uv == NULL)*/
		vpfhl_err("inputBuffery or inputBufferuv was null \n");
		return -HB_VPFHL_PYM_INPUT_BUFFER_NULL;
	}
	for (i = 0; i < HB_PYM_MAX_DS_NUM; i++) {
		if ((ds_roi_en & 1u << (uint8_t)i) == 0u)
			continue;
		if (outputBuffery[i] == NULL || outputBufferuv[i] == NULL) {
			/*! <explain> (outputBuffery/uv == NULL)*/
			vpfhl_err("ds %d ds_roi_en %d utBuffery or outputBufferuv was null \n", i, ds_roi_en);
			return -HB_VPFHL_PYM_OUTPUT_BUFFER_NULL;
		}
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief PYM set init attribute;
 *
 * @param[in] handle: pym handle
 * @param[in] pym_cfg: pym_cfg instance
 * @param[out] None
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
int32_t pym_init_process(hbn_vnode_handle_t handle, pym_cfg_t *pym_cfg)
{
	int32_t ret = 0;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(handle);
	if (vnode == NULL) {
		ret = -HB_VPFHL_PYM_INVALID_NODE;
		vpfhl_err("vnode is null ret %d\n", ret);
		return ret;
	}

	if (vnode->ichn_init_state == 0u) {
		ret = hbn_vnode_set_attr(handle, pym_cfg);
		if (ret < 0) {
			/*! <explain> pym set attr failed*/
			vpfhl_err("hbn_vnode_set_attr failed [ret=%d]", ret);
			return -HB_VPFHL_PYM_SET_ATTR_FAIL;
		}
		ret = hbn_vnode_set_ichn_attr(handle, 0, pym_cfg);
		if (ret < 0) {
			/*! <explain> pym set ichn attr failed*/
			vpfhl_err("hbn_vnode_set_ichn_attr failed [ret=%d]", ret);
			return -HB_VPFHL_PYM_SET_ICHN_FAIL;
		}
		ret = hbn_vnode_set_ochn_attr(handle, 0, pym_cfg);
		if (ret < 0) {
			/*! <explain> pym set ochn attr sfailed*/
			vpfhl_err("hbn_vnode_set_ochn_attr failed [ret=%d]", ret);
			return -HB_VPFHL_PYM_SET_OCHN_FAIL;
		}
		ret = hbn_vnode_start(handle);
		if (ret < 0) {
			/*! <explain> pym vnode start failed*/
			vpfhl_err("hbn_vnode_start failed [ret=%d]", ret);
			return -HB_VPFHL_PYM_START_FAIL;
		}
	} else {
		ret = hbn_vnode_set_attr_ex(handle, pym_cfg);
		if (ret < 0) {
			/*! <explain> pym set attr failed*/
			vpfhl_err("hbn_vnode_set_attr failed [ret=%d]", ret);
			return -HB_VPFHL_PYM_SET_ATTR_EX_FAIL;
		}
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Process one frame by PYM hardware;
 *
 * @param[in] handle: pym handle
 * @param[in] *inputBuffery: input Y virtual address
 * @param[in] *inputBufferuv: input UV virtual address
 * @param[in] *pym_cfg: pym_cfg_t instance;
 * @param[in] *outputBuffery[HB_PYM_MAX_DS_NUM]: output Y buffer virtual address array;
 * @param[in] *outputBufferuv[HB_PYM_MAX_DS_NUM]: output UV buffer virtual address array;
 * @param[out] None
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t pym_buffer_process(hbn_vnode_handle_t handle, void *inputBuffery, void *inputBufferuv, pym_cfg_t *pym_cfg,
							void *outputBuffery[HB_PYM_MAX_DS_NUM], void *outputBufferuv[HB_PYM_MAX_DS_NUM])
{
	int32_t ret = 0;
	hbn_vnode_image_t src_img = {0};
	hbn_vnode_image_group_t out_img_group = { 0 };
	uint8_t ds_roi_en;

	ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en;
	ret = pym_userbuff_to_src_image(&src_img, inputBuffery, inputBufferuv); // src
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vpfhl_err("pym_userbuff_to_src_image failed [ret=%d]", ret);
		return ret;
	}
	ret = pym_userbuff_to_dst_image(&out_img_group, ds_roi_en, outputBuffery, outputBufferuv);
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vpfhl_err("pym_userbuff_to_dst_image failed [ret=%d]", ret);
		return ret;
	}
	ret = hbn_vnode_set_output_groupframe(handle, 0, &out_img_group);
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vpfhl_err("hbn vnode set output frame failed [ret=%d]", ret);
		return -HB_VPFHL_PYM_SET_BUF_FAIL;
	}
	ret = hbn_vnode_sendframe(handle, 0, &src_img);
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vpfhl_err("hbn vnode sendframe failed [ret=%d]", ret);
		return -HB_VPFHL_PYM_SEND_FRAME_FAIL;
	}
	ret = hbn_vnode_get_output_groupframe(handle, 0, &out_img_group);
	if (ret < 0) {
		/*! <explain> pym process failed*/
		vpfhl_err("hbn vnode get outframe failed [ret=%d]", ret);
		return -HB_VPFHL_PYM_GET_BUF_FAIL;
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Covert user parameters pymAttr to pym_cfg_t;
 *
 * @param[in] *pym_Attr: pymAttr instance
 * @param[out] *pym_cfg: pym_cfg_t instance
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
int32_t pym_init_attr(pym_cfg_t *pym_cfg, pymAttr *pym_Attr)
{
	pym_cfg->output_buf_num = 0;
	pym_cfg->pym_mode = PYM_M2M_MODE;  // offline
	pym_cfg->timeout = 1000;  // 1s
	pym_cfg->layer_num_trans_next = -1;
	pym_cfg->layer_num_share_prev = -1;
	pym_cfg->magicNumber = MAGIC_NUMBER;
	pym_cfg->chn_ctrl.pixel_num_before_sol = DEF_PIX_NUM_BF_SOL;
	pym_cfg->chn_ctrl.suffix_hb_val = DEF_SUFFIX_HB;
	pym_cfg->chn_ctrl.prefix_hb_val = DEF_PREFIX_HB;
	pym_cfg->chn_ctrl.suffix_vb_val = DEF_SUFFIX_VB;
	pym_cfg->chn_ctrl.prefix_vb_val = DEF_PREFIX_VB;
	pym_cfg->chn_ctrl.src_in_width = pym_Attr->chnCtrl.srcInWidth;
	pym_cfg->chn_ctrl.src_in_height = pym_Attr->chnCtrl.srcInHeight;
	pym_cfg->chn_ctrl.src_in_stride_y = pym_Attr->chnCtrl.srcInStrideY;
	pym_cfg->chn_ctrl.src_in_stride_uv = pym_Attr->chnCtrl.srcInStrideUv;
	pym_cfg->chn_ctrl.bl_max_layer_en = pym_Attr->chnCtrl.blMaxLayerEn;
	pym_cfg->chn_ctrl.ds_roi_en = pym_Attr->chnCtrl.dsRoiEn;
	pym_cfg->chn_ctrl.ds_roi_uv_bypass = pym_Attr->chnCtrl.dsRoiUvBypass;

	memcpy(pym_cfg->chn_ctrl.ds_roi_sel, pym_Attr->chnCtrl.dsRoiSel,
		sizeof(uint8_t) * (uint32_t)HB_PYM_MAX_DS_NUM);
	memcpy(pym_cfg->chn_ctrl.ds_roi_layer, pym_Attr->chnCtrl.dsRoiLayer,
		sizeof(uint8_t)* (uint32_t)HB_PYM_MAX_DS_NUM);
	memcpy(pym_cfg->chn_ctrl.ds_roi_info, pym_Attr->chnCtrl.dsRoiInfo,
		sizeof(PymRoiBox) * (uint32_t)HB_PYM_MAX_DS_NUM);
	//Since adding variables is not allowed, the high bit of blMaxLayerEn is reused to represent the input format(indata_type)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	pym_cfg->chn_ctrl.bl_max_layer_en = pym_Attr->chnCtrl.blMaxLayerEn & PYM_INDATA_TYPE_MASK;
	pym_cfg->outdata_type = 0;
	pym_cfg->indata_type = (pym_Attr->chnCtrl.blMaxLayerEn & (uint8_t)(~PYM_INDATA_TYPE_MASK)) >> PYM_INDATA_TYPE_SHIFT;

	if (pym_cfg->hw_id == 0u) {
		if (pym_cfg->chn_ctrl.bl_max_layer_en > SIGIB_PYM0_BL_MAX_LAYER){
			pym_cfg->chn_ctrl.bl_max_layer_en = SIGIB_PYM0_BL_MAX_LAYER;
			vpfhl_warn("sigib: bl_max_layer_en should not exceed (0, %d] , change to %d\n",
					SIGIB_PYM0_BL_MAX_LAYER, pym_cfg->chn_ctrl.bl_max_layer_en);
		}
		if (pym_cfg->chn_ctrl.ds_roi_en > SIGIB_PYM0_DS_MAX_LAYER_MASK) {
			pym_cfg->chn_ctrl.ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en & SIGIB_PYM0_DS_MAX_LAYER_MASK;
			vpfhl_warn("sigib: ds_roi_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM0_DS_MAX_LAYER_MASK, pym_cfg->chn_ctrl.ds_roi_en);
		}
	} else if(pym_cfg->hw_id == 4u) {
		if (pym_cfg->chn_ctrl.bl_max_layer_en > SIGIB_PYM4_BL_MAX_LAYER) {
			pym_cfg->chn_ctrl.bl_max_layer_en = SIGIB_PYM4_BL_MAX_LAYER;
			vpfhl_warn("sigib: bl_max_layer_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM4_BL_MAX_LAYER, pym_cfg->chn_ctrl.bl_max_layer_en);
		}
		if (pym_cfg->chn_ctrl.ds_roi_en > SIGIB_PYM4_DS_MAX_LAYER_MASK) {
			pym_cfg->chn_ctrl.ds_roi_en = pym_cfg->chn_ctrl.ds_roi_en & SIGIB_PYM4_DS_MAX_LAYER_MASK;
			vpfhl_warn("sigib: ds_roi_en should not exceed (0, %d], change to %d\n",
					SIGIB_PYM4_DS_MAX_LAYER_MASK, pym_cfg->chn_ctrl.ds_roi_en);
		}
	} else {
		vpfhl_err("sigib: hw_id %d wrong\n", pym_cfg->hw_id);
		return -HB_VPFHL_PYM_INVALID_PARAMETER;
	}
#endif

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Print information of pym_cfg_t;
 *
 * @param[in] *pym_cfg: pym_cfg_t instance
 * @param[out] None
 *
 * @retval None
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
void pym_print_attr(pym_cfg_t *pym_cfg)
{
	vpfhl_log("output_buf_num %d", pym_cfg->output_buf_num);
	vpfhl_log("pym_mode %d", pym_cfg->pym_mode);
	vpfhl_log("timeout %d", pym_cfg->timeout);
	vpfhl_log("bl_max_layer_en %d", pym_cfg->chn_ctrl.bl_max_layer_en);
	vpfhl_log("ds_roi_en %d", pym_cfg->chn_ctrl.ds_roi_en);
	vpfhl_log("suffix_hb_val %d prefix_hb_val %d", pym_cfg->chn_ctrl.suffix_hb_val, pym_cfg->chn_ctrl.prefix_hb_val);
	vpfhl_log("suffix_vb_val %d prefix_vb_val %d", pym_cfg->chn_ctrl.suffix_vb_val, pym_cfg->chn_ctrl.prefix_vb_val);
	vpfhl_log("src_in_width %d src_in_height %d", pym_cfg->chn_ctrl.src_in_width, pym_cfg->chn_ctrl.src_in_height);
	vpfhl_log("src_in_stride_y %d src_in_stride_uv %d", pym_cfg->chn_ctrl.src_in_stride_y,
		pym_cfg->chn_ctrl.src_in_stride_uv);
}


