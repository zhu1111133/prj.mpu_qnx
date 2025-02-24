/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_MANAGER_H
#define HB_MEM_MANAGER_H
#include "hb_mem_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Define the linked list structure. This is used to link free blocks in order
 * of their memory address. */
typedef struct hb_heap_block_t {
	/* next block in the list */
	struct hb_heap_block_t * next_block; /*<< The next free block in the list. */
	size_t                   block_size; /*<< The size of the free block. */
} hb_heap_block_t;

/* Define the heap manager. */
typedef struct hb_heap_mgr_t{
	uint32_t initialized;				// heap status
	void * buffer;						// user provided heap for allocation
	size_t buffer_size;					// num bytes in heap
	size_t free_size;					// free bytes in the heap
	size_t alloc_size;					// allocated bytes in the heap
	hb_heap_block_t blocks_list_head;	// list of blocks
	hb_heap_block_t *blocks_list_tail;	// list of blocks
	uint32_t align_mask;				// heap alignment mask
	/* The size of the structure placed at the beginning of each allocated memory
	 * block must by correctly byte aligned. */
	size_t xHeapStructSize;
	size_t xMinimumEverFreeBytesRemaining;
	size_t xNumberOfSuccessfulAllocations;
	size_t xNumberOfSuccessfulFrees;
	struct XosMutex mem_lock;
} hb_heap_mgr_t;

extern hb_heap_mgr_t hb_heap_manager[HB_MEMORY_HEAP_MAX];

#ifdef __cplusplus
}
#endif
#endif
