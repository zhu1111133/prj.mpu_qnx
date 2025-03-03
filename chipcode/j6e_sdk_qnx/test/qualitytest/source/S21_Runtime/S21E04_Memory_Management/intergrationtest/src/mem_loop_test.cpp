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
#include "include/common.h"
#define gettid() syscall(SYS_gettid)

#define TAG "[MemLoopTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memLoop {
namespace test {

typedef struct MemLoopTestContext {
} MemLoopTestContext;

class MemLoopTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemLoopTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemLoopTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

//api test: single interface test/interface series test/interface loop test

/************************************************************************************
*********************************Compatible interface********************************
*************************************************************************************/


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

TEST_F(MemLoopTest, test_hbmem_version_loop) {
	uint32_t major, minor, patch;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	printf("test_hbmem_version_loop, loop number %d", loop_num);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hbmem_version(&major, &minor, &patch), 0);
		ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
		ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
		ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
	}
}

TEST_F(MemLoopTest, test_hbmem_alloc_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_free_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_mmap_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr2;
	uint64_t paddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	for (j = 0; j < loop_num; j++) {
		vaddr2 = hbmem_mmap(paddr, size, flags);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		hbmem_munmap(vaddr2);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemLoopTest, test_hbmem_mmap_with_share_id_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hb_mem_common_buf_t com_buf = {0, };
	hbmem_addr_t vaddr, vaddr2;
	uint64_t paddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;
	int32_t share_id = 1;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	for (j = 0; j < loop_num; j++) {
		vaddr2 = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		hbmem_munmap(vaddr2);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemLoopTest, test_hbmem_munmap_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr2;
	uint64_t paddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	for (j = 0; j < loop_num; j++) {
		vaddr2 = hbmem_mmap(paddr, size, flags);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		hbmem_munmap(vaddr2);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemLoopTest, test_hbmem_is_cacheable_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(hbmem_is_cacheable(vaddr), 1);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(hbmem_is_cacheable(vaddr), 0);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_cache_invalid_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		hbmem_cache_invalid(vaddr, size);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_cache_clean_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		hbmem_cache_clean(vaddr, size);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_phyaddr_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint64_t paddr = 0;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		paddr = hbmem_phyaddr(vaddr);
		ASSERT_NE(paddr, 0ULL);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_virtaddr_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr_out;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		vaddr_out = hbmem_virtaddr(vaddr);
		ASSERT_EQ(vaddr_out, vaddr);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_info_loop) {
	uint32_t size = 1024 * 64, out_size; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, start;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), 0);
		ASSERT_EQ(vaddr, start);
		ASSERT_EQ(size, out_size);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_dmacpy_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		dst_vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(dst_vaddr, 0ULL);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		src_vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(src_vaddr, 0ULL);
		ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
		hbmem_free(src_vaddr);
		hbmem_free(dst_vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemLoopTest, test_hbmem_get_share_id_loop) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t share_id = -1;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	for (j = 0; j < loop_num; j++) {
		vaddr = hbmem_alloc(size, flags, lable);
		ASSERT_NE(vaddr, 0ULL);
		ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
		ASSERT_NE(share_id, -1);
		hbmem_free(vaddr);
		ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

/************************************************************************************
**********************************manager interface**********************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_get_version_loop) {
	uint32_t major, minor, patch;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_get_version(&major, &minor, &patch), 0);
		ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
		ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
		ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
	}
}

TEST_F(MemLoopTest, test_hb_mem_module_open_loop) {
	uint64_t size = 64 *1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	}
}

TEST_F(MemLoopTest, test_hb_mem_module_close_loop) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	}
}

/*
TEST_F(MemLoopTest, test_hb_mem_check_version_loop) {
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_check_version(), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
} */

/************************************************************************************
**********************************memory alloc interface*****************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_alloc_com_buf_loop) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_com_buf_loop) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(com_buf.fd, info.fd);
		ASSERT_GT(com_buf.share_id, 0);
		ASSERT_EQ(com_buf.flags, info.flags);
		ASSERT_EQ(com_buf.size, info.size);
		ASSERT_EQ(com_buf.virt_addr, info.virt_addr);
		ASSERT_EQ(com_buf.phys_addr, info.phys_addr);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_alloc_graph_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_graphic_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_GE(graph_buf.fd[i], 0);
			ASSERT_GE(graph_buf.share_id[i], 0);
			ASSERT_EQ(graph_buf.size[i], (i == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[i], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[i], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_free_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_invalidate_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t offset = 0, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = size;
		ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_flush_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t offset = 0, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = size;
		ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_is_valid_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i, valid;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
			ASSERT_EQ(valid, (int32_t)1);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_phys_addr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t phys_addr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i ++) {
			ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
			ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_invalidate_buf_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = size;
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_flush_buf_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = size;
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		offset_size = graph_buf.size[0];
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_buf_info_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	uint64_t start_virt;
	uint64_t total_size;
	int64_t out_flags;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("/*************com buf test****************/\n");
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags), (int32_t)0);
		ASSERT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
		ASSERT_EQ(total_size, com_buf.size);
		ASSERT_EQ(out_flags, com_buf.flags);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	printf("/*************graphic buf test****************/\n");
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), (int32_t)0);
			ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
			ASSERT_EQ(total_size, graph_buf.size[i]);
			ASSERT_EQ(out_flags, graph_buf.flags);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_com_buf_with_vaddr_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), 0);
		compare_get_common_buf(&com_buf, &info);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_graph_buf_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &info), 0);
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
			compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
			ASSERT_EQ(info.offset[i], 0ULL);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_share_info_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf2 = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 2);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf2), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info(out_buf2.fd[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 2);
		}
		ASSERT_EQ(hb_mem_free_buf(out_buf2.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_share_info_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf2 = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_client_cnt;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 2);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf2), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 2);
		}
		ASSERT_EQ(hb_mem_free_buf(out_buf2.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt), (int32_t)0);
			ASSERT_EQ(share_client_cnt, 1);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_wait_share_status_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_client_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		share_client_cnt = 1;
		ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
			(int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			timeout = 0;
			share_client_cnt = 1;
			ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
				(int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_wait_share_status_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_client_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		share_client_cnt = 1;
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
			(int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			timeout = 0;
			share_client_cnt = 1;
			ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
				(int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_free_buf_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

#define MAX_PROCESS_INFO 16
TEST_F(MemLoopTest, test_hb_mem_get_buffer_process_info_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t pid[MAX_PROCESS_INFO + 1];
	int32_t ret_num;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, 1, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, 1, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
			ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, 1, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
			ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
		}
		ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_buffer_process_info_with_share_id_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t pid[MAX_PROCESS_INFO + 1];
	int32_t ret_num;
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, 1, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(pid[0], getpid());
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, 1, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
			ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, 1, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
			ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(ret_num, 1);
			ASSERT_EQ(pid[0], getpid());
		}
		ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_consume_info_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 64k
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[i], &share_consume_cnt), (int32_t)0);
			ASSERT_EQ(share_consume_cnt, 0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_wait_consume_status_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_consume_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			share_consume_cnt = 0;
			ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_consume_info_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 64k
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_consume_cnt),
				(int32_t)0);
			ASSERT_EQ(share_consume_cnt, 0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_wait_consume_status_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	int32_t share_consume_cnt;
	int64_t timeout = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
			(int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			share_consume_cnt = 0;
			ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_buf_type_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	hb_mem_buffer_type_t type;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
			ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_get_buf_type_and_buf_with_vaddr_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t com_outbuf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j, i;
	hb_mem_buffer_type_t type;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
		compare_get_common_buf(&com_buf, &com_outbuf);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			//ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
			//compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	for (j = 0; j < loop_num; j++) {
		flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < graph_buf.plane_cnt; i++) {
			ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)0);
			ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
			compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

/************************************************************************************
**********************************memory share interface*****************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_import_com_buf_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		compare_import_common_buf(&com_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_import_graph_buf_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t planes;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_info = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		// test import operation
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);

		// free previous buffer
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_inc_com_buf_consume_cnt_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		compare_import_common_buf(&com_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_inc_graph_buf_consume_cnt_loop) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&graph_buf, &out_buf, out_buf.plane_cnt);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_dec_consume_cnt_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		compare_import_common_buf(&com_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_dec_consume_cnt_with_vaddr_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
		compare_import_common_buf(&com_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

/************************************************************************************
**********************************memory pool interface******************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_pool_create_loop) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		assert_mem_pool_info(&pool, size, flags);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		assert_mem_pool_com_info(&pool, &com_buf);
		ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_pool_destroy_loop) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		assert_mem_pool_info(&pool, size, flags);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		assert_mem_pool_com_info(&pool, &com_buf);
		ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_pool_alloc_buf_loop) {
	uint64_t size = 1024 * 1024 * 4; // 4K
	uint64_t alloc_size;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	alloc_size = pool.page_size;
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_pool_free_buf_loop) {
	uint64_t size = 1024 * 1024 * 4; // 4K
	uint64_t alloc_size;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	alloc_size = pool.page_size;
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_pool_get_info_loop) {
	uint64_t size = 1024 * 1024* 4, num; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_pool_t out_pool = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)pool.page_size, 0UL);
		if (pool.page_size == 0) {
			return;
		}
		num = size / pool.page_size;
		assert_mem_pool_info(&pool, size, flags);
		ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		assert_mem_pool_get_info(&pool, &out_pool);
		ASSERT_EQ(out_pool.total_page_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_page_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.page_size, pool.page_size);
		ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

/************************************************************************************
**********************************memory queue interface*****************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_create_buf_queue_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_destroy_buf_queue_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_dequeue_buf_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_graphbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t in_graphbuf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	int32_t slot_array[QUEUE_ITEM_CNT];
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int64_t timeout = 0;
	int32_t j;
	uint32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_graphbuf), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_queue_buf_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_graphbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t in_graphbuf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	int32_t slot_array[QUEUE_ITEM_CNT];
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int64_t timeout = 0;
	int32_t j;
	uint32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_graphbuf), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_request_buf_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_graphbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t in_graphbuf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	int32_t slot_array[QUEUE_ITEM_CNT];
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int64_t timeout = 0;
	int32_t j;
	uint32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_graphbuf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_release_buf_loop) {
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_graphbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t in_graphbuf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	int32_t slot_array[QUEUE_ITEM_CNT];
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int64_t timeout = 0;
	int32_t j;
	uint32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_graphbuf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_cancel_buf_loop) {
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_graphbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t in_graphbuf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	queue.count = QUEUE_ITEM_CNT;
	int32_t slot_array[QUEUE_ITEM_CNT];
	queue.item_size = sizeof(com_buf);
	int32_t loop_num = mGlobalLoopNum;
	int64_t timeout = 0;
	int32_t j;
	uint32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}

	queue.item_size = sizeof(graph_buf);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_graphbuf), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_graphbuf, timeout), (int32_t)0);
		}
		for (uint32_t i = 0; i < queue.count; i++) {
			ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
		}
		ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

/************************************************************************************
********************************memory share pool interface**************************
*************************************************************************************/
TEST_F(MemLoopTest, test_hb_mem_share_pool_create_loop) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		assert_mem_share_pool_info(&pool, num, size, flags);
		ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_share_pool_destroy_loop) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		assert_mem_share_pool_info(&pool, num, size, flags);
		ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_share_pool_alloc_buf_loop) {
	uint32_t num = 10;
	uint64_t size = 1024 * 64; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	}
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_share_pool_free_buf_loop) {
	uint32_t num = 10;
	uint64_t size = 1024 * 64; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = { 0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	}
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_share_pool_get_info_loop) {
	uint32_t num = 10;
	uint64_t size = 1024 * 64; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_share_pool_t out_pool = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		assert_mem_share_pool_info(&pool, num, size, flags);
		ASSERT_EQ(hb_mem_share_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		ASSERT_EQ(out_pool.total_buf_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_buf_cnt, (int32_t)num);
		ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_inc_user_consume_cnt_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemLoopTest, test_hb_mem_inc_user_consume_cnt_with_vaddr_loop) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t loop_num = mGlobalLoopNum;
	int32_t j;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (j = 0; j < loop_num; j++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[0]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

}  // namespace test
}  // namespace memAllocator