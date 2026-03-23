//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <stdbool.h>
#include <hb_vdsp_mgr.h>
#include "vdsp_rb_tree_op.h"
#include "../vdsp_internal.h"

#if defined LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG 							"[VDSP_RBTREE_OP]"

int32_t vdsp_rbtree_create_com_node(vdsp_tree_node_t ** rbnode,
    uint64_t iova_base, uint64_t va, uint64_t size, hb_mem_common_buf_t * buf, uint32_t flag)
{
	int32_t ret = 0;
	vdsp_tree_node_t *new_node;

	if (rbnode == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL rbnode.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}
	if (buf == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL buf.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	new_node = (vdsp_tree_node_t *) malloc(sizeof(vdsp_tree_node_t));/* PRQA S 5118,2707 */
	if (new_node == NULL) {
		VDSP_ALOGE("<%s:%d> Fail to allocate tree node.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->buf_fd = buf->fd;
	new_node->buf_share_id = buf->share_id;
	new_node->virt_addr = va;
	new_node->iova_base = iova_base;
	new_node->size = size;
	new_node->type = HB_MEM_BUFFER_TYPE_COMMON;
	new_node->buf.com_buf = *buf;
	new_node->flag = flag;

	*rbnode =  new_node;

	return ret;
}

int32_t vdsp_rbtree_create_graph_node(vdsp_tree_node_t ** rbnode,
    uint64_t iova_base, uint64_t va, uint64_t size, hb_mem_graphic_buf_t * buf, int32_t idx, uint32_t flag)
{
	int32_t ret = 0;
	vdsp_tree_node_t *new_node;

	if (rbnode == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL rbnode.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}
	if (buf == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL buf.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	new_node = (vdsp_tree_node_t *) malloc(sizeof(vdsp_tree_node_t));/* PRQA S 2707,5118 */
	if (new_node == NULL) {
		VDSP_ALOGE("<%s:%d> Fail to allocate tree node.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_node, 0x00, sizeof(*new_node));

	new_node->buf_fd = buf->fd[(0 == buf->is_contig) ? idx : 0];
	new_node->buf_share_id = buf->share_id[(0 == buf->is_contig) ? idx : 0];
	new_node->virt_addr = va;
	new_node->iova_base = iova_base;
	new_node->size = size;
	new_node->type = HB_MEM_BUFFER_TYPE_GRAPHIC;
	new_node->plane_idx = idx;
	new_node->buf.graph_buf = *buf;
	new_node->flag = flag;

	*rbnode =  new_node;

	return ret;
}

int32_t vdsp_rbtree_destroy_node(vdsp_tree_node_t *rbnode)
{
	int32_t ret = 0;

	if (rbnode == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL rbnode.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}

	(void)memset(rbnode, 0x00, sizeof(*rbnode));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(rbnode);/* PRQA S 5118 */

	return ret;
}

static vdsp_tree_node_t *to_vdsp_tree_node_t(struct vdsp_rb_node *rbnode)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(rbnode, vdsp_tree_node_t, vdsprbnode);/* PRQA S 2810,3305,0311 */
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
vdsp_tree_node_t * vdsp_rbtree_search_node_with_fd(vdsp_rb_tree_root_t *root, int32_t fdmem)
{
	struct vdsp_rb_node *rbnode;
	vdsp_tree_node_t *data;

	if (root == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL root.\n", __FUNCTION__, __LINE__);
		return NULL;
	}

	rbnode = root->vdsp_rb_root_node;

	while (rbnode != NULL) {
		data = to_vdsp_tree_node_t(rbnode);
		if (fdmem < data->buf_fd) {
			rbnode = rbnode->rb_left;
		} else if (fdmem > data->buf_fd) {
			rbnode = rbnode->rb_right;
		} else {
			return data;
		}
	}

	return NULL;
}

static uint64_t p_to_uint64_t(uint8_t *p)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return (uint64_t)p;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static bool get_start_end_virt(vdsp_tree_node_t *data, uint64_t *start_virt, uint64_t *end_virt)
{
	if ((data->plane_idx < 0) || (data->plane_idx >= data->buf.graph_buf.plane_cnt)) {
		VDSP_ALOGE("<%s:%d> Invalid plane idx %d. Should be [0, %d).\n",
			__FUNCTION__, __LINE__,
		data->plane_idx, data->buf.graph_buf.plane_cnt);
		return false;
	}
	if ((data->buf.graph_buf.is_contig != 0) && (data->plane_idx != 0)) {
		VDSP_ALOGE("<%s:%d> Invalid plane idx %d, plane cnt %d. Should be 0 for contiguous memory.\n",
			__FUNCTION__, __LINE__,
		data->plane_idx, data->buf.graph_buf.plane_cnt);
		return false;
	}

	uint64_t size = data->buf.graph_buf.size[data->plane_idx];
	if (data->buf.graph_buf.is_contig != 0) {
		size = data->buf.graph_buf.size[0] + data->buf.graph_buf.size[1] + data->buf.graph_buf.size[2];
	}

	*start_virt = p_to_uint64_t(data->buf.graph_buf.virt_addr[data->plane_idx]);
	*end_virt = p_to_uint64_t(&data->buf.graph_buf.virt_addr[data->plane_idx][size]);

	return true;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
vdsp_tree_node_t * vdsp_rbtree_search_node_with_vaddr(vdsp_rb_tree_root_t *root,
						uint64_t virt_addr)
{
	struct vdsp_rb_node *rbnode;
	vdsp_tree_node_t *data = NULL;
	uint64_t start_virt, end_virt;

	if (root == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL root.\n", __FUNCTION__, __LINE__);
		return NULL;
	}

	rbnode = root->vdsp_rb_root_node;

	while (rbnode != NULL) {
		data = to_vdsp_tree_node_t(rbnode);
		if (data->type == HB_MEM_BUFFER_TYPE_COMMON) {
			start_virt = p_to_uint64_t(data->buf.com_buf.virt_addr);
			end_virt = p_to_uint64_t(&data->buf.com_buf.virt_addr[data->buf.com_buf.size]);
		} else if (data->type == HB_MEM_BUFFER_TYPE_GRAPHIC) {
			if (!get_start_end_virt(data, &start_virt, &end_virt)) {
				return NULL;
			}
		} else {
			VDSP_ALOGE("<%s:%d> Invalid node type %d. Ignore it.\n",
				__FUNCTION__, __LINE__, data->type);
			return NULL;
		}

		if (virt_addr < start_virt) {
			rbnode = rbnode->rb_left;
		} else if (virt_addr >= end_virt) {
			rbnode = rbnode->rb_right;
		} else {
			break;
		}
	}

	return data;
}

int32_t vdsp_rbtree_insert_node(vdsp_rb_tree_root_t *root, vdsp_tree_node_t * rbnode)
{
	struct vdsp_rb_node **new, *parent = NULL;
	vdsp_tree_node_t *data;

	if (root == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL root.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}
	if (rbnode == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL rbnode.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}

	new = &(root->vdsp_rb_root_node);

	/* Figure out where to put new node */
	while (*new != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		data = container_of(*new, vdsp_tree_node_t, vdsprbnode);/* PRQA S 2810,3305,0311 */

		parent = *new;
		if (rbnode->buf_fd < data->buf_fd) {
			new = &((*new)->rb_left);
		} else if (rbnode->buf_fd > data->buf_fd) {
			new = &((*new)->rb_right);
		} else {
			VDSP_ALOGE("<%s:%d> Same buf_fd %d in the rbnode tree.\n",
				__FUNCTION__, __LINE__, rbnode->buf_fd);
			return HB_VDSP_PARAM_INVALID;
		}
	}

	/* Add new node and rebalance tree. */
	vdsp_rb_link_node(&rbnode->vdsprbnode, parent, new);
	vdsp_rb_insert_color(&rbnode->vdsprbnode, root);
	rbnode->ref_cnt = 1;

	return 0;
}

int32_t vdsp_rbtree_erase_node(vdsp_rb_tree_root_t *root, vdsp_tree_node_t * rbnode)
{
	if (root == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL root.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}
	if (rbnode == NULL) {
		VDSP_ALOGE("<%s:%d> Invalid NULL rbnode.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_PARAM_INVALID;
	}

	rbnode->ref_cnt = 0;
	vdsp_rb_erase(&rbnode->vdsprbnode, root);

	return 0;
}

// node va mapping related operation
static struct vdsp_mapping_info_node_t *to_vdsp_mapping_info_node_t(struct vdsp_rb_node *rbnode)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	return container_of(rbnode, struct vdsp_mapping_info_node_t, vdsprbnode);/* PRQA S 2810,3305,0311 */
}

static
struct vdsp_mapping_info_node_t *vdsp_node_get_mapping_info_with_va(vdsp_tree_node_t *tree_node, uint64_t va)
{
	vdsp_rb_tree_root_t *root = &tree_node->vdsp_mapping_info_node_rbroot;
	struct vdsp_mapping_info_node_t *data = NULL;

	struct vdsp_rb_node *rbnode;
	rbnode = root->vdsp_rb_root_node;

	while (rbnode != NULL) {
		data = to_vdsp_mapping_info_node_t(rbnode);
		if (va < data->va) {
			rbnode = rbnode->rb_left;
		} else if (va > data->va) {
			rbnode = rbnode->rb_right;
		} else {
			return data;
		}
	}

	return NULL;
}

static
int32_t vdsp_node_insert_mapping_info(vdsp_tree_node_t *tree_node, uint64_t va)
{
	int32_t ret = 0;
	struct vdsp_mapping_info_node_t *data, *mapping_info_node;
	struct vdsp_rb_node **node, *parent = NULL;

	node = &(tree_node->vdsp_mapping_info_node_rbroot.vdsp_rb_root_node);

	/* Figure out where to put new node */
	while (*node != NULL) {
		data = to_vdsp_mapping_info_node_t(*node);
		parent = *node;
		if (va < data->va) {
			node = &((*node)->rb_left);
		} else if (va > data->va) {
			node = &((*node)->rb_right);
		} else {
			VDSP_ALOGE("va:0x%lx already in rbnode tree:%p\n", va, &tree_node->vdsp_mapping_info_node_rbroot);
			return HB_VDSP_PARAM_INVALID;
		}
	}

	// create node
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	mapping_info_node = (struct vdsp_mapping_info_node_t *)malloc(sizeof(struct vdsp_mapping_info_node_t));
	if (NULL == mapping_info_node) {
		VDSP_ALOGE("<%s:%d> Fail to allocate tree node.\n", __FUNCTION__, __LINE__);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}
	memset(mapping_info_node, 0, sizeof(*mapping_info_node));
	mapping_info_node->va = va;
	mapping_info_node->va_map_cnt = 1;

	/* Add new node and rebalance tree. */
	vdsp_rb_link_node(&mapping_info_node->vdsprbnode, parent, node);
	vdsp_rb_insert_color(&mapping_info_node->vdsprbnode, &tree_node->vdsp_mapping_info_node_rbroot);

	return ret;
}

int32_t vdsp_node_add_mapping_info(vdsp_tree_node_t *tree_node, uint64_t va)
{
	int32_t ret = 0;
	struct vdsp_mapping_info_node_t *data;

	data = vdsp_node_get_mapping_info_with_va(tree_node, va);
	if (NULL != data) {
		data->va_map_cnt++;
	} else {
		ret = vdsp_node_insert_mapping_info(tree_node, va);
	}

	return ret;
}

int32_t vdsp_node_remove_mapping_info(vdsp_tree_node_t *tree_node, uint64_t va)
{
	int32_t ret = 0;
	struct vdsp_mapping_info_node_t *data;

	data = vdsp_node_get_mapping_info_with_va(tree_node, va);
	if (NULL != data) {
		data->va_map_cnt--;
		if (0 == data->va_map_cnt) {
			vdsp_rb_erase(&data->vdsprbnode, &tree_node->vdsp_mapping_info_node_rbroot);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(data);
		}
	} else {
		VDSP_ALOGE("find va:0x%lx fail in rbnode tree:%p\n", va, &tree_node->vdsp_mapping_info_node_rbroot);
		return HB_VDSP_PARAM_INVALID;
	}

	return ret;
}
