/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>

#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <stdlib.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <hbmem.h>
#include <fcntl.h>
#include "include/common.h"
#define gettid() syscall(SYS_gettid)

#define TAG "[MemPerformanceTest]"

#define QUEUE_ITEM_CNT 5

using namespace ::testing;

namespace memPerformance {
namespace test {

typedef struct MemPerformanceTestContext {
	int32_t quit;
	int32_t buf_imported;
	int32_t buf_freed;
	int32_t share_client;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	hb_mem_graphic_buf_group_t graph_buf_group;
	hb_mem_pool_t pool;
	hb_mem_share_pool_t share_pool;
} MemPerformanceTestContext;

class MemPerformanceTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemPerformanceTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemPerformanceTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(MemPerformanceTest, test_hbmem_version) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint32_t major, minor, patch;

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_version(&major, &minor, &patch), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_version execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_version execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
}

TEST_F(MemPerformanceTest, test_hbmem_alloc) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr[1000];
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		vaddr[i] = hbmem_alloc(size, flags, lable);
		endTime = get_time_us();
		ASSERT_NE(vaddr[i], 0ULL);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_alloc execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_alloc execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		hbmem_free(vaddr[i]);
	}
}

TEST_F(MemPerformanceTest, test_hbmem_free) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr[1000];
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		vaddr[i] = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr[i], 0ULL);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		hbmem_free(vaddr[i]);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_free execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_free execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
}

TEST_F(MemPerformanceTest, test_hbmem_mmap) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr, paddr;
	hbmem_addr_t vaddr2[1000];
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		vaddr2[i] = hbmem_mmap(paddr, size, flags);
		endTime = get_time_us();
		ASSERT_NE(vaddr, 0ULL);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_mmap execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_mmap execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		hbmem_munmap(vaddr2[i]);
	}

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_mmap_with_share_id) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	hbmem_addr_t vaddr2[1000];
	int32_t share_id = -1;
	uint64_t paddr = 0;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
	ASSERT_NE(share_id, -1);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		vaddr2[i] = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
		endTime = get_time_us();
		ASSERT_NE(vaddr, 0ULL);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_mmap_with_share_id execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_mmap_with_share_id execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		hbmem_munmap(vaddr2[i]);
	}

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_munmap) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr, paddr;
	hbmem_addr_t vaddr2[1000];
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		vaddr2[i] = hbmem_mmap(paddr, size, flags);
		ASSERT_NE(vaddr, 0ULL);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		hbmem_munmap(vaddr2[i]);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_munmap execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_munmap execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_is_cacheable) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_is_cacheable(vaddr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_is_cacheable uncacheable execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_is_cacheable uncacheable execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	hbmem_free(vaddr);

	deltaTime2 = 0;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_is_cacheable(vaddr), 1);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_is_cacheable cacheable execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_is_cacheable cacheable execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_cache_invalid) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		hbmem_cache_invalid(vaddr, size);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_cache_invalid execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_cache_invalid execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_cache_clean) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		hbmem_cache_clean(vaddr, size);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_cache_clean execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_cache_clean execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_phyaddr) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr, paddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		paddr = hbmem_phyaddr(vaddr);
		endTime = get_time_us();
		ASSERT_NE(paddr, 0ULL);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_phyaddr execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_phyaddr execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_virtaddr) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr_out;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		vaddr_out = hbmem_virtaddr(vaddr);
		endTime = get_time_us();
		ASSERT_NE(vaddr_out, 0ULL);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_virtaddr execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_virtaddr execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_info) {
	uint32_t size = (uint32_t)mGlobalTestSize, out_size;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr, start;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), 0);
		endTime = get_time_us();
		ASSERT_EQ(vaddr, start);
		ASSERT_EQ(size, out_size);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_info execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_info execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_dmacpy) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	dst_vaddr = hbmem_alloc(size, flags, lable);
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_NE(src_vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_dmacpy execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_dmacpy execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(dst_vaddr);
	hbmem_free(src_vaddr);
}

TEST_F(MemPerformanceTest, test_hbmem_get_share_id) {
	uint32_t size = (uint32_t)mGlobalTestSize;
	uint64_t flags;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int32_t share_id = -1;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
		endTime = get_time_us();
		ASSERT_NE(share_id, -1);
		deltaTime1 = endTime - startTime;
		printf("%s: hbmem_get_share_id execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hbmem_get_share_id execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	hbmem_free(vaddr);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_version) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint32_t major, minor, patch;

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_version(&major, &minor, &patch), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_version execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_version execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
}

TEST_F(MemPerformanceTest, test_hb_mem_module_open) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_module_open(), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_module_open execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
	printf("%s:number of hb_mem_module_open execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
}

TEST_F(MemPerformanceTest, test_hb_mem_module_close) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_module_open(), 0);
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_module_close(), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_module_close execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_module_close execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_alloc_com_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_alloc_com_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_heap_flag) {
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_initialized_flag) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MAP_INITIALIZED;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_com_buf_initialized_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_com_buf_initialized_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_cache_flag) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_CACHED;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_com_buf_cache_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_com_buf_cache_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_read_write_flag) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_com_buf_read_write_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_com_buf_read_write_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_hw_flag) {
}

TEST_F(MemPerformanceTest, test_hb_mem_get_com_buf) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t buf_info = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &buf_info), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_com_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_com_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_alloc_graph_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_alloc_graph_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_heap_flag) {
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_initialized_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MAP_INITIALIZED;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_graph_buf_initialized_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_graph_buf_initialized_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_cache_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_CACHED;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_graph_buf_cache_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_graph_buf_cache_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_read_write_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_graph_buf_cache_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_graph_buf_cache_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_hw_flag) {
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_format) {
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_com_buf_contiguous_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_alloc_graph_com_buf_contiguous_flag execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_alloc_graph_com_buf_contiguous_flag execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_graphic_buf) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_get_graphic_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_get_graphic_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_free_buf) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_free_buf(com_buf[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_free_buf com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_free_buf com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_free_buf(graph_buf[i].fd[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_free_buf graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_free_buf graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_invalidate_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t j;
	uint8_t tmp = 55;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = graph_buf.size[0];
	offset = 0;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_invalidate_buf graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_invalidate_buf graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	offset_size = size;
	offset = 0;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_invalidate_buf com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_invalidate_buf com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = 0;
	for (j = 0; j < (uint64_t)graph_buf.plane_cnt; j++) {
		offset_size += graph_buf.size[j];
	}
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, graph_buf.size[0] + graph_buf.size[1]), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_invalidate_buf contiguous graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_invalidate_buf contiguous graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_flush_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t j;
	uint8_t tmp = 55;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = graph_buf.size[0];
	offset = 0;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	offset_size = size;
	offset = 0;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = 0;
	for (j = 0; j < (uint64_t)graph_buf.plane_cnt; j++) {
		offset_size += graph_buf.size[j];
	}
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf contiguous graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf contiguous graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_is_valid_buf) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0, valid;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_is_valid_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_is_valid_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_phys_addr) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint64_t phys_addr;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_phys_addr execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_phys_addr execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_invalidate_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t j;
	uint8_t tmp = 55;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = graph_buf.size[0];
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_invalidate_buf_with_vaddr graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_invalidate_buf_with_vaddr graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	offset_size = size;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_invalidate_buf_with_vaddr com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_invalidate_buf_with_vaddr com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = 0;
	for (j = 0; j < (uint64_t)graph_buf.plane_cnt; j++) {
		offset_size += graph_buf.size[j];
	}
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_invalidate_buf_with_vaddr contiguous graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_invalidate_buf_with_vaddr contiguous graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_flush_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t j;
	uint8_t tmp = 55;
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = graph_buf.size[0];
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf_with_vaddr graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf_with_vaddr graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	offset_size = size;
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf_with_vaddr com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf_with_vaddr com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	offset_size = 0;
	for (j = 0; j < (uint64_t)graph_buf.plane_cnt; j++) {
		offset_size += graph_buf.size[j];
	}
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		for (j = 0; j < offset_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_flush_buf_with_vaddr contiguous graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_flush_buf_with_vaddr contiguous graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_buf_info) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint64_t start_virt;
	uint64_t total_size;
	int64_t out_flags;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_buf_info execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_buf_info execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_com_buf_with_vaddr) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t buf_info = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &buf_info), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_com_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_com_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_graph_buf_with_vaddr) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &info), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_get_graphic_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of test_hb_mem_get_graphic_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_share_info) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_share_info execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_share_info execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_get_share_info_with_vaddr) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_get_share_info_with_vaddr execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_get_share_info_with_vaddr execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_wait_share_status) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int32_t share_client_cnt = 2;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_wait_share_status execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_wait_share_status execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_wait_share_status_with_vaddr) {
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int32_t share_client_cnt = 2;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_wait_share_status_with_vaddr execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_wait_share_status_with_vaddr execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_free_buf_with_vaddr) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_free_buf_with_vaddr com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_free_buf_with_vaddr com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf[i].virt_addr[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_free_buf_with_vaddr graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_free_buf_with_vaddr graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_import_com_buf) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf[1000] = {0, };

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	for (i = 0; i < exe_time; i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_import_com_buf graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of execution:%d, import total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; i < exe_time; i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_free_buf graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of execution:%d, free total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_import_graph_buf) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_import_graph_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_import_graph_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_group) {
	hb_mem_graphic_buf_group_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf[i], bitmap),
			(int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_import_graph_buf_group execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_import_graph_buf_group execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_import_graph_buf_group) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_import_graph_buf_group(&graph_buf, &out_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_import_graph_buf_group execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_import_graph_buf_group execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_inc_com_buf_consume_cnt) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 512 * 1024;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), 0);
	for (i = 0; i < exe_time; i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_inc_com_buf_consume_cnt execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of execution:%d, hb_mem_inc_com_buf_consume_cnt total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; i < exe_time; i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: test_hb_mem_dec_consume_cnt execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of execution:%d, hb_mem_dec_consume_cnt total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_create) {
	hb_mem_pool_t pool[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_pool_create execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_pool_create execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_destroy) {
	hb_mem_pool_t pool[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool[i]), 0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_pool_destroy(pool[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_pool_destroy execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_pool_destroy execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_alloc_buf) {
	hb_mem_pool_t pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf[1000] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(size * (uint64_t)exe_time, flags, &pool), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_pool_alloc_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_pool_alloc_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_free_buf) {
	hb_mem_pool_t pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf[1000] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(size * (uint64_t)exe_time, flags, &pool), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &com_buf[i]), 0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_pool_free_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_pool_free_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_get_info) {
	hb_mem_pool_t pool = {0, };
	hb_mem_pool_t out_pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(size * (uint64_t)exe_time, flags, &pool), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_pool_get_info execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_pool_get_info execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_create_buf_queue) {
	hb_mem_buf_queue_t queue[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		queue[i].count = QUEUE_ITEM_CNT;
		queue[i].item_size = sizeof(hb_mem_common_buf_t);
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_create_buf_queue(&queue[i]), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_create_buf_queue execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_create_buf_queue execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_destroy_buf_queue) {
	hb_mem_buf_queue_t queue[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		queue[i].count = QUEUE_ITEM_CNT;
		queue[i].item_size = sizeof(hb_mem_common_buf_t);
		ASSERT_EQ(hb_mem_create_buf_queue(&queue[i]), (int32_t)0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue[i]), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_destroy_buf_queue execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_destroy_buf_queue execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_dequeue_buf) {
	hb_mem_buf_queue_t queue = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	hb_mem_common_buf_t out_buf = {0};
	int32_t slot = 0;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = exe_time;
	queue.item_size = sizeof(hb_mem_common_buf_t);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dequeue_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dequeue_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_queue_buf) {
	hb_mem_buf_queue_t queue = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	hb_mem_common_buf_t out_buf = {0};
	hb_mem_common_buf_t in_buf = {0};
	int64_t timeout = 0;
	int32_t slot_array[1000];

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = exe_time;
	queue.item_size = sizeof(hb_mem_common_buf_t);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_queue_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_queue_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_request_buf) {
	hb_mem_buf_queue_t queue = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	hb_mem_common_buf_t out_buf = {0};
	hb_mem_common_buf_t in_buf = {0};
	int64_t timeout = 0;
	int32_t slot_array[1000];

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = exe_time;
	queue.item_size = sizeof(hb_mem_common_buf_t);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_request_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_request_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_release_buf) {
	hb_mem_buf_queue_t queue = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	hb_mem_common_buf_t out_buf = {0};
	hb_mem_common_buf_t in_buf = {0};
	int64_t timeout = 0;
	int32_t slot_array[1000];

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = exe_time;
	queue.item_size = sizeof(hb_mem_common_buf_t);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_release_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_release_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_cancel_buf) {
	hb_mem_buf_queue_t queue = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	hb_mem_common_buf_t out_buf = {0};
	int64_t timeout = 0;
	int32_t slot_array[1000];

	ASSERT_EQ(hb_mem_module_open(), 0);
	queue.count = exe_time;
	queue.item_size = sizeof(hb_mem_common_buf_t);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_release_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_release_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_share_pool_create) {
	hb_mem_share_pool_t share_pool[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum, buffer_num = 10;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_share_pool_create(buffer_num, size, flags, &share_pool[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_share_pool_create execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_share_pool_create execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_share_pool_destroy) {
	hb_mem_share_pool_t share_pool[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum, buffer_num = 10;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_share_pool_create(buffer_num, size, flags, &share_pool[i]), 0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_share_pool_destroy(share_pool[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_share_pool_destroy execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_share_pool_destroy execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_share_pool_alloc_buf) {
	hb_mem_share_pool_t share_pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf[1000] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(exe_time, size, flags, &share_pool), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf[i]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_share_pool_alloc_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_share_pool_alloc_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_share_pool_free_buf) {
	hb_mem_share_pool_t share_pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;
	hb_mem_common_buf_t com_buf[1000] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(exe_time, size, flags, &share_pool), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf[i]), 0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_share_pool_free_buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_share_pool_free_buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_share_pool_get_info) {
	hb_mem_share_pool_t share_pool = {0, };
	hb_mem_share_pool_t out_pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum, buffer_num = 10;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_share_pool_create(buffer_num, size, flags, &share_pool), 0);
	}

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_share_pool_get_info(share_pool.fd, &out_pool), (int32_t)0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_share_pool_get_info execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_share_pool_get_info execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_pool_buf_and_com_buf_time) {
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t pool_size = 64 * 1024 * 1024, size = 4 * 1024 * 1024;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_common_buf_t out_buf[1000] = {0, };
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_create(pool_size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	startTime = get_time_us();
	for (i = 0; i < exe_time; i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:number of execution:%d, alloc buffer total time:%ld(us)\n", TAG, exe_time, deltaTime1);
	printf("%s: start time: %ld(us), end time: %ld(us)\n", TAG, startTime, endTime);

	startTime = get_time_us();
	for (i = 0; i < exe_time; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &out_buf[i]), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	printf("%s:number of execution:%d, alloc pool buffer time:%ld(us)\n", TAG, exe_time, deltaTime2);
	printf("%s: start time: %ld(us), end time: %ld(us)\n", TAG, startTime, endTime);

	ASSERT_GT(deltaTime1, deltaTime2);

	startTime = get_time_us();
	for (i = 0; i < exe_time; i++) {
		ASSERT_EQ(hb_mem_free_buf(com_buf[i].fd), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:number of execution:%d, free buffer total time:%ld(us)\n", TAG, exe_time, deltaTime1);


	startTime = get_time_us();
	for (i = 0; i < exe_time; i++) {
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf[i].virt_addr), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_dma_copy) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t src_buf = {0, };
	hb_mem_common_buf_t dst_buf = {0, };
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t loop_time = mGlobalLoopNum;
	int32_t i = 0;

	printf("Test size is 0x%lx, loop num: %d\n", size, loop_time);

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_buf), (int32_t)0);

	for (i = 0; i < loop_time; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)src_buf.virt_addr, (uint64_t)dst_buf.virt_addr, size), (int32_t)0);
	}

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(dst_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
}

TEST_F(MemPerformanceTest, test_hb_mem_dma_copy_inline_ecc) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t src_buf = {0, };
	hb_mem_common_buf_t dst_buf = {0, };
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t loop_time = mGlobalLoopNum;
	int32_t i = 0;
	uint64_t startTime, endTime, deltaTime1;

	printf("Test size is 0x%lx, loop num: %d\n", size, loop_time);

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);

	//dma copy: no-line-ecc --> on-line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_buf), (int32_t)0);

	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)src_buf.virt_addr, (uint64_t)dst_buf.virt_addr, size), (int32_t)0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_buf.virt_addr, (uint64_t)src_buf.virt_addr, size), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:src paddr: 0x%lx; dts paddr: 0x%lx\n", TAG, src_buf.phys_addr, dst_buf.phys_addr);
	printf("%s:============DMA COPY:on-line-ecc --> no-line-ecc===============\n", TAG);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(dst_buf.fd), (int32_t)0);

	//dma copy: no-line-ecc --> line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_buf), (int32_t)0);

	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)src_buf.virt_addr, (uint64_t)dst_buf.virt_addr, size), (int32_t)0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_buf.virt_addr, (uint64_t)src_buf.virt_addr, size), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:============DMA COPY:on-line-ecc --> line-ecc===============\n", TAG);
	printf("%s:src paddr: 0x%lx; dts paddr: 0x%lx\n", TAG, src_buf.phys_addr, dst_buf.phys_addr);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(dst_buf.fd), (int32_t)0);

	//dma copy: line-ecc --> on-line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_buf), (int32_t)0);

	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)src_buf.virt_addr, (uint64_t)dst_buf.virt_addr, size), (int32_t)0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_buf.virt_addr, (uint64_t)src_buf.virt_addr, size), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:============DMA COPY:line-ecc --> no-line-ecc===============\n", TAG);
	printf("%s:src paddr: 0x%lx; dts paddr: 0x%lx\n", TAG, src_buf.phys_addr, dst_buf.phys_addr);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(dst_buf.fd), (int32_t)0);

	//dma copy: line-ecc --> line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_buf), (int32_t)0);

	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)src_buf.virt_addr, (uint64_t)dst_buf.virt_addr, size), (int32_t)0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_buf.virt_addr, (uint64_t)src_buf.virt_addr, size), (int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:============DMA COPY:line-ecc --> line-ecc===============\n", TAG);
	printf("%s:src paddr: 0x%lx; dts paddr: 0x%lx\n", TAG, src_buf.phys_addr, dst_buf.phys_addr);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(dst_buf.fd), (int32_t)0);

	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
}

TEST_F(MemPerformanceTest, test_hb_mem_set_inline_ecc) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t src_buf = {0, };
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t loop_time = mGlobalLoopNum;
	int32_t i = 0, index = 0;
	uint64_t startTime, endTime, deltaTime1, j;
	uint8_t tmp[2] = {0x55, 0xAA};
	uint8_t read_data;

	printf("Test size is 0x%lx, loop num: %d\n", size, loop_time);

	ASSERT_EQ(hb_mem_module_open(), (int32_t)0);

	//memory set: no-line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);

	ASSERT_NE((uint64_t)src_buf.virt_addr, 0UL);
	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		index = i % 2;
		for (j = 0; j < size; j++) {
			read_data = src_buf.virt_addr[j];
			src_buf.virt_addr[j] = tmp[index];
		}
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:src paddr: 0x%lx;read data: %d\n", TAG, src_buf.phys_addr, read_data);
	printf("%s:============Memory set:no-line-ecc===============\n", TAG);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);

	//memory set: line-ecc
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_buf), (int32_t)0);

	startTime = get_time_us();
	for (i = 0; i < loop_time; i++) {
		index = i % 2;
		for (j = 0; j < size; j++) {
			read_data = src_buf.virt_addr[j];
			src_buf.virt_addr[j] = tmp[index];
		}
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s:src paddr: 0x%lx;read data: %d\n", TAG, src_buf.phys_addr, read_data);
	printf("%s:============Memory set:line-ecc===============\n", TAG);
	printf("%s:number of execution:%d, free pool buffer time:%ld(us)\n", TAG, loop_time, deltaTime1);

	ASSERT_EQ(hb_mem_free_buf(src_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)0);
}

TEST_F(MemPerformanceTest, test_hb_mem_inc_user_consume_cnt) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}

	printf("test for common buffer\n");
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_inc_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_inc_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);


	printf("test for graphic buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf[i].fd[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_inc_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_inc_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf[i].fd[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_dec_user_consume_cnt) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}

	printf("test for common buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf[i].fd), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);


	printf("test for graphic buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf[i].fd[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_inc_user_consume_cnt_with_vaddr) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}

	printf("test for common buffer\n");
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_inc_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_inc_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);


	printf("test for graphic buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_buf[i].virt_addr[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_inc_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_inc_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf[i].virt_addr[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_dec_user_consume_cnt_with_vaddr) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}

	printf("test for common buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf[i].virt_addr), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt com buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt com buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);


	printf("test for graphic buffer\n");
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf[i].virt_addr[0]), 0);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		printf("%s: hb_mem_dec_user_consume_cnt graph buf execute time:%ld(us)\n", TAG, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of hb_mem_dec_user_consume_cnt graph buf execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_cache_memset) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	startTime = get_time_us();
	memset(com_buf.virt_addr, 0xAA, com_buf.size);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s: no cache memset size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	flags |= HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	startTime = get_time_us();
	memset(com_buf.virt_addr, 0xAA, com_buf.size);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s: cache memset size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_cache_file_write) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t fd, i;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	memset(com_buf.virt_addr, 0xAA, com_buf.size);
	fd = open("no_cahce_test", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ASSERT_GE(fd, 0);
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_GE(fd, 0);
		if (fd >= 0) {
			write(fd, com_buf.virt_addr, com_buf.size);
		} else {
			break;
		}
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		//printf("%s: no cache file write size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	if (fd >= 0)
		close(fd);
	printf("%s:number of no cache file write execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);


	flags |= HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	memset(com_buf.virt_addr, 0xAA, com_buf.size);
	fd = open("cahce_test", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ASSERT_GE(fd, 0);
	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		ASSERT_GE(fd, 0);
		if (fd >= 0) {
			write(fd, com_buf.virt_addr, com_buf.size);
		} else {
			break;
		}
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		//printf("%s: cache file write size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	if (fd >= 0)
		close(fd);
	printf("%s:number of cache file write execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_cache_read) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2 = 0;
	uint64_t size = (uint64_t)mGlobalTestSize;
	int32_t exe_time = mGlobalLoopNum;
	void *malloc_ptr = NULL;

	malloc_ptr = malloc(size);
	ASSERT_NE((uint64_t)malloc_ptr, 0UL);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	memset(com_buf.virt_addr, 0xAA, com_buf.size);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		memcpy(malloc_ptr, com_buf.virt_addr, com_buf.size);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		//printf("%s: no cache file write size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of no cache read(memcpy) execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);


	flags |= HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, 0, com_buf.size), (int32_t)0);
	memset(com_buf.virt_addr, 0xAA, com_buf.size);

	deltaTime2 = 0;
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		startTime = get_time_us();
		memcpy(malloc_ptr, com_buf.virt_addr, com_buf.size);
		endTime = get_time_us();
		deltaTime1 = endTime - startTime;
		//printf("%s: cache file write size: 0x%lx, time :%ld(us)\n", TAG, com_buf.size, deltaTime1);
		deltaTime2 += deltaTime1;
	}
	printf("%s:number of cache read(memcpy) execution:%d, total time:%ld(us)\n", TAG, exe_time, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

static void hb_mem_alloc_com_buf_multi_thread(void *arg)
{
	uint64_t size = (uint64_t)mGlobalTestSize;
	int64_t flags = 0;
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = *((int64_t *)arg);

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_alloc_com_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_free_buf(com_buf[i].fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_com_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_init_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_com_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_com_buf_cache_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_com_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}


static void hb_mem_alloc_graph_buf_multi_thread(void *arg)
{
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = 0;
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;

	flags = *((int64_t *)arg);

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf[i]),
			(int32_t)0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_alloc_com_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_free_buf(graph_buf[i].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_graph_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_init_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_graph_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemPerformanceTest, test_hb_mem_alloc_graph_buf_cache_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_graph_buf_multi_thread, &flags);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_import_com_buf_multi_thread(void *arg)
{
	hb_mem_common_buf_t com_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	MemPerformanceTestContext *ctx = (MemPerformanceTestContext *)arg;

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &com_buf[i]), 0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_import_com_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_free_buf(com_buf[i].fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_import_com_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	MemPerformanceTestContext ctx;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx.com_buf), 0);
	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_import_com_buf_multi_thread, &ctx);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	ASSERT_EQ(hb_mem_free_buf(ctx.com_buf.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_import_graph_buf_multi_thread(void *arg)
{
	hb_mem_graphic_buf_t graph_buf[1000] = {0, };
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	MemPerformanceTestContext *ctx = (MemPerformanceTestContext *)arg;

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &graph_buf[i]), 0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_import_graph_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_free_buf(graph_buf[i].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_import_graph_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	MemPerformanceTestContext ctx;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx.graph_buf),
			(int32_t)0);
	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_import_graph_buf_multi_thread, &ctx);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	ASSERT_EQ(hb_mem_free_buf(ctx.graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_invalidate_buf_multi_thread(void *arg)
{
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	MemPerformanceTestContext *ctx = (MemPerformanceTestContext *)arg;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_invalidate_buf(ctx->com_buf.fd, 0, size), 0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_invalidate_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_invalidate_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	MemPerformanceTestContext ctx;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx.com_buf), 0);
	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_invalidate_buf_multi_thread, &ctx);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	ASSERT_EQ(hb_mem_free_buf(ctx.com_buf.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_flush_buf_multi_thread(void *arg)
{
	uint64_t startTime, endTime, deltaTime1 = 0;
	int32_t exe_time = mGlobalLoopNum;
	int32_t i = 0;
	MemPerformanceTestContext *ctx = (MemPerformanceTestContext *)arg;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_EQ(hb_mem_module_open(), 0);
	startTime = get_time_us();
	for (i = 0; ((i < exe_time) && (i < 1000)); i++) {
		ASSERT_EQ(hb_mem_flush_buf(ctx->com_buf.fd, 0, size), 0);
	}
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	printf("%s [%d:%ld]:number of hb_mem_flush_buf execution:%d, total time:%ld(us)\n", TAG, getpid(), gettid(), exe_time, deltaTime1);

	ASSERT_EQ(hb_mem_module_close(), 0);
}
TEST_F(MemPerformanceTest, test_hb_mem_flush_buf_multi_thread) {
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	int32_t thread_num = mGlobalThreadNum;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	MemPerformanceTestContext ctx;
	uint64_t size = (uint64_t)mGlobalTestSize;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx.com_buf), 0);
	for (i = 0; i < thread_num; i++) {
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_flush_buf_multi_thread, &ctx);
	}

	for (i = 0; i < thread_num; i++) {
		pthread_join(thread_id[i], &retVal);
	}

	ASSERT_EQ(hb_mem_free_buf(ctx.com_buf.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

}  // namespace test
}  // namespace memAllocator
