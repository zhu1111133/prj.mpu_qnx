/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file ion.h
 *
 * @NO{S21E04C02I}
 * @ASIL{B}
 */
#ifndef _ION_H_
#define _ION_H_

#include <stddef.h>
#include <stdint.h>
#include <ioctl.h>

typedef int64_t ion_user_handle_t;
typedef int32_t ion_share_handle_t;

#define SPWQTIMEOUT 30

enum ion_heap_type {
	ION_HEAP_TYPE_SYSTEM,	/**< memory allocated via vmalloc */
	ION_HEAP_TYPE_SYSTEM_CONTIG,	/**< memory allocated via kmalloc */
	ION_HEAP_TYPE_CARVEOUT,	/**< memory allocated from a prereserved 
							 * carveout heap, allocations are physically
							 * contiguous*/
	ION_HEAP_TYPE_CHUNK,	/**< chunk memory */
	ION_HEAP_TYPE_DMA,		/**< memory allocated via DMA API*/
	ION_HEAP_TYPE_CUSTOM,	/**< memory allocaedf from SRAM heap*/
	ION_HEAP_TYPE_CMA_RESERVED,	/**< memory allocated from a prereserved 
								 * carveout heap, allocations are physically
								 * contiguous*/
	ION_HEAP_TYPE_SRAM_LIMIT,	/**< memory allocated from sram limit heap.*/
	ION_HEAP_TYPE_INLINE_ECC,	/**< memory allocated from inline ecc heap.*/
	ION_NUM_HEAPS = 16,
};

#define ION_HEAP_SYSTEM_MASK (1U << ION_HEAP_TYPE_SYSTEM)					/**< system heap mask */
#define ION_HEAP_SYSTEM_CONTIG_MASK (1U << ION_HEAP_TYPE_SYSTEM_CONTIG)		/**< system contigious heap mask */
#define ION_HEAP_CARVEOUT_MASK (1U << ION_HEAP_TYPE_CARVEOUT)				/**< carveout heap mask */
#define ION_HEAP_CHUNK_MASK (1U << ION_HEAP_TYPE_CHUNK)						/**< chunk heap mask */
#define ION_HEAP_DMA_MASK (1U << ION_HEAP_TYPE_DMA)							/**< dma heap mask */
#define ION_HEAP_CUSTOM_MASK (1U << ION_HEAP_TYPE_CUSTOM)					/**< custom heap mask */
#define ION_HEAP_CMA_RESERVED_MASK (1U << ION_HEAP_TYPE_CMA_RESERVED)		/**< cma reserved heap mask */
#define ION_HEAP_TYPE_SRAM_LIMIT_MASK	(1U << ION_HEAP_TYPE_SRAM_LIMIT)	/**< limit sram heap mask.*/
#define ION_HEAP_TYPE_INLINE_ECC_MASK	(1U << ION_HEAP_TYPE_INLINE_ECC)		/**< inline ecc heap mask.*/

#define ION_FLAG_CACHED 1				/**< cached flag */
#define ION_FLAG_CACHED_NEEDS_SYNC 2	/**< cached needs sync flag */
#define ION_FLAG_USE_POOL		4		/**< use memory pool flag*/
#define ION_FLAG_READ_PORT		8
#define ION_FLAG_WRITE_PORT		16
#define ION_FLAG_INITIALIZED 256		/**< buffer alloc with initialized flag*/
#define ION_FLAG_UNINITIALIZED 512		/**< buffer alloc with uninitialized flag*/

#define ION_PERMISSION_READ		0x4U
#define ION_PERMISSION_WRITE	0x2U

#endif