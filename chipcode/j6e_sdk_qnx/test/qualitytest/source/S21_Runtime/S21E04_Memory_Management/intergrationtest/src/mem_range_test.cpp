/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>

#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <stdlib.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include "include/common.h"
#include <hbmem.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[MemRangeTest]"
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)

using namespace ::testing;

namespace memRange {
namespace test {

typedef struct MemRangeTestContext {
} MemRangeTestContext;

class MemRangeTest:public testing::TestWithParam<int32_t> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemRangeTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemRangeTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(RangeTest1, MemRangeTest, testing::Range(4, 4096, 80));

static int64_t hbmem_convert_flags(uint64_t flag)
{
	int64_t hbmem_flags = 0;
	uint64_t type;

	type = BACKEND_TYPE_RAW(flag);
	if (type == BACKEND_ION_CMA) {
		hbmem_flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	} else if (type == BACKEND_ION_CARVEOUT) {
		hbmem_flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	} else if (type == BACKEND_ION_SRAM) {
		hbmem_flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	} else {
		hbmem_flags = 0;
	}

	return hbmem_flags;
}

//hbmem
TEST_P(MemRangeTest, test_hbmem_alloc_size_range) {
	uint64_t flags = BACKEND_ION_CMA;
	const char * test_lable = "horizon";
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr2;
	uint32_t num = GetParam();
	uint32_t size = 1024 * num;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

#ifdef HOBOT_J6P
	flags = BACKEND_TYPE(BACKEND_ION_SRAM);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, test_lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, test_lable);
	ASSERT_NE(vaddr, 0ULL);
	vaddr2 = hbmem_alloc(size, flags, test_lable);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	hbmem_free(vaddr2);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//hbmem_addr_t hbmem_mmap(uint64_t phyaddr, uint32_t size, uint64_t flag)
TEST_P(MemRangeTest, test_hbmem_mmap_size_range) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr;
	uint32_t mmap_size = 0;
	int32_t num = GetParam();

	mmap_size = 1024 * num;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, mmap_size, flags);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

/* hbmem_addr_t hbmem_mmap_with_share_id(uint64_t phyaddr, uint32_t size,
				uint64_t flag, int32_t share_id) */
TEST_P(MemRangeTest, test_hbmem_mmap_with_share_id_size_range) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	int32_t share_id = 1;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t mmap_size = 0;
	int32_t num = GetParam();

	mmap_size = num * 1024;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	vaddr2 = hbmem_mmap_with_share_id(paddr, mmap_size, flags, share_id);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hbmem_dmacpy(hbmem_addr_t dst, hbmem_addr_t src, uint32_t size)
TEST_P(MemRangeTest, test_hbmem_dmacpy_size_range) {
	uint32_t size = 1024 * 1024 * 4, i; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint8_t *tmp_vaddr;
	uint8_t value = 55;
	uint32_t dmacopy_size = 0, wirte_size = 1024 * 2;
	int32_t num = GetParam();

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < wirte_size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	dmacopy_size = num * 1024;
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, dmacopy_size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < wirte_size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hbmem_is_cacheable(hbmem_addr_t addr)
TEST_P(MemRangeTest, test_hbmem_is_cacheable_addr_range) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint32_t vaddr_offset = 0;
	int32_t num = GetParam();

	// case 1
	vaddr_offset = 1024 * num;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_is_cacheable(vaddr + vaddr_offset), 1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_is_cacheable(vaddr + vaddr_offset), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//void hbmem_cache_invalid(hbmem_addr_t addr, uint32_t size)
TEST_P(MemRangeTest, test_hbmem_cache_invalid_size_range) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint32_t invalid_size = 0;
	int32_t num = GetParam();

	invalid_size = 1024 * num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr, invalid_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr, invalid_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//void hbmem_cache_clean(hbmem_addr_t addr, uint32_t size)
TEST_P(MemRangeTest, test_hbmem_cache_clean_size_range) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint32_t clean_size = 0;
	int32_t num = GetParam();

	clean_size = 1024 * num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr, clean_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr, clean_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//uint64_t hbmem_phyaddr(hbmem_addr_t addr)
TEST_P(MemRangeTest, test_hbmem_phyaddr_addr_range) {
	uint32_t size = 1024 * 1024 * 4; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr = 0;
	hbmem_addr_t vaddr;
	hbmem_addr_t vaddr_offset = 0;
	int32_t num = GetParam();

	vaddr_offset = 1024 * (uint64_t)num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr + vaddr_offset);
	ASSERT_NE(paddr, 0ULL);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr + vaddr_offset);
	ASSERT_NE(paddr, 0ULL);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//uint64_t hbmem_virtaddr(hbmem_addr_t addr)
TEST_P(MemRangeTest, test_hbmem_virtaddr_addr_range) {
	uint32_t size = 1024 * 1024 * 4; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr_out;
	hbmem_addr_t vaddr_offset = 0;
	int32_t num = GetParam();

	vaddr_offset = 1024 * (uint64_t)num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr_out = hbmem_virtaddr(vaddr + vaddr_offset);
	ASSERT_EQ(vaddr_out, vaddr + vaddr_offset);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr_out = hbmem_virtaddr(vaddr + vaddr_offset);
	ASSERT_EQ(vaddr_out, vaddr + vaddr_offset);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hbmem_info(hbmem_addr_t addr, hbmem_addr_t *start, uint32_t *size)
TEST_P(MemRangeTest, test_hbmem_info_addr_range) {
	uint32_t size = 1024 * 1024 * 4, out_size; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, start;
	hbmem_addr_t vaddr_offset = 0;
	int32_t num = GetParam();

	vaddr_offset = 1024 * (uint64_t)num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_info(vaddr + vaddr_offset, &start, &out_size), 0);
	ASSERT_EQ(vaddr, start);
	ASSERT_EQ(size, out_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_info(vaddr + vaddr_offset, &start, &out_size), 0);
	ASSERT_EQ(vaddr, start);
	ASSERT_EQ(size, out_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hbmem_get_share_id(hbmem_addr_t addr, int32_t *share_id)
TEST_P(MemRangeTest, test_hbmem_get_share_id_addr_range) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t share_id = -1;
	hbmem_addr_t vaddr_offset = 0;
	int32_t num = GetParam();

	vaddr_offset = 1024 * (uint64_t)num;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_get_share_id(vaddr + vaddr_offset, &share_id), 0);
	ASSERT_NE(share_id, -1);
	share_id = -1;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_get_share_id(vaddr + vaddr_offset, &share_id), 0);
	ASSERT_NE(share_id, -1);
	share_id = -1;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

//allocator
TEST_P(MemRangeTest, test_hb_mem_alloc_com_buf_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	int32_t num = GetParam();
	uint64_t alloc_size = 0;

	alloc_size = 1024 * (uint64_t)num;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(alloc_size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_invalidate_buf_offset_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset = (uint64_t)num * 1024;
	offset_size = size - offset;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_invalidate_buf_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset_size = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_flush_buf_offset_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset = (uint64_t)num * 1024;
	offset_size = size - offset;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_flush_buf_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset_size = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_is_valid_buf_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t valid;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + vaddr_offset, com_buf.size - vaddr_offset,
			&valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_is_valid_buf_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t valid;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t in_size = 0;
	uint32_t num = GetParam();

	in_size = (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, in_size, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_get_phys_addr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	uint64_t phys_addr1 = 0, phys_addr2 = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();
	uint64_t vaddr_offset = 0;

	vaddr_offset = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr1), (int32_t)0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + vaddr_offset, &phys_addr2), (int32_t)0);
	ASSERT_EQ(phys_addr1 + vaddr_offset, phys_addr2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_get_buf_info_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int64_t out_flags1, out_flags2;
	uint64_t size = 1024 * 1024 * 4; // 4k
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t start_virt1, start_virt2, total_size1, total_size2;
	uint32_t num = GetParam();
	uint64_t vaddr_offset = 0;

	vaddr_offset = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt1, &total_size1, &out_flags1), (int32_t)0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + vaddr_offset, &start_virt2, &total_size2,
			&out_flags2), (int32_t)0);
	ASSERT_EQ(start_virt1, start_virt2);
	ASSERT_EQ(total_size1, total_size2);
	ASSERT_EQ(out_flags1, out_flags2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_invalidate_buf_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t vaddr_offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	offset_size = size - vaddr_offset;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_invalidate_buf_with_vaddr_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset_size = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_flush_buf_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t vaddr_offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	offset_size = size - vaddr_offset;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_flush_buf_with_vaddr_size_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = GetParam();

	offset_size = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_get_com_buf_with_vaddr_vaddr_range) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, vaddr_offset);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_free_buf_with_vaddr_vaddr_range) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

//share
TEST_P(MemRangeTest, test_hb_mem_import_com_buf_offset_range) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t tmp_buf = {0, };
	int32_t num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_buf = in_buf;
	tmp_buf.offset = (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&tmp_buf, &out_buf);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_import_com_buf_size_range) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t tmp_buf = {0, };
	int32_t num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_buf = in_buf;
	tmp_buf.size = (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&tmp_buf, &out_buf);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_import_com_buf_paddr_range) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t tmp_buf = {0, };
	int32_t num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_buf = in_buf;
	tmp_buf.phys_addr = tmp_buf.phys_addr + (uint64_t)num * 1024;
	tmp_buf.size = size - (uint64_t)num * 1024;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&tmp_buf, &out_buf);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_get_share_info_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	share_client_cnt = 0;
	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, &share_client_cnt), 
					(int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_wait_share_status_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	share_client_cnt = 0;
	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset,
					share_client_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//queue
TEST_P(MemRangeTest, test_hb_mem_create_buf_queue_count_range) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	uint32_t num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = num;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

//pool
TEST_P(MemRangeTest, test_hb_mem_pool_create_size_range) {
	uint64_t size = 1024 * 64; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 64 * 1024 * (uint64_t)num;
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 64 * 1024 * (uint64_t)num;
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
	//for J6P
#ifdef HOBOT_J6P
	size = 64 * 1024 * (uint64_t)num;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 64 * 1024 * (uint64_t)num;
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 64 * 1024 * (uint64_t)num;
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

//share pool
TEST_P(MemRangeTest, test_hb_mem_pool_alloc_buf_size_range) {
	uint64_t size = 1024 * 1024 * 64, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };
	int32_t param_num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	alloc_size = 4 * 1024 * (uint64_t)param_num;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_share_pool_create_size_range) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	int32_t param_num = GetParam();

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * (uint64_t)param_num;
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * (uint64_t)param_num;
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
	//for J6P
#ifdef HOBOT_J6P
	size = 1024 * (uint64_t)param_num;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * (uint64_t)param_num;
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * (uint64_t)param_num;
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hb_mem_wait_consume_status_with_vaddr(uint64_t virt_addr, int32_t share_consume_cnt, int64_t timeout);
TEST_P(MemRangeTest, test_hb_mem_wait_consume_status_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);
	share_client_cnt = 0;
	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset,
					share_client_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hb_mem_get_consume_info_with_vaddr(uint64_t virt_addr, int32_t * share_consume_cnt);
TEST_P(MemRangeTest, test_hb_mem_get_consume_info_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();

	vaddr_offset = (uint64_t)num * 1024;
	share_client_cnt = 0;
	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, &share_client_cnt), 
					(int32_t)0);
	ASSERT_EQ(share_client_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hb_mem_get_buffer_process_info(uint64_t virt_addr, int32_t *pid, int32_t num, int32_t *ret_num);
#define MAX_PROCESS_INFO 16
TEST_P(MemRangeTest, test_hb_mem_get_buffer_process_info_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();
	int32_t pid[MAX_PROCESS_INFO];
	int32_t pid_number = MAX_PROCESS_INFO;
	int32_t ret_num = 0;

	vaddr_offset = (uint64_t)num * 1024;
	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)com_buf.virt_addr + vaddr_offset, pid, pid_number, &ret_num), 
					(int32_t)0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//int32_t hb_mem_get_buf_type_with_vaddr(uint64_t virt_addr, hb_mem_buffer_type_t *type);
TEST_P(MemRangeTest, test_hb_mem_get_buf_type_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	hb_mem_common_buf_t com_buf = { 0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();
	hb_mem_buffer_type_t type;

	vaddr_offset = (uint64_t)num * 1024;
	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, &type), 
					(int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRangeTest, test_hb_mem_get_buf_type_and_buf_with_vaddr_vaddr_range) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4k
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_common_buf_t com_outbuf = { 0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	uint64_t vaddr_offset = 0;
	uint32_t num = GetParam();
	hb_mem_buffer_type_t type;

	vaddr_offset = (uint64_t)num * 1024;
	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + vaddr_offset, &type, &com_outbuf, &graph_outbuf), 
					(int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_outbuf);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/**********************************************************************************************************************
*************************************************GRAPHIC   TEST********************************************************
**********************************************************************************************************************/
class MemRange2Test:public testing::TestWithParam<int32_t> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemRangeTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemRangeTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(RangeTest2, MemRange2Test, testing::Range(4, 8, 4));
//graphic buffer range test
TEST_P(MemRange2Test, test_hb_mem_alloc_graph_buf_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_invalidate_buf_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t offset_size = 0, offset = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_flush_buf_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t offset_size = 0, offset = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_is_valid_buf_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t valid = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
			ASSERT_EQ(valid, (int32_t)1);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_phys_addr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t phys_addr;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		for (i = 0; i < graph_buf.plane_cnt; i ++) {
			ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
			ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_buf_info_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t start_virt;
	uint64_t total_size;
	int64_t out_flags;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags),
					(int32_t)0);
			ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
			ASSERT_EQ(total_size, graph_buf.size[i]);
			ASSERT_EQ(out_flags, graph_buf.flags);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_invalidate_buf_with_vaddr_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t offset_size = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_flush_buf_with_vaddr_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t offset_size = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_graph_buf_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &info), 0);
			compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_free_buf_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_free_buf_with_vaddr_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_import_graph_buf_wh_range) {
	uint64_t j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&graph_buf, &out_buf, out_buf.plane_cnt);
		ASSERT_EQ(do_sys_command(graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_share_info_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_wait_share_status_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			timeout = 0;
			share_client_cnt = 0;
			ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
				(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
			share_client_cnt = 1;
			ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
				(int32_t)0);
			share_client_cnt = 2;
			ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
				(int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_share_info_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt),
					(int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_wait_share_status_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			timeout = 0;
			share_client_cnt = 0;
			ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
			share_client_cnt = 1;
			ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)0);
			share_client_cnt = 2;
			ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_wait_consume_status_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			timeout = 0;
			share_client_cnt = 1;
			ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)0);
			share_client_cnt = 2;
			ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_consume_info_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt),
					(int32_t)0);
			ASSERT_EQ(share_client_cnt, 0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_buffer_process_info_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t pid[MAX_PROCESS_INFO];
	int32_t pid_number = MAX_PROCESS_INFO;
	int32_t ret_num = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, pid_number, &ret_num),
					(int32_t)0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_buf_type_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buffer_type_t type;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type),
					(int32_t)0);
			ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_P(MemRange2Test, test_hb_mem_get_buf_type_and_buf_with_vaddr_wh_range) {
	uint64_t j;
	int32_t i;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	hb_mem_common_buf_t com_outbuf = { 0, };
	hb_mem_buffer_type_t type;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (j = 0; j < sizeof(graph_buf_w)/sizeof(graph_buf_w[0]); j++) {
		printf("%s [%d:%ld] Test w %d and h %d.\n",
			TAG, getpid(), gettid(), graph_buf_w[j], graph_buf_h[j]);
		w = graph_buf_w[j];
		h = graph_buf_h[j];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf),
					(int32_t)0);
			ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
			compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}


/**********************************************************************************************************************
*************************************************COMBINE   TEST********************************************************
**********************************************************************************************************************/
class MemCombineTest:public testing::TestWithParam< testing:: tuple<uint32_t, uint32_t>> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemCombineTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemCombineTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(TestBisValuesCombine1, MemCombineTest, testing::Combine(::testing::Range(4u, 4096u, 1024), ::testing::Range(4u, 4096u, 1024)));
TEST_P(MemCombineTest, test_hb_mem_invalidate_buf_combine) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	uint64_t i;

	offset = (uint64_t)num * 1024;
	offset_size = (uint64_t)num2 * 1024;
	printf("the number : %d, number2 : %d\n", num, num2);

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hb_mem_flush_buf_combine) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	uint64_t i;

	offset = (uint64_t)num * 1024;
	offset_size = (uint64_t)num2 * 1024;
	printf("the number : %d, number2 : %d\n", num, num2);

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hb_mem_is_valid_buf_combine) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	int32_t valid = 0;

	offset = (uint64_t)num * 1024;
	offset_size = (uint64_t)num2 * 1024;
	printf("the number : %d, number2 : %d\n", num, num2);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	if (offset + offset_size > size) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + offset, offset_size, &valid), (int32_t)0);
		ASSERT_EQ(valid, 0);
	} else {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + offset, offset_size, &valid), (int32_t)0);
		ASSERT_EQ(valid, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hb_mem_invalidate_buf_with_vaddr_combine) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	uint64_t i;

	offset = (uint64_t)num * 1024;
	offset_size = (uint64_t)num2 * 1024;
	printf("the number : %d, number2 : %d\n", num, num2);

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hb_mem_flush_buf_with_vaddr_combine) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size = 0;
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	uint64_t i;

	offset = (uint64_t)num * 1024;
	offset_size = (uint64_t)num2 * 1024;
	printf("the number : %d, number2 : %d\n", num, num2);

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (offset + offset_size > size) {
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		} else {
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + offset, offset_size), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hbmem_mmap_combine) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr, offset;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr;
	uint32_t mmap_size = 0;
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	uint64_t page_size = getpagesize();

	offset = ((uint64_t)num * 1024 + page_size) & (~(page_size - 1));
	mmap_size = 1024 * num2;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr + offset, mmap_size, flags);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hbmem_mmap_with_share_id_combine) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr, offset;
	hbmem_addr_t vaddr, vaddr2;
	hb_mem_common_buf_t com_buf = {0, };
	uint8_t *tmp_vaddr;
	uint32_t mmap_size = 0;
	int32_t share_id = 1;
	
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());

	offset = (uint64_t)num * 1024;
	//offset = ((uint64_t)num * 1024 + page_size) & (~(page_size - 1));
	mmap_size = 1024 * num2;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	vaddr2 = hbmem_mmap_with_share_id(paddr + offset, mmap_size, flags, share_id);
	if (offset + mmap_size > size) {
		ASSERT_EQ(vaddr2, 0ULL);
	} else {
		ASSERT_NE(vaddr2, 0ULL);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		tmp_vaddr = (uint8_t *) vaddr2;
		tmp_vaddr[0] = 55;

		hbmem_munmap(vaddr2);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hbmem_cache_invalid_combine) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t offset;
	hbmem_addr_t vaddr;
	uint32_t invalid_size = 0;
	
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());

	offset = (uint64_t)num * 1024;
	invalid_size = 1024 * num2;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr + offset, invalid_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr + offset, invalid_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hbmem_cache_clean_combine) {
	uint32_t size = 1024 * 1024 * 4; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t offset;
	hbmem_addr_t vaddr;
	uint32_t clean_size = 0;

	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	

	offset = (uint64_t)num * 1024;
	clean_size = 1024 * num2;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr + offset, clean_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr + offset, clean_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombineTest, test_hb_mem_create_buf_queue_combine) {
	hb_mem_buf_queue_t queue = {0, };
	uint32_t num = get<0>(GetParam());
	uint32_t num2 = get<1>(GetParam());
	int32_t slot_array[num] = {0, };
	uint8_t out_buf[num2] = {0, };
	uint8_t in_buf[num2] = {0, };
	int64_t timeout = 0;
	//hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	queue.count = num;
	queue.item_size = num2;
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

//use for alloc graph buffer
class MemCombine2Test:public testing::TestWithParam< testing:: tuple<int32_t, int32_t, int32_t, int32_t, int32_t>> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemCombine2Test test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemCombine2Test test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(TestBisValuesCombine2, MemCombine2Test, testing::Combine(::testing::Range(0, HB_MEM_GRAPH_BUF_WH_TYPE_NUM, 1),\
																				  ::testing::Range(0, MAX_HEAP_NUM, 1),\
																				  ::testing::Range(0, MAX_CACHE_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_READ_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_WRITE_FLAG_NUM, 1)));
TEST_P(MemCombine2Test, test_hb_mem_alloc_graph_buf_combine) {
	//get paramter form gtest: w, h, heap_flag, init_flag, cache_flag, read, wirte
	int32_t w = 0, h = 0, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t wh_num = get<0>(GetParam());
	int32_t heap_num = get<1>(GetParam());
	int32_t cache_num = get<2>(GetParam());
	int32_t read_num = get<3>(GetParam());
	int32_t write_num = get<4>(GetParam());
	uint64_t i, k, read_size = 1024;
	int32_t m;
	uint8_t tmp = 0x55;
	int32_t planes;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;

	w = graph_buf_w[wh_num];
	h = graph_buf_h[wh_num];
	flags |= avail_heap_flag[heap_num];
	flags |= avalid_cache_flag[cache_num];
	flags |= avalid_read_flag[read_num];
	flags |= avalid_write_flag[write_num];
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < MAX_POOL_FLAG_NUM; i++) {
		flags |= avalid_pool_flag[i];

		//check w/h
		if ((w <= 0) || (h <= 0)) {
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
				(int32_t)HB_MEM_ERR_INVALID_PARAMS);
			continue;
		}

		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, graph_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		flags &= ((~HB_MEM_USAGE_MEM_POOL) & (~HB_MEM_USAGE_MEM_SHARE_POOL));
		ASSERT_EQ(graph_buf.flags, flags);
		for (m = 0; m < graph_buf.plane_cnt; m++) {
			ASSERT_GE(graph_buf.fd[m], 0);
			ASSERT_GT(graph_buf.share_id[m], 0);
			ASSERT_EQ(graph_buf.size[m], (m == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[m], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[m], 0ULL);
		}

		//check pool flags
		ASSERT_EQ((graph_buf.flags & HB_MEM_USAGE_MEM_POOL), (int64_t)0);
		ASSERT_EQ((graph_buf.flags & HB_MEM_USAGE_MEM_SHARE_POOL), (int64_t)0);

		//check r/w flag
		if (flags & HB_MEM_USAGE_CPU_WRITE_OFTEN) {
			for (k = 0; k < read_size; k++) {
				graph_buf.virt_addr[0][k] = tmp;
			}
		}

		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, graph_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//use for alloc com buffer
class MemCombine3Test:public testing::TestWithParam< testing:: tuple<int32_t, int32_t, int32_t, int32_t>> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemCombine3Test test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemCombine3Test test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(TestBisValuesCombine3, MemCombine3Test, testing::Combine(::testing::Range(0, MAX_HEAP_NUM, 1),\
																				  ::testing::Range(0, MAX_CACHE_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_READ_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_WRITE_FLAG_NUM, 1)));
TEST_P(MemCombine3Test, test_hb_mem_alloc_com_buf_combine) {
	//get paramter form gtest: w, h, heap_flag, init_flag, cache_flag, read, wirte
	uint64_t size, read_size = 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	int32_t heap_num = get<0>(GetParam());
	int32_t cache_num = get<1>(GetParam());
	int32_t read_num = get<2>(GetParam());
	int32_t write_num = get<3>(GetParam());
	uint64_t j, k;
	uint8_t tmp = 0x55;

	size = 1024 * 1024 * 4;
	flags |= avail_heap_flag[heap_num];
	flags |= avalid_cache_flag[cache_num];
	flags |= avalid_read_flag[read_num];
	flags |= avalid_write_flag[write_num];

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (j = 0; j < MAX_POOL_FLAG_NUM; j++) {
		flags |= avalid_pool_flag[j];
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);

		//check info
		ASSERT_GE(com_buf.fd, 0);
		ASSERT_GT(com_buf.share_id, 0);
		ASSERT_EQ(com_buf.size, size);
		ASSERT_GT(com_buf.virt_addr, (uint8_t *)0);
		ASSERT_GT(com_buf.phys_addr, 0ULL);

		//check r/w flag
		if (flags & HB_MEM_USAGE_CPU_WRITE_OFTEN) {
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				com_buf.virt_addr[k] = tmp;
			}
		}

		//check pool flags
		ASSERT_EQ((com_buf.flags & HB_MEM_USAGE_MEM_POOL), (int64_t)0);
		ASSERT_EQ((com_buf.flags & HB_MEM_USAGE_MEM_SHARE_POOL), (int64_t)0);

		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_P(MemCombine3Test, test_hb_mem_pool_create_combine) {
	//get paramter form gtest: w, h, heap_flag, init_flag, cache_flag, read, wirte
	uint64_t size, read_size = 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t heap_num = get<0>(GetParam());
	int32_t cache_num = get<1>(GetParam());
	int32_t read_num = get<2>(GetParam());
	int32_t write_num = get<3>(GetParam());
	uint64_t i, k;
	uint8_t tmp = 0x55;

	size = 1024 * 1024 * 4;
	flags |= avail_heap_flag[heap_num];
	flags |= avalid_cache_flag[cache_num];
	flags |= avalid_read_flag[read_num];
	flags |= avalid_write_flag[write_num];

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < MAX_POOL_FLAG_NUM; i++) {
		flags |= avalid_pool_flag[i];
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		if (flags & HB_MEM_USAGE_CPU_WRITE_OFTEN) {
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				com_buf.virt_addr[k] = tmp;
			}
		}
		ASSERT_NE((com_buf.flags & HB_MEM_USAGE_MEM_POOL), (int64_t)0);
		ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//use for dma copy
class MemCombine4Test:public testing::TestWithParam< testing:: tuple<uint32_t, uint32_t, uint32_t, int32_t, int32_t>> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemCombine4Test test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemCombine4Test test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(TestBisValuesCombine4, MemCombine4Test, testing::Combine(::testing::Range(4u, 4096u, 1024),\
																				  ::testing::Range(4u, 4096u, 1024),\
																				  ::testing::Range(4u, 4096u, 1024),\
																				  ::testing::Range(0, 2, 1),\
																				  ::testing::Range(0, 2, 1)));
TEST_P(MemCombine4Test, test_hbmem_dmacopy_combine) {
	uint32_t size = 1024 * 1024 * 4, i; // 4M
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint8_t *tmp_vaddr;
	uint8_t value = 55;
	uint32_t dmacopy_size = 0, wirte_size = 1024 * 2;
	uint64_t dst_offset, src_offset;
	uint32_t src_num = get<0>(GetParam());
	uint32_t dst_num = get<1>(GetParam());
	uint32_t size_num = get<2>(GetParam());
	int32_t src_cache = get<3>(GetParam());
	int32_t dst_cache = get<4>(GetParam());

	dst_offset = (uint64_t)dst_num * 1024;
	src_offset = (uint64_t)src_num * 1024;
	dmacopy_size = (uint64_t)size_num * 1024;
	if (src_cache == 1) {
		flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	} else {
		flags = BACKEND_TYPE(BACKEND_ION_CMA);
	}
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	if (dst_cache == 1) {
		flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	} else {
		flags = BACKEND_TYPE(BACKEND_ION_CMA);
	}
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	tmp_vaddr = (uint8_t *)(src_vaddr + src_offset);
	for (i = 0; i < wirte_size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	if (((dst_offset + dmacopy_size) > size) | ((src_offset + dmacopy_size) > size)) {
		ASSERT_EQ(hbmem_dmacpy(dst_vaddr + dst_offset, src_vaddr + src_offset, dmacopy_size), (int32_t)-1);
	} else {
		ASSERT_EQ(hbmem_dmacpy(dst_vaddr + dst_offset, src_vaddr + src_offset, dmacopy_size), 0);
		hbmem_cache_invalid(dst_vaddr, size);
		tmp_vaddr = (uint8_t *)(dst_vaddr + dst_offset);
		for (i = 0; i < wirte_size; i++) {
			ASSERT_EQ(tmp_vaddr[i], value);
		}
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

class MemCombine5Test:public testing::TestWithParam< testing:: tuple<uint32_t, int32_t, int32_t, int32_t, int32_t>> {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemCombine5Test test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemCombine5Test test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};
INSTANTIATE_TEST_SUITE_P(TestBisValuesCombine5, MemCombine5Test, testing::Combine(::testing::Range(0u, 11u, 5u),\
																				  ::testing::Range(0, MAX_HEAP_NUM, 1),\
																				  ::testing::Range(0, MAX_CACHE_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_READ_FLAG_NUM, 1),\
																				  ::testing::Range(0, MAX_WRITE_FLAG_NUM, 1)));
TEST_P(MemCombine5Test, test_hb_mem_share_pool_create_combine) {
	//get paramter form gtest: w, h, heap_flag, init_flag, cache_flag, read, wirte
	uint64_t size, read_size = 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	uint32_t num = get<0>(GetParam());
	int32_t heap_num = get<1>(GetParam());
	int32_t cache_num = get<2>(GetParam());
	int32_t read_num = get<3>(GetParam());
	int32_t write_num = get<4>(GetParam());
	uint64_t i, k;
	uint8_t tmp = 0x55;

	size = 1024 * 1024 * 4;
	flags |= avail_heap_flag[heap_num];
	flags |= avalid_cache_flag[cache_num];
	flags |= avalid_read_flag[read_num];
	flags |= avalid_write_flag[write_num];

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < MAX_POOL_FLAG_NUM; i++) {
		flags |= avalid_pool_flag[i];
		if (num == 0) {
			ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			continue;
		} else {
			ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		}
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		if (flags & HB_MEM_USAGE_CPU_WRITE_OFTEN) {
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				com_buf.virt_addr[k] = tmp;
			}
		}
		ASSERT_NE((com_buf.flags & HB_MEM_USAGE_MEM_SHARE_POOL), (int64_t)0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}



}  // namespace test
}  // namespace mem_range
