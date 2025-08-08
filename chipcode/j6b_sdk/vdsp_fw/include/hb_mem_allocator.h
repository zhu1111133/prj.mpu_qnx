/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_allocator.h
 *
 * @NO{S05E03C02}
 * @ASIL{B}
 */
#ifndef HB_MEM_ALLOCATOR_H
#define HB_MEM_ALLOCATOR_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define HB_MEM_OK                                    0
#define HB_MEM_ERR_INVALID_PARAMS                    (-16777215)	/**< invalid param error code*/ // 0xFF000001
#define HB_MEM_ERR_REPEAT_INIT                       (-16777214)	/**< repead error code*/  		// 0xFF000002
#define HB_MEM_ERR_HEAP_BUSY                         (-16777213)	/**< heap busy error code*/  	// 0xFF000003
#define HB_MEM_ERR_INSUFFICIENT_MEM                  (-16777212)	/**< insufficient error code*/  // 0xFF000004

/**
 * @struct mem_heap_t
 * @brief Define the mem heap struct
 * @NO{S05E03C02}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef enum mem_heap_t {
	HB_MEMORY_HEAP_INVALID = -1,
	HB_MEMORY_HEAP_DRAM_0 = 0,
	HB_MEMORY_HEAP_DRAM_1,
	HB_MEMORY_HEAP_MAX,
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_mem_heap_t;

/**
 * @struct hb_mem_heap_status_t
 * @brief Define the mem heap status struct
 * @NO{S05E03C02}
 */
typedef struct {
	void *start_vaddr;					// user provided heap for allocation
	size_t total_size;					// num bytes in the heap
	size_t free_size;					// free bytes in the heap
	size_t largest_free_block_size;		// The maximum size, in bytes, of all the free blocks.
	size_t smallest_free_block_size;	// The minimum size, in bytes, of all the free blocks. */
	size_t free_block_number;			// The number of free memory blocks within the heap.
	/* The minimum amount of total free memory (sum of all free blocks) there
	 has been in the heap since the system booted. */
	size_t min_ever_free_size_remain;
	size_t alloc_num;					// The number of calls to *alloc() that have returned a valid memory block.
	size_t free_num;					// The number of calls to *free() that has successfully freed a block of memory.
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} hb_mem_heap_status_t;

/**
 * @NO{S05E03C02I}
 * @ASIL{B}
 * @brief Initialize the heap.
 *
 * @param[in] heap_id: heap id
 * @param[in] start_vaddr: heap start address
 * @param[in] heap_size: heap size
 * @param[in] align: alignment of heap address
 *
 * @retval "0": successful
 * @retval HB_MEM_ERR_INVALID_PARAMS: invalid params
 * @retval HB_MEM_ERR_REPEAT_INIT: init repeat
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_mem_heap_initialize(hb_mem_heap_t heap_id, void *start_vaddr, size_t heap_size, uint32_t align);

/**
 * @NO{S05E03C02I}
 * @ASIL{B}
 * @brief Deinitialize the heap.
 *
 * @param[in] heap_id: heap id
 *
 * @retval "0": successful
 * @retval HB_MEM_ERR_INVALID_PARAMS: invalid params
 * @retval HB_MEM_ERR_HEAP_BUSY: heap busy
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_mem_heap_deinitialize(hb_mem_heap_t heap_id);

/**
 * @NO{S05E03C02I}
 * @ASIL{B}
 * @brief Allocate buffer from heap.
 *
 * @param[in] heap_id: heap id
 * @param[in] req_size: request size
 * @param[in] align: alignment of address
 * @param[out] vaddr: buffer start address
 *
 * @retval "0": successful
 * @retval HB_MEM_ERR_INVALID_PARAMS: invalid params
 * @retval HB_MEM_ERR_INSUFFICIENT_MEM: mem insufficient
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_mem_heap_alloc(hb_mem_heap_t heap_id, size_t req_size, uint32_t align, void ** vaddr);

/**
 * @NO{S05E03C02I}
 * @ASIL{B}
 * @brief Free buffer to heap.
 *
 * @param[in] heap_id: heap id
 * @param[in] start_vaddr: buffer start address
 *
 * @retval "0": successful
 * @retval HB_MEM_ERR_INVALID_PARAMS: invalid params
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_mem_heap_free(hb_mem_heap_t heap_id, void *vaddr);

/**
 * @NO{S05E03C02I}
 * @ASIL{B}
 * @brief Get status of heap.
 *
 * @param[in] heap_id: heap id
 * @param[out] heap_status: status of heap
 *
 * @retval "0": successful
 * @retval HB_MEM_ERR_INVALID_PARAMS: invalid params
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_mem_heap_get_status(hb_mem_heap_t heap_id, hb_mem_heap_status_t *heap_status);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_ALLOCATOR_H */
