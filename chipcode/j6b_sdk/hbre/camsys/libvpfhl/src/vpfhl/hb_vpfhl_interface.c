//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hb_vpfhl_interface.h"
#include "hb_vpfhl_common.h"
#include "pym_ex.h"
#include "gdc_ex.h"
#include "sth_ex.h"
#include "vpfhl_log.h"
#include "vpf_inter_interface.h"
#include "hbn_sth_cfg.h"

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create pym handle;
 *
 * @param[in] hwId: hardware id;
 * @param[out] None
 *
 * @retval Bigger than zero: Success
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t pymInit(uint32_t hwId)
{
	int32_t ret = 0;
	hbn_vnode_handle_t pym_handle = 0;

	ret = hbn_vnode_open(HB_PYM, hwId, AUTO_ALLOC_ID, &pym_handle);
	if (ret < 0) {
		vpfhl_err("PYM%d init failed.\n", hwId);
		return -HB_VPFHL_PYM_OPEN_DEV_FAIL;
	}

	return pym_handle;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Destroy pym handle;
 *
 * @param[in] handle: pym handle;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pymDeinit(hbn_vnode_handle_t handle)
{
	int32_t ret = 0;

	ret = hbn_vnode_close(handle);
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
 * @param[in] *pym_Attr: pymAttr instance;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t pymProcessImage(hbn_vnode_handle_t handle, void *inputBufferY, void *inputBufferUv, pymAttr *pym_Attr,
					void *outputBufferY[HB_PYM_MAX_DS_NUM], void *outputBufferUv[HB_PYM_MAX_DS_NUM])
{
	int32_t ret = 0;
	pym_cfg_t pym_cfg;
	vnode_entity_t *vnode;

	vnode = magic_fd_trans_vnode(handle);
	if (vnode == NULL) {
		ret = -HB_VPFHL_GDC_INVALID_NODE;
		vpfhl_err("wrong handle 0x%llx\n", handle);
		return ret;
	}

	memset(&pym_cfg, 0, sizeof(pym_cfg_t));
	pym_init_attr(&pym_cfg, pym_Attr);
	pym_print_attr(&pym_cfg);
	ret = pym_buffer_addr_check(inputBufferY, inputBufferUv, &pym_cfg, outputBufferY, outputBufferUv);
	if (ret < 0) {
		/*! <explain> pym buffer addr check failed*/
		vpfhl_err("pym_buffer_addr_check failed [ret=%d]", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	pthread_mutex_lock(&vnode->lock);
	ret = pym_init_process(handle, &pym_cfg);
	if (ret < 0) {
		/*! <explain> pym init process failed*/
		vpfhl_err("pym_init_process failed [ret=%d]", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	ret = pym_buffer_process(handle, inputBufferY, inputBufferUv, &pym_cfg, outputBufferY, outputBufferUv);
	if (ret < 0) {
		/*! <explain> pym buffer process failed*/
		vpfhl_err("pym_buffer_process failed [ret=%d]", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
err:
	pthread_mutex_unlock(&vnode->lock);
	vpfhl_log("%s ctx%d vnode done\n", vnode->name, vnode->ctx_id);
err1:
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create gdc handle;
 *
 * @param[in] hwId: hardware id;
 * @param[out] None
 *
 * @retval Bigger than zero: Success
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t gdcInit(uint32_t hwId)
{
    int32_t ret = 0;
    hbn_vnode_handle_t gdc_handle;

    ret = hbn_vnode_open(HB_GDC, hwId, AUTO_ALLOC_ID, &gdc_handle);
    if (ret < 0) {
		vpfhl_err("GDC%d init failed.\n", hwId);
		return -HB_VPFHL_GDC_OPEN_DEV_FAIL;
    }
    return gdc_handle;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Destroy gdc handle;
 *
 * @param[in] handle: gdc handle;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gdcDeinit(hbn_vnode_handle_t handle)
{
	int32_t ret = 0;

	ret = hbn_vnode_close(handle);

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Process one frame by GDC hardware;
 *
 * @param[in] handle: gdc handle
 * @param[in] *inputBuffery: input Y virtual address
 * @param[in] *inputBufferuv: input UV virtual address
 * @param[in] *outputBuffery: output Y buffer virtual address;
 * @param[in] *outputBufferuv: output UV buffer virtual address;
 * @param[in] *user_gdc_cfg: gdc_config_t instance;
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t gdcProcessImage(hbn_vnode_handle_t handle, void *inputBufferY, void *inputBufferUv,
	void *outputBufferY, void *outputBufferUv, gdc_config_t *user_gdc_cfg)
{
	int32_t ret;
	gdc_settings_t gdc_setting = { 0 };
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img = { 0 };
	vnode_entity_t *vnode;
	hb_mem_common_buf_t com_buf;

	vnode = magic_fd_trans_vnode(handle);
	if (vnode == NULL) {
		ret = -HBN_STATUS_INVALID_NODE;
		vpfhl_err("wrong handle 0x%llx\n", handle);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hb_mem_get_com_buf_with_vaddr(user_gdc_cfg->config_addr, &com_buf);
	if (ret != 0) {
		vpfhl_err("hb_mem_get_com_buf_with_vaddr error \n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	gdc_setting.gdc_config.config_addr = 0ULL;
	gdc_setting.gdc_config.config_size = (uint32_t)user_gdc_cfg->config_size;
	gdc_setting.magicNumber = MAGIC_NUMBER;
	gdc_setting.binary_ion_id = com_buf.share_id;
	gdc_setting.binary_offset = com_buf.offset;
	gdc_setting.gdc_config.input_width = user_gdc_cfg->input_width;
	gdc_setting.gdc_config.input_height =user_gdc_cfg->input_height;
	gdc_setting.gdc_config.input_stride = user_gdc_cfg->input_stride;
	gdc_setting.gdc_config.output_width = user_gdc_cfg->output_width;
	gdc_setting.gdc_config.output_height = user_gdc_cfg->output_height;
	gdc_setting.gdc_config.output_stride = user_gdc_cfg->output_stride;
	gdc_setting.gdc_config.div_width = user_gdc_cfg->div_width;
	gdc_setting.gdc_config.div_height = user_gdc_cfg->div_height;
	gdc_setting.gdc_config.total_planes = user_gdc_cfg->total_planes;
	gdc_setting.gdc_config.sequential_mode = user_gdc_cfg->sequential_mode;

	pthread_mutex_lock(&vnode->lock);
	if (vnode->ichn_init_state == 0u) {
		ret = hbn_vnode_set_attr(handle, &gdc_setting);
		if (ret < 0) {
			vpfhl_err("hbn_vnode_set_attr error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		ret = hbn_vnode_set_ichn_attr(handle, 0, &gdc_setting);
		if (ret < 0) {
			vpfhl_err("hbn_vnode_set_ichn_attr error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		ret = hbn_vnode_set_ochn_attr(handle, 0, &gdc_setting);
		if (ret < 0) {
			vpfhl_err("hbn_vnode_set_ochn_attr error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		ret = hbn_vnode_start(handle);
		if (ret < 0) {
			vpfhl_err("hbn_vnode_start fail ret %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

	} else {
		ret = hbn_vnode_set_attr_ex(handle, &gdc_setting);
		if (ret < 0) {
			vpfhl_err("hbn_vnode_set_attr_ex error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	ret = gdc_userbuff_to_src_image(&src_img, inputBufferY, inputBufferUv); // src
	if (ret < 0) {
		/*! <explain> gdc process failed*/
		vpfhl_err("gdc_userbuff_to_src_image failed [ret=%d]", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = gdc_userbuff_to_dst_image(&out_img, outputBufferY, outputBufferUv);
	if (ret < 0) {
		/*! <explain> gdc process failed*/
		vpfhl_err("gdc_userbuff_to_dst_image failed [ret=%d]", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = hbn_vnode_set_output_frame(handle, 0, &out_img);
	if (ret < 0) {
		vpfhl_err("hbn vnode send output frame failed [ret=%d]\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = hbn_vnode_sendframe(handle, 0, &src_img);
	if (ret < 0) {
		vpfhl_err("hbn vnode sendframe failed [ret=%d]\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = hbn_vnode_get_output_frame(handle, 0, &out_img);
	if (ret < 0) {
		vpfhl_err("hbn vnode getframe failed [ret=%d]\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
err:
	pthread_mutex_unlock(&vnode->lock);
	vpfhl_log("%s ctx%d vnode done\n", vnode->name, vnode->ctx_id);
err1:
	return ret;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief stitch init interface;
 * @param[in] hwId: hw ip id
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
hbn_vnode_handle_t sthInit(uint32_t hwId)
{
	int32_t ret = 0;
	hbn_vnode_handle_t sth_handle = 0;
	vnode_entity_t *vnode;

	ret = hbn_vnode_open(HB_STITCH, hwId, AUTO_ALLOC_ID, &sth_handle);
	if (ret < 0) {
		vpfhl_err("STH HW:%u sth vnode init failed.\n", hwId);
		return -HB_VPFHL_STH_OPEN_DEV_FAIL;
	}

	vnode = magic_fd_trans_vnode(sth_handle);
	if (vnode == NULL) {
		vpfhl_err("vnode is null ret %d\n", ret);
		return -HB_VPFHL_STH_INVALID_NODE;
	}
	vnode->vnode_start = NULL;
	vnode->vnode_stop = NULL;

	return sth_handle;
}

/**
 * @NO{S09E04C02I}
 * @ASIL{B}
 * @brief stitch deinit interface;
 * @param[in] handle: processing handle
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
int32_t sthDeinit(hbn_vnode_handle_t handle)
{
	int32_t ret = 0;

	ret = hbn_vnode_close(handle);
	if (ret != 0) {
		vpfhl_err("STH vnode close failed\n");
		ret = -HB_VPFHL_STH_STOP_VNODE_FAIL;
	}
	return ret;
}

/**
 * @NO{S09E04C02I}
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t sthProcessImage(hbn_vnode_handle_t handle, void *inputBufferY[HB_STH_MAX_SRC_CH], void *inputBufferUv[HB_STH_MAX_SRC_CH], sthAttr *sth_Attr,
					void *outputBufferY, void *outputBufferUv)
{
	int32_t ret = 0;
	uint32_t i, src_frame_num;

	if (sth_Attr == NULL || outputBufferY == NULL) {
		vpfhl_err("%s input param is NULL\n", __func__);
		return -HB_VPFHL_STH_NULL_POINTER;
	}
	src_frame_num =  sth_Attr->base_attr.img_nums;
	if (src_frame_num > (uint32_t)HB_STH_MAX_SRC_CH) {
		vpfhl_err("src_frame_num exceeds the maximum value, src_frame_num = %d\n", src_frame_num);
		return -HB_VPFHL_STH_INVALID_PARAMETER;
	}
	for(i = 0; i < src_frame_num; i++) {
		if (inputBufferY[i] == NULL) {
			vpfhl_err("%s input buffer Y is NULL\n", __func__);
			return -HB_VPFHL_STH_NULL_POINTER;
		}
	}

	ret = sth_buffer_process(handle, inputBufferY, inputBufferUv, sth_Attr, outputBufferY, outputBufferUv);
	if (ret != 0) {
		vpfhl_err("sth_buffer_process failed [ret=%d]", ret);
	}

	return ret;
}


