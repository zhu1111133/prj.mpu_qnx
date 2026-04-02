//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdlib.h>
#include <string.h>
#include "hb_mem_err.h"
#include "hb_mem_manager.h"
#include "mem_tree_node.h"
#include "mem_rb_tree.h"
#include "mem_log.h"

#define TAG "[TREE_NODE]"

int32_t mem_create_com_mem_fd_node(mem_tree_mem_node_t ** node, int32_t fd, hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 5118,2707 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->fd = fd;
	new_node->plane_idx = 0;
	new_node->type = HB_MEM_BUF_TYPE_COMMON;
	new_node->buf.com_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;
	__sync_fetch_and_add(&new_node->user_ref_cnt, 1);

	*node =  new_node;

	return ret;
}

int32_t mem_create_graph_mem_fd_node(mem_tree_mem_node_t ** node, int32_t fd,
			int32_t idx, hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((idx < 0) || (idx >= buf->plane_cnt)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf idx %d. Should be [0, %d).\n",
			TAG, __FUNCTION__, __LINE__, idx, buf->plane_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->fd = fd;
	new_node->vaddr = 0;
	new_node->plane_idx = idx;
	new_node->type = HB_MEM_BUF_TYPE_GRAPHIC;
	new_node->buf.graph_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;
	__sync_fetch_and_add(&new_node->user_ref_cnt, 1);

	*node =  new_node;

	return ret;
}

int32_t mem_create_com_mem_vaddr_node(mem_tree_mem_node_t ** node, uint64_t vaddr, hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->vaddr = vaddr;
	new_node->fd = -1;
	new_node->plane_idx = 0;
	new_node->type = HB_MEM_BUF_TYPE_COMMON;
	new_node->buf.com_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;
	__sync_fetch_and_add(&new_node->user_ref_cnt, 1);

	*node =  new_node;

	return ret;
}

int32_t mem_create_graph_mem_vaddr_node(mem_tree_mem_node_t ** node, uint64_t vaddr,
			int32_t idx, hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((idx < 0) || (idx >= buf->plane_cnt)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf idx %d. Should be [0, %d).\n",
			TAG, __FUNCTION__, __LINE__, idx, buf->plane_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->vaddr = vaddr;
	new_node->fd = -1;
	new_node->plane_idx = idx;
	new_node->type = HB_MEM_BUF_TYPE_GRAPHIC;
	new_node->buf.graph_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;
	__sync_fetch_and_add(&new_node->user_ref_cnt, 1);

	*node =  new_node;

	return ret;
}

int32_t mem_create_com_mem_mmap_node(mem_tree_mem_node_t ** node, int32_t fd, hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->fd = fd;
	new_node->plane_idx = 0;
	new_node->type = HB_MEM_BUF_TYPE_COMMON;
	new_node->buf.com_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;

	*node =  new_node;

	return ret;
}

int32_t mem_create_graph_mem_mmap_node(mem_tree_mem_node_t ** node, int32_t fd,
			int32_t idx, hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((idx < 0) || (idx >= buf->plane_cnt)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf idx %d. Should be [0, %d).\n",
			TAG, __FUNCTION__, __LINE__, idx, buf->plane_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->fd = fd;
	new_node->vaddr = 0;
	new_node->plane_idx = idx;
	new_node->type = HB_MEM_BUF_TYPE_GRAPHIC;
	new_node->buf.graph_buf = *buf;
	new_node->group_data = NULL;
	new_node->group_id = -1;

	*node =  new_node;

	return ret;
}

int32_t mem_create_graph_mem_groupid_node(mem_tree_mem_node_t ** node, int32_t groupid,
					  hb_mem_graphic_buf_group_t * buf)
{
	int32_t ret = 0;
	uint32_t i;
	mem_tree_mem_node_t *new_node;
	uint32_t bitmap;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	bitmap = buf->bit_map;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_mem_node_t *) malloc(sizeof(mem_tree_mem_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate tree node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node->group_data = (group_buffer_data_t *) malloc(sizeof(group_buffer_data_t));
	if (new_node->group_data == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate group data.\n", TAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(new_node);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node->group_data, 0x00, sizeof(group_buffer_data_t));

	new_node->fd = 0;
	new_node->vaddr = 0;
	new_node->plane_idx = 0;
	new_node->type = HB_MEM_BUF_TYPE_GRAPHIC_GROUP;
	new_node->group_id = groupid;

	//record graphic buffer information
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF_NUM; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			new_node->group_data->fd[i] = buf->graph_group[i].fd[0];
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			new_node->group_data->vaddr[i] = (uint64_t)buf->graph_group[i].virt_addr[0];
		}
	}
	new_node->group_data->bitmap = bitmap;

	*node =  new_node;

	return ret;
}


int32_t mem_destroy_mem_node(mem_tree_mem_node_t *node)
{
	int32_t ret = 0;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (node->group_data != NULL) {
		(void)memset(node->group_data, 0x00, sizeof(*node->group_data));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(node->group_data);
	}

	(void)memset(node, 0x00, sizeof(*node));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(node);/* PRQA S 5118 */

	return ret;
}

mem_tree_mem_node_t * mem_search_mem_node_with_fd(hbmem_tree_root_t *root,
					int32_t fd)
{
	struct hbmem_rb_node *node;
	mem_tree_mem_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	node = root->hbmem_rb_node;

	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(node, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Check mem node with fd %d, target is %d.\n",
			TAG, __FUNCTION__, __LINE__, data->fd, fd);
#endif
		if (fd < data->fd) {
			node = node->rb_left;
		} else if (fd > data->fd) {
			node = node->rb_right;
		} else {
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Find mem node with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, data->fd);
#endif
			return data;
		}
	}

	return NULL;
}

mem_tree_mem_node_t * mem_search_mem_node_with_vaddr(hbmem_tree_root_t *root,
						uint64_t virt_addr)
{
	struct hbmem_rb_node *node;
	mem_tree_mem_node_t *data = NULL;
	uint64_t start_virt, end_virt;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	node = root->hbmem_rb_node;

	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(node, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */
		if (data->type == HB_MEM_BUF_TYPE_COMMON) {
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Check common node with vaddr 0x%llx, target is 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, data->buf.com_buf.virt_addr, virt_addr);
#endif
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (virt_addr < (uint64_t)data->buf.com_buf.virt_addr) {
				node = node->rb_left;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			} else if (virt_addr >= ((uint64_t)data->buf.com_buf.virt_addr + data->buf.com_buf.size)) {
				node = node->rb_right;
			} else {
#ifdef CONFIG_HBMEM_DEBUG
				MEMLOG(TRACE, "%s <%s:%d> Find common node with virtual address 0x%llx, size %llu.\n",
					TAG, __FUNCTION__, __LINE__,
					data->buf.com_buf.virt_addr, data->buf.com_buf.size);
#endif
				return data;
			}
		} else if (data->type == HB_MEM_BUF_TYPE_GRAPHIC) {
			if ((data->plane_idx < 0) || (data->plane_idx >= data->buf.graph_buf.plane_cnt)) {
				MEMLOG(ERR, "%s <%s:%d> Invalid plane idx %d. Should be [0, %d).\n",
					TAG, __FUNCTION__, __LINE__,
				data->plane_idx, data->buf.graph_buf.plane_cnt);
				return NULL;
			}
#ifdef CONFIG_HBMEM_DEBUG
			MEMLOG(TRACE, "%s <%s:%d> Check graphic node with vaddr 0x%llx, target is 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__,
				data->buf.graph_buf.virt_addr[data->plane_idx], virt_addr);
#endif
			if ((data->buf.graph_buf.is_contig != 0) && (data->plane_idx != 0)) {
				MEMLOG(ERR, "%s <%s:%d> Invalid plane idx %d, plane cnt %d. Should be 0 for contiguous memory.\n",
					TAG, __FUNCTION__, __LINE__,
				data->plane_idx, data->buf.graph_buf.plane_cnt);
				return NULL;
			} else if (data->buf.graph_buf.is_contig != 0) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				start_virt = (uint64_t)data->buf.graph_buf.virt_addr[data->plane_idx];
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				end_virt = ((uint64_t)data->buf.graph_buf.virt_addr[data->plane_idx] +
					data->buf.graph_buf.size[0] + data->buf.graph_buf.size[1] +
					data->buf.graph_buf.size[2]);
			} else {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				start_virt = (uint64_t)data->buf.graph_buf.virt_addr[data->plane_idx];
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				end_virt = ((uint64_t)data->buf.graph_buf.virt_addr[data->plane_idx] +
					data->buf.graph_buf.size[data->plane_idx]);
			}
			if (virt_addr < start_virt) {
				node = node->rb_left;
			} else if (virt_addr >= end_virt) {
				node = node->rb_right;
			} else {
#ifdef CONFIG_HBMEM_DEBUG
				MEMLOG(TRACE, "%s <%s:%d> Find graphic node with virtual address 0x%llx, size %llu.\n",
					TAG, __FUNCTION__, __LINE__,
					data->buf.graph_buf.virt_addr[data->plane_idx], data->buf.graph_buf.size[data->plane_idx]);
#endif
				return data;
			}
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid node type %d. Ignore it.\n",
				TAG, __FUNCTION__, __LINE__, data->type);
			return NULL;
		}
	}

	return NULL;
}

mem_tree_mem_node_t * mem_search_mem_node_with_groupid(struct hbmem_tree_root_t *root,
							int32_t groupid)
{
	struct hbmem_rb_node *node;
	mem_tree_mem_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	node = root->hbmem_rb_node;

	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(node, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Check mem node with groupid %d, target is %d.\n",
			TAG, __FUNCTION__, __LINE__, data->group_id, groupid);
#endif
		if (groupid < data->group_id) {
			node = node->rb_left;
		} else if (groupid > data->group_id) {
			node = node->rb_right;
		} else {
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Find mem node with groupid %d.\n",
			TAG, __FUNCTION__, __LINE__, data->group_id);
#endif
			return data;
		}
	}

	return NULL;
}

int32_t mem_insert_mem_fd_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node)
{
	struct hbmem_rb_node **new, *parent = NULL;
	mem_tree_mem_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new = &(root->hbmem_rb_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(*new, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (node->fd < data->fd) {
			new = &((*new)->rb_left);
		} else if (node->fd > data->fd) {
			new = &((*new)->rb_right);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Same fd %d in the node tree.\n",
				TAG, __FUNCTION__, __LINE__, node->fd);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	/* Add new node and rebalance tree. */
	hbmem_rb_link_node(&node->node, parent, new);
	hbmem_rb_insert_color(&node->node, root);

	return 0;
}

int32_t mem_insert_mem_vaddr_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node)
{
	struct hbmem_rb_node **new, *parent = NULL;
	mem_tree_mem_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new = &(root->hbmem_rb_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(*new, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (node->vaddr < data->vaddr) {
			new = &((*new)->rb_left);
		} else if (node->vaddr > data->vaddr) {
			new = &((*new)->rb_right);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Same vaddr 0x%llx in the node tree.\n",
				TAG, __FUNCTION__, __LINE__, node->vaddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	/* Add new node and rebalance tree. */
	hbmem_rb_link_node(&node->node, parent, new);
	hbmem_rb_insert_color(&node->node, root);

	return 0;
}

int32_t mem_insert_mem_groupid_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node)
{
	struct hbmem_rb_node **new, *parent = NULL;
	mem_tree_mem_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new = &(root->hbmem_rb_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(*new, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (node->group_id < data->group_id) {
			new = &((*new)->rb_left);
		} else if (node->group_id > data->group_id) {
			new = &((*new)->rb_right);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Same group_id 0x%d in the node tree.\n",
				TAG, __FUNCTION__, __LINE__, node->group_id);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	/* Add new node and rebalance tree. */
	hbmem_rb_link_node(&node->node, parent, new);
	hbmem_rb_insert_color(&node->node, root);

	return 0;
}

int32_t mem_erase_mem_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node)
{
	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	hbmem_rb_erase(&node->node, root);

	return 0;
}

int32_t mem_create_queue_node(mem_tree_queue_node_t ** node,
			uint64_t vaddr, mem_queue_mgr_t * mgr)
{
	int32_t ret = 0;
	mem_tree_queue_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (mgr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ctx.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_queue_node_t *) malloc(sizeof(mem_tree_queue_node_t));/* PRQA S 5118,2707 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate queue node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->vaddr = vaddr;
	new_node->mgr = mgr;
	*node = new_node;

	return ret;
}

int32_t mem_destroy_queue_node(mem_tree_queue_node_t *node)
{
	int32_t ret = 0;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)memset(node, 0x00, sizeof(*node));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(node);/* PRQA S 5118 */

	return ret;
}

mem_tree_queue_node_t * mem_search_queue_node_with_vaddr(hbmem_tree_root_t *root, uint64_t vaddr)
{
	struct hbmem_rb_node *node;
	mem_tree_queue_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	node = root->hbmem_rb_node;

	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(node, mem_tree_queue_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Check queue node with data 0x%llx, target is 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, data->vaddr, vaddr);
#endif

		if (vaddr < data->vaddr) {
			node = node->rb_left;
		} else if (vaddr > data->vaddr) {
			node = node->rb_right;
		} else {
#ifdef CONFIG_HBMEM_DEBUG
			MEMLOG(TRACE, "%s <%s:%d> Find queue node with vaddr 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__, data->vaddr);
#endif
			return data;
		}
	}

	return NULL;
}
int32_t mem_insert_queue_node(hbmem_tree_root_t *root, mem_tree_queue_node_t * node)
{
	struct hbmem_rb_node **new, *parent = NULL;
	mem_tree_queue_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new = &(root->hbmem_rb_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(*new, mem_tree_queue_node_t, node);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (node->vaddr < data->vaddr) {
			new = &((*new)->rb_left);
		} else if (node->vaddr > data->vaddr) {
			new = &((*new)->rb_right);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Same vaddr 0x%llx in the node tree.\n",
				TAG, __FUNCTION__, __LINE__, node->vaddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	/* Add new node and rebalance tree. */
	hbmem_rb_link_node(&node->node, parent, new);
	hbmem_rb_insert_color(&node->node, root);

	return 0;
}

int32_t mem_erase_queue_node(hbmem_tree_root_t *root, mem_tree_queue_node_t * node)
{
	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	hbmem_rb_erase(&node->node, root);

	return 0;
}

int32_t mem_create_pool_node(mem_tree_pool_node_t ** node,
			int32_t fd, mem_pool_mgr_t * mgr)
{
	int32_t ret = 0;
	mem_tree_pool_node_t *new_node;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (mgr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ctx.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_node = (mem_tree_pool_node_t *) malloc(sizeof(mem_tree_pool_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate pool node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->fd = fd;
	new_node->mgr = mgr;
	*node = new_node;

	return ret;
}

int32_t mem_destroy_pool_node(mem_tree_pool_node_t *node)
{
	int32_t ret = 0;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)memset(node, 0x00, sizeof(*node));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(node);/* PRQA S 5118 */

	return ret;
}

mem_tree_pool_node_t * mem_search_pool_node_with_fd(hbmem_tree_root_t *root, int32_t fd)
{
	struct hbmem_rb_node *node;
	mem_tree_pool_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	node = root->hbmem_rb_node;

	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(node, mem_tree_pool_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Check pool node with fd %d, target is %d.\n",
			TAG, __FUNCTION__, __LINE__, data->fd, fd);
#endif

		if (fd < data->fd) {
			node = node->rb_left;
		} else if (fd > data->fd) {
			node = node->rb_right;
		} else {
#ifdef CONFIG_HBMEM_DEBUG
		MEMLOG(TRACE, "%s <%s:%d> Find pool node with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, data->fd);
#endif
			return data;
		}
	}

	return NULL;
}

int32_t mem_insert_pool_node(hbmem_tree_root_t *root, mem_tree_pool_node_t * node)
{
	struct hbmem_rb_node **new, *parent = NULL;
	mem_tree_pool_node_t *data;

	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	new = &(root->hbmem_rb_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		data = container_of(*new, mem_tree_pool_node_t, node);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (node->fd < data->fd) {
			new = &((*new)->rb_left);
		} else if (node->fd > data->fd) {
			new = &((*new)->rb_right);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Same fd %d in the node tree.\n",
				TAG, __FUNCTION__, __LINE__, node->fd);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}

	/* Add new node and rebalance tree. */
	hbmem_rb_link_node(&node->node, parent, new);
	hbmem_rb_insert_color(&node->node, root);

	return 0;
}

int32_t mem_erase_pool_node(hbmem_tree_root_t *root, mem_tree_pool_node_t * node)
{
	if (root == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL root.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	hbmem_rb_erase(&node->node, root);

	return 0;
}
