//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_ALLOCATOR_H
#define HB_MEM_ALLOCATOR_H

#include "mem_allocator/mem_allocator_osal.h"
#include "hb_mem_manager.h"
#include "utils/mem_tree_node.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	int32_t hb_mem_free_mem_node_tree(mem_manager_ctx_t * ctx);
	int32_t mem_insert_com_buf_fd_tree(mem_manager_ctx_t * ctx,
					hb_mem_common_buf_t * buf,
					mem_osal_alloc_handle_t priv_handle,
					mem_tree_mem_node_t **node);
	int32_t mem_insert_com_buf_vaddr_tree(mem_manager_ctx_t * ctx,
					hb_mem_common_buf_t * buf,
					mem_osal_alloc_handle_t priv_handle,
					mem_tree_mem_node_t **node);
	int32_t mem_insert_com_buf_mmap_tree(mem_manager_ctx_t * ctx,
				hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle,
				mem_tree_mem_node_t **node);
	int32_t mem_erase_tree_node(hbmem_tree_root_t * tree_root,
					mem_tree_mem_node_t *node);
	int32_t mem_insert_graph_buf_groupid_tree(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t * buf,
					mem_tree_mem_node_t **back_node);
	int32_t mem_insert_groupid_to_graph_buf_node(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t * buf);
	int32_t hb_mem_alloc_com_buf_with_lable(uint64_t size, int64_t flags, const char * lable,
				hb_mem_common_buf_t * buf);

	int32_t mem_get_vaddr_info(mem_manager_ctx_t * ctx, uint64_t virt_addr, uint64_t *buf_size,
				mem_osal_alloc_handle_t *buf_handle, uint8_t **start_virt_addr, uint64_t *phys_addr,
				int64_t *flags);

	int32_t mem_try_alloc_com_buf_locked(mem_manager_ctx_t * ctx,
				uint64_t size, int64_t flags, const char * lable, hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t * handle);
	int32_t mem_try_free_buf_locked(mem_manager_ctx_t * ctx, int32_t fd);
	int32_t mem_try_get_graph_buf_group_locked(mem_manager_ctx_t *ctx, int32_t fd,
					hb_mem_graphic_buf_group_t *buf_group);
	int32_t mem_try_get_graph_buf_group_with_vaddr_locked(mem_manager_ctx_t *ctx, uint64_t virt_addr,
							hb_mem_graphic_buf_group_t *buf_group);
	int32_t mem_try_free_graph_buf_group_lock(mem_manager_ctx_t * ctx,
			hb_mem_graphic_buf_group_t * buf_group, uint32_t max_index);
	int32_t mem_try_insert_graph_buf_node(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_t * out_buf,
					mem_osal_alloc_handle_t priv_handle0,
					mem_osal_alloc_handle_t priv_handle1,
					mem_osal_alloc_handle_t priv_handle2);
	int32_t mem_get_graph_buf_group_nolock(mem_manager_ctx_t *ctx, mem_tree_mem_node_t *group_node,
						hb_mem_graphic_buf_group_t *buf_group);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_ALLOCATOR_H */
