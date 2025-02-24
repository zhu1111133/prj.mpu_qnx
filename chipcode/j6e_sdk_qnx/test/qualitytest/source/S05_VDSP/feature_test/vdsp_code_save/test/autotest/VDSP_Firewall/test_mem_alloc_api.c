#include <stdio.h>
#include <stdlib.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_mem_allocator.h"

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

#define MEM_STACK_SIZE (XOS_STACK_MIN_SIZE + 0x400)
#define TEST_ALLOC_NUM		30
#define INVALID_ALIGN		2
#define INVALID_HEAP_ADDR	0x8000001

__attribute__ ((section(".dram0.data"))) unsigned int heapapiDRAM0[0x1000];
__attribute__ ((section(".dram1.data"))) unsigned int heapapiDRAM1[0x1000];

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

int32_t hb_mem_heap_init_deinit_loop(void)
{
	int32_t ret = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	hb_mem_heap_status_t heap_status = {0, };

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	DSP_INFO("Input heap status: %p:%u\n", heapapiDRAM0, sizeof(heapapiDRAM0));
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


int32_t hb_mem_heap_init_more_deinit(void)
{
	int32_t ret = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	hb_mem_heap_status_t heap_status = {0, };

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	DSP_INFO("Input heap status: %p:%u\n", heapapiDRAM0, sizeof(heapapiDRAM0));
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

	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);

    // test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	DSP_INFO("Input heap status: %p:%u\n", heapapiDRAM1, sizeof(heapapiDRAM1));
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

	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);


	return 0;
}


int32_t hb_mem_heap_init_free_loop(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}


int32_t hb_mem_heap_alloc_free_loop(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_0, start_vaddr[0], heap_size[0], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_0, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_0, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_0, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_0);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}



int32_t hb_mem_heap_alloc_free_threetime(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}


int32_t hb_mem_heap_alloc_fivetimes(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/5, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/5, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/5, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/5, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/5, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}

int32_t hb_mem_heap_alloc_threetimes(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/2, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/2, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, sizeof(heap_size[1])/2, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);

    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}

int32_t hb_mem_heap_alloc_twotimes_free(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}

int32_t hb_mem_heap_alloc_free_fivetimes(void)
{
	int32_t ret = 0;
	int32_t i = 0;
	void *start_vaddr[HB_MEMORY_HEAP_MAX] = {(void *)heapapiDRAM0, heapapiDRAM1};
	size_t heap_size[HB_MEMORY_HEAP_MAX] = {sizeof(heapapiDRAM0), sizeof(heapapiDRAM1)};
	uint32_t align = 8;
	uint32_t malloc_alignment = 64;
	hb_mem_heap_status_t heap_status = {0, };
	size_t req_size = 8;
	void *vaddr = NULL;
	void *vaddr2 = NULL;

	// test normal case
	ret = hb_mem_heap_initialize(HB_MEMORY_HEAP_DRAM_1, start_vaddr[1], heap_size[1], align);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_alloc(HB_MEMORY_HEAP_DRAM_1, req_size, malloc_alignment, &vaddr);
    ASSERT_EQ(__FUNCTION__, ret, 0);
    ret = hb_mem_heap_free(HB_MEMORY_HEAP_DRAM_1, vaddr);
	ASSERT_EQ(__FUNCTION__, ret, 0);

	ret = hb_mem_heap_get_status(HB_MEMORY_HEAP_DRAM_1, &heap_status);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	ret = hb_mem_heap_deinitialize(HB_MEMORY_HEAP_DRAM_1);
	ASSERT_EQ(__FUNCTION__, ret, 0);
	return 0;
}