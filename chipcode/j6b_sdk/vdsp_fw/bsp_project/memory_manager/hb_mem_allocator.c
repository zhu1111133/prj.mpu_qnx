/*
 * Copyright (c) 2021 by Cadence Design Systems, Inc.  ALL RIGHTS RESERVED.
 * These coded instructions, statements, and computer programs are the
 * copyrighted works and confidential proprietary information of
 * Cadence Design Systems Inc.  They may be adapted and modified by bona fide
 * purchasers for internal use, but neither the original nor any adapted
 * or modified version may be disclosed or distributed to third parties
 * in any manner, medium, or form, in whole or in part, without the prior
 * written consent of Cadence Design Systems Inc.  This software and its
 * derivatives are to be executed solely on products incorporating a Cadence
 * Design Systems processor.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_hardware_cfg.h"
#include "hb_mem_mgr.h"

#define TAG "[HBMEM_HEAP]"

/* Assumes 8bit bytes! */
#define HEAP_BITS_PER_BYTE         ((size_t)8)

/* Max value that fits in a size_t type. */
#define HEAP_SIZE_MAX              (~((size_t)0))

/* Check if adding a and b will result in overflow. */
#define HEAP_ADD_WILL_OVERFLOW(a, b)         ((a) > (HEAP_SIZE_MAX - (b)))

/* Heap size align min. */
#define HEAP_ADDR_ALIGN_MIN               ((size_t)4)

#define HEAP_BLOCK_ALLOCATED_BITMASK    (((size_t)1) << ((sizeof(size_t) * HEAP_BITS_PER_BYTE) - 1U))
#define HEAP_BLOCK_SIZE_IS_VALID(xBlockSize)    (((xBlockSize) & HEAP_BLOCK_ALLOCATED_BITMASK) == 0U)
#define HEAP_BLOCK_IS_ALLOCATED(pHeapBlock)        (((pHeapBlock->block_size) & HEAP_BLOCK_ALLOCATED_BITMASK) != 0U)
#define HEAP_ALLOCATE_BLOCK(pHeapBlock)            ((pHeapBlock->block_size) |= HEAP_BLOCK_ALLOCATED_BITMASK)
#define HEAP_FREE_BLOCK(pHeapBlock)                ((pHeapBlock->block_size) &= (~HEAP_BLOCK_ALLOCATED_BITMASK))

#define ASSERT(x) if ((x)) fprintf(stderr, "pt: assertion failed in %s:%i.\n", \
                    __FILE__, __LINE__)

hb_heap_mgr_t hb_heap_manager[HB_MEMORY_HEAP_MAX];

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_mem_heap_initialize(hb_mem_heap_t heap_id, void *start_vaddr, size_t heap_size, uint32_t align)
{
	int32_t ret = 0, i;
	hb_heap_mgr_t *heap_ptr, *tmp_ptr;
	size_t totalRegionSize, totalHeapSize = 0;
	size_t address;
	size_t alignedHeap;
	hb_heap_block_t * pFirstFreeBlockInRegion = NULL, * pPreviousFreeBlock;
	uint32_t align_mask;

	if ((heap_id <= HB_MEMORY_HEAP_INVALID) || (heap_id >= HB_MEMORY_HEAP_MAX)) {
		DSP_ERR("%s %s:%d Invalid heap id %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, HB_MEMORY_HEAP_INVALID, HB_MEMORY_HEAP_MAX);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (start_vaddr == NULL) {
		DSP_ERR("%s %s:%d Invalid NULL start address.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (heap_size == 0U) {
		DSP_ERR("%s %s:%d Invalid size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (heap_size > VDSP_DTCM_SIZE) {
		DSP_ERR("%s %s:%d Invalid size > 0x%x.\n", TAG, __FUNCTION__, __LINE__, VDSP_DTCM_SIZE);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (((align & (align - 1U)) != 0U) || (align < HEAP_ADDR_ALIGN_MIN)) {
		DSP_ERR("%s %s:%d Align %u should be power of two and should be >= %d.\n",
			TAG, __FUNCTION__, __LINE__, align, HEAP_ADDR_ALIGN_MIN);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ASSERT(xos_mutex_lock(&hb_heap_manager[heap_id].mem_lock));

	heap_ptr = &hb_heap_manager[heap_id];
	if (heap_ptr->initialized != 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap %d has been initialized.\n", TAG, __FUNCTION__, __LINE__, heap_id);
		return HB_MEM_ERR_REPEAT_INIT;
	}

	for (i = 0; i < (int32_t)HB_MEMORY_HEAP_MAX; i++) {
		tmp_ptr = &hb_heap_manager[i];
		if (tmp_ptr->initialized != 0U) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			if (((uint8_t *)start_vaddr >= (uint8_t *)tmp_ptr->buffer) &&
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				((uint8_t *)start_vaddr + heap_size) <= ((uint8_t *)tmp_ptr->buffer + tmp_ptr->buffer_size)) {
				ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
				DSP_ERR("%s %s:%d Invalid input region %p:%u. Overlap memory region with heap[%d] %p:%u.\n",
					TAG, __FUNCTION__, __LINE__, start_vaddr, heap_size, i,
					tmp_ptr->buffer, tmp_ptr->buffer_size);
				return HB_MEM_ERR_INVALID_PARAMS;
			}
		}
	}

	totalRegionSize = heap_size;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	address = (size_t)start_vaddr;
	align_mask = align - 1U;
	if ((address & align_mask) != 0U) {
		address += align_mask;
		address &= ~align_mask;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		totalRegionSize -= address - (size_t)start_vaddr;
		if (totalRegionSize > heap_size) {
			ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
			DSP_ERR("%s %s:%d Align %u is too large.\n", TAG, __FUNCTION__, __LINE__, align);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}
	alignedHeap = address;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	heap_ptr->blocks_list_head.next_block = (struct hb_heap_block_t *)alignedHeap;
	heap_ptr->buffer_size = (size_t)0;
	heap_ptr->xHeapStructSize = (sizeof(hb_heap_block_t) + ((size_t)align_mask)) & ~((size_t )align_mask);
	heap_ptr->align_mask = align_mask;

	pPreviousFreeBlock = heap_ptr->blocks_list_tail;

	address = alignedHeap + totalRegionSize;
	address -= heap_ptr->xHeapStructSize;
	address &= ~((size_t)align_mask);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	heap_ptr->blocks_list_tail = (hb_heap_block_t *)address;
	heap_ptr->blocks_list_tail->block_size = 0;
	heap_ptr->blocks_list_tail->next_block = NULL;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	pFirstFreeBlockInRegion = (hb_heap_block_t *)alignedHeap;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	pFirstFreeBlockInRegion->block_size = address - (size_t)pFirstFreeBlockInRegion;
	pFirstFreeBlockInRegion->next_block = heap_ptr->blocks_list_tail;

	if( pPreviousFreeBlock != NULL ) {
		pPreviousFreeBlock->next_block = pFirstFreeBlockInRegion;
	}
	totalHeapSize += pFirstFreeBlockInRegion->block_size;

	heap_ptr->initialized = 1U;
	heap_ptr->buffer = start_vaddr;
	heap_ptr->buffer_size = heap_size;
	heap_ptr->free_size = totalHeapSize;
	heap_ptr->alloc_size = 0;
	heap_ptr->xMinimumEverFreeBytesRemaining = totalHeapSize;

	ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_mem_heap_deinitialize(hb_mem_heap_t heap_id)
{
	int32_t ret = 0;
	hb_heap_mgr_t *heap_ptr;

	if ((heap_id <= HB_MEMORY_HEAP_INVALID) || (heap_id >= HB_MEMORY_HEAP_MAX)) {
		DSP_ERR("%s %s:%d Invalid heap id %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, HB_MEMORY_HEAP_INVALID, HB_MEMORY_HEAP_MAX);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ASSERT(xos_mutex_lock(&hb_heap_manager[heap_id].mem_lock));

	heap_ptr = &hb_heap_manager[heap_id];
	if (heap_ptr->initialized == 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap[%d] is uninitialized.\n", TAG, __FUNCTION__, __LINE__, heap_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (heap_ptr->alloc_size != 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap[%d] is busy(alloc size %lu).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, heap_ptr->alloc_size);
		return HB_MEM_ERR_HEAP_BUSY;
	}
	heap_ptr->initialized = 0U;
	heap_ptr->buffer = NULL;
	heap_ptr->buffer_size = 0;
	heap_ptr->free_size = 0;
	memset(&heap_ptr->blocks_list_head, 0x00, sizeof(heap_ptr->blocks_list_head));
	heap_ptr->blocks_list_tail = NULL;
	heap_ptr->align_mask = 0;
	heap_ptr->xHeapStructSize = 0;
	heap_ptr->xMinimumEverFreeBytesRemaining = 0;
	heap_ptr->xNumberOfSuccessfulAllocations = 0;
	heap_ptr->xNumberOfSuccessfulFrees = 0;
	ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hb_mem_block_insert_free_list(hb_mem_heap_t heap_id, hb_heap_block_t * insert_block)
{
	hb_heap_block_t * pIterator, *pHeapBlockToInsert;
	uint8_t * puc;
	hb_heap_mgr_t * heap_ptr;

	heap_ptr = &hb_heap_manager[heap_id];
	pHeapBlockToInsert = insert_block;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_18_3_violation:SUPPRESS], ## violation reason SYSSW_V_18.3_01
	for(pIterator = &heap_ptr->blocks_list_head; pIterator->next_block < pHeapBlockToInsert;
		pIterator = pIterator->next_block) {
		;
	}

	puc = (uint8_t *)pIterator;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if((puc + pIterator->block_size) == (uint8_t *)insert_block) {
		pIterator->block_size += insert_block->block_size;
		pHeapBlockToInsert = pIterator;
	}

	puc = (uint8_t *)pHeapBlockToInsert;

	//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if((puc + pHeapBlockToInsert->block_size) == (uint8_t *)pIterator->next_block) {
		if(pIterator->next_block != heap_ptr->blocks_list_tail) {
			pHeapBlockToInsert->block_size += pIterator->next_block->block_size;
			pHeapBlockToInsert->next_block = pIterator->next_block->next_block;
		} else {
			pHeapBlockToInsert->next_block = heap_ptr->blocks_list_tail;
		}
	} else {
		pHeapBlockToInsert->next_block = pIterator->next_block;
	}

	if(pIterator != pHeapBlockToInsert) {
		pIterator->next_block = pHeapBlockToInsert;
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_mem_heap_alloc(hb_mem_heap_t heap_id, size_t req_size, uint32_t align, void ** vaddr)
{
	int32_t ret = 0;
	hb_heap_mgr_t *heap_ptr;
	size_t additionalSize;
	size_t needAllocSize;
	hb_heap_block_t * pHeapBlock, * pHeapPrevBlock, * pHeapNewBlockLink;
	void * pRet = NULL;
	uint32_t align_offset;
	size_t *pTemp = NULL;

	if ((heap_id <= HB_MEMORY_HEAP_INVALID) || (heap_id >= HB_MEMORY_HEAP_MAX)) {
		DSP_ERR("%s %s:%d Invalid heap id %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, HB_MEMORY_HEAP_INVALID, HB_MEMORY_HEAP_MAX);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (req_size == 0U) {
		DSP_ERR("%s %s:%d Invalid size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (((align & (align - 1U)) != 0U) || (align < HEAP_ADDR_ALIGN_MIN)) {
		DSP_ERR("%s %s:%d Align %u should be power of two and should be >= %d.\n",
			TAG, __FUNCTION__, __LINE__, align, HEAP_ADDR_ALIGN_MIN);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (vaddr == NULL) {
		DSP_ERR("%s %s:%d Invalid NULL vaddr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ASSERT(xos_mutex_lock(&hb_heap_manager[heap_id].mem_lock));

	heap_ptr = &hb_heap_manager[heap_id];
	if (heap_ptr->initialized == 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap[%d] is uninitialized.\n", TAG, __FUNCTION__, __LINE__, heap_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	align_offset = (align - 1U) + sizeof(void *);
	needAllocSize = req_size + align_offset;

	additionalSize = heap_ptr->xHeapStructSize + heap_ptr->align_mask + 1U -
									(needAllocSize & heap_ptr->align_mask);
	if (!(HEAP_ADD_WILL_OVERFLOW(req_size, align_offset)) &&
		(!(HEAP_ADD_WILL_OVERFLOW(needAllocSize, additionalSize)))) {
		needAllocSize += additionalSize;
	} else {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Size overflow (require size %lu, align_offset %u, additional size %lu).\n",
			TAG, __FUNCTION__, __LINE__,
			req_size, align_offset, additionalSize);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	if (HEAP_BLOCK_SIZE_IS_VALID(needAllocSize)) {
		if(needAllocSize <= heap_ptr->free_size) {
			pHeapPrevBlock = &heap_ptr->blocks_list_head;
			pHeapBlock = heap_ptr->blocks_list_head.next_block;
			while ((pHeapBlock->block_size < needAllocSize) && (pHeapBlock->next_block != NULL)) {
				pHeapPrevBlock = pHeapBlock;
				pHeapBlock = pHeapBlock->next_block;
			}

			if (pHeapBlock != heap_ptr->blocks_list_tail) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				pRet = (void *)(((uint8_t *)pHeapPrevBlock->next_block) + heap_ptr->xHeapStructSize);

				pHeapPrevBlock->next_block = pHeapBlock->next_block;

				if ((pHeapBlock->block_size - needAllocSize) > (heap_ptr->xHeapStructSize << 1)) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
					pHeapNewBlockLink = (void *)(((uint8_t *)pHeapBlock) + needAllocSize);

					pHeapNewBlockLink->block_size = pHeapBlock->block_size - needAllocSize;
					pHeapBlock->block_size = needAllocSize;

					hb_mem_block_insert_free_list(heap_id, pHeapNewBlockLink);
				}

				heap_ptr->free_size -= pHeapBlock->block_size;
				heap_ptr->alloc_size += pHeapBlock->block_size;

				if (heap_ptr->free_size < heap_ptr->xMinimumEverFreeBytesRemaining) {
					heap_ptr->xMinimumEverFreeBytesRemaining = heap_ptr->free_size;
				}

				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
				HEAP_ALLOCATE_BLOCK(pHeapBlock);
				pHeapBlock->next_block = NULL;
				heap_ptr->xNumberOfSuccessfulAllocations++;
			}
		} else {
			ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
			DSP_ERR("%s %s:%d Heap size not enough (require size %lu, free size %lu).\n", TAG, __FUNCTION__, __LINE__,
				needAllocSize, heap_ptr->free_size);
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
	} else {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Size invalid(Top bit should be 0) (require size %lu, additional size %lu).\n",
			TAG, __FUNCTION__, __LINE__,
			needAllocSize, additionalSize);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	if (pRet != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		pTemp = (size_t *)(((size_t)pRet + (size_t)align_offset) & (~(size_t)(align - 1U)));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pTemp = (size_t *)((void *)((uint8_t *)pTemp - sizeof(void *)));
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		*pTemp = (size_t)pRet;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		*vaddr = (void *)((uint8_t *)pTemp + sizeof(void *));

	} else {
		DSP_ERR("%s %s:%d Reach block list tail.\n", TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_mem_heap_free(hb_mem_heap_t heap_id, void *start_vaddr)
{
	uint8_t * puc;
	hb_heap_block_t * pLink;
	hb_heap_mgr_t *heap_ptr;
	size_t check_puc;

	if ((heap_id <= HB_MEMORY_HEAP_INVALID) || (heap_id >= HB_MEMORY_HEAP_MAX)) {
		DSP_ERR("%s %s:%d Invalid heap id %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, HB_MEMORY_HEAP_INVALID, HB_MEMORY_HEAP_MAX);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (start_vaddr == NULL) {
		DSP_ERR("%s %s:%d Invalid NULL vaddr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if ((size_t)start_vaddr & (HEAP_ADDR_ALIGN_MIN - 1U)) {
		DSP_ERR("%s %s:%d Virtual address %p is not aligned with %d.\n",
			TAG, __FUNCTION__, __LINE__, start_vaddr, HEAP_ADDR_ALIGN_MIN);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ASSERT(xos_mutex_lock(&hb_heap_manager[heap_id].mem_lock));

	heap_ptr = &hb_heap_manager[heap_id];
	if (heap_ptr->initialized == 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap[%d] is uninitialized.\n", TAG, __FUNCTION__, __LINE__, heap_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	if (((uint8_t *)start_vaddr < (uint8_t *)heap_ptr->buffer) ||
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		((uint8_t *)start_vaddr >= ((uint8_t *)heap_ptr->buffer + heap_ptr->buffer_size))) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		DSP_ERR("%s %s:%d Invalid vaddr %p. Should be [%p, %p).\n",
			TAG, __FUNCTION__, __LINE__, start_vaddr, heap_ptr->buffer,
			(uint8_t *)heap_ptr->buffer + heap_ptr->buffer_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	puc = (uint8_t *)(*(size_t *)((void *)((uint8_t *)start_vaddr - sizeof(void *))));

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	puc -= heap_ptr->xHeapStructSize;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	check_puc = (size_t)puc;

	if(check_puc & (HEAP_ADDR_ALIGN_MIN - 1U)) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Virtual address %p is not aligned with %d.\n",
			TAG, __FUNCTION__, __LINE__, puc, HEAP_ADDR_ALIGN_MIN);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	pLink = (void *)puc;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if (!(HEAP_BLOCK_IS_ALLOCATED(pLink)) || (pLink->next_block != NULL)) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Virtual address %p is invalid(%p:%p).\n",
			TAG, __FUNCTION__, __LINE__, start_vaddr, pLink, pLink->next_block);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	HEAP_FREE_BLOCK(pLink);
#if (CONFIG_HEAP_CLEAR_MEMORY_ON_FREE == 1)
	(void)memset(puc + heap_ptr->xHeapStructSize, 0, (size_t)(pLink->next_block - heap_ptr->xHeapStructSize));
#endif

	heap_ptr->free_size += pLink->block_size;
	heap_ptr->alloc_size -= pLink->block_size;
	hb_mem_block_insert_free_list(heap_id, ((hb_heap_block_t *)pLink));
	heap_ptr->xNumberOfSuccessfulFrees++;

	ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_mem_heap_get_status(hb_mem_heap_t heap_id, hb_mem_heap_status_t *heap_status)
{
	hb_heap_mgr_t *heap_ptr;
	hb_heap_block_t * pHeapBlock;
	size_t xBlocks = 0, xMaxSize = 0, xMinSize = 0xFFFF;

	if ((heap_id <= HB_MEMORY_HEAP_INVALID) || (heap_id >= HB_MEMORY_HEAP_MAX)) {
		DSP_ERR("%s %s:%d Invalid heap id %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, heap_id, HB_MEMORY_HEAP_INVALID, HB_MEMORY_HEAP_MAX);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (heap_status == NULL) {
		DSP_ERR("%s %s:%d Invalid NULL status.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ASSERT(xos_mutex_lock(&hb_heap_manager[heap_id].mem_lock));

	heap_ptr = &hb_heap_manager[heap_id];
	if (heap_ptr->initialized == 0U) {
		ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));
		DSP_ERR("%s %s:%d Heap[%d] is uninitialized.\n", TAG, __FUNCTION__, __LINE__, heap_id);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	pHeapBlock = heap_ptr->blocks_list_head.next_block;

	if(pHeapBlock != NULL) {
		do {
			xBlocks++;

			if(pHeapBlock->block_size > xMaxSize) {
				xMaxSize = pHeapBlock->block_size;
			}

			if(pHeapBlock->block_size != 0U) {
				if(pHeapBlock->block_size < xMinSize) {
					xMinSize = pHeapBlock->block_size;
				}
			}

			pHeapBlock = pHeapBlock->next_block;
		} while (pHeapBlock != heap_ptr->blocks_list_tail);
	}

	heap_status->start_vaddr = heap_ptr->buffer;
	heap_status->total_size = heap_ptr->buffer_size;
	heap_status->largest_free_block_size = xMaxSize;
	heap_status->smallest_free_block_size = xMinSize;
	heap_status->free_block_number = xBlocks;

	heap_status->free_size = heap_ptr->free_size;
	heap_status->alloc_num = heap_ptr->xNumberOfSuccessfulAllocations;
	heap_status->free_num = heap_ptr->xNumberOfSuccessfulFrees;
	heap_status->min_ever_free_size_remain = heap_ptr->xMinimumEverFreeBytesRemaining;
	ASSERT(xos_mutex_unlock(&hb_heap_manager[heap_id].mem_lock));

	return 0;
}
