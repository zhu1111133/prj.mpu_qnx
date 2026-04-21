/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_mem_allocator.h"
#include "hb_auto_test.h"

#define FAIL(x) {fprintf(stderr, "%s:%d Failure\n", x, __LINE__); return -1;}
#define SUSS(x) {fprintf(stdout, "%s:%d Success\n", x, __LINE__);}

#define ASSERT_EQ(f, a, b) \
	if ((a) == (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define ASSERT_LE(f, a, b) \
	if ((a) <= (b)) \
		SUSS(f) \
	else \
		FAIL(f)

#define MEM_STACK_SIZE (XOS_STACK_MIN_SIZE + 1024 * 10)
#define TEST_ALLOC_NUM		30
#define INVALID_ALIGN		2
#define INVALID_HEAP_ADDR	0x8000001

__attribute__ ((section(".dram0.data"))) unsigned int heapDRAM0[0x1000];
__attribute__ ((section(".dram1.data"))) unsigned int heapDRAM1[0x1000];

static XosThread mem_alloc_test_thread0;
static XosThread mem_alloc_test_thread1;
static uint8_t mem_alloc_test_stack0[MEM_STACK_SIZE];
static uint8_t mem_alloc_test_stack1[MEM_STACK_SIZE];

static inline void print_heap_status(hb_mem_heap_status_t *heap_status)
{
	DSP_INFO("Heap status:\n"
		"  start addr=%p, heap size=%u, free size=%u, \n"
		"  largest_free_block_size=%u, smallest_free_block_size=%u, \n"
		"  free_block_number=%u, min_ever_free_size_remain=%u, \n"
		"  alloc_num=%u, free_num=%u.\n",
		heap_status->start_vaddr, heap_status->total_size,
		heap_status->free_size, heap_status->largest_free_block_size,
		heap_status->smallest_free_block_size, heap_status->free_block_number,
		heap_status->min_ever_free_size_remain,
		heap_status->alloc_num, heap_status->free_num);
}


int32_t hb_mem_heap_initialize_test_param_check(void)
{
	int32_t ret = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;

	// Test with invalid input parameters
	/* heap_id param check */
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_INVALID, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_MAX, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* start_vaddr param check */
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, NULL, heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, NULL, heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	// ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[0], heap_size[0], align);
	// ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* heap_size param check */
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], 0, align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], VDSP_DTCM_SIZE+0x1000, align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], 0, align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], VDSP_DTCM_SIZE+0x1000, align);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* align param check */
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], 3);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], (~0));
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], 3);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], (~0));
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	return 0;
}

int32_t hb_mem_heap_initialize_test_flow_func(void)
{
	int32_t ret = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	hb_mem_heap_status_t heap_status = {0, };

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	DSP_INFO("Input heap status: %p:%u\n", heapDRAM0, sizeof(heapDRAM0));
	print_heap_status(&heap_status);
	ASSERT_EQ(__FUNCTION__, heap_status.start_vaddr, start_vaddr[0]);
	ASSERT_EQ(__FUNCTION__, heap_status.total_size, heap_size[0]);
	ASSERT_LE(__FUNCTION__, heap_status.free_size, heap_size[0]);
	ASSERT_EQ(__FUNCTION__, heap_status.largest_free_block_size, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.smallest_free_block_size, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.free_block_number, 1);
	ASSERT_EQ(__FUNCTION__, heap_status.min_ever_free_size_remain, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 0);
	ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);

	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	// test large alignment
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], 0x100);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ASSERT_EQ(__FUNCTION__, heap_status.start_vaddr, start_vaddr[0]);
	ASSERT_EQ(__FUNCTION__, heap_status.total_size, heap_size[0]);
	ASSERT_LE(__FUNCTION__, heap_status.free_size, heap_size[0]);
	ASSERT_EQ(__FUNCTION__, heap_status.largest_free_block_size, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.smallest_free_block_size, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.free_block_number, 1);
	ASSERT_EQ(__FUNCTION__, heap_status.min_ever_free_size_remain, heap_status.free_size);
	ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 0);
	ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	return 0;
}

int32_t hb_mem_heap_initialize_test_flow_exp(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;

	// Test repeat case
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		DSP_ERR("arthurwang ret %d.\n", ret);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_REPEAT_INIT);
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_REPEAT_INIT);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_deinitialize_test_param_check(void)
{
	int32_t ret = 0;

	/* heap_id param check */
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_INVALID);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_MAX);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	return 0;
}


int32_t hb_mem_heap_deinitialize_test_flow_func(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_deinitialize_test_flow_exp(void)
{
	int32_t ret = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;

	/* not init */
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* repeat deinit */
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	return 0;
}


int32_t hb_mem_heap_alloc_test_param_check(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	size_t req_size = 8;
	void *vaddr = NULL;

	/* heap_id param check */
	ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_INVALID, req_size, malloc_alignment, &vaddr);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_MAX, req_size, malloc_alignment, &vaddr);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* not init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		/* req_size param check */
		ret = hb_mem_heap_alloc(i, 0, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		/* align param check */
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment - 1, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		ret = hb_mem_heap_alloc(i, req_size, 3, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		ret = hb_mem_heap_alloc(i, req_size, (~0), &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		/* vaddr param check */
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, NULL);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	/* after init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		/* req_size param check */
		ret = hb_mem_heap_alloc(i, 0, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		/* align param check */
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment - 1, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		ret = hb_mem_heap_alloc(i, req_size, 3, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		ret = hb_mem_heap_alloc(i, req_size, (~0), &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		/* vaddr param check */
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, NULL);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

		/* req_size param check */
		ret = hb_mem_heap_alloc(i, (~0), malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INSUFFICIENT_MEM);
		ret = hb_mem_heap_alloc(i, heap_size[i], malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INSUFFICIENT_MEM);
		ret = hb_mem_heap_alloc(i, (~0 - 0xFF), malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INSUFFICIENT_MEM);
		/* align param check */
		ret = hb_mem_heap_alloc(i, req_size, (0x10000000), &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INSUFFICIENT_MEM);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}


int32_t hb_mem_heap_alloc_test_flow_func(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 1);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 2);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_free(i, vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_alloc_test_flow_exp(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	size_t req_size = 8;
	void *vaddr = NULL;

	/* not init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	/* after deinit */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	return 0;
}

int32_t hb_mem_heap_free_test_param_check(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *vaddr = (void *)1;

	/* heap_id param check */
	ret = hb_mem_heap_free(HB_MEMORY_HEAP_INVALID, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_free(HB_MEMORY_HEAP_MAX, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* not init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		/* vaddr param check */
		ret = hb_mem_heap_free(i, NULL);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
		ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, (void *)INVALID_HEAP_ADDR);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	/* after init */


	return 0;
}


int32_t hb_mem_heap_free_test_flow_func(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = (void *)1;
	void *vaddr2 = NULL;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
	}
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 1);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);

		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 2);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);

		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 2);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 1);

		ret = hb_mem_heap_free(i, vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 2);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 2);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_free_test_flow_exp(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	size_t req_size = 8;
	void *vaddr = (void *)1;

	/* not init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	/* after init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
		/* not alloc */
//		ret = hb_mem_heap_free(i, start_vaddr[i]);
//		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
		/* free 3 time, after alloc */
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	/* after deinit */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		DSP_INFO("%s-%d: %d - 0x%p 0x%x\n", __func__, __LINE__, i, start_vaddr[i], heap_size[i]);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}
	return 0;
}

int32_t hb_mem_heap_free_test_flow_exp2(void)
{
	int32_t ret = 0, i;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 4;
	uint32_t malloc_alignment = 64;
	size_t req_size = 129;
	void *vaddr;

	// Test normal case
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_get_status_test_param_check(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	hb_mem_heap_status_t heap_status = {0, };

	/* heap_id param check */
	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_INVALID, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_MAX, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* not init */
	/* heap_status param check */
	ret = hb_mem_heap_get_status(i, NULL);
	ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);

	/* after init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, NULL);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}


int32_t hb_mem_heap_get_status_test_flow_func(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = (void *)1;
	void *vaddr2 = NULL;
	void *vaddr3 = NULL;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.start_vaddr, start_vaddr[i]);
		ASSERT_EQ(__FUNCTION__, heap_status.total_size, heap_size[i]);
		ASSERT_LE(__FUNCTION__, heap_status.free_size, heap_size[i]);
		ASSERT_EQ(__FUNCTION__, heap_status.largest_free_block_size, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.smallest_free_block_size, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.free_block_number, 1);
		ASSERT_EQ(__FUNCTION__, heap_status.min_ever_free_size_remain, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 1);

		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr3);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 3);

		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 1);


		ret = hb_mem_heap_free(i, vaddr2);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_free(i, vaddr3);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 3);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_get_status_test_flow_exp(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	hb_mem_heap_status_t heap_status = {0, };

	/* not init */
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, HB_MEM_ERR_INVALID_PARAMS);
	}

	return 0;
}

int32_t hb_mem_heap_allflow_func(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = (void *)1;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);

		ret = hb_mem_heap_get_status(i, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.start_vaddr, start_vaddr[i]);
		ASSERT_EQ(__FUNCTION__, heap_status.total_size, heap_size[i]);
		ASSERT_LE(__FUNCTION__, heap_status.free_size, heap_size[i]);
		ASSERT_EQ(__FUNCTION__, heap_status.largest_free_block_size, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.smallest_free_block_size, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.free_block_number, 1);
		ASSERT_EQ(__FUNCTION__, heap_status.min_ever_free_size_remain, heap_status.free_size);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, 0);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);

		ret = hb_mem_heap_alloc(i, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);

		ret = hb_mem_heap_free(i, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);

		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return ret;
}


int32_t hb_mem_heap_allflow_exp(void)
{
	int32_t ret = 0;
// 2. 异常流程：
// 2.1. alloc->initialize->alloc->get_status->free->deinitialize
// 2.2. alloc->initialize->free->alloc->get_status->free->deinitialize
// 2.3. initialize->deinitialize->alloc->get_status->free->deinitialize
// 2.4. initialize->free->alloc->get_status->free->deinitialize
// 2.5. get_status->initialize->alloc->get_status->free->deinitialize
// 2.6. initialize->alloc->get_status->free->deinitialize->get_status
	return ret;
}

int32_t hb_mem_heap_initialize_deinit_test_loop(void)
{
	int32_t ret = 0, i, j;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		for (j = 0; j < TEST_ALLOC_NUM; j++) {
			ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
			ASSERT_EQ(__FUNCTION__, ret, 0);

			ret = hb_mem_heap_deinitialize(i);
			ASSERT_EQ(__FUNCTION__, ret, 0);
		}
	}

	return 0;
}

int32_t hb_mem_heap_alloc_free_test_loop(void)
{
	int32_t ret = 0, i;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 128;
	void *vaddr[TEST_ALLOC_NUM];

	// Test normal case
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	for (i = 0; i < TEST_ALLOC_NUM; i++) {
		ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr[i]);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, i+1);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, 0);
	}

	for (i = 0; i < TEST_ALLOC_NUM; i++) {
		ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr[TEST_ALLOC_NUM - 1 - i]);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
		ASSERT_EQ(__FUNCTION__, heap_status.alloc_num, TEST_ALLOC_NUM);
		ASSERT_EQ(__FUNCTION__, heap_status.free_num, i+1);
	}

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

int32_t hb_mem_heap_all_test_loop(void)
{
	int32_t ret = 0, i;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 16;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 128;
	void *vaddr[TEST_ALLOC_NUM];

	for (i = 0; i < TEST_ALLOC_NUM; i++) {
		ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);

		ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr[i]);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);

		ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr[i]);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);

		ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}

static int32_t mem_alloc_thread0(void *arg, int32_t unused)
{
	uint32_t *quit = (uint32_t *)arg;
	size_t req_size = 16;
	uint32_t malloc_alignment = 16;
	void * vaddr;
	int32_t ret;
	hb_mem_heap_status_t heap_status = {0, };

	DSP_INFO("Run %s.\n", __FUNCTION__);

	while (*quit == 0 && hb_is_thread_stop() != 1) {
		ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		xos_thread_sleep_msec(1000);
		ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
	}

	DSP_INFO("Quit %s.\n", __FUNCTION__);

	return 0;
}

static int32_t mem_alloc_thread1(void *arg, int32_t unused)
{
	uint32_t *quit = (uint32_t *)arg;
	size_t req_size = 16;
	uint32_t malloc_alignment = 16;
	void * vaddr;
	int32_t ret;
	hb_mem_heap_status_t heap_status = {0, };

	DSP_INFO("Run %s.\n", __FUNCTION__);

	while (*quit == 0 && hb_is_thread_stop() != 1) {
		ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		xos_thread_sleep_msec(1000);
		ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
		ASSERT_EQ(__FUNCTION__, ret, 0);
		print_heap_status(&heap_status);
	}

	DSP_INFO("Quit %s.\n", __FUNCTION__);

	return 0;
}

int32_t hb_mem_heap_multi_thread_test(void)
{
	int32_t ret = 0, i;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapDRAM0, heapDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapDRAM0), sizeof(heapDRAM1)};
	uint32_t align = 8;
	uint32_t quit = 0;
	int32_t exit_code;

	// Test normal case
	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_initialize(i, start_vaddr[i], heap_size[i], align);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	ret = xos_thread_create(&mem_alloc_test_thread0, 0, mem_alloc_thread0, &quit, "mem_alloc_thread0",
			mem_alloc_test_stack0, sizeof(mem_alloc_test_stack0) / sizeof(mem_alloc_test_stack0[0]), 8, 0, 0);
	if(ret != XOS_OK) {
		xos_fatal_error(XOS_ERR_INTERNAL_ERROR, "Error creating thread\n");
	}
	ret = xos_thread_create(&mem_alloc_test_thread1, 0, mem_alloc_thread1, &quit, "mem_alloc_thread1",
			mem_alloc_test_stack1, sizeof(mem_alloc_test_stack1) / sizeof(mem_alloc_test_stack1[0]), 8, 0, 0);
	if(ret != XOS_OK) {
		xos_fatal_error(XOS_ERR_INTERNAL_ERROR, "Error creating thread\n");
	}

	// Line up with a tick interval
	xos_thread_sleep_msec(10000);
	quit = 1;
	DSP_INFO("Try to quit.\n");

	ret = xos_thread_join(&mem_alloc_test_thread0, &exit_code);
	if(ret != XOS_OK) {
		xos_fatal_error(XOS_ERR_INTERNAL_ERROR, "Error creating thread\n");
	}
	ret = xos_thread_join(&mem_alloc_test_thread1, &exit_code);
	if(ret != XOS_OK) {
		xos_fatal_error(XOS_ERR_INTERNAL_ERROR, "Error creating thread\n");
	}
	DSP_INFO("Finish quitting.\n");

	xos_thread_delete(&mem_alloc_test_thread0);
	xos_thread_delete(&mem_alloc_test_thread1);

	for (i = HB_MEMORY_HEAP_DRAM_0; i < HB_MEMORY_HEAP_MAX; i++) {
		ret = hb_mem_heap_deinitialize(i);
		ASSERT_EQ(__FUNCTION__, ret, 0);
	}

	return 0;
}
