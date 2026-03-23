//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_MANAGER_H
#define HB_MEM_MANAGER_H

#include <stdint.h>
#include <pthread.h>
#include "utils/mem_rb_tree.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define MEM_MAX_HEAP_NUM	16
/**
 * @struct mem_manager_ctx_t
 * Define the descriptor of memory management ctx.
 * @NO{S21E04C02I}
 */
	typedef struct mem_manager_ctx_t {
		int32_t debug;						/**< Determine whether print more log or not.*/
		int32_t mem_alloc_fd;				/**< the open ion fd.*/
		hbmem_tree_root_t mem_node_fd_tree;	/**< fd rbtree root.*/
		hbmem_tree_root_t mem_node_vaddr_tree;/**< vaddr rbtree root.*/
		hbmem_tree_root_t mem_node_mmap_tree;
		hbmem_tree_root_t mem_node_groupid_tree;
		pthread_mutexattr_t lock_attr;		/**< memory manager attribute mutex lock.*/
		pthread_mutex_t mem_alloc_mutex;	/**< memory alloc mutex lock.*/
		hbmem_tree_root_t queue_node_tree;	/**< memory queue rbtree root.*/
		pthread_mutex_t mem_queue_mutex;	/**< memory queue mutex lock.*/
		hbmem_tree_root_t share_node_tree;	/**< memory share rbtree root.*/
		pthread_mutex_t mem_share_mutex;	/**< memory share mutex lock.*/
		hbmem_tree_root_t pool_node_tree;		/**< memory pool rbtree root.*/
		pthread_mutex_t mem_pool_mutex;		/**< memory pool mutex lock.*/
		hbmem_tree_root_t share_pool_node_tree;	/**< memory share pool rbtree root.*/
		pthread_mutex_t mem_share_pool_mutex;	/**< memory share pool mutex lock.*/
		pthread_mutex_t mem_group_mutex;	/**< memory share pool mutex lock.*/
		int32_t ref_cnt;	/**< the manager ctx reference count.*/
		int32_t open_cnt;	/**< the manager ctx open count.*/
		uint64_t heap_size[MEM_MAX_HEAP_NUM];
		int32_t heap_update_flag;
	} mem_manager_ctx_t;
	mem_manager_ctx_t * mem_manager_get_ctx(void);
	void mem_manager_dec_ref(mem_manager_ctx_t * ctx);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_MANAGER_H */
