/*
 * drivers/staging/android/ion/ion_mem_pool.c
 *
 * Copyright (C) 2011 Google, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <devctl.h>
#include <fcntl.h>

#include "osal.h"
#include "hb_mem_log.h"
#include "ion.h"

#if 0
#define TRUE		(bool)1
#define FALSE		(bool)0

static inline struct page *ion_page_pool_alloc_pages(struct ion_page_pool *pool)
{
	//if (fatal_signal_pending(current))
	//	return NULL;
	return alloc_pages(pool->gfp_mask, pool->order);
}

static void ion_page_pool_free_pages(struct ion_page_pool *pool,
				     struct page *heap_page)
{
	__free_pages(heap_page, pool->order);
}

static int ion_page_pool_add(struct ion_page_pool *pool, struct page *heap_page)
{
	osal_mutex_t *pool_mutex;

	pool_mutex = &pool->pool_mutex;
	osal_mutex_lock(pool_mutex);
	if (PageHighMem(heap_page)) {
		osal_list_add_tail(&heap_page->lru, &pool->high_items);
		pool->high_count++;
	} else {
		osal_list_add_tail(&heap_page->lru, &pool->low_items);
		pool->low_count++;
	}
	osal_mutex_unlock(pool_mutex);
	return 0;
}

static struct page *ion_page_pool_remove(struct ion_page_pool *pool, bool high)
{
	struct page *heap_page;

	if (high) {
		BUG_ON(pool->high_count == 0);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		heap_page = osal_list_first_entry(&pool->high_items, struct page, lru);
		pool->high_count--;
	} else {
		BUG_ON(pool->low_count == 0);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		heap_page = osal_list_first_entry(&pool->low_items, struct page, lru);
		pool->low_count--;
	}

	osal_list_del(&heap_page->lru);
	return heap_page;
}

struct page *ion_page_pool_alloc(struct ion_page_pool *pool)
{
	struct page *heap_page = NULL;

	BUG_ON(pool == NULL);

	osal_mutex_lock(&pool->pool_mutex);
	if (pool->high_count)
		heap_page = ion_page_pool_remove(pool, TRUE);
	else if (pool->low_count)
		heap_page = ion_page_pool_remove(pool, FALSE);
	else
		;
	osal_mutex_unlock(&pool->pool_mutex);

	if (heap_page == NULL)
		heap_page = ion_page_pool_alloc_pages(pool);

	return heap_page;
}

void ion_page_pool_free(struct ion_page_pool *pool, struct page *hb_page)
{
	BUG_ON(pool->order != compound_order(hb_page));

	(void)ion_page_pool_add(pool, hb_page);
}

static int ion_page_pool_total(struct ion_page_pool *pool, bool high)
{
	int count = pool->low_count;
	uint32_t return_count = 0;

	if (high)
		count += pool->high_count;

	return_count = (uint32_t)count << pool->order;

	return (int)return_count;
}

int ion_page_pool_shrink(struct ion_page_pool *pool, uint32_t gfp_mask,
			 int nr_to_scan)
{
	int freed = 0;
	uint32_t u_freed = 0U;
	bool high = TRUE;
#if 0
	if (current_is_kswapd())
		high = TRUE;
	else
		high = !((gfp_mask & __GFP_HIGHMEM) == 0U);
#endif
	if (nr_to_scan == 0)
		return ion_page_pool_total(pool, high);

	while (freed < nr_to_scan) {
		struct page *heap_page;

		osal_mutex_lock(&pool->pool_mutex);
		if (pool->low_count) {
			heap_page = ion_page_pool_remove(pool, FALSE);
		} else if (high && (pool->high_count != 0)) {
			heap_page = ion_page_pool_remove(pool, TRUE);
		} else {
			osal_mutex_unlock(&pool->pool_mutex);
			break;
		}
		osal_mutex_unlock(&pool->pool_mutex);
		ion_page_pool_free_pages(pool, heap_page);
		u_freed = ((uint32_t)1U << pool->order);
		freed += (int32_t)u_freed;
	}

	return freed;
}

struct ion_page_pool *ion_page_pool_create(uint32_t gfp_mask, unsigned int order,
					   bool cached)
{
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_page_pool *pool = osal_kzalloc(sizeof(*pool), 0);

	if (pool == NULL)
		return NULL;
	pool->high_count = 0;
	pool->low_count = 0;
	osal_list_head_init(&pool->low_items);
	osal_list_head_init(&pool->high_items);
	pool->gfp_mask = gfp_mask | __GFP_COMP;
	pool->order = order;
	osal_mutex_init(&pool->pool_mutex);
	osal_list_head_init(&pool->list);
	if (cached)
		pool->cached = TRUE;

	return pool;
}

void ion_page_pool_destroy(struct ion_page_pool *pool)
{
	osal_kfree(pool);
}

#endif
