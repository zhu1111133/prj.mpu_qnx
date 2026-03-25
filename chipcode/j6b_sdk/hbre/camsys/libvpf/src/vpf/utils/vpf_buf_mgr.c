//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vpf_buf_mgr.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include <hb_mem_mgr.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include "vpf_buf_mgr.h"
#include "vpf_log.h"

#define HBN_META_PLANE 3u
osal_static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER; //lock for ion operation
osal_static uint32_t g_ion_opened = 0; //ion open control
osal_static int32_t g_m_ionClient = -1; //ion open client

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Create hbmem handle
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vpm_hb_mem_init(void)
{
	uint32_t v_major, v_minor, v_patch;

	pthread_mutex_lock(&g_ion_lock);
	if (g_ion_opened == 0u) {
		g_m_ionClient = hb_mem_module_open();
		if (g_m_ionClient < 0) {
			vpf_err("hb_mem_module_open failed ret %d\n", g_m_ionClient);
			g_m_ionClient = -1;
			g_ion_opened = 0;
			pthread_mutex_unlock(&g_ion_lock);
			return -1;
		}
		hb_mem_get_version(&v_major, &v_minor, &v_patch);
		vpf_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major, v_minor, v_patch);
		g_ion_opened = 1;
	} else {
		g_ion_opened++;
		vpf_dbg("skip hb mem open count %d.\n", g_ion_opened);
	}
	pthread_mutex_unlock(&g_ion_lock);
	return 0;
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Destroy hbmem handle
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static void vpm_hb_mem_deinit(void)
{
	int32_t ret;

	pthread_mutex_lock(&g_ion_lock);
	if (g_ion_opened > 0u) {
		g_ion_opened--;
		vpf_dbg("Try release hb mem  open count %d.\n", g_ion_opened);
	}

	if ((g_ion_opened == 0u) && (g_m_ionClient == 0)) {
		ret = hb_mem_module_close();
		if (ret < 0) {
			vpf_dbg("hb_mem_module_close failed ret %d\n", ret);
		} else {
			vpf_dbg("vpm release hb mem done.\n");
		}
		g_m_ionClient = -1;
		g_ion_opened = 0;
	}
	pthread_mutex_unlock(&g_ion_lock);
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Mmap buffers of vnode image group
 *
 * @param[in] *this: hbn_vnode_image_group_t instance
 * @param[in] vbuf_group: struct vbuf_group_info instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_image_group_map(hbn_vnode_image_group_t *this, struct vbuf_group_info *vbuf_group)
{
	int32_t ret = 0;
	uint32_t i, j;
	hb_mem_graphic_buf_group_t hb_mem_group = { 0 };
	hb_mem_common_buf_t hb_com_mem = { 0 }, hb_mem_need;
	vbuf_attr_t *buf_attr;
	struct vbuf_info *info, *meta_info = NULL;

	if (this == NULL) {
		vpf_err("input image group is null");
		return -1;
	}
	if (vbuf_group == NULL) {
		vpf_err("input vbuf_group is null");
		return -1;
	}

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if (((uint32_t)1 << i & vbuf_group->bit_map) == 0u)
			continue;
		info = &vbuf_group->info[i];
		if (meta_info == NULL)
			meta_info = info;

		buf_attr = &info->buf_attr;
		for (j = 0; j < buf_attr->planecount; j++) {
			hb_mem_group.graph_group[i].share_id[j] = info->share_id[j];
			hb_mem_group.graph_group[i].phys_addr[j] = info->paddr[j];
			hb_mem_group.graph_group[i].size[j] = info->planeSize[j];

			vpf_log("plane%d %d 0x%llx 0x%llx\n", j, info->share_id[j], info->paddr[j], info->planeSize[j]);
		}
		hb_mem_group.graph_group[i].flags = vbuf_group->flags;
		hb_mem_group.graph_group[i].format = buf_attr->format;
		hb_mem_group.graph_group[i].width = (int32_t)buf_attr->width;
		hb_mem_group.graph_group[i].stride = (int32_t)buf_attr->wstride;
		hb_mem_group.graph_group[i].height = (int32_t)buf_attr->height;
		hb_mem_group.graph_group[i].vstride = (int32_t)buf_attr->vstride;
		hb_mem_group.graph_group[i].is_contig = (int32_t)vbuf_group->is_contig;
		hb_mem_group.graph_group[i].plane_cnt = (int32_t)buf_attr->planecount;
	}

	hb_mem_group.bit_map = vbuf_group->bit_map;
	ret = hb_mem_import_graph_buf_group(&hb_mem_group, &this->buf_group);
	if (ret < 0) {
		vpf_err("hb_mem_import_graph_buf_group %u failed ret%d", i, ret);
		return -1;
	}

	if (((uint64_t)vbuf_group->flags & (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED) != 0u) {
		for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
			if (((uint32_t)1 << i & this->buf_group.bit_map) == 0u)
				continue;
			for (j = 0; j < (uint32_t)this->buf_group.graph_group[i].plane_cnt; j++) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				hb_mem_flush_buf_with_vaddr((uint64_t)this->buf_group.graph_group[i].virt_addr[j],
					this->buf_group.graph_group[i].size[j]);				
			}
		}
	}
	if (vbuf_group->metadata_en == 1u && meta_info != NULL) {
		hb_com_mem.share_id = meta_info->share_id[HBN_META_PLANE];
		hb_com_mem.phys_addr = meta_info->paddr[HBN_META_PLANE];
		hb_com_mem.size = meta_info->planeSize[HBN_META_PLANE];
		hb_com_mem.flags = vbuf_group->flags;

		ret = hb_mem_import_com_buf(&hb_com_mem, &hb_mem_need);
		if (ret < 0) {
			vpf_err("import_com_buf 0 phys_addr %lx failed ret%d", hb_com_mem.phys_addr, ret);
			return ret;
		}
		this->metadata = hb_mem_need.virt_addr;
	}
	vpf_log("done\n");

	return ret;
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Unmmap buffers of vnode image group
 *
 * @param[in] *this: hbn_vnode_image_group_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
osal_static void buffer_mgr_image_group_unmap(hbn_vnode_image_group_t *this)
{
	int32_t ret;
	uint32_t i;
	hb_mem_common_buf_t hb_com_mem = { 0 };
	hb_mem_graphic_buf_group_t *hb_mem_group;

	if (this == NULL) {
		vpf_err("input image group is null");
		return;
	}

	hb_mem_group = &this->buf_group;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (((uint32_t)1 << i & hb_mem_group->bit_map) == 0u)
			continue;

		if (hb_mem_group->graph_group[i].fd[0] > 0) {
			ret = hb_mem_free_buf(hb_mem_group->graph_group[i].fd[0]);
			if (ret < 0) {
				vpf_err("hb_mem_free_buf %u failed ret%d", i, ret);
				return;
			}
			break;
		}
	}

	if (this->metadata != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = hb_mem_get_com_buf_with_vaddr((uint64_t)this->metadata, &hb_com_mem);
		if (ret < 0) {
			vpf_err("get common buf fail, vaddr=%p\n", this->metadata);
			return;
		}

		ret = hb_mem_free_buf(hb_com_mem.fd);
		if (ret < 0) {
			vpf_err("hb_mem_free_buf failed ret%d", ret);
			return;
		}
	}
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Mmap buffers of vnode image;
 *
 * @param[in] *this: hbn_vnode_image_t instance
 * @param[in] vbuf_group: struct vbuf_group_info instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_image_map(hbn_vnode_image_t *this, struct vbuf_group_info *vbuf_group)
{
	int32_t ret = 0;
	uint32_t i;
	hb_mem_graphic_buf_t hb_mem = { 0 };
	hb_mem_common_buf_t hb_com_mem = { 0 }, hb_mem_need;
	vbuf_attr_t *buf_attr;
	struct vbuf_info *info;

	if (this == NULL) {
		vpf_err("input image is null");
		return -1;
	}
	if (vbuf_group == NULL) {
		vpf_err("input vbuf_group is null");
		return -1;
	}

	if ((vbuf_group->bit_map & 0x1u) == 0u) {
		vpf_err("bit_map(0x%x) is wrong\n", vbuf_group->bit_map);
		return -1;
	}

	info = &vbuf_group->info[0];
	buf_attr = &info->buf_attr;
	for (i = 0; i < buf_attr->planecount; i++) {
		hb_mem.share_id[i] = info->share_id[i];
		hb_mem.phys_addr[i] = info->paddr[i];
		hb_mem.size[i] = info->planeSize[i];

		vpf_log("plane%d %d 0x%llx 0x%llx\n", i, hb_mem.share_id[i], hb_mem.phys_addr[i], hb_mem.size[i]);
	}
	hb_mem.flags = vbuf_group->flags;
	hb_mem.format = buf_attr->format;
	hb_mem.width = (int32_t)buf_attr->width;
	hb_mem.stride = (int32_t)buf_attr->wstride;
	hb_mem.height = (int32_t)buf_attr->height;
	hb_mem.vstride = (int32_t)buf_attr->vstride;
	hb_mem.is_contig = (int32_t)vbuf_group->is_contig;
	hb_mem.plane_cnt = (int32_t)buf_attr->planecount;

	ret = hb_mem_import_graph_buf(&hb_mem, &this->buffer);
	if (ret < 0) {
		vpf_err("hb_mem_import_graph_buf failed ret%d", ret);
		return -1;
	}

	if (((uint64_t)vbuf_group->flags & (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED) != 0u) {
		for (i = 0; i < (uint32_t)this->buffer.plane_cnt; i++) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			hb_mem_flush_buf_with_vaddr((uint64_t)this->buffer.virt_addr[i], this->buffer.size[i]);
		}
	}
	if (vbuf_group->metadata_en == 1u) {
		hb_com_mem.share_id = info->share_id[HBN_META_PLANE];
		hb_com_mem.phys_addr = info->paddr[HBN_META_PLANE];
		hb_com_mem.size = info->planeSize[HBN_META_PLANE];
		hb_com_mem.flags = vbuf_group->flags;

		ret = hb_mem_import_com_buf(&hb_com_mem, &hb_mem_need);
		if (ret < 0) {
			vpf_err("import_com_buf 0 phys_addr %llx failed ret%d", hb_com_mem.phys_addr, ret);
			return ret;
		}
		this->metadata = hb_mem_need.virt_addr;
	}
	vpf_log("done\n");

	return ret;
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Unmmap buffers of vnode image;
 *
 * @param[in] *this: hbn_vnode_image_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
osal_static void buffer_mgr_image_unmap(hbn_vnode_image_t *this)
{
	int32_t ret;
	hb_mem_common_buf_t hb_com_mem = { 0 };

	if (this == NULL) {
		vpf_err("input image group is null");
		return;
	}

	if (this->buffer.fd[0] > 0) {
		ret = hb_mem_free_buf(this->buffer.fd[0]);
		if (ret < 0) {
			vpf_err("hb_mem_free_buf failed ret%d", ret);
			return;
		}
	}

	if (this->metadata != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = hb_mem_get_com_buf_with_vaddr((uint64_t)this->metadata, &hb_com_mem);
		if (ret < 0) {
			vpf_err("get common buf fail, vaddr=%p\n", this->metadata);
			return;
		}

		ret = hb_mem_free_buf(hb_com_mem.fd);
		if (ret < 0) {
			vpf_err("hb_mem_free_buf failed ret%d", ret);
			return;
		}
	}
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Create vnode_buffer_mgr_t instance;
 *
 * @param[in] *this: vnode_buffer_mgr_t instance;
 * @param[in] image_group：image group flag;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
vnode_buffer_mgr_t *vnode_buf_mgr_create(uint32_t buffer_num, int8_t image_group)
{
	vnode_buffer_mgr_t *me = NULL;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	me = (vnode_buffer_mgr_t *)osal_malloc(sizeof(vnode_buffer_mgr_t)); /*PRQA S 5118*/
	if (me == NULL) {
		vpf_err("mgr create failed, malloc failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	memset(me, 0, sizeof(vnode_buffer_mgr_t));
	me->image_group_type = image_group;
	me->num_buffers = buffer_num;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	me->frame_desc = osal_malloc(sizeof(frame_desc_t) * buffer_num);
	if (me->frame_desc == NULL) {
		vpf_err("frame_desc create failed, malloc failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}

	if (image_group == 1) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		me->image_group = osal_malloc(sizeof(hbn_vnode_image_group_t) * buffer_num);
		if (me->image_group == NULL) {
			vpf_err("vnode_image_group create failed, malloc failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err2;
		}
		memset(me->image_group, 0, sizeof(hbn_vnode_image_group_t) * buffer_num);
	} else {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		me->image = osal_malloc(sizeof(hbn_vnode_image_t) * buffer_num);
		if (me->image == NULL) {
			vpf_err("vnode_image_group create failed, malloc failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err2;
		}
		memset(me->image, 0, sizeof(hbn_vnode_image_t) * buffer_num);
	}

	vpm_hb_mem_init();

	vpf_log("buffer_num %d\n", buffer_num);
	return me;

err2:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(me->frame_desc);
err1:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(me);
err:
	return NULL;
}

/**
 * @NO{S09E05C02}
 * @ASIL{B}
 * @brief Destroy vnode_buffer_mgr_t instance;
 *
 * @param[in] *this: vnode_buffer_mgr_t instance
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01, SYSSW_V_HIS_VOCF_01
void vnode_buf_mgr_destroy(vnode_buffer_mgr_t *this)
{
	uint32_t i;

	if (this != NULL) {
		if (this->image_group != NULL) {
			for (i = 0; i < this->num_buffers; i++)
				buffer_mgr_image_group_unmap(&this->image_group[i]);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(this->image_group);
		}

		if (this->image != NULL) {
			for (i = 0; i < this->num_buffers; i++)
				buffer_mgr_image_unmap(&this->image[i]);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(this->image);
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(this->frame_desc);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(this);
		this = NULL;
		vpm_hb_mem_deinit();
	}
}
