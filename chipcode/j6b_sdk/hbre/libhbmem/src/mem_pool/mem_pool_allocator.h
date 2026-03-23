//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_pool_allocator.h
 *
 * @NO{S21E04C02I}
 * @ASIL{B}
 */
#ifndef HB_MEM_POOL_ALLOCATOR_H
#define HB_MEM_POOL_ALLOCATOR_H

#include "mem_allocator/mem_allocator_osal.h"
#include "utils/mem_rb_tree.h"
#include "utils/mem_pool_tree.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifdef __linux__
#define MEM_POOL_PAGE_SIZE (65536ULL)		/**< the memory pool page size.*/
#else
#define MEM_POOL_PAGE_SIZE (4096ULL)		/**< the memory pool page size.*/
#endif

typedef uint64_t mem_pool_handle_t;			/**< the memory pool handle addr.*/

/**
 * @struct mem_pool_mgr_t
 * Define the descriptor of memory pool management.
 * @NO{S21E04C02I}
 */
typedef struct mem_pool_mgr_t {
	pthread_mutex_t lock;				/**< the memory pool management mutex.*/
	pthread_mutexattr_t lock_attr;		/**< the attribute mutex.*/
	mem_avl_tree_node_t * free_tree;	/**< the free memory rbtree.*/
	mem_avl_tree_node_t * alloc_tree;	/**< the alloced memory rbtree.*/
	mem_page_t * page_list;				/**< the page list.*/
	uint64_t base_paddr;				/**< the base paddr of the memory pool.*/
	uint64_t base_vaddr;				/**< the base vaddr of the memory pool.*/
	uint64_t mem_size;					/**< the memory size of the memory pool.*/
	int32_t total_page_cnt;				/**< the total page number of the memory pool.*/
	int32_t free_page_cnt;				/**< the free page number of the memory pool.*/
	int32_t alloc_page_cnt;				/**< the alloced page number of the memory pool.*/
	int32_t client_cnt;					/**< the client number of using the memory pool.*/
	volatile int32_t ref_cnt;			/**< the reference count of the memory pool.*/
	int32_t terminated;					/**< whether the memory pool is destriied.*/
	hb_mem_common_buf_t com_buf;		/**< the common buffer of the memory pool.*/
	mem_osal_alloc_handle_t handle;		/**< the asal alloc handle of the memory pool.*/
	hbmem_tree_root_t share_pool_buf_node_free;	/**< the free rbtree root of the share memory pool.*/
	hbmem_tree_root_t share_pool_buf_node_used;	/**< the used rbtree root of the share memory pool.*/
	int32_t share_pool_total_buf_cnt;	/**< the total buffer count of the share memory pool.*/
	int32_t share_pool_free_buf_cnt;	/**< the free buffer count of the share memory pool.*/
} mem_pool_mgr_t;

int32_t mem_osal_pool_create(uint64_t paddr, uint64_t vaddr, uint64_t size,
			mem_pool_mgr_t ** pool);
int32_t mem_osal_pool_destroy(mem_pool_mgr_t * pool);
int32_t mem_osal_pool_alloc(mem_pool_mgr_t * pool, uint64_t size, uint64_t *paddr);
int32_t mem_osal_pool_free(mem_pool_mgr_t * pool, uint64_t paddr);
int32_t mem_osal_share_pool_create(mem_pool_mgr_t ** pool);
int32_t mem_osal_share_pool_destroy(mem_pool_mgr_t * pool);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_POOL_ALLOCATOR_H */
