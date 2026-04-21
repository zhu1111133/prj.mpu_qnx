//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef VDSP_RB_TREE_OP_H
#define VDSP_RB_TREE_OP_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdlib.h>
#include <string.h>
#include <log.h>
#include "rb_tree.h"

/**
 * @enum vdsp_buf_flag_t
 * @brief Define the buffer flag
 * @NO{S05E06C01U}
 */
typedef enum vdsp_buf_flag_t {
	VDSP_BUF_FLAG_ALLOC = 1U,	/**< vdsp buf flag for alloc */
	VDSP_BUF_FLAG_JUST_MAP = 2U,	/**< vdsp buf flag for map */
	VDSP_BUF_FLAG_MAX = 3U,	/**< the buffer type max index*/
} vdsp_buf_flag_t;

typedef struct vdsp_mapping_info_node_t {
    struct vdsp_rb_node vdsprbnode;
    uint64_t va;
    // uint64_t size;  /**< only care for va */
    int32_t va_map_cnt;
} vdsp_mapping_info_node;

typedef struct vdsp_tree_node_t {
    struct vdsp_rb_node vdsprbnode;
    struct vdsp_rb_tree_root_t vdsp_mapping_info_node_rbroot;
    int32_t buf_fd;
    int32_t buf_share_id;
    uint32_t flag;
    uint64_t size;       /**< store size when insert this node(from first map) */
    uint64_t virt_addr;  /**< store va when insert this node(from first map) */
    uint64_t iova_base;  /**< buf block vdsp va */
    int32_t plane_idx;
    hb_mem_buffer_type_t type;
    union {
        hb_mem_common_buf_t com_buf;
        hb_mem_graphic_buf_t graph_buf;
    } buf;
    int32_t ref_cnt;
} vdsp_tree_node_t;

int32_t vdsp_rbtree_create_com_node(vdsp_tree_node_t ** rbnode,
    uint64_t iova_base, uint64_t va, uint64_t size, hb_mem_common_buf_t * buf, uint32_t flag);
int32_t vdsp_rbtree_create_graph_node(vdsp_tree_node_t ** rbnode,
    uint64_t iova_base, uint64_t va, uint64_t size, hb_mem_graphic_buf_t * buf, int32_t idx, uint32_t flag);
int32_t vdsp_rbtree_destroy_node(vdsp_tree_node_t *rbnode);
vdsp_tree_node_t * vdsp_rbtree_search_node_with_fd(vdsp_rb_tree_root_t *root, int32_t fd);
vdsp_tree_node_t * vdsp_rbtree_search_node_with_vaddr(vdsp_rb_tree_root_t *root,
						uint64_t virt_addr);
int32_t vdsp_rbtree_insert_node(vdsp_rb_tree_root_t *root, vdsp_tree_node_t * rbnode);
int32_t vdsp_rbtree_erase_node(vdsp_rb_tree_root_t *root, vdsp_tree_node_t * rbnode);

// mapping info
int32_t vdsp_node_add_mapping_info(vdsp_tree_node_t *rbnode, uint64_t va);
int32_t vdsp_node_remove_mapping_info(vdsp_tree_node_t *rbnode, uint64_t va);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* VDSP_RB_TREE_OP_H */
