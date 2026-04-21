//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_TREE_NODE_H
#define HB_MEM_TREE_NODE_H

#include "mem_queue/mem_data_queue.h"
#include "mem_pool/mem_pool_allocator.h"

#define TREE_NODE_LABLE_LEN 16
#define DEFAULT_TREE_NODE_LABLE "hbmem_dft"
#define MAX_GRAPHIC_BUF_NUM 3
#define HB_MEM_MAXIMUM_GRAPH_BUF_NUM 8

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

	/**
	* Define the buffer type.
	**/
	typedef enum hb_mem_buf_type_t {
		/* buffer type for common buffer */
		HB_MEM_BUF_TYPE_COMMON,
		/* buffer type for graphic buffer */
		HB_MEM_BUF_TYPE_GRAPHIC,
		HB_MEM_BUF_TYPE_GRAPHIC_GROUP,
		HB_MEM_BUF_TYPE_MAX,
	} hb_mem_buf_type_t;

	typedef struct group_buffer_data_t {
		uint32_t bitmap;
		int32_t fd[HB_MEM_MAXIMUM_GRAPH_BUF_NUM];
		uint64_t vaddr[HB_MEM_MAXIMUM_GRAPH_BUF_NUM];
		volatile int32_t ref_cnt;
	} group_buffer_data_t;

	/**
	* Define the descriptor of sharable buffer.
	**/
	typedef struct hb_mem_buf_t {
	/**
	 * Buffer type.
	 * @hb_mem_buf_type_t
	 */
		hb_mem_buf_type_t type;
		union {
	/**
	 * Common buffer.
	 * @hb_mem_common_buf_t
	 */
			hb_mem_common_buf_t com_buf;
	/**
	 * Graphic buffer.
	 * @hb_mem_graphic_buf_t
	 */
			hb_mem_graphic_buf_t graph_buf;
		} buf;
		uint64_t priv_data;
	} hb_mem_buf_t;

	typedef struct mem_tree_mem_node_t {
		struct hbmem_rb_node node;
		char label[TREE_NODE_LABLE_LEN];
		int32_t fd;
		int32_t plane_idx;
		uint64_t vaddr;
		uint64_t priv_handle;
		hb_mem_buf_type_t type;
		union {
			hb_mem_common_buf_t com_buf;
			hb_mem_graphic_buf_t graph_buf;
		} buf;
		int32_t group_id;
		struct group_buffer_data_t *group_data;
		volatile int32_t user_ref_cnt;
	} mem_tree_mem_node_t;

	typedef struct mem_queue_mgr_t {
		uint64_t unique_id;
		mem_array_t array;
		pthread_mutex_t lock;
		pthread_mutexattr_t lock_attr;
		pthread_cond_t freeq_cond;
		pthread_cond_t queuedq_cond;
		pthread_condattr_t cond_attr;
		mem_queue_t *free_queue;
		mem_queue_t *queued_queue;
		volatile int32_t ref_cnt;
		int32_t terminated;
	} mem_queue_mgr_t;

	typedef struct mem_tree_queue_node_t {
		struct hbmem_rb_node node;
		uint64_t vaddr;
		mem_queue_mgr_t * mgr;
	} mem_tree_queue_node_t;

	typedef struct mem_tree_pool_node_t {
		struct hbmem_rb_node node;
		int32_t fd;
		mem_pool_mgr_t * mgr;
	} mem_tree_pool_node_t;

	int32_t mem_create_com_mem_fd_node(mem_tree_mem_node_t ** node,
				int32_t fd, hb_mem_common_buf_t * buf);
	int32_t mem_create_graph_mem_fd_node(mem_tree_mem_node_t ** node, int32_t fd,
				int32_t idx, hb_mem_graphic_buf_t * buf);
	int32_t mem_create_com_mem_vaddr_node(mem_tree_mem_node_t ** node, uint64_t vaddr, hb_mem_common_buf_t * buf);
	int32_t mem_create_graph_mem_vaddr_node(mem_tree_mem_node_t ** node, uint64_t vaddr,
				int32_t idx, hb_mem_graphic_buf_t * buf);
	int32_t mem_create_com_mem_mmap_node(mem_tree_mem_node_t ** node, int32_t fd, hb_mem_common_buf_t * buf);
	int32_t mem_create_graph_mem_mmap_node(mem_tree_mem_node_t ** node, int32_t fd,
				int32_t idx, hb_mem_graphic_buf_t * buf);
	int32_t mem_create_graph_mem_groupid_node(mem_tree_mem_node_t ** node, int32_t groupid,
					  hb_mem_graphic_buf_group_t * buf);
	int32_t mem_destroy_mem_node(mem_tree_mem_node_t *node);
	mem_tree_mem_node_t * mem_search_mem_node_with_fd(hbmem_tree_root_t *root, int32_t fd);
	mem_tree_mem_node_t * mem_search_mem_node_with_vaddr(hbmem_tree_root_t *root, uint64_t virt_addr);
	mem_tree_mem_node_t * mem_search_mem_node_with_groupid(struct hbmem_tree_root_t *root, int32_t groupid);
	int32_t mem_insert_mem_fd_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node);
	int32_t mem_insert_mem_vaddr_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node);
	int32_t mem_insert_mem_groupid_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node);
	int32_t mem_erase_mem_node(hbmem_tree_root_t *root, mem_tree_mem_node_t * node);

	int32_t mem_create_queue_node(mem_tree_queue_node_t ** node,
				uint64_t vaddr, mem_queue_mgr_t * mgr);
	int32_t mem_destroy_queue_node(mem_tree_queue_node_t *node);
	mem_tree_queue_node_t * mem_search_queue_node_with_vaddr(hbmem_tree_root_t *root, uint64_t vaddr);
	int32_t mem_insert_queue_node(hbmem_tree_root_t *root, mem_tree_queue_node_t * node);
	int32_t mem_erase_queue_node(hbmem_tree_root_t *root, mem_tree_queue_node_t * node);

	int32_t mem_create_pool_node(mem_tree_pool_node_t ** node,
				int32_t fd, mem_pool_mgr_t * mgr);
	int32_t mem_destroy_pool_node(mem_tree_pool_node_t *node);
	mem_tree_pool_node_t * mem_search_pool_node_with_fd(hbmem_tree_root_t *root, int32_t fd);
	int32_t mem_insert_pool_node(hbmem_tree_root_t *root, mem_tree_pool_node_t * node);
	int32_t mem_erase_pool_node(hbmem_tree_root_t *root, mem_tree_pool_node_t * node);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_TREE_NODE_H */
