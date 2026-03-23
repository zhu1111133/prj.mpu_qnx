//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_pool_allocator.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "hb_mem_err.h"
#include "mem_pool_allocator.h"
#include "utils/mem_log.h"
#include "utils/mem_pool_tree.h"

#define TAG "[MEM_POOL_ALLOCATOR]"

static inline void avl_tree_destroy(mem_avl_tree_node_t * tree)
{
	if (tree == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(tree);/* PRQA S 2721,5118 */
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief set free memory block.
 *
 * @param[in] pool: the memory pool manager structuer
 * @param[in] first_page_no: the first page number
 * @param[in] page_cnt: the page count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_pool_set_free_blocks(mem_pool_mgr_t * pool, int32_t first_page_no, int32_t page_cnt)
{
	int32_t last_page_no = first_page_no + page_cnt - 1;
	int32_t i;
	mem_page_t* first_page;
	mem_page_t* last_page;

	if (page_cnt <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid page count %d.\n", TAG, __FUNCTION__, __LINE__, page_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (first_page_no < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid page number %d.\n", TAG, __FUNCTION__, __LINE__, first_page_no);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	for (i = first_page_no; i <= last_page_no; i++) {
		pool->page_list[i].used = 0;
		pool->page_list[i].alloc_page_cnt  = 0;
		pool->page_list[i].first_page_no = -1;
	}

	first_page = &pool->page_list[first_page_no];
	first_page->alloc_page_cnt = page_cnt;
	last_page = &pool->page_list[last_page_no];
	last_page->first_page_no = first_page_no;

	pool->free_tree = avl_tree_insert(pool->free_tree, AVL_NODE_KEY((uint64_t)page_cnt, (uint64_t)first_page_no), first_page);
	if (pool->free_tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> First page number %d failed to set free tree.\n", TAG, __FUNCTION__, __LINE__, first_page_no);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief set alloced memory block.
 *
 * @param[in] pool: the memory pool manager structuer
 * @param[in] first_page_no: the first page number
 * @param[in] page_cnt: the page count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_pool_set_alloc_blocks(mem_pool_mgr_t * pool, int32_t first_page_no, int32_t page_cnt)
{
	int32_t last_page_no = first_page_no + page_cnt - 1;
	int32_t i;
	mem_page_t* first_page;
	mem_page_t* last_page;

	if (page_cnt <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid page count %d.\n", TAG, __FUNCTION__, __LINE__, page_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (first_page_no < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid page number %d.\n", TAG, __FUNCTION__, __LINE__, first_page_no);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	for (i = first_page_no; i <= last_page_no; i++) {
		pool->page_list[i].used         = 1;
		pool->page_list[i].alloc_page_cnt  = 0;
		pool->page_list[i].first_page_no = -1;
	}

	first_page = &pool->page_list[first_page_no];
	first_page->alloc_page_cnt = page_cnt;
	last_page = &pool->page_list[last_page_no];
	last_page->first_page_no = first_page_no;

	pool->alloc_tree = avl_tree_insert(pool->alloc_tree, AVL_NODE_KEY(first_page->paddr, 0ULL), first_page);
	if (pool->alloc_tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> First page number %d failed to set alloc tree.\n",
		    TAG, __FUNCTION__, __LINE__, first_page_no);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create a memory pool.
 *
 * @param[in] paddr: the start physical address
 * @param[in] vaddr: the start virtual address
 * @param[in] size: the pool size
 * @param[out] pool: the pool manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_osal_pool_create(uint64_t paddr, uint64_t vaddr, uint64_t size,
			mem_pool_mgr_t ** pool)
{
	int32_t ret, i;
	mem_pool_mgr_t *new_pool;

	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_pool = (mem_pool_mgr_t *)malloc(sizeof(mem_pool_mgr_t));/* PRQA S 2707,5118 */
	if (new_pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate new pool.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_pool, 0x00, sizeof(*new_pool));

	(void)pthread_mutexattr_init(&new_pool->lock_attr);
	(void)pthread_mutexattr_setprotocol(&new_pool->lock_attr, PTHREAD_PRIO_INHERIT);

	if (pthread_mutex_init(&new_pool->lock, &new_pool->lock_attr) != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(ret));
		(void)pthread_mutexattr_destroy(&new_pool->lock_attr);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(new_pool);/* PRQA S 5118 */
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	new_pool->base_paddr = (paddr + (MEM_POOL_PAGE_SIZE - 1ULL)) & ~(MEM_POOL_PAGE_SIZE - 1ULL);
	new_pool->base_vaddr = vaddr + (new_pool->base_paddr - paddr);
	new_pool->mem_size = size & ~(MEM_POOL_PAGE_SIZE - 1ULL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	new_pool->total_page_cnt = new_pool->mem_size / MEM_POOL_PAGE_SIZE;
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_pool->page_list = (mem_page_t *)malloc((uint64_t)new_pool->total_page_cnt * sizeof(mem_page_t));/* PRQA S 1820,5118,2707 */
	if (new_pool->page_list == NULL) {
		(void)pthread_mutex_destroy(&new_pool->lock);
		(void)pthread_mutexattr_destroy(&new_pool->lock_attr);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(new_pool);/* PRQA S 5118 */
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory page.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	new_pool->free_tree  = NULL;
	new_pool->alloc_tree = NULL;
	new_pool->free_page_cnt = new_pool->total_page_cnt;
	new_pool->alloc_page_cnt = 0;
	new_pool->ref_cnt = 0;
	new_pool->terminated = 0;

	for (i = 0; i < new_pool->total_page_cnt; i++) {
		new_pool->page_list[i].page_no = i;
		new_pool->page_list[i].paddr = new_pool->base_paddr + (uint64_t)i * MEM_POOL_PAGE_SIZE;
		new_pool->page_list[i].alloc_page_cnt  = 0;
		new_pool->page_list[i].used         = 0;
		new_pool->page_list[i].first_page_no = -1;
	}

	ret = mem_pool_set_free_blocks(new_pool, 0, new_pool->total_page_cnt);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(new_pool->page_list);/* PRQA S 5118 */
		(void)pthread_mutex_destroy(&new_pool->lock);
		(void)pthread_mutexattr_destroy(&new_pool->lock_attr);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(new_pool);/* PRQA S 5118 */
		MEMLOG(ERR, "%s <%s:%d> Fail to set free blocks.\n", TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	*pool = new_pool;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the memory pool.
 *
 * @param[in] pool: the pool manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_pool_destroy(mem_pool_mgr_t * pool)
{
	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL poll.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (pool->free_tree != NULL) {
		avl_tree_free(pool->free_tree);
		pool->free_tree = NULL;
	}
	if (pool->alloc_tree != NULL) {
		avl_tree_free(pool->alloc_tree);
		pool->alloc_tree = NULL;
	}

	if (pool->page_list != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(pool->page_list);/* PRQA S 5118 */
		pool->page_list = NULL;
	}

	(void)pthread_mutex_destroy(&pool->lock);
	(void)pthread_mutexattr_destroy(&pool->lock_attr);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(pool);/* PRQA S 5118 */

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc the memory from memory pool.
 *
 * @param[in] pool: the pool manager structure
 * @param[in] size: the pool alloc rbtree node
 * @param[out] paddr: physical address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_pool_alloc(mem_pool_mgr_t * pool, uint64_t size, uint64_t *paddr)
{
	int32_t ret;
	mem_avl_tree_node_t * node;
	mem_page_t* free_page;
	int32_t page_cnt, free_size;
	uint64_t free_size_tmp;
	int32_t alloc_page_no, free_page_no;

	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL poll.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (paddr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL paddr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	page_cnt = (size + MEM_POOL_PAGE_SIZE -1ULL) / MEM_POOL_PAGE_SIZE;

	pool->free_tree = avl_tree_remove_approx_value(pool->free_tree, &node, AVL_NODE_KEY(page_cnt, 0ULL));
	if (node == NULL) {
		MEMLOG(INFO, "%s <%s:%d> Memory pool state: total(%d), alloc(%d), free(%d).\n", TAG, __FUNCTION__, __LINE__,
			pool->total_page_cnt, pool->alloc_page_cnt, pool->free_page_cnt);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory %llu.\n", TAG, __FUNCTION__, __LINE__, size);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	free_page = node->page;
	free_size_tmp = AVL_NODE_KEY_TO_VALUE(node->key);
	free_size = (int32_t)free_size_tmp;

	alloc_page_no = free_page->page_no;
	ret = mem_pool_set_alloc_blocks(pool, alloc_page_no, page_cnt);
	if (ret != 0) {
		(void)mem_pool_set_free_blocks(pool, alloc_page_no, free_size);
		avl_tree_destroy(node);
		MEMLOG(ERR, "%s <%s:%d> Fail to set alloc tree.\n", TAG, __FUNCTION__, __LINE__);
		return ret;
	}
	if (page_cnt != free_size) {
		free_page_no = alloc_page_no + page_cnt;
		ret = mem_pool_set_free_blocks(pool, free_page_no, (free_size - page_cnt));
		if (ret != 0) {
			(void)mem_pool_set_free_blocks(pool, alloc_page_no, page_cnt);
			avl_tree_destroy(node);
			MEMLOG(ERR, "%s <%s:%d> Fail to set free tree.\n", TAG, __FUNCTION__, __LINE__);
			return ret;
		}
	}

	avl_tree_destroy(node);

	*paddr = pool->page_list[alloc_page_no].paddr;
	pool->alloc_page_cnt += page_cnt;
	pool->free_page_cnt -= page_cnt;
	pool->client_cnt++;

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief merge the memory.
 *
 * @param[in] pool: the pool manager structure
 * @param[in] node: the pool alloc rbtree node
 * @param[in] paddr: physical address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_pool_merge_free_block(mem_pool_mgr_t * pool, mem_avl_tree_node_t* node, uint64_t paddr)
{
	int32_t ret;
	mem_page_t* page;
	mem_avl_tree_node_t* found;
	int32_t pageno, prev_free_pageno, next_free_pageno;
	int32_t prev_size, next_size;
	int32_t merge_page_no, merge_page_size, free_page_size;

	/* find previous free block */
	page = node->page;
	pageno = page->page_no;
	free_page_size = page->alloc_page_cnt;
	prev_free_pageno = pageno - 1;
	prev_size = -1;
	if ((prev_free_pageno >= 0) && (pool->page_list[prev_free_pageno].used == 0)) {
		prev_free_pageno = pool->page_list[prev_free_pageno].first_page_no;
		prev_size = pool->page_list[prev_free_pageno].alloc_page_cnt;
	}

	/* find next free block */
	next_free_pageno = pageno + page->alloc_page_cnt;
	next_free_pageno = (next_free_pageno == pool->total_page_cnt) ? -1 : next_free_pageno;
	next_size = -1;
	if ((next_free_pageno >= 0) && (pool->page_list[next_free_pageno].used == 0)) {
		next_size = pool->page_list[next_free_pageno].alloc_page_cnt;
	}
	avl_tree_destroy(node);

	/* merge */
	merge_page_no = page->page_no;
	merge_page_size = page->alloc_page_cnt;
	if (prev_size >= 0) {
		pool->free_tree = avl_tree_remove(pool->free_tree, &found, AVL_NODE_KEY((uint64_t)prev_size,
							(uint64_t)prev_free_pageno));
		if (found == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fatal error: fail to find remove node 0x%llx.\n", TAG, __FUNCTION__, __LINE__, paddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
		merge_page_no = found->page->page_no;
		merge_page_size += found->page->alloc_page_cnt;
		avl_tree_destroy(found);
	}
	if (next_size >= 0) {
		pool->free_tree = avl_tree_remove(pool->free_tree, &found, AVL_NODE_KEY((uint64_t)next_size,
							(uint64_t)next_free_pageno));
		if (found == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fatal error: fail to find remove node 0x%llx.\n", TAG, __FUNCTION__, __LINE__, paddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
		merge_page_size += found->page->alloc_page_cnt;
		avl_tree_destroy(found);
	}

	page->alloc_page_cnt = 0;
	page->first_page_no = -1;

	ret = mem_pool_set_free_blocks(pool, merge_page_no, merge_page_size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fatal error: fail to set free blocks.\n", TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	pool->alloc_page_cnt -= free_page_size;
	pool->free_page_cnt += free_page_size;
	pool->client_cnt--;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory buffer to memory pool.
 *
 * @param[in] pool: the pool manager structure
 * @param[in] paddr: physical address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_pool_free(mem_pool_mgr_t * pool, uint64_t paddr)
{
	int32_t ret;
	mem_avl_tree_node_t* found;

	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL poll.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	pool->alloc_tree = avl_tree_remove(pool->alloc_tree, &found, AVL_NODE_KEY(paddr, 0ULL));
	if (found == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find pool memory 0x%llx.\n", TAG, __FUNCTION__, __LINE__, paddr);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_pool_merge_free_block(pool, found, paddr);
	if (ret != 0) {
		return ret;
	}

	MEMLOG(TRACE, "%s <%s:%d> Memory pool state: total(%d), alloc(%d), free(%d).\n", TAG, __FUNCTION__, __LINE__,
		pool->total_page_cnt, pool->alloc_page_cnt, pool->free_page_cnt);

	return 0;
}

