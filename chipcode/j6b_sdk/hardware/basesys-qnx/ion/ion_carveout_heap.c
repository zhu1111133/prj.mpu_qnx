/*
 * drivers/staging/android/ion/ion_carveout_heap.c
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
//#include "find.h"
#include "ion.h"
#ifdef GEN_ALLOCTOR
#include "genalloc.h"
#endif

#define ION_CARVEOUT_ALLOCATE_FAIL	-1
//reserved last 256KB size of each ion heap for codec image height 32 align
#define ION_HEAP_RESERVED_SIZE		(256UL * 1024UL)

struct ion_carveout_heap {
	struct ion_heap heap;
#ifdef GEN_ALLOCTOR
	struct gen_pool *pool;
	void *virt_base;
	size_t size;
#endif
	phys_addr_t base;
};

//get the avail size and max_contigous
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t get_carveout_info(struct ion_heap *heap, uint64_t *avail, uint64_t *max_contigous)
{
#ifdef GEN_ALLOCTOR
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_carveout_heap *carveout_heap = container_of(heap, struct ion_carveout_heap, heap);
	struct gen_pool_chunk *chunk;

	struct gen_pool *pool = carveout_heap->pool;
	uint64_t avail_mem = 0, max_range = 0;
	uint64_t start_bit, end_bit, index, i, max_range_bit = 0;
	int32_t order;
	order = pool->min_alloc_order;

	//rcu_read_lock();
	osal_spin_lock(&pool->lock);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//list_for_each_entry_rcu(chunk, &pool->chunks, next_chunk) {
	osal_list_for_each_entry(chunk, &pool->chunks, next_chunk) {
		avail_mem += (uint64_t)atomic_read((&chunk->avail));
		if (max_range > (uint64_t)atomic_read((&chunk->avail)))
			continue;

		start_bit = 0;
		end_bit = (chunk->end_addr - chunk->start_addr + 1U) >> (uint32_t)order;

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		index = osal_find_next_zero_bit(chunk->bits, end_bit, start_bit);
		while(index < end_bit) {
			//find next set bit
			i = osal_find_next_bit(chunk->bits, end_bit, index);
			//compare and get the max range
			max_range_bit = max_range_bit > (i - index) ? max_range_bit : (i - index);
			max_range = (uint64_t)max_range_bit << (uint64_t)order;
			//get the next range
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			index = osal_find_next_zero_bit(chunk->bits, end_bit, i);
		}
	}
	//rcu_read_unlock();
	spin_unlock(&pool->lock);
	*avail = avail_mem;
	*max_contigous = max_range;
#endif
	return 0;
}
#ifdef GEN_ALLOCTOR
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
phys_addr_t ion_carveout_allocate(struct ion_heap *heap,
				      unsigned long size,
				      unsigned long align)
{
	struct ion_carveout_heap *carveout_heap =
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		container_of(heap, struct ion_carveout_heap, heap);
	unsigned long offset = gen_pool_alloc(carveout_heap->pool, size);

	if (offset == 0UL) {
		pr_debug("%s: alloc buffer from pool failed\n", __func__);
		return (phys_addr_t)ION_CARVEOUT_ALLOCATE_FAIL;
	} else {
		MEMLOG(TRACE, "%s <%s:%d> Got buffer paddr 0x%lx \n", TAG, __FUNCTION__, __LINE__,offset);
	}
	

	return offset;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_carveout_free(struct ion_heap *heap, phys_addr_t addr,
		       unsigned long size)
{
#ifdef GEN_ALLOCTOR
	struct ion_carveout_heap *carveout_heap =
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		container_of(heap, struct ion_carveout_heap, heap);

	if (addr == (phys_addr_t)ION_CARVEOUT_ALLOCATE_FAIL)
		return;

	gen_pool_free(carveout_heap->pool, addr, size);
#endif
}

static int ion_carveout_heap_phys(struct ion_heap *heap,
				  struct ion_buffer *buffer,
				  phys_addr_t *addr, size_t *len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//struct sg_table *table = buffer->priv_virt;
	//struct page *heap_page = sg_page(table->sgl);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	phys_addr_t paddr = buffer->priv_phys;//PFN_PHYS(page_to_pfn(heap_page));

	*addr = paddr;
	*len = buffer->size;
	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int ion_carveout_heap_allocate(struct ion_heap *heap,
				      struct ion_buffer *buffer,
				      unsigned long size, unsigned long align,
				      unsigned long flags)
{
	struct sg_table *table;
	phys_addr_t paddr;
	//unsigned long vaddr;
	int ret;
#ifdef GEN_ALLOCTOR
	struct ion_carveout_heap *carveout_heap =
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		container_of(heap, struct ion_carveout_heap, heap);
#endif
	if (align > (unsigned long)PAGE_SIZE) {
		(void)pr_err("%s: align should <= page size\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	table = osal_kzalloc(sizeof(struct sg_table), 0);
	if (table == NULL)
		return -ENOMEM;

	ret = sg_alloc_table(table, 1, 0);
	if (ret) {
		(void)pr_err("%s: sg alloc table failed\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}
#ifdef GEN_ALLOCTOR
	paddr = ion_carveout_allocate(heap, size, align);
	if (paddr == (phys_addr_t)ION_CARVEOUT_ALLOCATE_FAIL) {
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_table;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (qnx_buffer_map(heap, carveout_heap->base, buffer, paddr, size, (uint64_t)carveout_heap->virt_base, flags)) {
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_table;
	}
	//sg_set_page(table->sgl, buffer->vaddr, size, offset_in_page(paddr));
#else
	if(qnx_common_alloc(heap, buffer, size, flags)) {
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_table;
	}
	paddr = buffer->priv_phys;
	/* 注意：这里的 pfn_to_page(PFN_DOWN(paddr)) 用法在QNX上是否成立，需要再确认*/
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	sg_set_page(table->sgl, buffer->vaddr, (uint32_t)size, offset_in_page(paddr));

#endif
	buffer->priv_virt = table;
	buffer->hb_sg_table = table;
#if 0
	if ((buffer->flags & (uint64_t)ION_FLAG_INITIALIZED) != 0U) {
		(void)ion_heap_buffer_zero_ex(table, buffer->flags);
	}
#endif
	return 0;

err_free_table:
	sg_free_table(table);
err_free:
	osal_kfree(table);
	return ret;
}

static void ion_carveout_heap_free(struct ion_buffer *buffer)
{
	struct ion_heap *heap = buffer->heap;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct sg_table *table = buffer->priv_virt;
	//struct page *heap_page = sg_page(table->sgl);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	phys_addr_t paddr = buffer->priv_phys;

	//ion_heap_buffer_zero(buffer);
	
	if (ion_buffer_cached(buffer)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		CACHE_INVAL(&buffer->dev->cinfo, buffer->vaddr, buffer->priv_phys, buffer->size);
	}

	//qnx_buffer_unmap(buffer);
	qnx_buffer_free(buffer);
	ion_carveout_free(heap, paddr, buffer->size);
	sg_free_table(table);
	osal_kfree(table);
}

static struct sg_table *ion_carveout_heap_map_dma(struct ion_heap *heap,
						  struct ion_buffer *buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return buffer->priv_virt;
}

static void ion_carveout_heap_unmap_dma(struct ion_heap *heap,
					struct ion_buffer *buffer)
{
}

static struct ion_heap_ops carveout_heap_ops = {
	.allocate = ion_carveout_heap_allocate,
	.free = ion_carveout_heap_free,
	.phys = ion_carveout_heap_phys,
	.map_dma = ion_carveout_heap_map_dma,
	.unmap_dma = ion_carveout_heap_unmap_dma,
	//.map_user = ion_heap_map_user,
	//.map_kernel = ion_heap_map_kernel,
	//.unmap_kernel = ion_heap_unmap_kernel,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct ion_heap *ion_carveout_heap_create(struct ion_platform_heap *heap_data)
{
	struct ion_carveout_heap *carveout_heap;
#ifndef GEN_ALLOCTOR
	int ret;
	struct page *heap_page;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	carveout_heap = osal_kzalloc(sizeof(*carveout_heap), 0);
	if (carveout_heap == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_heap *)ERR_PTR(-ENOMEM);
	}

	carveout_heap->heap.fd = posix_typed_mem_open(heap_data->name, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
	if (carveout_heap->heap.fd < 0) {
		carveout_heap->heap.fd = posix_typed_mem_open(heap_data->alias_name, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
		if (carveout_heap->heap.fd < 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to open heap %s(%s).\n",
				TAG, __FUNCTION__, __LINE__, heap_data->name, strerror(errno));
			osal_kfree(carveout_heap);
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			return (struct ion_heap *)ERR_PTR(-EFAULT);
		}
	}

#ifdef GEN_ALLOCTOR
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	carveout_heap->virt_base = (void *)mmap(NULL, heap_data->size,
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(uint32_t)PROT_READ | (uint32_t)PROT_WRITE | (uint32_t)PROT_NOCACHE,
			MAP_SHARED, carveout_heap->heap.fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (carveout_heap->virt_base == MAP_FAILED) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap physical address (%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		return (struct ion_heap *)MAP_FAILED;
	}
	MEMLOG(TRACE, "%s <%s:%d> Success to mmap physical address:0x%lx, vaddr: 0x%lx, size: 0x%lx.\n", TAG, __FUNCTION__, __LINE__,
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			heap_data->base, (uint64_t)carveout_heap->virt_base, heap_data->size);

	carveout_heap->pool = gen_pool_create(PAGE_SHIFT, -1);
	if (carveout_heap->pool == NULL) {
		munmap(carveout_heap->virt_base, heap_data->size);
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);
	}
	carveout_heap->base = heap_data->base;
#ifdef QNX_SMMU_OPT
	(void)gen_pool_add(carveout_heap->pool, carveout_heap->base + (size_t)SZ_4K,
			heap_data->size - (size_t)SZ_4K - (size_t)ION_HEAP_RESERVED_SIZE, -1);
#else
	(void)gen_pool_add(carveout_heap->pool, carveout_heap->base, heap_data->size,
		     -1);
#endif
	carveout_heap->size = heap_data->size;
#else
	carveout_heap->base = heap_data->base;
#endif
	carveout_heap->heap.ops = &carveout_heap_ops;
	carveout_heap->heap.type = ION_HEAP_TYPE_CARVEOUT;
	//carveout_heap->heap.flags = ION_HEAP_FLAG_DEFER_FREE;
	//snprintf(carveout_heap->heap.name, sizeof(carveout_heap->heap.name), "%s", heap_data->name);
	carveout_heap->heap.name = heap_data->name;
	carveout_heap->heap.raw_name = heap_data->raw_name;

#ifndef GEN_ALLOCTOR
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	heap_page = pfn_to_page(PFN_DOWN(heap_data->base));
	ret = ion_heap_pages_zero(&carveout_heap->heap, heap_page, heap_data->size);
	if (ret) {
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_heap *)ERR_PTR(ret);
	}
#endif

	return &carveout_heap->heap;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct ion_heap *ion_custom_heap_create(struct ion_platform_heap *heap_data)
{
	struct ion_carveout_heap *carveout_heap;
#ifndef GEN_ALLOCTOR
	int ret;
	struct page *heap_page;
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	carveout_heap = osal_kzalloc(sizeof(struct ion_carveout_heap), 0);
	if (carveout_heap == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_heap *)ERR_PTR(-ENOMEM);
	}

	carveout_heap->heap.fd = posix_typed_mem_open(heap_data->name, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
	if (carveout_heap->heap.fd < 0) {
		carveout_heap->heap.fd = posix_typed_mem_open(heap_data->alias_name, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
		if (carveout_heap->heap.fd < 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to open heap %s(%s).\n",
				TAG, __FUNCTION__, __LINE__, heap_data->name, strerror(errno));
			osal_kfree(carveout_heap);
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			return (struct ion_heap *)ERR_PTR(-EFAULT);
		}
	}

#ifdef GEN_ALLOCTOR
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	carveout_heap->virt_base = (void *)mmap(NULL, heap_data->size,
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(uint32_t)PROT_READ | (uint32_t)PROT_WRITE | (uint32_t)PROT_NOCACHE,
			MAP_SHARED, carveout_heap->heap.fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (carveout_heap->virt_base == MAP_FAILED) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap physical address (%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		return (struct ion_heap *)MAP_FAILED;
	}
	MEMLOG(TRACE, "%s <%s:%d> Success to mmap physical address:0x%lx, vaddr: 0x%lx, size: 0x%lx.\n", TAG, __FUNCTION__, __LINE__,
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			heap_data->base, (uint64_t)carveout_heap->virt_base, heap_data->size);

	carveout_heap->pool = gen_pool_create(PAGE_SHIFT, -1);
	if (carveout_heap->pool == NULL) {
		munmap(carveout_heap->virt_base, heap_data->size);
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	carveout_heap->base = heap_data->base;
#ifdef QNX_SMMU_OPT
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	(void)gen_pool_add(carveout_heap->pool, carveout_heap->base + SZ_4K,
			heap_data->size - SZ_4K - ION_HEAP_RESERVED_SIZE, -1);
#else
	(void)gen_pool_add(carveout_heap->pool, carveout_heap->base, heap_data->size,
					-1);
#endif
	carveout_heap->size = heap_data->size;
#else
	carveout_heap->base = heap_data->base;
#endif
	carveout_heap->heap.ops = &carveout_heap_ops;
	carveout_heap->heap.type = heap_data->type;
	//snprintf(carveout_heap->heap.name, sizeof(carveout_heap->heap.name), "%s", heap_data->name);
	carveout_heap->heap.name = heap_data->name;
	carveout_heap->heap.raw_name = heap_data->raw_name;
#ifndef GEN_ALLOCTOR
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	heap_page = pfn_to_page(PFN_DOWN(heap_data->base));
	ret = ion_heap_pages_zero(&carveout_heap->heap, heap_page, heap_data->size);
	if (ret) {
		(void)close(carveout_heap->heap.fd);
		osal_kfree(carveout_heap);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(ret);
	}
#endif

	return &carveout_heap->heap;
}

void ion_carveout_heap_destroy(struct ion_heap *heap)
{
	struct ion_carveout_heap *carveout_heap =
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	     container_of(heap, struct  ion_carveout_heap, heap);
#ifdef GEN_ALLOCTOR
	gen_pool_destroy(carveout_heap->pool);
	munmap(carveout_heap->virt_base, carveout_heap->size);
#endif
	osal_kfree(carveout_heap);
	carveout_heap = NULL;
}

